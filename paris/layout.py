# Puts the city together: junctions, streets, pavements, building lines, water, parks. The result is a plain dictionary that pack.py writes out.
import math, os, time
import numpy as np
from collections import defaultdict, Counter
import streets as S, ground as G, blocks as B
from ground import X0, Z0, NX, NZ, lay, field, signed, area

# Streets that were open to cars in 2002 and are closed or narrowed today: name -> class, lanes along, lanes back
OLD = {"RUE DE RIVOLI": ("secondary", 3, 0), "RUE SAINT-ANTOINE": ("secondary", 2, 2)}
# Two bridges that are missing in the data because they are closed to cars today, from (lon, lat) to (lon, lat), and footbridges
BRIDGES = [("PONT D'IENA", "primary", 2, 2, [(2.29108, 48.86056), (2.29330, 48.85905)]),
           ("PONT DU CARROUSEL", "secondary", 2, 1, [(2.33265, 48.86010), (2.33330, 48.85845)])]
FOOT = [("PONT DES ARTS", [(2.33790, 48.85905), (2.33700, 48.85760)]), ("PASSERELLE DEBILLY", [(2.29655, 48.86325), (2.29750, 48.86205)]),
        ("PASSERELLE SENGHOR", [(2.32430, 48.86250), (2.32530, 48.86110)]), ("PASSERELLE SIMONE DE BEAUVOIR", [(2.37580, 48.83440), (2.37890, 48.83620)])]

# Squares and forecourts that stay open though the data shows no square there: (lon, lat, radius)
OPEN = [(2.32115, 48.86555, 175), (2.36915, 48.85300, 75), (2.36880, 48.85160, 60), (2.28760, 48.86270, 120), (2.39590, 48.84840, 105), (2.34700, 48.85800, 45),
        (2.33170, 48.87110, 60), (2.31370, 48.86050, 130), (2.31300, 48.85830, 130), (2.29450, 48.85820, 110), (2.34880, 48.85330, 70), (2.32960, 48.86750, 62),
        (2.36330, 48.86740, 100), (2.35590, 48.83110, 80), (2.33250, 48.83390, 60), (2.33780, 48.86080, 0)]

def val(F, p):
    i, j = int(round(p[0] - X0)), int(round(p[1] - Z0))
    return float(F[j, i]) if 0 <= i < NX and 0 <= j < NZ else 60.0

def along(p, step):
    for a, b in zip(p, p[1:]):
        n = int(math.dist(a, b) / step) + 1
        for k in range(n): yield (a[0] + (b[0] - a[0]) * (k + .5) / n, a[1] + (b[1] - a[1]) * (k + .5) / n)

def add_bridge(E, at, name, cls, nf, nb, line):
    """Ties a road by hand into the network: each end goes to the nearest junction or splits the nearest stretch."""
    ends = []
    for q in (line[0], line[-1]):
        p = S.P(*q)
        best = min(((math.dist(p, c), e, i) for e in E for i, c in enumerate(e.pts) if e.cls not in ("living_street",)), key=lambda t: t[0])
        d, e, i = best
        if i in (0, len(e.pts) - 1): ends.append(e.a if i == 0 else e.b); continue
        f = S.Edge()
        for k in S.Edge.__slots__: setattr(f, k, getattr(e, k, None))
        n = e.ids[i]
        f.a, f.pts, f.ids = n, e.pts[i:], e.ids[i:]
        e.b, e.pts, e.ids = n, e.pts[:i + 1], e.ids[:i + 1]
        at[n] = e.pts[-1]
        E.append(f); ends.append(n)
    e = S.Edge()
    e.a, e.b = ends
    e.pts = [at[ends[0]], at[ends[1]]]
    e.ids = list(ends)
    e.name, e.cls, e.one, e.nf, e.nb, e.ring, e.bridge, e.link, e.sett, e.low, e.dead, e.way = name, cls, False, nf, nb, False, True, False, False, False, False, {}
    E.append(e)

HOUSE = 8.0  # the least depth of ground, in metres, that gets a house

FORMAL = [(-757, -1242), (-46, 643), (60, -1390), (1665, 940)]  # Tuileries, Luxembourg, Palais-Royal, Jardin des Plantes: gravel is right there

def lawns_of_ours(parks, lawns, paths, lakes, pad, hard):
    """The plan shows the lawns of some parks, or of one half of them, and leaves the rest bare. There: lawns with winding paths between them, made up."""
    out = []
    strict = [q[0] for q in parks if any(S.inside(q[0], *f) for f in FORMAL)]
    for k, (o, holes, name, grave) in enumerate(parks):
        mid = (sum(p[0] for p in o) / len(o), sum(p[1] for p in o) / len(o))
        if grave or abs(area(o)) < 900 or any(S.inside(r, *mid) for r in strict) or any(S.inside(o, *q) for q in FORMAL): continue
        i0, i1 = max(0, int(min(p[0] for p in o) - X0) - 2), min(NX, int(max(p[0] for p in o) - X0) + 3)
        j0, j1 = max(0, int(min(p[1] for p in o) - Z0) - 2), min(NZ, int(max(p[1] for p in o) - Z0) + 3)
        if i1 - i0 < 12 or j1 - j0 < 12: continue
        gx, gz = (np.arange(i0, i1) + X0).astype(np.float32)[None, :], (np.arange(j0, j1) + Z0).astype(np.float32)[:, None]
        def dist(rs, closed=True, reach=24):  # metres to these lines, negative inside
            F, m = np.full((j1 - j0, i1 - i0), reach, np.float32), np.zeros((j1 - j0, i1 - i0), bool)
            x0, z0 = i0 + X0, j0 + Z0
            for r in rs:
                if max(p[0] for p in r) < x0 - reach or min(p[0] for p in r) > i1 + X0 + reach or max(p[1] for p in r) < z0 - reach or min(p[1] for p in r) > j1 + Z0 + reach: continue
                for (ax, az), (bx, bz) in zip(r, r[1:] + r[:1] if closed else r[1:]):
                    a0, a1 = max(0, int(min(ax, bx) - reach - x0)), min(i1 - i0, int(max(ax, bx) + reach - x0) + 2)
                    b0, b1 = max(0, int(min(az, bz) - reach - z0)), min(j1 - j0, int(max(az, bz) + reach - z0) + 2)
                    if closed and az != bz:
                        c0, c1 = max(0, int(min(az, bz) - z0) - 1), min(j1 - j0, int(max(az, bz) - z0) + 2)
                        if c0 < c1:
                            g = gz[c0:c1]
                            m[c0:c1] ^= ((az > g) != (bz > g)) & (gx < (bx - ax) * (g - az) / (bz - az) + ax)
                    if a0 >= a1 or b0 >= b1: continue
                    u, v = gx[:, a0:a1] - ax, gz[b0:b1] - az
                    ex, ez = bx - ax, bz - az
                    t = np.clip((u * ex + v * ez) / max(ex * ex + ez * ez, 1e-6), 0, 1)
                    np.minimum(F[b0:b1, a0:a1], np.hypot(u - t * ex, v - t * ez), out=F[b0:b1, a0:a1])
            return np.where(m, -F, F) if closed else F
        A = -dist([o] + holes) - 2.6                                   # a path runs along the edge
        known = np.minimum(dist([q[0] for q in lawns] + [q[0][0] for q in lakes]), dist([q[0] for q in out]))  # a garden inside a larger park is filled once
        A = np.minimum(A, known - 2.8)
        A = np.minimum(A, hard[j0:j1, i0:i1] - 1)                      # squares and tracks stay free
        A = np.minimum(A, dist([p for p, n, st in paths], False) - 1.7)
        A = np.minimum(A, pad[j0:j1, i0:i1] - 2.6)
        if (A > 5).sum() < 150: continue                               # nothing bare of any size
        h = S.HASH(name, k)
        c, s_ = math.cos(h * 3), math.sin(h * 3)
        u, v = gx * c + gz * s_, gz * c - gx * s_
        for a, b, w, q, sh in ((u, v, 47, 9, h * 40), (v, u, 71, 12, h * 90)):  # two families of winding paths that cross
            A = np.minimum(A, np.abs((a + q * np.sin(b / 21 + sh) + sh) % w - w / 2) - 1.3)
        A[0, :] = A[-1, :] = -1; A[:, 0] = A[:, -1] = -1
        for p, a in B.outlines(A.copy(), .45, 90):
            if a > 0: out.append(([(x + i0, z + j0) for x, z in p], a, name or str(k)))
    return out

def build(raw, log=print):
    t0 = time.time()
    say = lambda *a: log("%4d s" % (time.time() - t0), *a)
    E, at, foot, areas = S.network(raw, log)
    for e in E:
        if e.name in OLD:
            e.cls, e.nf, nb = OLD[e.name]
            if not e.one: e.nb = max(1, nb)
    E = S.join(E, at)
    for b in BRIDGES: add_bridge(E, at, *b)
    E, J = S.usable(E, at, log)
    for e in E:
        S.widths(e)
        if e.ring and e.name == "PLACE CHARLES DE GAULLE": e.hw, e.sw, e.off = 14.0, 9.0, [round(-13.6 + 5.44 * (i + .5), 2) for i in range(5)]  # round the arch without lanes
    seine, canal, lakes = G.water(raw)
    wet = signed(*seine)
    can = signed(*canal, reach=8) if canal[0] else field()
    parks, rail, lawns = B.green(raw)
    say("read")

    # what keeps houses away: parks, tracks, squares
    plaza = [p[:-1] if p[0] == p[-1] else p for p, t in areas if abs(area(p)) > 60]
    frame = lambda r: any(X0 < x < G.X1 and Z0 < z < G.Z1 for x, z in r)
    parks = [q for q in parks if frame(q[0])]
    lawns = [q for q in lawns if frame(q[0])]
    plaza = [q for q in plaza if frame(q)]
    keep = G.mask([q[0] for q in parks], [h for q in parks for h in q[1]]) | G.mask(plaza) | G.mask([q[0] for q in rail], [h for q in rail for h in q[1]])

    # streets for walkers: those with a name, outside parks and squares
    walks, paths = [], []
    for p, n, t in foot:
        st = t["highway"] == "steps"
        if st and not t.get("name"): continue
        if t.get("indoor") == "yes" or t.get("conveying") or S.length(p) < 8: continue
        q = list(along(p, 5))
        inn = sum(1 for c in q if val(keep, c)) / len(q)
        lim = all(S.inside(S.LIMIT, *c) for c in (p[0], p[-1]))
        w = sum(1 for c in q if val(wet, c) < 0) / len(q)
        if not lim or w > .2: continue
        (paths if inn > .5 else walks).append((p, S.clean(t.get("name", "")), st))
    say(len(E), "stretches", len(walks), "streets for walkers", len(paths), "paths", len(parks), "parks")

    Fr, Fb = field(), field()
    Ur = field()
    wide = defaultdict(list)
    for e in E:
        for q in {J[e.a], J[e.b]}: wide[q].append((e.hw, id(e)))
    def cut(e):  # a broad avenue ends at the edge of the street it meets, not in a half circle beyond it
        p = list(e.pts)
        for end in (0, 1):
            w = max([h for h, i in wide[J[e.b if end else e.a]] if i != id(e)] or [99])
            d = e.hw - w - .5
            if end: p.reverse()
            while d > 0 and len(p) > 1:
                l = math.dist(p[0], p[1])
                if l > d: p[0] = (p[0][0] + (p[1][0] - p[0][0]) * d / l, p[0][1] + (p[1][1] - p[0][1]) * d / l); break
                if len(p) == 2: break
                d -= l; p.pop(0)
            if end: p.reverse()
        return p
    yards = [q[0] for q in parks if q[3]]
    def aloft(a, b):  # the parts of this piece of a bridge that do not cross a cemetery: only there the road lies on the ground
        n = max(1, int(math.dist(a, b)))
        at_ = [(a[0] + (b[0] - a[0]) * k / n, a[1] + (b[1] - a[1]) * k / n) for k in range(n + 1)]
        def rim(r, q):  # metres to the outline r
            d = 1e9
            for (ax, az), (bx, bz) in zip(r, r[1:] + r[:1]):
                ex, ez = bx - ax, bz - az
                t = min(1, max(0, ((q[0] - ax) * ex + (q[1] - az) * ez) / max(1e-6, ex * ex + ez * ez)))
                d = min(d, math.hypot(q[0] - ax - ex * t, q[1] - az - ez * t))
            return d
        free = [not any(S.inside(r, *q) and rim(r, q) > 3.5 for r in yards) for q in at_]  # the street reaches a little way in, until the ground lies below the deck
        return [(at_[k], at_[k + 1]) for k in range(n) if free[k] and free[k + 1]]
    for e in E:
        p = cut(e)
        for a, b in zip(p, p[1:]):
            if e.bridge:
                for u, v in aloft(a, b): lay(Fr, u, v, e.hw, 6)
            else: lay(Fr, a, b, e.hw, 6)
            lay(Fb, a, b, e.hw + e.sw, 6)
            if not e.bridge and min(val(wet, a), val(wet, b)) < 60: lay(Ur, a, b, e.hw, 6)
    # a junction of several nodes is one surface: no islands in it
    hub = defaultdict(set)
    for e in E:
        for q in (e.a, e.b): hub[J[q]].add(q)
    for j, m in hub.items():
        if len(m) < 2: continue
        P = [at[q] for q in m]
        c = (sum(p[0] for p in P) / len(P), sum(p[1] for p in P) / len(P))
        for p in P: lay(Fr, c, p, 3.5, 6)
    # the ends of streets that lead nowhere are round
    deg = Counter(J[q] for e in E for q in (e.a, e.b) if J[e.a] != J[e.b])
    for e in E:
        for q in (e.a, e.b):
            if deg[J[q]] == 1:
                lay(Fr, at[q], at[q], 7.6, 6); lay(Fb, at[q], at[q], 7.6 + e.sw, 6)
    for p, n, st in walks:
        h = 1.7 if st else B.KERB_FOOT
        for a, b in zip(p, p[1:]): lay(Fb, a, b, h + 1.1, 6)  # no roadway: the pavement runs on across its mouth, and the game paves it
    say("streets laid")

    # the town above the quays; positive on it
    U = np.minimum(np.maximum(wet - B.QUAY, 3.5 - Ur), wet)
    np.minimum(U, can, out=U)
    pad = np.minimum(Fr, U)
    pads = B.outlines(pad.copy(), .11, 5)
    say(len(pads), "pavements", sum(len(p) for p, a in pads), "points")
    trench = B.outlines(-U, .15, 30)
    river = B.outlines(-np.minimum(wet, can), .2, 60)
    quay = np.minimum(np.minimum(wet, can), -U)
    quays = B.outlines(quay, .15, 60)
    del quay, Ur
    # houses: clear of parks, squares, tracks and of the water
    Fk = field()
    for rs in [[q[0]] + q[1] for q in parks] + [[q] for q in plaza] + [[q[0]] + q[1] for q in rail]:
        for r in rs:
            for i in range(len(r)): lay(Fk, r[i - 1], r[i], 0, 6)
    np.negative(Fk, out=Fk, where=keep)
    for lon, lat, r in OPEN:
        x, z = S.P(lon, lat)
        i0, i1, j0, j1 = int(x - r - 8 - X0), int(x + r + 8 - X0), int(z - r - 8 - Z0), int(z + r + 8 - Z0)
        d = np.hypot((np.arange(i0, i1) + X0 - x)[None, :], (np.arange(j0, j1) + Z0 - z)[:, None]).astype(np.float32) - r
        if r: np.minimum(Fk[j0:j1, i0:i1], np.where(d < 6, d, G.BIG), out=Fk[j0:j1, i0:i1])
    np.minimum(Fb, Fk - .6, out=Fb)
    np.minimum(Fb, wet - B.QUAY - 6, out=Fb)
    np.minimum(Fb, can - 7, out=Fb)
    del Fk
    np.minimum(Fb, pad - 1.0, out=Fb)
    # beyond the last streets there is one row of houses and no more
    rim = field()
    lim = G.mask([S.LIMIT])
    for e in E:
        m = e.pts[len(e.pts) // 2]
        for a, b in zip(e.pts, e.pts[1:]): lay(rim, a, b, 0, 44)
    np.minimum(Fb, np.where(lim & (np.abs(np.arange(NX) + X0)[None, :] < 5080) & (np.abs(np.arange(NZ) + Z0)[:, None] < 4350), 60, 42 - rim), out=Fb)
    del rim, lim
    # nothing is built in the middle of a roundabout, nor where there is no room for a house
    loops = []
    left = {id(e): e for e in E if e.ring}
    while left:
        _, e = left.popitem()
        r = list(e.pts); q = e.b; more = True
        while more:
            more = False
            for k, f in left.items():
                if f.a == q: r += f.pts[1:]; q = f.b; del left[k]; more = True; break
        if q == e.a and abs(area(r)) > 60: loops.append(r)
    say(len(loops), "roundabouts")
    # No house where there is no depth for one: only what lies in or right beside a circle of HOUSE metres across that fits between street and park stays.
    core = field()
    for p, a in B.outlines(Fb - HOUSE / 2, .3, 0, False):
        for i in range(len(p)): lay(core, p[i - 1], p[i], 0, 6)
    core[Fb > HOUSE / 2] = 0
    was = int((Fb > 0).sum())
    np.minimum(Fb, 1.45 * HOUSE / 2 - core, out=Fb, where=core > 0)  # 1.45: a square corner keeps its tip, a straight front stays where it is
    del core
    say("ground too shallow for houses:", was - int((Fb > 0).sum()), "of", was, "square metres")
    fronts, F0 = [], Fb.copy()
    for p, a in B.outlines(Fb, .8, 90):  # straight walls: a finer line would follow the grid in little steps
        xs, zs = [q[0] for q in p], [q[1] for q in p]
        if a > 0:
            i0, i1, j0, j1 = int(min(xs) - X0), int(max(xs) - X0) + 2, int(min(zs) - Z0), int(max(zs) - Z0) + 2
            if a < 60000 and F0[j0:j1, i0:i1].max() < 4.4: continue
            c = (sum(xs) / len(xs), sum(zs) / len(zs))
            if a < 25000 and any(S.inside(r, *c) for r in loops): continue
        fronts.append((p, a))
    del F0
    say(len(fronts), "building lines", sum(len(p) for p, a in fronts), "points")
    # what lies on the pavements: parks, graves, lawns, trees, squares, tracks, all cut to size
    def over(rs, holes, inset, least, tol=.6):
        F = field()
        for r in rs + holes:
            for i in range(len(r)): lay(F, r[i - 1], r[i], 0, 3)
        np.negative(F, out=F, where=~G.mask(rs, holes))
        np.minimum(F, pad - inset, out=F)
        return B.outlines(F, tol, least)
    outer, inner = lambda l: [q[0] for q in l], lambda l: [h for q in l for h in q[1]]
    cover = {}
    cover["parks"] = over(outer([q for q in parks if not q[3]]), inner([q for q in parks if not q[3]]), .0, 60)
    cover["graves"] = over(outer([q for q in parks if q[3]]), inner([q for q in parks if q[3]]), .0, 60)
    cover["lawns"] = over(outer([q for q in lawns if not q[2]]), inner([q for q in lawns if not q[2]]), .6, 60)
    cover["woods"] = over(outer([q for q in lawns if q[2]]), inner([q for q in lawns if q[2]]), .6, 60)
    cover["squares"] = over(plaza, [], .0, 60)
    cover["tracks"] = over(outer(rail), inner(rail), .0, 300)
    fill = lawns_of_ours(parks, lawns, paths, lakes, pad, signed(plaza + outer(rail), reach=4))
    bare = Counter()
    for p, a, n in fill: bare[n] += a
    say("bare parks:", ", ".join("%s %d" % (n.title() or "-", a) for n, a in bare.most_common(24)))
    say("lawns made up:", len(fill), "in", len({n for p, a, n in fill}), "parks,", round(sum(a for p, a, n in fill)), "square metres")
    cover["lawns"] += [(p, a) for p, a, n in fill]
    say("covers", {k: (len(v), sum(len(p) for p, a in v)) for k, v in cover.items()})
    H = G.heights(raw, wet)
    # traffic lights: those on the arms of a junction belong to it
    lit = {x["id"] for x in S.load(raw, "junctions") if x["tags"]["highway"] == "traffic_signals"}
    signal = set()
    for e in E:
        for q, ids, pts in ((e.a, e.ids, e.pts), (e.b, e.ids[::-1], e.pts[::-1])):
            s = 0
            for i, n in enumerate(ids):
                if i: s += math.dist(pts[i], pts[i - 1])
                if s > 32: break
                if n in lit: signal.add(J[q])
    signal = {j for j in signal if deg[j] > 2}
    say(len(signal), "junctions with lights of", sum(1 for j in deg if deg[j] > 2))
    return dict(cover=cover, signal=signal, loops=loops, E=E, J=J, at=at, walks=walks, paths=paths, pads=pads, trench=trench, river=river, quays=quays, fronts=fronts, parks=parks, lawns=lawns, plaza=plaza,
                rail=rail, lakes=lakes, H=H, wet=wet, pad=pad, U=U)
