# The real street plan of Paris, cleaned up for traffic: reads what tools fetched from OpenStreetMap (c) OpenStreetMap contributors, ODbL,
# and makes a network of junctions and stretches of road out of it. Used by pack.py.
import json, glob, math, os, re, unicodedata, zlib
from collections import defaultdict, Counter

LON0, LAT0 = 2.3370, 48.8525     # the origin of the map, near the Odeon
KX, KZ = 73388.0, 111207.0       # metres a degree there
X0, X1, Z0, Z1 = -5120, 5120, -4416, 4416
def P(lon, lat): return ((lon - LON0) * KX, (LAT0 - lat) * KZ)   # x east, z south

# How far one can drive: inside the boulevards on the edge of the city, and the frame of the map.
LIMIT = [P(*q) for q in [(2.2684, 48.8915), (2.2684, 48.8385), (2.2700, 48.8372), (2.2790, 48.8352), (2.2870, 48.8318), (2.2930, 48.8302), (2.3045, 48.8268),
         (2.3125, 48.8256), (2.3250, 48.8219), (2.3350, 48.8196), (2.3440, 48.8176), (2.3560, 48.8182), (2.3645, 48.8187), (2.3755, 48.8217), (2.3850, 48.8262),
         (2.3950, 48.8302), (2.4040, 48.8330), (2.4060, 48.8345), (2.4060, 48.8915)]]

def inside(poly, x, z):
    r = False
    for i in range(len(poly)):
        (ax, az), (bx, bz) = poly[i], poly[i - 1]
        if (az > z) != (bz > z) and x < (bx - ax) * (z - az) / (bz - az) + ax: r = not r
    return r

def load(raw, name):
    o = {}
    for f in sorted(glob.glob(os.path.join(raw, name + ".*.json"))):
        for e in json.load(open(f))["elements"]: o[(e["type"], e["id"])] = e
    return list(o.values())

# Names given after 2002, and what the place was called then. Only where the earlier name is certain.
THEN = {"QUAI JACQUES CHIRAC": "QUAI BRANLY", "QUAI FRANCOIS MITTERRAND": "QUAI DU LOUVRE", "QUAI AIME CESAIRE": "QUAI DES TUILERIES",
        "QUAI VALERY GISCARD D'ESTAING": "QUAI ANATOLE FRANCE", "QUAI DE LA CORSE - PASQUALE PAOLI": "QUAI DE LA CORSE",
        "QUAI DU MARCHE NEUF - MAURICE GRIMAUD": "QUAI DU MARCHE NEUF", "PETIT-PONT - CARDINAL LUSTIGER": "PETIT-PONT",
        "PONT DE GRENELLE - CADETS DE SAUMUR": "PONT DE GRENELLE", "PLACE DU PONT-NEUF - CHRISTO ET JEANNE-CLAUDE": "PLACE DU PONT-NEUF",
        "PLACE DE L'EUROPE - SIMONE VEIL": "PLACE DE L'EUROPE", "PLACE DE FONTENOY - UNESCO": "PLACE DE FONTENOY",
        "ROND-POINT DES CHAMPS-ELYSEES - MARCEL DASSAULT": "ROND-POINT DES CHAMPS-ELYSEES", "PARVIS NOTRE-DAME - PLACE JEAN-PAUL II": "PLACE DU PARVIS NOTRE-DAME",
        "BD MARGUERITE DE ROCHECHOUART": "BD DE ROCHECHOUART", "RUE MARGUERITE DE ROCHECHOUART": "RUE DE ROCHECHOUART",
        "RUE CATHERINE DE LA ROCHEFOUCAULD": "RUE LA ROCHEFOUCAULD", "RUE LOUISE-EMILIE DE LA TOUR D'AUVERGNE": "RUE DE LA TOUR D'AUVERGNE",
        "RUE MARIE-ELEONORE DE BELLEFOND": "RUE DE BELLEFOND", "SQUARE LOUISE MICHEL": "SQUARE WILLETTE", "JARDIN NELSON MANDELA": "JARDIN DES HALLES"}

def clean(s):  # names in capitals, without accents
    s = s.replace("\u2019", "'").replace("\u0153", "oe").replace("\u0152", "OE").replace("\u2013", "-").replace("\u2014", "-")
    s = unicodedata.normalize("NFD", s)
    s = "".join(c for c in s if not unicodedata.combining(c)).upper()
    s = re.sub(r"[^A-Z0-9 '\-.,/]", "", s).strip()
    for a, b in (("BOULEVARD ", "BD "), ("AVENUE ", "AV "), ("PLACE DE LA PORTE", "PORTE")):
        if s.startswith(a): s = b + s[len(a):]
    return THEN.get(s, s)

CLASS = ["motorway", "trunk", "primary", "secondary", "tertiary", "unclassified", "residential", "living_street"]
HASH = lambda *a: zlib.crc32(repr(a).encode()) / 2**32

class Edge:
    __slots__ = ("a", "b", "pts", "ids", "name", "cls", "one", "nf", "nb", "ring", "bridge", "link", "sett", "hw", "sw", "park", "way", "off", "low", "dead")

def length(p): return sum(math.dist(p[i], p[i - 1]) for i in range(1, len(p)))

def lanes(e, t):
    n = 0
    try: n = int(t.get("lanes", "0").split(";")[0])
    except ValueError: pass
    c = e.cls
    if e.one:
        e.nf, e.nb = n or (2 if c in ("primary", "trunk") else 1), 0
        if c in ("primary", "secondary") and not e.ring and not e.link:  # what bus and cycle lanes have taken since 2002 goes back to the cars
            e.nf = max(e.nf, 3 if e.name == "PONT AU CHANGE" else 2)
    else:
        def g(k):
            try: return int(t.get(k, "0"))
            except ValueError: return 0
        n = max(2, n or (4 if c == "primary" else 2))
        f, b = g("lanes:forward"), g("lanes:backward")
        if f and b: e.nf, e.nb = f, b
        elif f: e.nf, e.nb = f, max(1, n - f)
        elif b: e.nf, e.nb = max(1, n - b), b
        else: e.nf, e.nb = (n + 1) // 2, max(1, n // 2)
    e.nf, e.nb = min(e.nf, 5), min(e.nb, 4)

def widths(e):  # half width of the roadway, kerb to centre; pavement; sides where cars are parked (1 right, 2 left)
    h = HASH(e.name, e.cls)
    n, c = e.nf + e.nb, e.cls
    w = 3.2 if c in ("primary", "trunk", "secondary") else 3.1 if n > 1 else 3.6
    if e.ring or e.link: e.park = 0
    elif c in ("residential", "unclassified", "tertiary"): e.park = 3 if n > 1 or h < .45 or c == "tertiary" else 1 if h < .8 else 2
    elif c == "living_street": e.park = 0 if h < .6 else 1
    else: e.park = 3 if n <= 3 else 1 if n <= 4 and e.one else 0
    if e.bridge: e.park = 0
    left, right = (2.15 if e.park & 2 else .35 if n > 1 else .15), (2.15 if e.park & 1 else .35 if n > 1 else .15)
    if e.link or (e.ring and n == 1): w = max(w, 4.0)
    e.hw = round((n * w + left + right) / 2, 2)
    x = -e.hw + left  # from the left kerb, seen along the road
    e.off = [round(x + w * (i + .5), 2) for i in range(n)]
    e.sw = {"primary": 6.0, "trunk": 5.0, "secondary": 4.6, "tertiary": 3.6, "unclassified": 2.9, "residential": 2.7, "living_street": 1.9}.get(c, 3.0)
    if c in ("primary", "secondary") and n >= 4: e.sw += 1.6
    if c == "residential" and h > .7: e.sw += .8
    if e.link: e.sw = min(e.sw, 3.2)
    if e.bridge: e.sw = 3.2

BRIDGED = set()  # pairs of neighbouring points between which a street lies on a bridge

UNDER = []  # roads below ground: read() puts them here instead of among the streets

def beside(pts, others, near=15.0):  # how much of a road has one of the others running along it
    hit = n = 0
    for (ax, az), (bx, bz) in zip(pts, pts[1:]):
        L = math.dist((ax, az), (bx, bz))
        m = max(1, int(L / 8))
        for i in range(m):
            x, z = ax + (bx - ax) * (i + .5) / m, az + (bz - az) * (i + .5) / m
            n += L / m
            for q in others:
                if any(math.dist(u, v) > .5 and abs((bx - ax) * (v[0] - u[0]) + (bz - az) * (v[1] - u[1])) > .9 * L * math.dist(u, v) and gap(x, z, u, v) < near for u, v in zip(q, q[1:])):
                    hit += L / m
                    break
    return hit / max(n, .1)

def gap(x, z, a, b):  # from a point sideways to a stretch; one that lies ahead or behind does not count
    dx, dz = b[0] - a[0], b[1] - a[1]
    t = ((x - a[0]) * dx + (z - a[1]) * dz) / (dx * dx + dz * dz or 1)
    return math.hypot(a[0] + t * dx - x, a[1] + t * dz - z) if -.05 < t < 1.05 else 1e9

def box(p, m=0): return min(q[0] for q in p) - m, max(q[0] for q in p) + m, min(q[1] for q in p) - m, max(q[1] for q in p) + m
def meet(a, b): return a[0] <= b[1] and b[0] <= a[1] and a[2] <= b[3] and b[2] <= a[3]

def shallow(ways):
    """Streets that only pass under a railway or a viaduct stay on the level of the ground, so they are streets like all others; where such a short one passes
    under another street, the two meet at a crossing instead. What dives below houses, or beside a roadway that stays up, is left out, see stumps().
    Returns all ways, with the new corners put into those that are crossed, and the names of the streets it opened."""
    up = {}
    def root(q):
        while up.get(q, q) != q: q = up[q]
        return q
    for w, *_ in UNDER:
        for a, b in zip(w["nodes"], w["nodes"][1:]):
            if root(a) != root(b): up[root(b)] = root(a)
    chain = defaultdict(list)
    for u in UNDER: chain[root(u[0]["nodes"][0])].append(u)
    ends = {q for w, *_ in ways for q in w["nodes"]}
    boxes = [box(p) for *_, p in ways]
    side = lambda a, b, c: (b[0] - a[0]) * (c[1] - a[1]) - (b[1] - a[1]) * (c[0] - a[0])
    cut, names, fresh = defaultdict(list), set(), 0  # way -> [(stretch, how far along it, node, point)]
    for l in chain.values():
        if sum(length(p) for *_, p in l) > 130 or any(t.get("tunnel") == "building_passage" or (t.get("covered") == "yes" and length(p) > 30) for _, t, _, p in l): continue
        nodes = Counter(q for w, *_ in l for q in (w["nodes"][0], w["nodes"][-1]))
        tips = {q for q, n in nodes.items() if n == 1}
        if not tips or any(q not in ends for q in tips): continue
        around = box([c for *_, p in l for c in p], 16)
        near = [i for i, k in enumerate(boxes) if meet(k, around)]
        if sum(length(p) * beside(p, [ways[i][3] for i in near if not tips & set(ways[i][0]["nodes"])]) for *_, p in l) > .5 * sum(length(p) for *_, p in l): continue
        new = []
        for w, t, k, p in l:
            here = len(ways)
            for m, (a, b) in enumerate(zip(p, p[1:])):
                for i in near:
                    q = ways[i][3]
                    for n, (c, d) in enumerate(zip(q, q[1:])):
                        if side(a, b, c) * side(a, b, d) < 0 and side(c, d, a) * side(c, d, b) < 0:
                            u, v = side(c, d, a) / (side(c, d, a) - side(c, d, b)), side(a, b, c) / (side(a, b, c) - side(a, b, d))
                            at = (a[0] + (b[0] - a[0]) * u, a[1] + (b[1] - a[1]) * u)
                            fresh += 1
                            cut[here].append((m, u, -7000 - fresh, at)); cut[i].append((n, v, -7000 - fresh, at))
            ways.append((w, t, k, p)); boxes.append(box(p)); new.append(w["id"])
        names.add(clean(l[0][1].get("name", "-")))
        UNDER[:] = [u for u in UNDER if u[0]["id"] not in new]
    for i, l in cut.items():
        w, t, k, p = ways[i]
        n, p = list(w["nodes"]), list(p)
        for m, u, q, c in sorted(l, reverse=True): n.insert(m + 1, q); p.insert(m + 1, c)
        ways[i] = (dict(w, nodes=n), t, k, p)
    return ways, names

def stumps(edges, at, log=print):
    """Takes away the roads that lead nowhere but into a tunnel that is not in the game: the lanes that dive under a square or a bridge, where others stay up."""
    mouth, gone, far = {q for w, *_ in UNDER for q in w["nodes"]}, 0, 0
    lost = [p for *_, p in UNDER]
    while True:
        inc = incident(edges)
        ends = [(e, q) for e in edges for q in (e.a, e.b) if q in mouth and len(inc[q]) == 1]
        blind = {id(e) for e, _ in ends}
        drop = []
        for e, q in ends:
            if e.ring or e.low or id(e) in {id(d) for d in drop}: continue
            L, around = length(e.pts), box(e.pts, 16)
            if L < 45 or e.cls == "primary" or (e.one and e.cls in ("secondary", "tertiary")) or beside(e.pts, [f.pts for f in edges if id(f) not in blind and meet(box(f.pts), around)]) > .55:
                drop.append(e)
                lost.append(e.pts)
                mouth.add(e.b if e.a == q else e.a)
                gone += 1
                far += L
        if not drop: break
        no = {id(e) for e in drop}
        edges = join([e for e in edges if id(e) not in no], at)
    wide = 0
    for e in edges:  # the lanes beside them take over their traffic, so none of them stays a single one
        if not e.one or e.ring or e.low or e.nf > 1 or e.cls not in ("primary", "secondary") and e.name not in ("QUAI BRANLY", "QUAI DE BERCY"): continue
        around = box(e.pts, 16)
        if beside(e.pts, [p for p in lost if meet(box(p), around)]) > .5: e.nf = 2; wide += 1
    log("roads into tunnels left out:", gone, "stretches,", round(far), "m;", wide, "beside them made wider")
    return edges

def read(raw):
    out, foot, areas = [], [], []
    for w in load(raw, "streets"):
        if w["type"] != "way" or "geometry" not in w: continue
        t = w["tags"]
        h = t["highway"]
        k = h.replace("_link", "")
        pts = [P(g["lon"], g["lat"]) for g in w["geometry"]]
        try: lay = int(re.split(";", t.get("layer", "0"))[0] or 0)
        except ValueError: lay = 0
        if t.get("bridge", "no") != "no": BRIDGED.update(frozenset(k) for k in zip(w["nodes"], w["nodes"][1:]))
        if t.get("tunnel") in ("yes", "building_passage") or lay < 0 or t.get("covered") == "yes":
            if k in CLASS and k not in ("motorway", "trunk") and h not in ("pedestrian", "steps") and t.get("area") != "yes" and t.get("access") not in ("private", "no", "customers"):
                UNDER.append((w, t, k, pts))
            continue
        if h in ("pedestrian", "steps"):
            if t.get("area") == "yes": areas.append((pts, t))
            else: foot.append((pts, w["nodes"], t))
            continue
        if t.get("area") == "yes" or k not in CLASS: continue
        if t.get("access") in ("private", "no", "customers") or t.get("motor_vehicle") == "private": continue
        if k in ("motorway", "trunk"): continue            # the ring road lies outside
        out.append((w, t, k, pts))
    return out, foot, areas

def network(raw, log=print):
    ways, foot, areas = read(raw)
    ways, names = shallow(ways)
    log("streets under railways, viaducts and other streets:", ", ".join(sorted(names)))
    deg = Counter()
    for w, t, k, pts in ways:
        n = w["nodes"]
        for i, q in enumerate(n): deg[q] += 1 if i in (0, len(n) - 1) else 2
        if n[0] == n[-1]: deg[n[0]] += 1
    at, edges = {}, []
    for w, t, k, pts in ways:
        n = w["nodes"]
        one = t.get("oneway") in ("yes", "-1", "1", "true") or t.get("junction") in ("roundabout", "circular")
        if t.get("oneway") == "-1": n, pts = n[::-1], pts[::-1]
        s = 0
        for i in range(1, len(n)):
            if i < len(n) - 1 and deg[n[i]] < 3: continue
            e = Edge()
            e.a, e.b, e.pts, e.ids = n[s], n[i], pts[s:i + 1], n[s:i + 1]
            e.name, e.cls, e.one, e.way = clean(t.get("name", "")), k, one, t
            e.ring = t.get("junction") in ("roundabout", "circular")
            e.bridge, e.link, e.sett = t.get("bridge", "no") != "no", t["highway"].endswith("_link"), t.get("surface") == "sett"
            e.low = e.dead = False
            lanes(e, t)
            at[e.a], at[e.b] = e.pts[0], e.pts[-1]
            s = i
            if all(inside(LIMIT, *q) and X0 + 30 < q[0] < X1 - 30 and Z0 + 30 < q[1] < Z1 - 30 for q in (e.pts[0], e.pts[-1], e.pts[len(e.pts) // 2])): edges.append(e)
    log(len(edges), "stretches", round(sum(length(e.pts) for e in edges) / 1000), "km")
    return edges, at, foot, areas

def incident(edges):
    d = defaultdict(list)
    for e in edges:
        d[e.a].append(e)
        d[e.b].append(e)
    return d

def strong(edges, allowed):  # the largest set of stretches among which one can drive from any to any other
    # states: (edge, direction). Tarjan without recursion
    st, idx = [], {}
    for e in edges:
        for d in ((0,) if e.one else (0, 1)): idx[(id(e), d)] = len(st); st.append((e, d))
    out = defaultdict(list)
    for i, (e, d) in enumerate(st): out[e.a if d == 0 else e.b].append(i)
    nxt = []
    for e, d in st:
        n = e.b if d == 0 else e.a
        nxt.append([j for j in out[n] if (st[j][0] is not e or len(out[n]) == 1) and allowed(n, e, d, *st[j])])
    N = len(st); num = [0] * N; low = [0] * N; on = [False] * N; stack = []; comp = [-1] * N; c = 0; cnt = 0
    for r in range(N):
        if num[r]: continue
        work = [(r, 0)]
        while work:
            v, i = work.pop()
            if i == 0:
                cnt += 1; num[v] = low[v] = cnt; stack.append(v); on[v] = True
            rec = False
            for k in range(i, len(nxt[v])):
                w = nxt[v][k]
                if not num[w]:
                    work.append((v, k + 1)); work.append((w, 0)); rec = True; break
                if on[w]: low[v] = min(low[v], num[w])
            if rec: continue
            if low[v] == num[v]:
                while True:
                    w = stack.pop(); on[w] = False; comp[w] = c
                    if w == v: break
                c += 1
            if work: low[work[-1][0]] = min(low[work[-1][0]], low[v])
    big = Counter(comp).most_common(1)[0][0]
    good = set()
    for i, (e, d) in enumerate(st):
        if comp[i] == big: good.add(id(e))
    return good

def join(edges, at, log=print):  # melts nodes with two ends into one stretch
    while True:
        inc, n = incident(edges), 0
        gone = set()
        for q, l in inc.items():
            if len(l) != 2 or l[0] is l[1] or id(l[0]) in gone or id(l[1]) in gone: continue
            e, f = l
            if e.ring != f.ring or e.link != f.link: continue
            if e.one != f.one: continue
            if e.one:
                if e.b != q: e, f = f, e
                if e.b != q or f.a != q: continue
            else:
                def turn(x):
                    x.a, x.b, x.pts, x.ids, x.nf, x.nb = x.b, x.a, x.pts[::-1], x.ids[::-1], x.nb, x.nf
                if e.b != q: turn(e)
                if f.a != q: turn(f)
            if e.a == f.b and length(e.pts) + length(f.pts) < 60: continue
            if e.name != f.name and min(length(e.pts), length(f.pts)) > 45: continue
            if e.bridge != f.bridge and min(length(e.pts), length(f.pts)) > 25: continue
            main = e if length(e.pts) >= length(f.pts) else f
            e.pts, e.ids, e.b = e.pts + f.pts[1:], e.ids + f.ids[1:], f.b
            if main is f:
                for k in ("name", "cls", "nf", "nb", "bridge", "sett", "way"): setattr(e, k, getattr(f, k))
            gone.add(id(f)); gone.add(id(e)); f.dead = True; n += 1
        edges = [e for e in edges if not e.dead]
        if not n: break
    return edges

def cluster(edges, at, log=print):
    """Junctions of several nodes, as where a street crosses the two roadways of a boulevard, become one. Returns node -> junction."""
    up = {}
    def root(q):
        while up.get(q, q) != q: q = up[q]
        return q
    inc = incident(edges)
    members = defaultdict(set)
    for q in inc: members[q].add(q)
    def away(e, q):  # heading out of node q along e
        p = e.pts if e.a == q else e.pts[::-1]
        i = 1
        while i < len(p) - 1 and math.dist(p[0], p[i]) < 6: i += 1
        d = (p[i][0] - p[0][0], p[i][1] - p[0][1]); L = math.hypot(*d) or 1
        return d[0] / L, d[1] / L
    def pair(e):  # does it lead from one roadway of a boulevard to the other?
        d = away(e, e.a)
        flow = []
        for q in (e.a, e.b):
            s = 0
            for f in inc[q]:
                if f is e or not f.one: continue
                u = away(f, q)
                if abs(u[0] * d[0] + u[1] * d[1]) > .6: continue
                c = d[0] * u[1] - d[1] * u[0]
                s += c if f.a == q else -c
            flow.append(s)
        return flow[0] * flow[1] < -.3
    order = sorted((e for e in edges), key=lambda e: length(e.pts))
    ringlen = Counter()
    for e in edges:
        if e.ring: ringlen[e.name] += length(e.pts)
    for e in order:
        L = length(e.pts)
        if L > 34: break
        small = e.ring and ringlen[e.name] < 75
        if e.ring and not small: continue
        if e.bridge and L > 10: continue
        if not (small or L < 13 or (L < 20 and (e.link or len(inc[e.a]) + len(inc[e.b]) > 6)) or pair(e)): continue
        a, b = root(e.a), root(e.b)
        if a == b: continue
        m = members[a] | members[b]
        if any(any(f.ring and ringlen[f.name] >= 75 for f in inc[q]) for q in m) and L > 13: continue
        xs, zs = [at[q][0] for q in m], [at[q][1] for q in m]
        if math.hypot(max(xs) - min(xs), max(zs) - min(zs)) > 48: continue
        up[b] = a; members[a] = m; members.pop(b, None)
    return {q: root(q) for q in inc}

def within(edges, J):
    """For every junction of several nodes: which of its nodes can be driven to from which, along the short stretches inside it."""
    step = defaultdict(set)
    for e in edges:
        if J[e.a] == J[e.b]:
            step[e.a].add(e.b)
            if not e.one: step[e.b].add(e.a)
    memo = {}
    def reach(q):
        if q not in memo:
            seen, todo = {q}, [q]
            while todo:
                for r in step[todo.pop()]:
                    if r not in seen: seen.add(r); todo.append(r)
            memo[q] = seen
        return memo[q]
    return reach

def usable(edges, at, log=print):
    """Leaves out what cannot be reached, and opens dead ends in one-way streets to both directions."""
    opened = 0
    for turn in range(12):
        J = cluster(edges, at)
        reach = within(edges, J)
        net = [e for e in edges if J[e.a] != J[e.b]]
        class V:  # the same stretch between junctions
            __slots__ = ("a", "b", "one", "e")
        vs = []
        for e in net:
            v = V(); v.a, v.b, v.one, v.e = J[e.a], J[e.b], e.one, e; vs.append(v)
        def allowed(n, e, d, f, g):
            u, w = e.e.b if d == 0 else e.e.a, f.e.a if g == 0 else f.e.b
            return u == w or w in reach(u)
        good = strong(vs, allowed)
        bad = [v.e for v in vs if id(v) not in good]
        if not bad: break
        flip = [e for e in bad if e.one and not e.ring and not e.low and length(e.pts) > 8] if turn < 6 else []
        if turn < 6 and flip:
            for e in flip:
                e.one = False
                n = e.nf
                e.nf, e.nb = max(1, (n + 1) // 2), max(1, n // 2)
                opened += 1
        else:
            keep = {id(v.e) for v in vs if id(v) in good}
            ok = {q for e in net if id(e) in keep for q in (J[e.a], J[e.b])}
            edges = [e for e in edges if id(e) in keep or (J[e.a] == J[e.b] and J[e.a] in ok)]
            edges = join(edges, at)
    log("left out what no car can reach:", len(edges), "stretches,", opened, "opened to both directions, rounds", turn)
    J = cluster(edges, at)
    return edges, J
