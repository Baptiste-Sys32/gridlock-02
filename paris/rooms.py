#!/usr/bin/env python3
"""The rooms of the metro: ticket halls, stairs, corridors and the ways down from the street, as a table for the game (rooms.inc).

    python3 -I paris/rooms.py RESEARCH TOWN GROUND OUT [part ...]

RESEARCH  the folder with metro/entrances.csv
TOWN      what rooms_ground.cpp wrote, and way.so (see rooms_way.cpp)
GROUND    what metro_ground.cpp wrote (only places.txt is read)
OUT       work files; the table itself goes to paris/rooms.inc

Everything hangs on the network as metro.py lays it (metro.inc): platforms and tunnels stay where they are, rooms go round them. Steps, each a command of its own so that
none takes long: `halls` puts ticket halls and the stairs to the platforms, `ways N K` finds the corridors and the openings of every K-th station from N on, `join` puts
the parts together, lets stations that got into each other's way try again, and writes the table.

Heights are floors. A passage takes 2.0 m to either side of its middle, .4 m below its floor and 3.0 m above it; a flight of stairs to a platform 1.5 m; between two
things stay .3 m, over a passage 1.4 m of earth.
"""
import sys, os, re, math, csv, json, pickle, ctypes, collections, time
import numpy as np
HERE = os.path.dirname(os.path.abspath(__file__))
FL, HI, COVER, GAP = .4, 3.0, 1.4, .3
SLOPE = 4.74 / 8.2          # of every stairs and escalator, as in the old stations
DOWN = 4.6                  # a ticket hall under the street
TUBE, STAIR = 2.0, 1.5      # half widths, outside
HALLW = 7.5
hyp = math.hypot

# ---- the network, as the game reads it ----
class Bag:
    def __init__(s, **k): s.__dict__.update(k)
def network(f):
    t = open(f).read(); tab = lambda n: re.search(r'RAIL_%s\[\] = \{\n(.*?)\n\};' % n, t, re.S)[1]
    nums = lambda n: np.array([[float(v) for v in r.split(',')] for r in re.findall(r'\{([^{}]*)\}', tab(n))])
    N = Bag(bit=nums('BIT'), lev=nums('LEV'), stop=nums('STOP'), part=nums('PART'), stn=[], line=[])
    for r in tab('STN').split('\n'):
        m = re.match(r'\{"((?:[^"\\]|\\.)*)",(\d+),([^"]*?),"((?:[^"\\]|\\.)*)",(\d+),(\d+)\},$', r); v = [float(q.rstrip('f')) for q in m[3].split(',')]
        sign = re.sub(r'(?:\\\d{3})+', lambda q: bytes(int(o, 8) for o in q[0][1:].split('\\')).decode(), m[4])
        N.stn.append(Bag(name=m[1], raw=m[4], line=int(m[2]), x=v[0], z=v[1], yaw=v[2], y=v[3], half=v[4], gap=v[5], form=int(v[6]), look=int(v[7]), land=v[8], sign=sign, ends=int(m[5]), air=int(m[6])))
    for r in tab('LINE').split('\n'):
        m = re.match(r'\{"([^"]*)",([^,]*),([^,]*),(\w+),(.*)\},$', r); v = [float(q) for q in m[5].split(',')]; b0, b1, v0, v1, s0, s1, p0, p1 = map(int, v[5:])
        l = Bag(name=m[1], col=int(m[2], 16)); l.x, l.z, l.a, l.len, l.k = N.bit[b0:b1].T; l.s = np.concatenate(([0], np.cumsum(l.len))); l.total = l.s[-1]
        l.lev = N.lev[v0:v1]; l.stop = N.stop[s0:s1]; l.part = N.part[p0:p1]; N.line.append(l)
    for l in N.line:
        for p in l.part:
            if p[0] == 0: N.stn[int(p[5])].part = p
    return N
def xz(l, s):
    s = np.asarray(s, float) % l.total; i = np.clip(np.searchsorted(l.s, s, 'right') - 1, 0, len(l.len) - 1); d = s - l.s[i]; a = l.a[i]; k = l.k[i]; e = a + k * d
    flat = np.abs(k) < 1e-9; kk = np.where(flat, 1, k)
    return np.where(flat, l.x[i] + np.cos(a) * d, l.x[i] + (np.sin(e) - np.sin(a)) / kk), np.where(flat, l.z[i] + np.sin(a) * d, l.z[i] - (np.cos(e) - np.cos(a)) / kk), e
def rail(l, s): s = np.asarray(s, float); return sum(np.interp((s + 5 * i) % l.total, l.lev[:, 0], l.lev[:, 1]) for i in range(-4, 5)) / 9
def volumes(N, step=2.):
    """All that the trains need, in boxes: x z heading half-length half-width bottom top owner. Owner: number of a station, or 1000 + number of a line."""
    o = []
    for li, l in enumerate(N.line):
        rer = l.name == 'A'; more = .6 if rer else 0
        for k, s0, s1, g0, g1, fl, o0, o1 in l.part:
            n = max(1, int(math.ceil((s1 - s0) / step))); t = (np.arange(n) + .5) / n; s = s0 + t * (s1 - s0); x, z, a = xz(l, s); y = rail(l, s); top = y + (5.7 if rer else 4.8); own = 1000 + li; low = y - .6
            if k == 0: off = (g0 + g1) / 4; w = 9.9 if rer else HALLW; top = y + (8.5 if rer else 6.6); own = int(fl)
            elif k == 2 or o0 < 0: off = 0 * s; w = 1.95 + more
            else:
                x2, z2, _ = xz(l, o0 + t * (o1 - o0)); g = (x2 - x) * np.sin(a) - (z2 - z) * np.cos(a); off = g / 2; w = g / 2 + 1.95 + more
            if k == 9 or (k == 0 and N.stn[int(fl)].air == 9): top = np.full(n, 300.)
            q = [np.broadcast_to(v, n) for v in (x + np.sin(a) * off, z - np.cos(a) * off, a, (s1 - s0) / n / 2 + .02, w, low, top, own, k, s)]
            o.append(np.column_stack(q))
    return np.vstack(o)

# ---- the ground, by way of the library ----
class Ground:
    def __init__(g, town):
        w = g.w = ctypes.CDLL(os.path.join(town, 'way.so')); D, I, PD, PI = ctypes.c_double, ctypes.c_int, ctypes.POINTER(ctypes.c_double), ctypes.POINTER(ctypes.c_int)
        w.w_open.argtypes = [ctypes.c_char_p] * 2; w.w_town.argtypes = [D, D]; w.w_town.restype = I
        for f in (w.w_land, w.w_firm): f.argtypes = [D, D]; f.restype = D
        w.w_low.argtypes = [D] * 3; w.w_low.restype = D; w.w_box.argtypes = [D] * 7 + [I]; w.w_drop.argtypes = [I]
        w.w_hit.argtypes = [D] * 8 + [PI, I]; w.w_route.argtypes = [D, D, I, I, PD, I, PD, PI, I, D, I, PD, I, PI, PD]; w.w_line.argtypes = [D, D, I] + [D] * 6 + [PI, I]
        w.w_floor.argtypes = [D, D, I, D, D, D, PI, I]; w.w_steps.argtypes = [D, D, I, I, PD, D, D, D, PI, I, I, D, I, D, PD, I]
        w.w_open(os.path.join(town, 'town.bin').encode(), os.path.join(town, 'level.bin').encode())
        g.land, g.firm, g.low, g.town = w.w_land, w.w_firm, w.w_low, w.w_town
    @staticmethod
    def ints(v): v = [int(q) for q in v]; return (ctypes.c_int * max(1, len(v)))(*v), len(v)
    @staticmethod
    def nums(v): v = np.asarray(v, float).ravel(); return (ctypes.c_double * max(1, len(v)))(*v)
    def add(g, b, own): g.w.w_box(*[float(q) for q in b[:7]], int(own))
    def hit(g, b, ign=(), gap=GAP): return g.w.w_hit(*[float(q) for q in b[:7]], gap, *g.ints(ign))
    def lowest(g, x, z, a, hl, hw, step=1.5):
        c, s = math.cos(a), math.sin(a); nu, nv = max(1, math.ceil(2 * hl / step)), max(1, math.ceil(2 * hw / step))
        return min(g.firm(x + c * u - s * v, z + s * u + c * v) for u in np.linspace(-hl, hl, nu + 1) for v in np.linspace(-hw, hw, nv + 1))
def local(x, z, a, u, v): c, s = math.cos(a), math.sin(a); return x + c * u - s * v, z + s * u + c * v
def strip(P, w, step=.5):
    """A way given by corners (x z floor) as boxes, so short that steps matter little."""
    o = []
    for (x0, z0, y0), (x1, z1, y1) in zip(P, P[1:]):
        L = hyp(x1 - x0, z1 - z0)
        if L < 1e-6: continue
        n = 1 if abs(y1 - y0) < 1e-6 else max(1, math.ceil(L / step)); a = math.atan2(z1 - z0, x1 - x0)
        for i in range(n):
            t = (i + .5) / n; lo, hi = sorted((y0 + (y1 - y0) * i / n, y0 + (y1 - y0) * (i + 1) / n)); o.append((x0 + (x1 - x0) * t, z0 + (z1 - z0) * t, a, L / n / 2, w, lo - FL, hi + HI))
    for a, b, c in zip(P, P[1:], P[2:]):   # the outer corner of a bend, cut off
        p, q = math.atan2(b[1] - a[1], b[0] - a[0]), math.atan2(c[1] - b[1], c[0] - b[0]); d = math.remainder(q - p, 2 * math.pi)
        if abs(d) > .05: o.append((b[0], b[1], p + d / 2, w * math.tan(abs(d) / 4), w, b[2] - FL, b[2] + HI))
    return o

# ---- ticket halls over the running tunnel, and the stairs from there to the platforms ----
def frame(N, i, e):
    """An end of the platforms of station i (e: 0 the near one, 1 the far one): its middle, the way out, and which side is the right of the first direction."""
    s = N.stn[i]; l = N.line[s.line]; p = s.part; q, o = (p[2], p[7]) if e else (p[1], p[6]); x, z, a = map(float, xz(l, q)); g = (p[4] if e else p[3]) / 2
    x, z = x + math.sin(a) * g, z - math.cos(a) * g
    return x, z, a if e else a + math.pi, 1 if e else -1
def sides(s, right): return {0: (1, -1), 1: (0,), 2: (right,), 3: (right,)}[s.form]
class Halls:
    def __init__(h, N, G): h.N, h.G = N, G
    def flight(h, i, e, side, v0, turn, H, more):
        """Stairs from a platform up to floor H: corners x z floor, from the platform to the hall."""
        N, s = h.N, h.N.stn[i]; x, z, a, r = frame(N, i, e); P = s.y; run = (H - P) / SLOPE
        u0 = -(run + 1 if run < 9 else 9.) if s.form == 1 else 0.
        X, Z = local(x, z, a, u0, side * v0); b = a + turn; lead = 1 - side * v0 * math.sin(turn) + more + u0 * (1 - math.cos(turn))
        if lead < .5: return None
        c, q = math.cos(b), math.sin(b)
        return [(X, Z, P), (X + c * lead, Z + q * lead, P), (X + c * (lead + run), Z + q * (lead + run), H)]
    def clear(h, P, w, ign):
        for b in strip(P, w):
            k = h.G.hit(b, ign)
            if k >= 0: return k
            if h.G.low(b[0], b[1], w * 1.1) < b[6] + COVER - .02: return -2
        return -1
    def tries(h, i, e, most=6, deep=(0, .5, 1, 2, 3, 4.5, 6)):
        """Halls that fit at this end, the best first."""
        N, G = h.N, h.G; s = N.stn[i]; rer = N.line[s.line].name == 'A'; x, z, a, r = frame(N, i, e); found = []
        v0s = (7.0, 6.6, 7.4) if rer else (0.,) if s.form == 1 else (5.25, 5.33, 5.41, 5.18); why = collections.Counter()
        for d in deep:
            if d and len(found) >= 2: break
            for turn in (0, .035, -.035, .055, -.055, .08, -.08, .11, -.11, .16, -.16, .22, -.22):
                for more in (0, 1.5, 3, 5, 8, 12, 18, 25):
                    if more and any(f['turn'] == turn for f in found): break
                    # the street over it says how high the floor is
                    H = None
                    for _ in range(2):
                        run = ((H if H is not None else s.land - DOWN) - s.y) / SLOPE; near = 1 + run + more - ((run + 1 if run < 9 else 9.) if s.form == 1 else 0)
                        X, Z = local(x, z, a + turn, near + 6, 0); lo = G.lowest(X, Z, a + turn, 6, HALLW)
                        H = math.ceil((lo - DOWN - d) * 10 - 1e-6) / 10
                    if H < s.y + (4.45 if s.form == 1 else 2.2): why['shallow'] += 1; continue
                    run = (H - s.y) / SLOPE; near = 1 + run + more - ((run + 1 if run < 9 else 9.) if s.form == 1 else 0)
                    if near > 85: continue
                    way = None
                    for v0 in v0s:
                        F = [h.flight(i, e, q, v0, turn, H, more) for q in sides(s, r)]
                        if any(f is None for f in F): why['turn'] += 1; continue
                        k = max((h.clear(f, STAIR, (i,)) for f in F), key=lambda q: q != -1)
                        if k == -1: way = F; break
                        why['stairs %d' % k] += 1
                    if not way: continue
                    for L in (16, 14, 12, 10, 8.5):
                        X, Z = local(x, z, a + turn, near + L / 2, 0); lo = G.lowest(X, Z, a + turn, L / 2, HALLW)
                        if lo < H + HI + COVER - 1e-6: why['earth'] += 1; continue
                        b = (X, Z, a + turn, L / 2, HALLW, H - FL, H + HI); k = G.hit(b)
                        if k >= 0: why['hall %d' % k] += 1; continue
                        found.append(dict(stn=i, end=e, x=X, z=Z, yaw=a + turn, hl=L / 2, hw=HALLW, y=H, turn=turn, stairs=way, side=sides(s, r), cost=(16 - L) * 1.2 + abs(turn) * 12 + more * .35 + d * 2.5 + run * .02)); break
                    if len(found) >= most: break
                if len(found) >= most: break
        found.sort(key=lambda q: q['cost']); return found, why
    @staticmethod
    def boxes(q):
        return [(q['x'], q['z'], q['yaw'], q['hl'], q['hw'], q['y'] - FL, q['y'] + HI)] + [b for f in q['stairs'] for b in strip(f, STAIR)]
def meet(A, B, gap=GAP):
    for a in A:
        for b in B:
            if a[5] >= b[6] + gap - 1e-4 or b[5] >= a[6] + gap - 1e-4: continue
            if apart(a, b) < gap - 1e-4: return True
    return False
def apart(a, b):
    dx, dz = b[0] - a[0], b[1] - a[1]; ca, sa, cb, sb = math.cos(a[2]), math.sin(a[2]), math.cos(b[2]), math.sin(b[2]); c, s = abs(ca * cb + sa * sb), abs(ca * sb - sa * cb)
    return max(abs(dx * ca + dz * sa) - a[3] - b[3] * c - b[4] * s, abs(dz * ca - dx * sa) - a[4] - b[3] * s - b[4] * c, abs(dx * cb + dz * sb) - b[3] - a[3] * c - a[4] * s, abs(dz * cb - dx * sb) - b[4] - a[3] * s - a[4] * c)

# ---- what else lies in the ground ----
PARKS = [('Vendome', -530, -1665), ('Concorde', -1130, -1438), ('Bastille', 2389, -58), ('Republique', 1956, -1680), ('Saint-Sulpice', -136, 209), ('Carrousel', -138, -973), ('Bercy', 3108, 1594), ('Italie', 1372, 2365), ('Nation', 4337, 446)]
def hollows(ground, G):
    """Catacombs: owner 2000, the two round stairs down to them 2001."""
    o = []
    for n, l in enumerate([l.split() for l in open(os.path.join(ground, 'places.txt')) if l.startswith('vault')]):
        v = [float(q) for q in l[1:]]; p = np.array(v[:8]).reshape(4, 2); m = p.mean(0); e = p[1] - p[0]; f = p[2] - p[1]
        o.append(((m[0], m[1], math.atan2(e[1], e[0]), hyp(*e) / 2, hyp(*f) / 2, v[8] - 14.8, 300. if n < 2 else v[8] - 9.8), 2001 if n < 2 else 2000))
    return o
def start(town, ground, parks=True):
    N = network(os.path.join(HERE, 'metro.inc')); G = Ground(town); V = volumes(N)
    for b in V: G.add(b, b[7])
    for b, own in hollows(ground, G): G.add(b, own)
    if parks and os.path.exists(os.path.join(town, 'parks.json')):
        for k, (n, x, z, a) in enumerate(json.load(open(os.path.join(town, 'parks.json')))):
            lo = G.lowest(x, z, a, 25, 15, 3); G.add((x, z, a, 25, 15, G.land(x, z) - 12.3, lo - .5), 2100 + k)
    return N, G, V

# ---- names, entrances, openings ----
NAME = {"Gare de L'Est": "Gare de l'Est", 'Réaumur Sébastopol': 'Réaumur - Sébastopol', 'Porte de Pantin (Parc de la Villette)': 'Porte de Pantin', "Trinité d'Estienne d'Orves": "Trinité - d'Estienne d'Orves",
        'Montparnasse-Bienvenüe': 'Montparnasse - Bienvenüe', 'Cluny-La Sorbonne': 'Cluny - La Sorbonne', 'Bréguet-Sabin': 'Bréguet - Sabin', 'Sèvres-Lecourbe': 'Sèvres - Lecourbe',
        'Sèvres-Babylone': 'Sèvres - Babylone', 'Alma-Marceau': 'Alma - Marceau'}
ONE = {'Châtelet - Les Halles': 'Châtelet', 'Les Halles': 'Châtelet', 'Auber': 'Opéra'}   # stations of two names that one walks between below ground
def house(sign): return ONE.get(sign, sign)
def groups(N):
    g = collections.OrderedDict()
    for i, s in enumerate(N.stn): g.setdefault(house(s.sign), []).append(i)
    return g
def entrances(res, N):
    """What was surveyed: name, number, x, z, row. Lifts, emergency exits and doubles do not count."""
    o = []; names = {s.sign for s in N.stn}
    for k, r in enumerate(csv.DictReader(open(os.path.join(res, 'metro/entrances.csv'), encoding='utf-8'))):
        n = NAME.get(r['station'], r['station']); t = r['name_or_number'].strip(); t = '' if t == 'unknown' else t; m = re.match(r'(\d+)\s*(.*)', t)
        if n not in names: continue
        b = Bag(k=k, sign=n, no=int(m[1]) if m else 0, text=(m[2] if m else t), x=(float(r['lon']) - 2.3370) * 73388, z=(48.8525 - float(r['lat'])) * 111207, style=r['style'], skip='')
        if r['style'] == 'lift': b.skip = 'lift'
        elif 'secours' in t.lower(): b.skip = 'emergency exit'
        elif any(hyp(b.x - q.x, b.z - q.z) < 7 and not q.skip and house(q.sign) == house(b.sign) for q in o): b.skip = 'double'
        o.append(b)
    return o
WIDER = (.6, 1.2, 1.8, 2.4, 3.2)   # metres
def spots(town, file='spot.csv'):
    o = collections.defaultdict(list)
    for r in np.loadtxt(os.path.join(town, file), delimiter=','):
        o[int(r[0])].append(Bag(x=r[1], z=r[2], a=r[3], ways=int(r[4]), side=int(r[5]), far=r[6], tree=int(r[7]), small=int(r[8]), big=int(r[9]), soft=int(r[10]), cost=r[6] + r[7] * 1.5 + r[8] * .4 + r[9] * 4 + r[10] * 5))
    return o
OPEN, WIDE = 5.8, 2.2       # an opening in the pavement
CURB = .14
class Mouth:
    """Stairs down from the street. (x, z): middle of the opening; a: the way one comes up; the foot lies under the pavement."""
    def __init__(m, G, x, z, a, deep=0.):
        m.x, m.z, m.a = x, z, a; c, s = math.cos(a), math.sin(a); m.top = (x + c * OPEN / 2, z + s * OPEN / 2); m.y = G.land(*m.top)
        lo = min(G.land(m.top[0] - c * u, m.top[1] - s * u) for u in np.arange(0, 11.1, 1.)); m.floor = math.floor((lo - DOWN - deep) * 10 + 1e-6) / 10; run = (m.y + CURB - m.floor) / SLOPE
        m.run = run; m.foot = (m.top[0] - c * run, m.top[1] - s * run); m.out = (m.foot[0] - c * (TUBE + GAP + .05), m.foot[1] - s * (TUBE + GAP + .05))
    def boxes(m):
        o = []; n = math.ceil(m.run / .5); c, s = math.cos(m.a), math.sin(m.a)
        for i in range(n):
            u = m.run * (i + .5) / n; y = m.y + CURB - u * SLOPE; o.append((m.top[0] - c * u, m.top[1] - s * u, m.a, m.run / n / 2, WIDE / 2 + .3, y - .3 - FL, m.y + 9. if u < OPEN + .3 else min(y + HI, m.y - .2)))
        return o
    def blocked(m, G):
        """What is in the way of it below: nothing (None), 'town', or the owner of a room or tunnel."""
        for b in m.boxes():
            if (G.town(b[0], b[1]) & 7) in (3, 5, 6, 7): return 'town'
            k = G.hit(b)
            if k >= 0: return k
        return None

# ---- finding ways ----
def doors(h, kind, r):
    """Where a way may leave a hall: (place in the wall, first place clear of the wall, floor in tenths, extra cost, owner). The end towards the platforms lies inside the
    gates, the rest outside; the gates move outwards when a change needs a door there."""
    o = []; L, W = h['hl'], h['hw']; far = r + GAP + .05; gate = h.setdefault('gate', -L + min(6.6, 2 * L - 1.5)); lev = round(h['y'] * 10)
    def add(u, v, du, dv, cost): o.append((local(h['x'], h['z'], h['yaw'], u, v), local(h['x'], h['z'], h['yaw'], u + du * far, v + dv * far), lev, cost, h['own'], u, kind))
    if kind == 'street':
        for v in (0, 2.65, -2.65, 5.3, -5.3): add(L, v, 1, 0, abs(v) * .1)
        for u in np.arange(gate + r + .1, L - r - .1, 1.3):
            for q in (1, -1): add(u, q * W, 0, q, 1.)
    else:
        last = min([d for d in h.get('street', [])] + [L]) - 2.5 if h.get('street') else L - 2.
        for u in np.arange(-L + r + .2, last - r + .01, 1.2):
            for q in (1, -1): add(u, q * W, 0, q, 0. if u + r < gate + .3 else 1. + (u + r - gate) * .5)
        if not h.get('mid'): add(-L, 0, -1, 0, 2.)
        if kind == 'platform':
            for v in (5.25, -5.25): add(-L, v, -1, 0, 0.)
    return o
def quays(N, i, side, r):
    """Where a way may leave a platform: through the end walls and through the wall behind it."""
    s = N.stn[i]; o = []; lev = round(s.y * 10); far = r + GAP + .05; w = 9.9 if N.line[s.line].name == 'A' else HALLW
    for e in (0, 1):
        x, z, a, right = frame(N, i, e); q = side * right; v = 7. if w > 9 else 5.35
        o.append((local(x, z, a, 0, q * v), local(x, z, a, far, q * v), lev, 0., i))
    x, z = s.x, s.z
    for e in (0, 1):
        x, z, a, right = frame(N, i, e); q = side * right
        for d in (4, 9, 16, 26):
            l = N.line[s.line]; p = s.part; t = (p[2] - d) if e else (p[1] + d); X, Z, A = map(float, xz(l, t)); g = s.gap / 2; X, Z = X + math.sin(A) * g, Z - math.cos(A) * g
            o.append((local(X, Z, A, 0, side * w), local(X, Z, A, 0, side * (w + far)), lev, 3., i))
    return o
class Ways:
    def __init__(w, N, G): w.N, w.G, w.way, w.base = N, G, [], 0
    def joints(w, group, kinds, r):
        """Places on ways already dug where another may join: on their level parts, from the side."""
        o = []
        for k in w.way:
            if k['group'] != group or k['kind'] not in kinds: continue
            far = k['r'] + r + GAP + .05; P = k['pts']; d = [0.]; steps = []
            for a, b in zip(P, P[1:]):
                d.append(d[-1] + hyp(b[0] - a[0], b[1] - a[1]))
                if abs(a[2] - b[2]) > .011: steps.append((d[-2], d[-1]))
            for s in np.arange(r + .25, d[-1] - r - .2, 1.6):
                if any(u - r - .1 < s < v + r + .1 for u, v in steps): continue
                i = max(0, min(len(P) - 2, int(np.searchsorted(d, s, 'right')) - 1)); L = max(1e-6, d[i + 1] - d[i])
                if L < .5: continue
                c, q = (P[i + 1][0] - P[i][0]) / L, (P[i + 1][1] - P[i][1]) / L; x, z = P[i][0] + c * (s - d[i]), P[i][1] + q * (s - d[i])
                for e in (1, -1): o.append(((x, z), (x - q * e * far, z + c * e * far), round(P[i][2] * 10), 1., k['own']))
        return o
    def soften(w, P, r, ign, gap):
        """Sharp bends become two."""
        k = 1
        while k + 1 < len(P):
            a, b, c = P[k - 1], P[k], P[k + 1]; u, v = unit(a, b), unit(b, c); la, lc = hyp(b[0] - a[0], b[1] - a[1]), hyp(c[0] - b[0], c[1] - b[1])
            if u[0] * v[0] + u[1] * v[1] < -.1 and abs(a[2] - b[2]) < .02 and abs(c[2] - b[2]) < .02:
                for d in (1.8, 1.4, 1., .7):
                    if d > min(la, lc) - .3: continue
                    p, q = (b[0] - u[0] * d, b[1] - u[1] * d, b[2]), (b[0] + v[0] * d, b[1] + v[1] * d, b[2])
                    if w.G.w.w_line(r, gap, w.base, p[0], p[1], float(round(b[2] * 10)), q[0], q[1], float(round(b[2] * 10)), *w.G.ints(ign)): P[k:k + 1] = [p, q]; k += 1; break
            k += 1
        return P
    def find(w, A, B, r, ign=(), climb=8., most=250000, gap=GAP):
        """The best way from one of the places A to one of B. Where its steps do not work out, the doors it took are left out one after the other."""
        A, B = list(A), list(B)
        for k in range(8):
            f, a, b = w.seek(A, B, r, ign, climb, most, gap)
            if f or a is None: return f
            if k % 2 and len(B) > 1 or len(A) < 2: B = [p for p in B if hyp(p[1][0] - b[1][0], p[1][1] - b[1][1]) > .5]
            else: A = [p for p in A if hyp(p[1][0] - a[1][0], p[1][1] - a[1][1]) > .5]
        return None
    def seek(w, A, B, r, ign, climb, most, gap):
        G = w.G
        if not A or not B: return None, None, None
        def clear(p):
            (dx, dz), (ax, az), lev, c, own = p[:5]
            b = ((dx + ax) / 2, (dz + az) / 2, math.atan2(az - dz, ax - dx), hyp(ax - dx, az - dz) / 2, r, lev / 10 - FL, lev / 10 + HI)
            return G.w.w_floor(r, gap, w.base, ax, az, float(lev), *G.ints(ign)) and G.hit(b, list(ign) + ([own] if own is not None else []), gap) < 0 and min(G.low(dx, dz, r * .9), G.low(ax, az, r)) >= lev / 10 + HI + COVER - .011
        A = [p for p in A if clear(p)]; B = [p for p in B if clear(p)]
        if not A or not B: return None, None, None
        if len(A) > 50: A = sorted(A, key=lambda p: min(hyp(p[1][0] - q[1][0], p[1][1] - q[1][1]) for q in B))[:50]
        P = (ctypes.c_double * 1500)(); wh = (ctypes.c_int * 2)(); co = ctypes.c_double()
        n = G.w.w_route(r, gap, w.base, len(A), G.nums([(p[1][0], p[1][1], p[2], p[3], *unit(p[0], p[1])) for p in A]), len(B), G.nums([(p[1][0], p[1][1], p[2], p[3], *unit(p[1], p[0])) for p in B]), *G.ints(ign), climb, most, P, 500, wh, ctypes.byref(co))
        if not n: return None, None, None
        a, b = A[wh[0]], B[wh[1]]; C = [a[0]] + [(P[i * 3], P[i * 3 + 1]) for i in range(n)] + [b[0]]; C = tidy(C)
        o = (ctypes.c_double * 2000)(); near = [q for p in (a, b) for q in (p[4] if p[4] is not None else -9, hyp(p[0][0] - p[1][0], p[0][1] - p[1][1]) + .02)]
        def steps(C, calms=(1.2, .6, 0.)):
            for calm in calms:
                m = G.w.w_steps(r, gap, w.base, len(C), G.nums(C), float(a[2]), float(b[2]), calm, *G.ints(ign), *near, o, 900)
                if m: return m
            return 0
        def turn(p, q, s): u, v = unit(p, q), unit(q, s); return math.degrees(math.acos(max(-1., min(1., u[0] * v[0] + u[1] * v[1]))))
        k = 1
        while k + 1 < len(C) and len(C) > 3:   # away with short pieces, if one can do without
            p, q, s = C[k - 1:k + 2]; L = min(hyp(q[0] - p[0], q[1] - p[1]), hyp(s[0] - q[0], s[1] - q[1])); D = C[:k] + C[k + 1:]
            t_ = [turn(*D[i:i + 3]) for i in range(max(0, k - 2), min(len(D) - 2, k))]; door = (k == 1 and turn(C[0], C[1], D[1]) > 30) or (k == len(C) - 2 and turn(D[-2], C[-2], C[-1]) > 30)
            if (L < 2.2 or turn(p, q, s) > 95) and not door and max(t_, default=0) <= max(92, turn(p, q, s)) and steps(D, (.6, 0.)): C = D; k = max(1, k - 1)
            else: k += 1
        m = steps(C)
        if not m: return None, a, b
        P = w.soften(heights(C, [(o[i * 2], o[i * 2 + 1] / 10) for i in range(m)]), r, ign, gap)
        return None if knotted(P, r) else dict(cost=co.value, pts=P, a=a, b=b, r=r), a, b
def unit(a, b): L = max(1e-9, hyp(b[0] - a[0], b[1] - a[1])); return (b[0] - a[0]) / L, (b[1] - a[1]) / L
def knotted(P, r):
    """Does a way run into itself?"""
    q = []; s = 0.
    for a, b in zip(P, P[1:]):
        L = hyp(b[0] - a[0], b[1] - a[1]); n = max(1, math.ceil(L))
        for i in range(n): t = i / n; q.append((s + L * t, a[0] + (b[0] - a[0]) * t, a[1] + (b[1] - a[1]) * t, a[2] + (b[2] - a[2]) * t))
        s += L
    q.append((s, *P[-1])); q = np.array(q); d = np.hypot(q[:, 1, None] - q[None, :, 1], q[:, 2, None] - q[None, :, 2]); e = np.abs(q[:, 0, None] - q[None, :, 0])
    y = np.abs(q[:, 3, None] - q[None, :, 3])   # on one floor two arms side by side are only a wider place
    return bool(((d < 2 * r + .3) & (y > .05) & (y < HI + FL + GAP) & (e > 1.6 * d + 1.5)).any())
def tidy(C):
    """Corners without those that are none."""
    o = [C[0]]
    for p in C[1:]:
        if hyp(p[0] - o[-1][0], p[1] - o[-1][1]) > .02: o.append(p)
    k = 1
    while k + 1 < len(o):
        a, b, c = o[k - 1], o[k], o[k + 1]; L = hyp(c[0] - a[0], c[1] - a[1])
        if L > 1e-6 and abs((b[0] - a[0]) * (c[1] - a[1]) - (b[1] - a[1]) * (c[0] - a[0])) / L < .03 and (b[0] - a[0]) * (c[0] - b[0]) + (b[1] - a[1]) * (c[1] - b[1]) > 0: o.pop(k)
        else: k += 1
    return o
def heights(C, S):
    """Corners in plan and the places where steps begin or end, put together: (x, z, floor)."""
    d = [0.]
    for a, b in zip(C, C[1:]): d.append(d[-1] + hyp(b[0] - a[0], b[1] - a[1]))
    t = sorted(set([round(q, 4) for q in d] + [round(min(q[0], d[-1]), 4) for q in S])); u = [t[0]]
    for q in t[1:]:
        if q - u[-1] > .02: u.append(q)
        elif min(abs(q - v) for v in d) < 1e-3: u[-1] = q
    f = lambda v, k: float(np.interp(v, d, [c[k] for c in C])); return [(f(v, 0), f(v, 1), float(np.interp(v, [q[0] for q in S], [q[1] for q in S]))) for v in u]
def length(P): return sum(hyp(b[0] - a[0], b[1] - a[1]) for a, b in zip(P, P[1:]))

def inside(p, x, z):
    c = False
    for (x0, z0), (x1, z1) in zip(p, p[-1:] + p[:-1]):
        if (z0 > z) != (z1 > z) and x < (x1 - x0) * (z - z0) / (z1 - z0) + x0: c = not c
    return c
def clearance(N, G, margin=1.5):
    """Where the lines run in the open through houses of the game: outlines of the ground they need. Tunnels end below ground, so only pieces of kind 6 and 9 and the stations on them count."""
    o = []
    for l in N.line:
        cut = []
        for p in l.part:
            k = int(p[0])
            if not (k in (6, 9) or (k == 0 and N.stn[int(p[5])].air)): continue
            for s in np.arange(p[1], p[2] + .1, max(2., (p[2] - p[1]) / max(1, math.ceil((p[2] - p[1]) / 5)))):
                x, z, a = map(float, xz(l, s)); f = (s - p[1]) / (p[2] - p[1]); g = p[3] + (p[4] - p[3]) * f
                w = HALLW if k == 0 else (g / 2 if p[6] >= 0 else 0) + 1.95; off = g / 2 if k == 0 or p[6] >= 0 else 0.; x += math.sin(a) * off; z -= math.cos(a) * off
                hit = any(G.town(*local(x, z, a, u, v)) & 7 in (1, 2) and not G.town(*local(x, z, a, u, v)) & 8 for u in (-2.5, 0, 2.5) for v in np.linspace(-w - margin, w + margin, 9)); cut.append((s, x, z, a, w + margin, hit))
        cut.sort(); run = []
        def close():
            if len(run) > 1:
                a = run[0]; b = run[-1]; e = lambda q, d, side: local(q[1], q[2], q[3], d, side * q[4]); m = run[1:-1:2]
                o.append([e(a, -4, -1)] + [e(q, 0, -1) for q in m] + [e(b, 4, -1), e(b, 4, 1)] + [e(q, 0, 1) for q in m[::-1]] + [e(a, -4, 1)])
            run.clear()
        for i, q in enumerate(cut):
            if run and q[0] - run[-1][0] > 9: close()
            if q[5]: run.append(q)
            elif run and not any(v[5] for v in cut[i:i + 4]): close()
            elif run: run.append(q)
        close()
    return o

# ---- one station (all lines of a name) ----
BIG = 4                     # stations with this many platform halls may have twelve openings, the others eight
class Town:
    """What is dug so far, everywhere."""
    def __init__(t, res, town, ground, parks=True):
        t.N, t.G, t.V = start(town, ground, parks); t.ent = entrances(res, t.N); t.spot = spots(town); t.wide = {}
        for m in WIDER:   # what rooms_ground.cpp finds for the few places in wide.txt (number of the place, x, z) on wider pavements
            f = 'wider_%.1f.csv' % m
            if os.path.exists(os.path.join(town, f)): who = [int(l.split()[0]) for l in open(os.path.join(town, 'wide.txt'))]; t.wide.update({((m, who[k])): v for k, v in spots(town, f).items()})
        t.halls = []; t.mouths = []; t.tried = set(); t.w = Ways(t.N, t.G); t.g = groups(t.N); t.log = collections.defaultdict(list); t.gone = clearance(t.N, t.G); t.bare = np.memmap(os.path.join(town, 'free.bin'), np.uint8, 'r')
    def going(t, x, z):
        """Do the houses here have to go for a line in the open?"""
        return any(inside(p, x, z) for p in t.gone if abs(p[0][0] - x) < 200 and abs(p[0][1] - z) < 200)
    def hall(t, h):
        h['id'] = len(t.halls); h['own'] = 10000 + h['id']; h['group'] = house(t.N.stn[h['stn']].sign); t.halls.append(h)
        for n, b in enumerate(Halls.boxes(h)): t.G.add(b, h['own'] + 10000 * (n > 0))
        return h
    def bend(t, f, long=90.):
        """Breaks a very long straight passage in two places, as nobody ever dug one like that."""
        P = f['pts']; o = [P[0]]; g = t.G
        for p, q in zip(P, P[1:]):
            L = hyp(q[0] - p[0], q[1] - p[1])
            if L > long and abs(p[2] - q[2]) < .01:
                c, s = (q[0] - p[0]) / L, (q[1] - p[1]) / L; k = round(p[2] * 10); free = lambda a, b: g.w.w_line(f['r'], GAP, t.w.base, a[0], a[1], float(k), b[0], b[1], float(k), *g.ints(()))
                if p is P[0]: h = 4.6; p = (p[0] + c * h, p[1] + s * h, p[2]); o.append(p); L -= h
                last = q is P[-1]
                if last: h = 4.6; q = (q[0] - c * h, q[1] - s * h, q[2]); L -= h
                for off, u, v in ((9, .3, .62), (-9, .3, .62), (6, .35, .6), (-6, .35, .6), (9, .5, 0), (-9, .5, 0), (5, .4, 0), (-5, .4, 0)):
                    a = (p[0] + c * L * u - s * off, p[1] + s * L * u + c * off, p[2]); b = (p[0] + c * L * v - s * off, p[1] + s * L * v + c * off, p[2]) if v else a
                    if free(p, a) and free(a, b) and free(b, q): o += [a, b] if v else [a]; break
                if last: o.append(q); q = P[-1]
            o.append(q)
        f['pts'] = o; return f
    def dig(t, group, kind, f, a, b, **more):
        if kind != 'platform': f = t.bend(f)
        k = dict(id=len(t.w.way), group=group, kind=kind, pts=f['pts'], r=f['r'], a=a, b=b, cost=f['cost'], **more); k['own'] = 30000 + k['id']; t.w.way.append(k)
        for q in strip(k['pts'], k['r']): t.G.add(q, k['own'])
        for p in (f.get('a'), f.get('b')):   # the gates of a hall stand between the doors of the two kinds
            if p and len(p) > 5 and p[6] != 'street':
                h = t.halls[p[4] - 10000]; h['gate'] = max(h['gate'], min(h['hl'] - 1., p[5] + f['r'] + .1))
        return k
    def level(t, group):
        i = t.g[group]; y = [t.G.land(t.N.stn[k].x, t.N.stn[k].z) for k in i]; t.w.base = math.floor((max(max(y) - 34, min(min(y) - 16, min(t.N.stn[k].y for k in i) - 7))) * 10)
    def missing(t, i):
        """A station whose ends leave no room for a hall with stairs at its sides: a hall near by, and a way of its own for every platform."""
        N, G, w = t.N, t.G, t.w; s = N.stn[i]; grp = house(s.sign); t.level(grp); best = None; tried = 0; r = STAIR; cand = []
        for e in (0, 1):
            x, z, a, right = frame(N, i, e)
            for L in (16, 12, 9):
                for near in np.arange(-60, 46, 3.):
                    for v in np.arange(-33, 34, 3.):
                        for d in (0, 1, 2.5):
                            X, Z = local(x, z, a, near + L / 2, v); lo = G.lowest(X, Z, a, L / 2, HALLW, 3); H = math.floor((lo - DOWN + .2 - d) * 10) / 10
                            if G.hit((X, Z, a, L / 2, HALLW, H - FL, H + HI)) >= 0: continue
                            house_ = sum((G.town(*local(X, Z, a, uu, vv)) & 7) in (1, 2, 3) for uu in (-L / 2, 0, L / 2) for vv in (-7, 0, 7))
                            cand.append((abs(near) * .25 + abs(v) * .5 + (16 - L) * 1.5 + d * 3 + house_ * 1.5, e, near, v, L, H, X, Z, a)); break
        cand.sort(); taken = []
        for c in cand:
            if len(taken) >= 14: break
            if any(hyp(c[6] - q[6], c[7] - q[7]) < 9 for q in taken): continue
            taken.append(c)
        for c in taken:
            for flip in (0, math.pi, math.pi / 2, -math.pi / 2):
                X, Z, a = c[6], c[7], c[8] + flip; hl, hw = c[4] / 2, HALLW
                if flip in (math.pi / 2, -math.pi / 2):
                    hl, hw = HALLW, c[4] / 2
                h = dict(stn=i, end=c[1], x=X, z=Z, yaw=a, hl=hl, hw=hw, y=c[5], turn=0., stairs=[], side=(), cost=c[0], mid=0)
                n = len(t.halls); t.hall(h); got = []; cost = c[0]
                right = 1
                for side in sides(s, 1):
                    f = w.find(quays(N, i, side, r), doors(h, 'platform', r) + w.joints(grp, ('platform',), r), r, most=400000)
                    if not f: break
                    k = t.dig(grp, 'platform', f, ('platform', i, side), f['b'][4], stn=i, side=side); k['how'] = f; got.append(k); cost += f['cost'] + 40 * (f['b'][4] != h['own'])
                bad = len(got) < len(sides(s, 1))
                rows = [dict(k) for k in got]
                for k in got: G.w.w_drop(k['own'])
                G.w.w_drop(h['own']); G.w.w_drop(h['own'] + 10000); del w.way[len(w.way) - len(got):]; t.halls.pop()
                if not bad and (best is None or cost < best[0]): best = (cost, h, rows)
        G.w.w_sweep()
        if best is None: return None
        h = t.hall(best[1])
        first = None
        for k in best[2]:   # the numbers of hall and ways are new
            f = k['how']; own = h['own'] if len(f['b']) > 5 else first; f['b'] = f['b'][:4] + (own,) + f['b'][5:]; q = t.dig(grp, 'platform', f, k['a'], own, stn=i, side=k['side']); first = first or q['own']
        return h

    # ---- stations in the open ----
    def free(t, x, z, a, side):
        """How far it is from here to the roadway (or a house), across: at most 12 m."""
        for d in np.arange(0, 12.01, .25):
            if (t.G.town(x - math.sin(a) * side * d, z + math.cos(a) * side * d) & 7) in (1, 2, 4, 5, 6): return d
        return 12.
    def raised(t, i, both):
        """Under a viaduct: a hall on the middle strip of the boulevard, from there stairs up through both platforms."""
        N, G = t.N, t.G; s = N.stn[i]; o = []
        for e in (0, 1):
            x, z, a, right = frame(N, i, e); L = 14.; wide = [t.free(*local(x, z, a, u, 0), a, q) for u in np.arange(-10, 3 + L + .1, 1.) for q in (1, -1)]; m = min(wide); m = 7. if m == 0 else m   # among houses that have to go
            v0 = min(5.25 + (s.gap - 2.84) / 2, max(4.1, m - .3 - 1.4)); ys = [G.land(*local(x, z, a, u, v)) for u in np.arange(1, 3 + L, 2.) for v in (-5, 0, 5)]; y = round(max(ys) + CURB, 2); X, Z = local(x, z, a, 3 + L / 2, 0)
            over = min(q[5] for q in t.V[((t.V[:, 7] == 1000 + s.line) | (t.V[:, 7] == i)) & (np.hypot(t.V[:, 0] - X, t.V[:, 1] - Z) < 10)]); y = round(max(y - .75, min(y, over - HI - .05)), 2); run = (s.y - y) / SLOPE   # steps down at the doors where the viaduct is low
            stairs = []
            for q in sides(s, right):
                f = [local(x, z, a, 1.5 - run - 1, q * v0) + (s.y,), local(x, z, a, 1.5 - run, q * v0) + (s.y,), local(x, z, a, 1.5, q * v0) + (y,), local(x, z, a, 3., q * v0) + (y,)]; stairs.append(f)
            wet = sum((G.town(*local(x, z, a, u, v)) & 7) in (5, 6) for u in (3, 10, 17) for v in (-5, 0, 5)); built = sum((G.town(*local(x, z, a, u, v)) & 7) in (1, 2) for u in np.arange(-10, 18, 2.) for v in (-6, -3, 0, 3, 6))
            over -= y
            h = dict(stn=i, end=e, x=X, z=Z, yaw=a, hl=L / 2, hw=round(v0 + 1.5, 2), y=y, turn=0., stairs=stairs, side=sides(s, right), cost=wet * 5 + built * .1 + (max(0, 6.65 - m) * 3 if not built else 0) + max(0, 3.04 - over) * 50, kind=1, strip=round(m, 2), head=round(over, 2), built=built)
            o.append(h)
        o.sort(key=lambda h: h['cost']); return o if both else o[:1]
    def beside(t, i):
        """In a cutting: a house at street level by the side of one platform, and a passage below the tracks to the other."""
        N, G = t.N, t.G; s = N.stn[i]; l = N.line[s.line]; best = None
        for u in np.arange(-s.half + 8, s.half - 7.9, 2.):
            p = s.part; X, Z, A = map(float, xz(l, (p[1] + p[2]) / 2 + u)); X, Z = X + math.sin(A) * s.gap / 2, Z - math.cos(A) * s.gap / 2
            for q in (1, -1):
                for hl, hw in ((8., 4.5), (7., 4.), (6.5, 3.5)):
                    cx, cz = local(X, Z, A, 0, q * (HALLW + .1 + hw)); pts = [local(cx, cz, A, uu, vv) for uu in np.linspace(-hl, hl, 9) for vv in np.linspace(-hw, hw, 7)]; k = [G.town(*v) & 7 for v in pts]
                    if any(v in (3, 4, 5, 6) for v in k): continue
                    y = round(max(G.land(*v) for v in pts) + CURB, 2); own = [b for b in t.V[np.hypot(t.V[:, 0] - cx, t.V[:, 1] - cz) < 16] if b[7] != i and b[6] > y - 4 and apart((cx, cz, A, hl, hw), b) < .3]
                    if own: continue
                    cost = sum(v in (1, 2) for v in k) * .6 + abs(u) * .05 + (8 - hl) * 2
                    if best is None or cost < best[0]: best = (cost, u, q, hl, hw, cx, cz, A, y, sum(v in (1, 2) for v in k) / len(k))
        if best is None: return None
        cost, u, q, hl, hw, cx, cz, A, y, built = best; run = abs(y - s.y) / SLOPE; v = -q * (hw - 1.6)
        f = [local(cx, cz, A, -hl + 1.6, -q * (hw + .1)) + (s.y,), local(cx, cz, A, -hl + 1.6, v) + (s.y,), local(cx, cz, A, -hl + 3., v) + (s.y,), local(cx, cz, A, -hl + 3. + run, v) + (y,)]
        h = dict(stn=i, end=2, x=cx, z=cz, yaw=A, hl=hl, hw=hw, y=y, turn=0., stairs=[f], side=(q,), cost=cost, kind=2, built=round(built, 2), strip=0., head=4.)
        under = t.crossing(i, u) if s.form == 0 else None
        return h, under

    def crossing(t, i, near=None):
        """A passage below the tracks of a station, with stairs on both platforms."""
        N, G = t.N, t.G; s = N.stn[i]; p = s.part; l = N.line[s.line]; deep = s.y - 1.05 - .6 - GAP - HI - .05; r = (s.y - deep) / SLOPE; mid = (p[1] + p[2]) / 2
        def g(d, v): x, z, a = map(float, xz(l, mid + d)); return x + math.sin(a) * (s.gap / 2 - v), z - math.cos(a) * (s.gap / 2 - v)
        for c in sorted(np.arange(-s.half + 2, s.half - 1.9, 2.), key=lambda c: abs(c) if near is None else abs(abs(c - near) - 18)):
            for q in (1, -1):
                if abs(c + q * (r + 4)) > s.half - 1: continue
                P = [g(c, 5.25) + (s.y,), g(c + q * r, 5.25) + (deep,), g(c + q * (r + 2), 5.25) + (deep,), g(c + q * (r + 2), -5.25) + (deep,), g(c + q * r, -5.25) + (deep,), g(c, -5.25) + (s.y,)]
                if all(G.hit(b, (i,)) < 0 for b in strip(P, STAIR)): return P
        return None
    def below(t, i):
        """In a shallow cutting with no ground beside it: a hall below the tracks."""
        N, G = t.N, t.G; s = N.stn[i]; p = s.part; l = N.line[s.line]; H = math.floor((s.y - 1.05 - .6 - GAP - HI) * 10 + 1e-6) / 10; run = (s.y - H) / SLOPE; best = None
        for top in np.arange(-s.half + 2, s.half - 1.9, 2.):
            for q in (1, -1):
                c = top + q * (1 + run + 8); x, z, a = map(float, xz(l, (p[1] + p[2]) / 2 + c)); x, z = x + math.sin(a) * s.gap / 2, z - math.cos(a) * s.gap / 2; a += 0 if q > 0 else math.pi
                if abs(c) + 8 > s.half or G.hit((x, z, a, 8, HALLW, H - FL, H + HI)) >= 0 or G.lowest(x, z, a, 8, HALLW) < H + HI + COVER: continue
                F = [[local(x, z, a, -9 - run, v) + (s.y,), local(x, z, a, -8 - run, v) + (s.y,), local(x, z, a, -8, v) + (H,)] for v in (5.25, -5.25)]
                if any(G.hit(b, (i,)) >= 0 for f in F for b in strip(f, STAIR)): continue
                d = sum(hyp(e.x - x, e.z - z) for e in t.ent if not e.skip and house(e.sign) == house(s.sign)) + abs(c) * .1
                if best is None or d < best[0]: best = (d, dict(stn=i, end=2, x=x, z=z, yaw=a, hl=8., hw=HALLW, y=H, turn=0., stairs=F, side=(q, -q), cost=0.))
        return best and best[1]
    def borrow(t, i):
        """A line without a hall of its own: its platforms lead into the halls of the others."""
        N, w = t.N, t.w; s = N.stn[i]; grp = house(s.sign); t.level(grp); got = []
        for q in sides(s, 1):
            H = [h for h in t.halls if h['group'] == grp and not h.get('kind')]
            f = w.find(quays(N, i, q, STAIR), [p for h in H for p in doors(h, 'platform', STAIR)] + w.joints(grp, ('platform',), STAIR), STAIR, most=900000)
            if f: got.append(q); t.dig(grp, 'platform', f, ('platform', i, q), f['b'][4], stn=i, side=q)
        if len(got) < len(sides(s, 1)):
            P = t.crossing(i)
            if P: t.dig(grp, 'platform', dict(pts=P, r=STAIR, cost=0), ('platform', i, 1), ('platform', i, -1), stn=i, side=0)
            t.log[grp].append('line %s: platforms joined to the halls of other lines: %d of %d%s' % (N.line[s.line].name, len(got), len(sides(s, 1)), ', and a passage below the tracks' if P else ''))
        return bool(got)

    # ---- the ways of a station ----
    def changes(t, group):
        """Joins the lines of a station, inside the gates."""
        N, w = t.N, t.w; left = sorted({h['stn'] for h in t.halls if h['group'] == group}); r = TUBE
        if len(left) < 2: return
        def ports(i): return [p for h in t.halls if h['stn'] == i for p in (doors(h, 'change', r) if not h.get('kind') else t.cellar(h))]
        P = {i: ports(i) for i in left}; own = lambda i: [k for k in w.way if k['group'] == group and k.get('stn') == i and k['kind'] == 'platform']
        def joint(S): return [p for p in w.joints(group, ('change', 'platform'), r) if any(p[4] == k['own'] and (k['kind'] == 'change' and k['line'] & S or k.get('stn') in S) for k in w.way)]
        inn = {left.pop(0)}
        while left:
            best = None
            for i in left:
                f = w.find(P[i] + joint({i}), [p for j in inn for p in P[j]] + joint(inn), r, most=2000000)
                if f and (best is None or f['cost'] < best[0]): best = (f['cost'], i, f)
            if best is None:   # a second hall of some line may be in the way
                loose = [h for h in t.halls if h['group'] == group and not h.get('drop') and not h.get('kind') and sum(q['stn'] == h['stn'] and not q.get('drop') for q in t.halls) > 1 and not any(h['own'] in (k['a'], k['b']) for k in w.way if k['group'] == group)]
                for h in sorted(loose, key=lambda h: near_doors(t, h)):
                    t.G.w.w_drop(h['own']); t.G.w.w_drop(h['own'] + 10000); off = lambda i: [p for p in P[i] if p[4] != h['own']]
                    for i in left:
                        f = w.find(off(i) + joint({i}), [p for j in inn for p in off(j)] + joint(inn), r, most=2000000)
                        if f and (best is None or f['cost'] < best[0]): best = (f['cost'], i, f)
                    if best: h['drop'] = True; P = {i: off(i) for i in P}; break
                    for n, b in enumerate(Halls.boxes(h)): t.G.add(b, h['own'] + 10000 * (n > 0))
            if best is None:
                for i in left:   # not inside the gates: then by way of the halls outside them
                    A = [p for h in t.halls if h['stn'] == i and not h.get('kind') for p in doors(h, 'street', r)]; B = [p for h in t.halls if h['stn'] in inn and not h.get('kind') for p in doors(h, 'street', r)]
                    f = w.find(P[i] + A + joint({i}), [p for j in inn for p in P[j]] + B + joint(inn), r, most=2500000)
                    if f and (best is None or f['cost'] < best[0]): best = (f['cost'], i, f)
                if best is None: t.log[group].append('NO CHANGE between ' + ', '.join(N.line[N.stn[i].line].name for i in left) + ' and ' + ', '.join(N.line[N.stn[i].line].name for i in sorted(inn))); return
                t.log[group].append('change to line %s outside the gates' % N.line[N.stn[best[1]].line].name)
            i, f = best[1:]
            t.stair_ends(f)
            t.dig(group, 'change', f, f['a'][4], f['b'][4], line=inn | {i}, gate=int(any(len(q) > 5 and q[6] == 'street' for q in (f['a'], f['b'])))); inn.add(i); left.remove(i)
        for _ in range(4):   # and once more where the way round is much too long
            D = t.walks(group); far = []
            for a, i in enumerate(sorted(inn)):
                for j in sorted(inn)[:a]:
                    d = D(i).get(('p', j), 1e9); s = min(hyp(h['x'] - q['x'], h['z'] - q['z']) for h in t.halls if h['stn'] == i for q in t.halls if q['stn'] == j)
                    on = N.stn[i].half + N.stn[j].half + 40
                    if d - on > 2 * s + 130 and (i, j) not in t.tried: far.append((d - on - 2 * s, d, i, j, on))
            if not far: break
            _, d, i, j, on = max(far); t.tried.add((i, j)); f = w.find(P[i], P[j], r, most=1500000)
            if f and length(f['pts']) + on < .7 * d: t.stair_ends(f); t.dig(group, 'change', f, f['a'][4], f['b'][4], line={i, j}, gate=0)
    def walks(t, group):
        """Distances on foot inside a station: a function from a platform (number of the station) to all places."""
        G = collections.defaultdict(list); N = t.N; K = [k for k in t.w.way if k['group'] == group]; by = {k['own']: k for k in K}; cut = {k['own']: {0., length(k['pts'])} for k in K}
        def link(a, b, d): G[a].append((b, d)); G[b].append((a, d))
        def end(v, me, p, q):
            if isinstance(v, tuple): link(me, ('p', v[1]), N.stn[v[1]].half)
            elif v in by:
                s = 0.; best = (9., 0.)
                for a, b in zip(by[v]['pts'], by[v]['pts'][1:]):
                    L = max(1e-9, hyp(b[0] - a[0], b[1] - a[1])); f = max(0., min(1., ((p[0] - a[0]) * (b[0] - a[0]) + (p[1] - a[1]) * (b[1] - a[1])) / L / L)); best = min(best, (hyp(a[0] + (b[0] - a[0]) * f - p[0], a[1] + (b[1] - a[1]) * f - p[1]), s + L * f)); s += L
                cut[v].add(best[1]); link(me, ('w', v, best[1]), 0.)
            elif v is not None and v < 30000: h = t.halls[v - 10000]; link(me, ('h', v), hyp(p[0] - h['x'], p[1] - h['z']))
        for k in K: end(k['a'], ('w', k['own'], 0.), k['pts'][0], 0); end(k['b'], ('w', k['own'], length(k['pts'])), k['pts'][-1], 1)
        for o, c in cut.items():
            c = sorted(c)
            for a, b in zip(c, c[1:]): link(('w', o, a), ('w', o, b), b - a)
        for h in t.halls:
            if h['group'] == group and h['stairs']: link(('h', h['own']), ('p', h['stn']), N.stn[h['stn']].half + max(length(f) for f in h['stairs']) + h['hl'])
        def run(i):
            import heapq
            D = {('p', i): 0.}; q = [(0., ('p', i))]
            while q:
                d, v = heapq.heappop(q)
                if d > D[v]: continue
                for u, e in G[v]:
                    if d + e < D.get(u, 1e9): D[u] = d + e; heapq.heappush(q, (d + e, u))
            return D
        return run
    def stair_ends(t, f):
        """From a hall on the street the stairs down belong to the way."""
        for q, first in ((f['a'], True), (f['b'], False)):
            h = t.halls[q[4] - 10000] if 10000 <= q[4] < 30000 else {}
            if h.get('kind'): top = (*h['down'].top, h['y']); f['pts'] = [top] + f['pts'] if first else f['pts'] + [top]
    def cellar(t, h):
        """The foot of the stairs that lead down from a hall at street level."""
        if 'down' not in h:
            G = t.G; h['down'] = None
            for a, u in ((h['yaw'] + math.pi, h['hl'] - 8.), (h['yaw'], -h['hl'] + 8.)):
                x, z = local(h['x'], h['z'], h['yaw'], u, 0); m = Mouth(G, x, z, a); m.y = h['y'] - CURB; m.run = (h['y'] - m.floor) / SLOPE; c, s = math.cos(a), math.sin(a)
                m.foot = (m.top[0] - c * m.run, m.top[1] - s * m.run); m.out = (m.foot[0] - c * (TUBE + GAP + .05), m.foot[1] - s * (TUBE + GAP + .05))
                if all(G.hit(b[:6] + (min(b[6], m.y),), (h['own'],)) < 0 for b in m.boxes()) and G.w.w_floor(TUBE, GAP, t.w.base, *m.out, round(m.floor * 10.), *G.ints(())): h['down'] = m; [G.add(b[:6] + (min(b[6], m.y),), h['own']) for b in m.boxes()]; break
        m = h['down']; return [(m.foot, m.out, round(m.floor * 10), 0., h['own'])] if m else []
    def roomy(t, s, a):
        c, q = math.cos(a), math.sin(a); side = s.side * (1 if math.cos(a - s.a) > 0 else -1)
        for u0, u1, v0, v1 in ((-3.3, 3.3, -1.5, 1.5), (-3., 3., 1.3, 2.35) if side > 0 else (-3., 3., -2.35, -1.3), (3., 4.2, -1.1, 1.1)):
            u, v = np.meshgrid(np.arange(u0, u1 + .01, .2), np.arange(v0, v1 + .01, .2)); i = ((s.x + c * u - q * v + 5120) * 2).astype(np.int64); j = ((s.z + q * u + c * v + 4416) * 2).astype(np.int64); n = j * 20480 + i
            if ((t.bare[n >> 3] >> (n & 7) & 1) == 0).mean() > .07: return False
        return True
    def what(t, k):
        N = t.N
        return k if isinstance(k, str) else 'platforms of line ' + N.line[N.stn[k].line].name if k < 1000 else 'tunnel of line ' + N.line[k - 1000].name if k < 2000 else 'catacombs' if k < 2100 else 'car park' if k < 3000 else 'hall' if k < 30000 else 'way' if k < 50000 else 'opening'
    def openings(t, group):
        """Finds places for the ways down from the street and digs to them."""
        N, G, w = t.N, t.G, t.w; I = t.g[group]; H = [h for h in t.halls if h['group'] == group]; most = 16 if group == 'Châtelet' else 12 if len(I) >= BIG else 8; mine = []
        E = [e for e in t.ent if house(e.sign) == group and not e.skip]; under = [h for h in H if not h.get('kind') and not h.get('drop')]
        for h in H:
            if h.get('kind'): t.gates(h, mine)
        if not under: return mine
        def attempt(S, e, limit, far=1e9, tries=6, gate=False, gone=False):
            c = []
            for s in S:
                for bit, a in ((1, s.a), (2, s.a + math.pi)):
                    if not s.ways & bit or s.cost > limit: continue
                    q = (s.x - math.cos(a) * 9, s.z - math.sin(a) * 9); d = min(hyp(h['x'] - q[0], h['z'] - q[1]) for h in under)
                    if d < far: c.append((s.cost + .04 * d, s, a))
            c.sort(key=lambda q: q[0]); good = []; asked = 0; seen = []; t.why = why = collections.Counter({'spots': len(c)})
            for score, s, a in c:
                if not gone and not t.roomy(s, a): continue
                if len(good) >= 3 or asked >= tries: break
                if any(hyp(s.x - q[0], s.z - q[1]) < 2.2 and abs(math.remainder(a - q[2], 2 * math.pi)) < .4 for q in seen): continue
                if any(hyp(m.x - s.x, m.z - s.z) < 8.5 for m in t.mouths): why['another opening'] += 1; continue
                for deep in (0., 1., 2.4):
                    m = Mouth(G, s.x, s.z, a, deep)
                    k = m.blocked(G)
                    if k is not None: why[t.what(k)] += 1; continue
                    if not G.w.w_floor(TUBE, GAP, w.base, *m.out, round(m.floor * 10.), *G.ints(())): why['foot'] += 1; continue
                    asked += 1; seen.append((s.x, s.z, a)); own = 50000 + len(t.mouths)
                    for b in m.boxes(): G.add(b, own)
                    B = [p for h in under for p in doors(h, 'street', TUBE)] + w.joints(group, ('street',), TUBE)
                    if gate: B += [p for h in under for p in doors(h, 'change', TUBE)] + w.joints(group, ('change', 'platform'), TUBE)
                    f = w.find([(m.foot, m.out, round(m.floor * 10), 0., own)], B, TUBE, most=900000); G.w.w_drop(own)
                    if f: good.append((score + .1 * f['cost'], s, m, f)); break
                    why['no way'] += 1
                    if asked >= tries: break
            if not good: return False
            _, s, m, f = min(good, key=lambda q: q[0]); own = 50000 + len(t.mouths)
            for b in m.boxes(): G.add(b, own)
            k = t.dig(group, 'street', f, own, f['b'][4], gate=int(gate)); m.way = k['id']; m.own = own; m.ent = e; m.spot = s; m.group = group; m.kind = 0; t.mouths.append(m); mine.append(m); return True
        todo = list(E); lost = []
        while todo and len(mine) < most:
            def worth(e):
                S = t.spot.get(e.k); 
                if not S: return -1e9
                d = min([hyp(m.x - e.x, m.z - e.z) for m in mine] + [70.]); return d - 3 * min(12., S[0].cost)
            e = max(todo, key=worth); todo.remove(e)
            if not t.spot.get(e.k): lost.append(e); continue
            if attempt(t.spot[e.k], e, 24.): continue
            e.why = dict(t.why.most_common(6)); lost.append(e)
        for tries, gate in ((8, False), (8, True)):
            if len(mine) >= 2: break
            V = [(k, i) for i in I if not N.stn[i].air for k in range(873 + 6 * i, 873 + 6 * i + 6)]
            while V and len(mine) < 2:
                S = [s for k, i in V for s in t.spot.get(k, [])[:40] if all(hyp(s.x - m.x, s.z - m.z) > 22 for m in mine)]; S.sort(key=lambda s: s.cost)
                S += [s for e in E for s in t.spot.get(e.k, []) if s.cost > 24 and all(hyp(s.x - m.x, s.z - m.z) > 22 for m in mine)]
                if not attempt(S[:400], None, 60., 140., tries * (1 + (not mine)), gate): break
        if not mine:   # nowhere wide enough: then the pavement has to be made wider
            for more in WIDER:
                S = [s for k in [e.k for e in E] + [873 + 6 * i + q for i in I for q in range(6)] for s in t.wide.get((more, k), []) if s.soft == 0]; S.sort(key=lambda s: s.cost)
                for _ in (0, 1):
                    if attempt(S[:300], None, 40., 140., 12, gone=True): mine[-1].wider = more
                if mine: t.log[group].append('NARROW: %d openings if the pavement is made %.1f m wider' % (len(mine), more)); lost = []; break
        for i in I:   # halls that nobody needs
            K = [h for h in under if h['stn'] == i]
            for h in K:
                if len(K) > 1 and not any(h['own'] in (k['a'], k['b']) for k in w.way if k['group'] == group) and sum(not q.get('drop') for q in K) > 1: h['drop'] = True; G.w.w_drop(h['own']); G.w.w_drop(h['own'] + 10000)
        t.log[group] += ['entrance %d %s: no room (%.0f %.0f) %s' % (e.no, e.text, e.x, e.z, getattr(e, 'why', 'no spot')) for e in lost] + (['%d entrances more than there may be' % len(todo)] if todo else [])
        return mine
    def gates(t, h, mine):
        """The doors of a hall at street level."""
        G = t.G; w = t.w; o = []; L, W = h['hl'], h['hw']
        for u, v, a in ((L, 0, 0.), (L - 2.5, W, math.pi / 2), (L - 2.5, -W, -math.pi / 2)) if h['kind'] == 1 else ((L - 2.5, W, math.pi / 2), (L - 2.5, -W, -math.pi / 2), (L, 0, 0.), (-L, 0, math.pi)):
            x, z = local(h['x'], h['z'], h['yaw'], u, v); b = h['yaw'] + a; q = [G.town(x + math.cos(b) * d - math.sin(b) * k, z + math.sin(b) * d + math.cos(b) * k) & 7 for d in (.6, 1.4) for k in (-1, 0, 1)]
            if any(v and not (v in (1, 2) and h.get('built')) for v in q) or G.hit((x + math.cos(b) * 1., z + math.sin(b) * 1., b, .8, 1.2, h['y'], h['y'] + 2.3), (h['own'], h['own'] + 10000, h['stn'])) >= 0: continue
            m = Bag(x=x, z=z, a=b, y=G.land(x + math.cos(b), z + math.sin(b)), floor=h['y'], foot=(x, z), way=-1, own=50000 + len(t.mouths), ent=None, spot=None, group=h['group'], kind=1, hall=h['id'], run=0.); t.mouths.append(m); mine.append(m); o.append(m)
            if len(o) >= (3 if h['kind'] == 1 else 2): break
        if not o: t.log[h['group']].append('no door to the street from the hall at %.0f %.0f' % (h['x'], h['z']))

# ---- the steps ----
def near_doors(t, h): return sum(1 for e in t.ent if not e.skip and house(e.sign) == house(t.N.stn[h['stn']].sign) and hyp(e.x - h['x'], e.z - h['z']) < 90)
def place(t, C):
    """Which halls there will be: one for every line of a station, and one at the other end where entrances lie nearer to that one."""
    N = t.N; put = {}; boxes = []
    def free(h):
        b = Halls.boxes(h); return not any(hyp(h['x'] - q[0], h['z'] - q[1]) < 95 and meet(b, q[2]) for q in boxes)
    def take(h): t.hall(h); boxes.append((h['x'], h['z'], Halls.boxes(h))); put[(h['stn'], h['end'])] = h
    low = [i for i, s in enumerate(N.stn) if not s.air]
    for i in sorted(low, key=lambda i: (min(len(C[i][0]), 1) + min(len(C[i][1]), 1), -len(t.g[house(N.stn[i].sign)]))):
        c = [(h['cost'] - 1.5 * near_doors(t, h), n, h) for n, h in enumerate(C[i][0] + C[i][1])]
        for _, _, h in sorted(c, key=lambda q: q[:2]):
            if free(h): take(h); break
    for i, s in enumerate(N.stn):
        if s.air == 6:
            both = t.raised(i, True); take(both[0]); others = [h for h in t.halls if h['group'] == house(s.sign)]
            if both[1]['cost'] < 12 and (both[0]['strip'] < 8.2 or any(hyp(e.x - both[1]['x'], e.z - both[1]['z']) < min(110, hyp(e.x - both[0]['x'], e.z - both[0]['z']) - 20) for e in t.ent if not e.skip and house(e.sign) == house(s.sign))): take(both[1])
        elif s.air == 9 and s.sign != 'Bastille':
            r = t.beside(i)
            if not r:
                h = t.below(i)
                if h: take(h); t.log[house(s.sign)].append('hall below the tracks, no room beside them')
                else: t.log[house(s.sign)].append('NO ROOM for a hall beside or below the cutting')
                continue
            take(r[0])
            if r[1]: t.level(house(s.sign)); t.dig(house(s.sign), 'platform', dict(pts=r[1], r=STAIR, cost=0), ('platform', i, 1), ('platform', i, -1), stn=i, side=0)
            elif s.form == 0: t.log[house(s.sign)].append('NO passage below the tracks')
    for i, s in enumerate(N.stn):
        if not any(k[0] == i for k in put) and (not s.air or s.sign == 'Bastille'):
            h = t.missing(i)
            if h: boxes.append((h['x'], h['z'], Halls.boxes(h))); put[(i, h['end'])] = h; t.log[h['group']].append('line %s: hall with ways of its own to the platforms' % N.line[s.line].name)
            elif not t.borrow(i): t.log[house(s.sign)].append('NO HALL for line ' + N.line[s.line].name)
    for i in low:
        grp = house(N.stn[i].sign)
        for e in (0, 1):
            if (i, e) in put or not C[i][e]: continue
            H = [h for h in t.halls if h['group'] == grp]; far = lambda h, K: min([hyp(h['x'] - o['x'], h['z'] - o['z']) for o in K] + [1e9])
            others = [[h for h in H if h['stn'] == j] for j in t.g[grp] if j != i]; own = [h for h in H if h['stn'] == i]
            for h in C[i][e]:
                wanted = any(min([hyp(q.x - o['x'], q.z - o['z']) for o in H]) - 15 > hyp(q.x - h['x'], q.z - h['z']) < 130 for q in t.ent if not q.skip and house(q.sign) == grp)
                closer = any(K and far(h, K) < min([far(o, K) for o in own] + [1e9]) - 30 for K in others)   # a shorter way to another line
                if (wanted or closer) and free(h) and all(t.G.hit(b, (i,)) < 0 for b in Halls.boxes(h)): take(h); break
def keep(t, f, groups_=None):
    pickle.dump(dict(halls=t.halls, way=t.w.way, mouths=t.mouths, log=dict(t.log), groups=groups_), open(f, 'wb'))
def load(t, f):
    d = pickle.load(open(f, 'rb'))
    for h in d['halls']:
        t.halls.append(h)
        for n, b in enumerate(Halls.boxes(h)): t.G.add(b, h['own'] + 10000 * (n > 0))
    for k in d['way']:
        t.w.way.append(k)
        for b in strip(k['pts'], k['r']): t.G.add(b, k['own'])
    t.log.update(d['log'])
def join(t, out):
    """Puts the parts together. Where the ways of two stations are in each other's way, the later one looks again."""
    P = {}
    for f in sorted(os.listdir(out)):
        if re.match(r'ways_\d+\.pkl$', f):
            d = pickle.load(open(os.path.join(out, f), 'rb'))
            for g in d['groups']: P[g] = Bag(halls=[h for h in d['halls'] if h['group'] == g], way=[k for k in d['way'] if k['group'] == g], mouths=[m for m in d['mouths'] if m.group == g], log=d['log'].get(g, []))
    lack = [g for g in t.g if g not in P]
    if lack: print('no part for', lack)
    order = sorted(P, key=lambda n: (-len(t.g[n]), n)); again = []; base = {}
    for g in order:   # halls first: all of them stay
        for h in P[g].halls:
            h = dict(h); old = h['own']; h['old'] = old
            if h.get('drop'): continue
            t.hall(h); base[(g, old)] = h['own']
    def add(g):
        p = P[g]; own = {h['own'] for h in t.halls if h['group'] == g}; new = {k: v for (n, k), v in base.items() if n == g}; done = []; ok = True
        for k in p.way:
            new[k['own']] = 30000 + len(t.w.way) + len(done); done.append(k)
        mine = own | {o + 10000 for o in own} | set(new.values()) | set(t.g[g]); bad = [b for k in p.way for b in strip(k['pts'], k['r'])] + [b for m in p.mouths if m.kind == 0 for b in m.boxes()]
        for b in bad:
            k = t.G.hit(b, mine)
            if k >= 10000: return False
        for m in p.mouths: new[m.own] = 50000 + len(t.mouths) + p.mouths.index(m)
        turn = lambda q: new.get(q, q) if not isinstance(q, tuple) else q
        for k in p.way:
            k['a'], k['b'] = turn(k['a']), turn(k['b']); k['id'] = len(t.w.way); k['own'] = 30000 + k['id']; t.w.way.append(k)
            for q in strip(k['pts'], k['r']): t.G.add(q, k['own'])
        for m in p.mouths:
            m.own = 50000 + len(t.mouths); m.way = new[30000 + m.way] - 30000 if m.kind == 0 else -1; m.hall = new.get(10000 + m.hall, -1) - 10000 if m.kind else -1; t.mouths.append(m)
            if m.kind == 0:
                for b in m.boxes(): t.G.add(b, m.own)
        t.log[g] = p.log; return True
    for g in order:
        if not add(g): again.append(g)
    for g in again:
        t.level(g); t.log[g] = ['found again after a clash with another station']
        plat = [k for k in P[g].way if k['kind'] == 'platform']
        for k in plat:
            k = dict(k); new = {o: v for (n, o), v in base.items() if n == g}; b = k['b'] if isinstance(k['b'], tuple) else new.get(k['b'], None); f = dict(pts=k['pts'], r=k['r'], cost=k['cost']); q = t.dig(g, 'platform', f, k['a'], b, stn=k['stn'], side=k['side'])
            if b is None: q['b'] = next((o['own'] for o in t.w.way if o['group'] == g and o is not q and o.get('stn') == k['stn']), None)
        t.changes(g); m = t.openings(g); print('again', g, len(m), t.log[g])
    return again
# ---- the table ----
def text(s): return ''.join(c if ord(c) < 128 and c not in '"\\' else ''.join('\\%03o' % b for b in c.encode('utf-8')) for c in s.replace('\u2013', '-').replace('\u2014', '-').replace('\u2019', "'"))
def plain(s):
    import unicodedata
    return ''.join(c for c in unicodedata.normalize('NFD', s.replace('œ', 'oe').replace('Œ', 'Oe')) if ord(c) < 128)
def write(t, town, f):
    N = t.N; F = lambda v, d=3: ('%.*f' % (d, v)).rstrip('0').rstrip('.') if abs(v) > .5 * 10 ** -d else '0'; pts = []; edge = []; rows = collections.defaultdict(list); order = list(t.g); hall, way = {}, {}
    H = sorted(t.halls, key=lambda h: order.index(h['group'])); W = sorted(t.w.way, key=lambda k: order.index(k['group'])); Q = sorted(t.mouths, key=lambda m: order.index(m.group)); L = []
    for n, h in enumerate(H): hall[h['own']] = n
    for g in order:   # the stairs of the halls are ways as well
        for h in H:
            if h['group'] != g: continue
            r = 1 if h['end'] == 2 else frame(N, h['stn'], h['end'])[3]
            for q, p in zip(h['side'], h['stairs']): L.append(dict(group=g, kind='platform', pts=p, r=STAIR if h.get('kind') != 1 else 1.4, a=('platform', h['stn'], q * r), b=h['own'], own=None))
        L += [k for k in W if k['group'] == g]
    for n, k in enumerate(L): way[k['own']] = n
    num = {m.own: n for n, m in enumerate(Q)}
    def node(v):
        if isinstance(v, tuple): return 200000 + v[1] * 4 + v[2] + 1
        return hall[v] if v in hall else 100000 + way[v] if v in way else 300000 + num[v]
    for h in H: rows['HALL'].append('{%d,%d,%d,%d,%s,%s,%s,%s}' % (order.index(h['group']), h['stn'], h.get('kind', 0), h['end'], ','.join(F(h[q]) for q in ('x', 'z')) + ',' + F(math.remainder(h['yaw'], 2 * math.pi), 5), ','.join(F(h[q]) for q in ('hl', 'hw', 'y')), F(h.get('gate', -h['hl'] + min(6.6, 2 * h['hl'] - 1.5)), 2), F(min(h.get('head', 3.), 4.), 2)))
    for k in L:
        rise = most = 0.; way_ = 0
        for a, b in zip(k['pts'], k['pts'][1:]):
            d = b[2] - a[2]; s = 1 if d > .02 else -1 if d < -.02 else 0; rise = (rise if s == way_ else 0.) + abs(d) if s else 0.; way_ = s; most = max(most, rise)
        rows['WAY'].append('{%d,%d,%d,%d,%d,%s,%d,%d}' % (order.index(k['group']), {'platform': 0, 'change': 1, 'street': 2}[k['kind']], (1 if most > 6.5 else 0) | (2 if k.get('gate') else 0) | (4 if isinstance(k['a'], tuple) and isinstance(k['b'], tuple) else 0), node(k['a']), node(k['b']), F(k['r']), len(pts), len(pts) + len(k['pts'])))
        pts += ['{%s,%s,%s}' % (F(p[0]), F(p[1]), F(p[2])) for p in k['pts']]
    things = [l.split(',') for l in open(os.path.join(town, 'thing.csv'))]; TX = np.array([(float(q[1]), float(q[2])) for q in things]); used = set()
    for n, m in enumerate(Q):
        e = m.ent
        if e is None:
            near = sorted((hyp(q.x - m.x, q.z - m.z), q.k, q) for q in t.ent if house(q.sign) == m.group and q.style != 'lift' and q.k not in used)
            e = near[0][2] if near and near[0][0] < 90 else None
        if e: used.add(e.k)
        side = 0 if m.spot is None else m.spot.side * (1 if math.cos(m.a - m.spot.a) > 0 else -1); m.named = e
        rows['MOUTH'].append('{%d,%d,%d,%s,%s,%s,%s,%s,%s,%d,%d,%d,%s,"%s"}' % (order.index(m.group), m.kind, e.no if e else 0, F(m.x), F(m.z), F(math.remainder(m.a, 2 * math.pi), 5), F(m.y), F(m.floor), F(m.run), way[30000 + m.way] if m.kind == 0 else -1, hall[10000 + m.hall] if m.kind else -1, side, F(getattr(m, 'wider', 0.), 1), text(e.text if e else '')))
        if m.kind: continue
        c, s = math.cos(m.a), math.sin(m.a); d = TX - (m.x, m.z); u, v = np.abs(d[:, 0] * c + d[:, 1] * s), np.abs(d[:, 1] * c - d[:, 0] * s)
        for i in np.where((u < 4.5) & (v < 2.7))[0]:
            w = things[i][0]; big = w in ('kiosk', 'column', 'toilet'); r = 1.4 if big else .5
            if u[i] < 3.1 + r and v[i] < 1.3 + r: rows['MOVE'].append("{%s,%s,%d,'%s'}" % (F(TX[i][0], 2), F(TX[i][1], 2), n, 't' if w == 'tree' else 'k' if big else 'b'))
        if getattr(m, 'wider', 0.): v0, v1 = (-1.9, 2.8) if side > 0 else (-2.8, 1.9); rows['OUTLINE'].append('{%d,%d,1}' % (len(edge), len(edge) + 4)); edge += [local(m.x, m.z, m.a, *q) for q in ((-3.7, v0), (4.8, v0), (4.8, v1), (-3.7, v1))]
    for h in H:   # round a hall on the street among houses: the hall, and beside it a way to the street at the end of the platforms
        if h.get('kind') and h.get('built'): w = h['hw'] + 2.5; t.gone.append([local(h['x'], h['z'], h['yaw'], *q) for q in ((-h['hl'] - 25, -w), (h['hl'] + 2.5, -w), (h['hl'] + 2.5, w), (-h['hl'] - 25, w))])
    for p in t.gone: rows['OUTLINE'].append('{%d,%d,0}' % (len(edge), len(edge) + len(p))); edge += p
    h0 = w0 = m0 = 0
    for g in order:
        h1, w1, m1 = h0 + sum(h['group'] == g for h in H), w0 + sum(k['group'] == g for k in L), m0 + sum(m.group == g for m in Q); rows['GROUP'].append('{"%s","%s",%d,%d,%d,%d,%d,%d}' % (plain(g), text(g), h0, h1, w0, w1, m0, m1)); h0, w0, m0 = h1, w1, m1
    rows['PT'] = pts; rows['EDGE'] = ['{%s,%s}' % (F(x, 2), F(z, 2)) for x, z in edge]
    if not rows['MOVE']: rows['MOVE'] = ["{0,0,-1,'-'}"]
    with open(f, 'w') as o:
        o.write('// The rooms of the metro as rooms.py lays them. Places of the entrances: (c) OpenStreetMap contributors, Open Database License 1.0\n// (https://www.openstreetmap.org/copyright). This table is available under the Open Database License.\n')
        for n, T in (('PT', 'RoomPoint'), ('HALL', 'RoomHallRow'), ('WAY', 'RoomWayRow'), ('MOUTH', 'RoomMouthRow'), ('GROUP', 'RoomGroupRow'), ('OUTLINE', 'RoomOutline'), ('EDGE', 'vec2'), ('MOVE', 'RoomMoveRow')):
            per = 6 if n in ('PT', 'EDGE', 'MOVE') else 1; r = rows[n]; o.write('static const %s ROOM_%s[] = {\n' % (T, n) + ''.join(','.join(r[i:i + per]) + ',\n' for i in range(0, len(r), per)) + '};\n')
    print({k: len(v) for k, v in rows.items()})
def main(res, town, ground, out, what='', a='0', b='1', only=''):
    t0 = time.time(); J = lambda n: os.path.join(out, n); a, b = int(a), int(b)
    if what == 'halls':
        N, G, _ = start(town, ground); h = Halls(N, G); pickle.dump({i: [h.tries(i, e)[0] for e in (0, 1)] for i, s in enumerate(N.stn) if i % b == a and not s.air}, open(J('halls_%d.pkl' % a), 'wb'))
    elif what == 'place':
        C = {}
        for f in os.listdir(out):
            if re.match(r'halls_\d+\.pkl$', f): C.update(pickle.load(open(J(f), 'rb')))
        t = Town(res, town, ground); place(t, C); keep(t, J('place.pkl')); print(len(t.halls), 'halls;', *('%s: %s' % (k, '; '.join(v)) for k, v in t.log.items()), sep='\n')
    elif what == 'ways':
        t = Town(res, town, ground); load(t, J('place.pkl')); names = sorted(t.g, key=lambda n: (-len(t.g[n]), n))[a::b] if len(sys.argv) < 9 else sys.argv[8].split('+')
        for n in names:
            t1 = time.time(); t.level(n); t.changes(n); m = t.openings(n); print(n, len(m), 'openings', round(time.time() - t1, 1), *t.log.get(n, []), sep=' | ')
        keep(t, J('ways_%d.pkl' % a), names)
    elif what == 'join':
        t = Town(res, town, ground); join(t, out); write(t, town, os.path.join(HERE, 'rooms.inc')); keep(t, J('all.pkl'), list(t.g)); print(len(t.halls), 'halls', len(t.w.way), 'ways', len(t.mouths), 'openings')
    print('%s %d: %.0f s' % (what, a, time.time() - t0))
if __name__ == '__main__': main(*sys.argv[1:])
