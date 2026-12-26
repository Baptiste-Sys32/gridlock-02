#!/usr/bin/env python3
"""Lays the metro of Paris: from the research tables to paris/metro.inc.   python3 -I metro.py RESEARCH GROUND OUT.inc [PICTURES]

RESEARCH  the folder with metro/, metro2002/, look2002/ and trams/
GROUND    the folder with what metro_ground.cpp read from the game's plan (a step by itself, see the top of that file): ground.bin, places.txt, strips.csv

1 the surveyed routes    where the map has both tracks of a line the axis is halfway between them, otherwise the one track it has
2 the axis               the smoothest course near the survey: no curve tighter than allowed, platforms straight or on one steady arc, some places moved aside
3 arcs                   the axis as straight runs and arcs that meet without a kink, and both tracks beside it
4 the ends               a hidden loop at either end of a line, where the ground is free, or the one-way parts of lines 7bis and 10
5 heights                the highest rails that obey every rule: streets, river, other lines, room for halls, slopes
6 the tables             see rail.inc

Takes about 10 s. When the plan of the city changes: run metro_ground.cpp again, then this, then a check of the table. Places that needed a hand stand in tables: ROUND, PLATFORM,
SHIFT, MOVE (where a line lies), OPEN, UNDER (what passes over what), UNDERPASS, LOWER, ARCH, SHALLOW (heights), KNOWN (depths that are written down somewhere).
"""
import sys, os, csv, math, re, json, time, collections, unicodedata
import numpy as np
from scipy.linalg import solveh_banded
from scipy.spatial import cKDTree

RES, GND, OUT = sys.argv[1], sys.argv[2], sys.argv[3]
PIC = sys.argv[4] if len(sys.argv) > 4 else None
TIME = time.time()
XM, ZM = 5120, 4416          # the edge of the map
P = lambda lat, lon: ((float(lon) - 2.3370) * 73388, (48.8525 - float(lat)) * 111207)
def rows(f): return csv.DictReader(open(os.path.join(RES, f), encoding='utf-8'))
def say(*a): print('%5.1f' % (time.time() - TIME), *a, flush=True)

#        sign   first way    way back   colour    ink       cars     a train every .. s, doors on the platforms
LINES = [('1',   'main',       None,     0xffce00, 0x101010, 'MP05', 6, 150, 1), ('2',  'main',       None,   0x0064b0, 0xffffff, 'MF67', 5, 150, 0),
         ('3',   'main',       None,     0x9f9825, 0xffffff, 'MF67', 5, 150, 0), ('3bis', 'main',     None,   0x98d4e2, 0x101010, 'MF67', 3, 150, 0),
         ('4',   'main',       None,     0xc04191, 0xffffff, 'MP05', 6, 150, 1), ('5',  'main',       None,   0xf28e42, 0x101010, 'MF67', 5, 150, 0),
         ('6',   'main',       None,     0x83c491, 0x101010, 'MP73', 5, 150, 0), ('7',  'ivry',       None,   0xf3a4ba, 0x101010, 'MF77', 5, 150, 0),
         ('7bis', 'outbound', 'inbound', 0x83c491, 0x101010, 'MF19', 4, 150, 0), ('8',  'main',       None,   0xceadd2, 0x101010, 'MF77', 5, 150, 0),
         ('9',   'main',       None,     0xd5c900, 0x101010, 'MF67', 5, 150, 0), ('10', 'east',       'west', 0xe3b32a, 0x101010, 'MF67', 5, 150, 0),
         ('11',  'main',       None,     0x8d5e2a, 0xffffff, 'MP05', 5, 150, 0), ('12', 'main',       None,   0x00814f, 0xffffff, 'MF67', 5, 150, 0),
         ('13',  'courtilles', None,     0x98d4e2, 0x101010, 'MF77', 5, 150, 0), ('14', 'main',       None,   0x662483, 0xffffff, 'MP05', 8, 150, 1),
         ('A',   'main',       None,     0xe2231a, 0xffffff, 'MI09', 5, 150, 0)]
CAR = dict(MP05=15, MF67=15, MF19=15.4, MP73=15, MI09=22.4, MF77=15.48)   # length of a car, as in Rolling
GAP, GAP_A = 2.84, 3.4       # tracks apart, RER
H = 4.0                      # the axis is worked out at points this far apart

# Names as on today's signs, the same for all lines of a station, where the tables differ
NAME = {"Gare de L'Est": "Gare de l'Est", 'Réaumur Sébastopol': 'Réaumur - Sébastopol', 'Porte de Pantin (Parc de la Villette)': 'Porte de Pantin', "Trinité d'Estienne d'Orves": "Trinité - d'Estienne d'Orves",
        'Charles De Gaulle-Étoile': 'Charles de Gaulle - Étoile', 'Châtelet-Les Halles': 'Châtelet - Les Halles', 'Montparnasse-Bienvenüe': 'Montparnasse - Bienvenüe', 'Cluny-La Sorbonne': 'Cluny - La Sorbonne',
        'Bréguet-Sabin': 'Bréguet - Sabin', 'Sèvres-Lecourbe': 'Sèvres - Lecourbe', 'Sèvres-Babylone': 'Sèvres - Babylone', 'Alma-Marceau': 'Alma - Marceau'}
def sign(n): return NAME.get(n, n)

# ======================================================================== 1 the surveyed routes
class Line: pass
def dense(p, h):
    """Points h apart along a chain of points, with the way ahead and the distance to the next point of the chain."""
    o = []
    for a, b in zip(p, p[1:]):
        L = math.hypot(b[0] - a[0], b[1] - a[1])
        if L < .02: continue
        n = max(1, math.ceil(L / h))
        for k in range(n): t = k / n; o.append((a[0] + t * (b[0] - a[0]), a[1] + t * (b[1] - a[1]), (b[0] - a[0]) / L, (b[1] - a[1]) / L, min(t, 1 - t) * L))
    return o

def survey():
    read = lambda f: {i: (t, m) for i, t, m in map(json.loads, open(os.path.join(RES, 'metro', f), encoding='utf-8'))}
    R, W, N = read('rels'), read('ways'), read('nodes')
    xy = lambda n: ((N[n][1][0] - 2.3370) * 73388, (48.8525 - N[n][1][1]) * 111207)
    way = collections.OrderedDict()
    for r in rows('metro/routes.csv'): way.setdefault((r['line'], r['branch']), []).append((*P(r['lat'], r['lon']), r['level'], r['source']))
    for r in rows('trams/routes.csv'):
        if (r['line'], r['branch']) == ('RER A', 'A1-A4'): way.setdefault(('A', 'main'), []).append((*P(r['lat'], r['lon']), 'tunnel', r['source']))
    stops, plats = collections.defaultdict(list), collections.defaultdict(list)   # every point where trains stop, both ways; the outlines of platforms
    for i, (t, m) in R.items():
        ref = t.get('ref', 'x')
        if t.get('route') != 'subway' or not ref[0].isdigit(): continue
        s = [n for k, n, r in m if k == 'n' and r.startswith('stop') and n in N]
        for n in s: stops[ref, N[n][0].get('name', '').replace('\u2013', '-').replace('\u2014', '-').replace('Champs-Elysées - Clémenceau', 'Champs-Élysées - Clemenceau')].append(xy(n))
        for k, w, r in m:
            if k == 'w' and r.startswith('platform') and w in W and s:
                q = [xy(n) for n in W[w][1] if n in N]; c = np.mean(q, 0); b = min(s, key=lambda n: math.dist(xy(n), c))
                d, a, e = max((math.dist(a, e), a, e) for a in q for e in q)
                if d > 60: plats[ref, N[b][0].get('name', '').replace('\u2013', '-').replace('\u2014', '-')].append(((a[0] + e[0]) / 2, (a[1] + e[1]) / 2))
    stn = collections.defaultdict(dict)
    for r in rows('metro/stations.csv'): stn[r['line']].setdefault(r['station'], (*P(r['lat'], r['lon']), r['branch'], r['open_air']))
    for r in rows('trams/stations.csv'):
        if r['line'] == 'RER A' and r['branch'] == 'A1-A4': stn['A'].setdefault(r['station'], (*P(r['lat'], r['lon']), 'main', 'no'))
    twin = {}
    for ref in {k[0] for k in way}:
        own = {int(m) for (l, b), p in way.items() if l == ref for q in p for m in re.findall(r'way/(\d+)', q[3])}
        o = [q for i, (t, m) in W.items() if t.get('ref') == ref and t.get('railway') == 'subway' and not t.get('service') and i not in own for q in dense([xy(n) for n in m if n in N], 2)]
        if o: twin[ref] = (cKDTree(np.array(o)[:, :2]), np.array(o))
    out = {}
    for key, p in way.items():
        D = np.array(dense([q[:2] for q in p], H)); lev = []
        for a, b in zip(p, p[1:]):
            L = math.hypot(b[0] - a[0], b[1] - a[1])
            if L < .02: continue
            l = 'tunnel' if 'tunnel' in (a[2], b[2]) and (a[2] == b[2]) else a[2] if a[2] != 'tunnel' else b[2]
            lev += [l] * max(1, math.ceil(L / H))
        X = D[:, :2].copy(); off = np.full(len(D), np.nan)
        if key[0] in twin:                                       # halfway to the other track
            t, o = twin[key[0]]
            for i, (x, z, ux, uz, _) in enumerate(D):
                best = None
                for j in t.query_ball_point((x, z), 9):
                    ex, ez = o[j, 0] - x, o[j, 1] - z
                    if abs(ex * ux + ez * uz) > 1.6 or abs(o[j, 2] * ux + o[j, 3] * uz) < .94: continue
                    l = ez * ux - ex * uz                         # to the right
                    if abs(l) > 1.2 and (best is None or abs(l) < abs(best)): best = l
                if best is not None: off[i] = best / 2
            for i in np.where(~np.isnan(off))[0]: X[i] += np.array((-D[i, 3], D[i, 2])) * off[i]
        l = Line(); l.x, l.lev, l.w, l.raw = X, lev, np.where(D[:, 4] < 1.5, 1.0, .25), D[:, :2]     # points the map really has count more than those between them
        l.stn = []
        for n, (x, z, b, air) in stn[key[0]].items():
            if b not in ('common', 'main', key[1]): continue
            q = plats.get((key[0], n)) or stops.get((key[0], n)) or [(x, z)]
            q = [v for v in q if math.dist(v, (x, z)) < 140] or [(x, z)]
            if key[0] != 'A' and math.dist((x, z), X[np.argmin(np.hypot(X[:, 0] - x, X[:, 1] - z))]) > 30: continue
            l.stn.append((n, q, air))
        out[key] = l
    return out

# ======================================================================== 2 the axis
PLAT = {'1': 90, '4': 90, '14': 120, '7': 90, '8': 105, '9': 105, 'A': 225}   # platforms, where halls.csv gives no length: else 75
def halls():
    o = {}
    for r in rows('look2002/halls.csv'):
        m = re.match(r'(\d+)', r['platform_length_m']); o[r['line'], r['station']] = (int(m[1]) if m else None, r['platform_kind'], r['tracks'])
    return o
R_TUN, R_RER, R_PLAT, R_AIR = 78.5, 129., 92., 46.          # the tightest curves of the axis: tunnel, RER, along a platform, in the open where the street asks for it. A little to spare for the arcs

def turnof(p):
    """Curvature at each point (positive to the right), way ahead, spacing."""
    d = np.diff(p, axis=0); L = np.hypot(d[:, 0], d[:, 1]); a = np.unwrap(np.arctan2(d[:, 1], d[:, 0])); k = np.zeros(len(p))
    k[1:-1] = np.diff(a) / (.5 * (L[1:] + L[:-1])); k[0], k[-1] = k[1], k[-2]
    t = np.empty(len(p)); t[1:-1] = (a[1:] * L[:-1] + a[:-1] * L[1:]) / (L[1:] + L[:-1]); t[0], t[-1] = 1.5 * a[0] - .5 * a[1] if len(a) > 1 else a[0], 1.5 * a[-1] - .5 * a[-2] if len(a) > 1 else a[-1]
    return k, t, L
def beside(p, t, tree, X, U):
    """How far the points p (heading t) lie to the right of the survey X (ways U), and how close to one of its points."""
    n = len(X); _, j = tree.query(p); best = np.full(len(p), 1e9); o = np.zeros(len(p)); at = np.zeros(len(p))
    for e in (-1, 0):
        i = np.clip(j + e, 0, n - 2); a, b = X[i], X[i + 1]; d = b - a; L = np.maximum(1e-9, (d ** 2).sum(1)); q = np.clip(((p - a) * d).sum(1) / L, 0, 1); c = a + d * q[:, None]; v = p - c; r = np.hypot(v[:, 0], v[:, 1])
        f = r < best; best[f] = r[f]; o[f] = (-v[:, 0] * np.sin(t) + v[:, 1] * np.cos(t))[f]; at[f] = (i + q)[f]
    return o, at

def settle(p, X, w, kmax, plats, lam, hold=(0, 0), rounds=9, pull=None):
    """Moves the points of p sideways until they form the smoothest curve near the survey X. kmax(p) -> tightest curvature allowed at each point; plats: [(middle, half length, curved)] with the
    middle as a point; hold: how many points at either end stay where they are; pull(at) -> how far to the right of the survey to stay."""
    tree = cKDTree(X); n = len(p); mu = None
    for r in range(rounds):
        k, t, L = turnof(p); h = np.empty(n); h[1:-1] = .5 * (L[1:] + L[:-1]); h[0], h[-1] = h[1], h[-2]
        o, at = beside(p, t, tree, X, None); ia = np.clip(np.round(at).astype(int), 0, len(X) - 1); wt = np.interp(at, np.arange(len(w)), w) * h
        if pull is not None: o = o - pull(at)
        K = kmax(p); s = np.concatenate(([0], np.cumsum(L)))
        # curvature after moving by u:  k + C u, C with three diagonals
        lo = np.zeros(n); hi = np.zeros(n); lo[1:-1] = 1 / (L[:-1] * h[1:-1]); hi[1:-1] = 1 / (L[1:] * h[1:-1]); mi = -(lo + hi) + np.where((lo + hi) > 0, k * k, 0)
        A = np.zeros((4, n))                                      # upper bands of the normal matrix, column j holds rows j-3 .. j
        b = np.zeros(n)
        def add(rowsel, cf, rhs, wgt):                            # rows of a least squares system: cf = {offset: coefficients} over points i + offset
            for o1, c1 in cf.items():
                b[rowsel + o1] += wgt * c1 * rhs
                for o2, c2 in cf.items():
                    if o2 >= o1: A[3 - (o2 - o1), rowsel + o2] += wgt * c1 * c2
        i = np.arange(n); add(i, {0: np.ones(n)}, -o, wt)
        i = np.arange(1, n - 2); dk = {-1: -lo[i], 0: lo[i + 1] - mi[i], 1: mi[i + 1] - hi[i], 2: hi[i + 1]}   # change of curvature from one point to the next
        dh = .5 * (h[i] + h[i + 1]); W = lam / dh
        rhs = -(k[i + 1] - k[i]); flat = np.zeros(n, bool); steady = np.zeros(n, bool); pid = np.full(n, -1)
        for q, (c, half, bent) in enumerate(plats):
            m = int(np.argmin(np.hypot(p[:, 0] - c[0], p[:, 1] - c[1]))); f = np.abs(s - s[m]) <= half + 1.5 * H; pid[f] = q; steady |= f
            if not bent: flat |= f
        W = np.where((pid[i] >= 0) & (pid[i] == pid[i + 1]), 3e9, W)
        add(i, dk, rhs, W)
        j = np.where(flat[1:-1])[0] + 1; add(j, {-1: lo[j], 0: mi[j], 1: hi[j]}, -k[j], np.full(len(j), 3e8))
        for e, m in ((0, hold[0]), (1, hold[1])):
            if m: j = np.arange(m) if not e else np.arange(n - m, n); add(j, {0: np.ones(m)}, np.zeros(m), np.full(m, 1e6))
        base, rb = A.copy(), b.copy(); A[3] += 1e-9; u = solveh_banded(A, b)
        m_ = np.zeros(n) if mu is None else mu; rho = 3e7                 # curves no tighter than K: a price on every curvature beyond it, raised until it holds
        for it in range(40):
            kk = k + mi * u; kk[1:-1] += lo[1:-1] * u[:-2] + hi[1:-1] * u[2:]
            q = m_ + rho * kk; new = np.maximum(0, q - rho * K) + np.minimum(0, q + rho * K); new[0] = new[-1] = 0
            j = np.where(new)[0]
            if np.abs(new - m_).max() < rho * 2e-6: break
            m_ = new; A[:], b[:] = base, rb
            if len(j): add(j, {-1: lo[j], 0: mi[j], 1: hi[j]}, np.sign(new[j]) * K[j] - m_[j] / rho - k[j], np.full(len(j), rho))
            A[3] += 1e-9; u = solveh_banded(A, b)
        lamk = m_
        mu = lamk
        u = u * min(1, 5 / max(1e-9, np.abs(u).max()))
        p = p + np.stack((-np.sin(t), np.cos(t)), 1) * u[:, None]
        if np.abs(u).max() < .004 and r > 2: break
    return p

def even(p, h=H):
    """The same course with points h apart."""
    s = np.concatenate(([0], np.cumsum(np.hypot(*np.diff(p, axis=0).T)))); n = max(4, int(round(s[-1] / h))); q = np.linspace(0, s[-1], n + 1)
    return np.stack((np.interp(q, s, p[:, 0]), np.interp(q, s, p[:, 1])), 1)
def soft(p, sigma=3.5):
    """Corners rounded: a mean over the neighbours."""
    g = np.exp(-.5 * (np.arange(-12, 13) / sigma) ** 2); g /= g.sum(); q = np.concatenate((2 * p[0] - p[12:0:-1], p, 2 * p[-1] - p[-2:-14:-1]))
    return np.stack([np.convolve(q[:, c], g, 'valid') for c in (0, 1)], 1)
def sag(p):
    """How far a course bends away from its chord."""
    d = p[-1] - p[0]; L = math.hypot(*d) or 1e-9; return np.abs((p[:, 0] - p[0, 0]) * d[1] - (p[:, 1] - p[0, 1]) * d[0]).max() / L
def length(tag): c = next(l for l in LINES if l[0] == tag); return CAR[c[5]] * c[6]

def strips():
    o = collections.defaultdict(list)
    for r in csv.DictReader(open(os.path.join(GND, 'strips.csv'))): o[r['line']].append([float(r[k]) for k in ('x', 'z', 'nx', 'nz', 'left', 'right', 'zone')])
    return {k: np.array(v) for k, v in o.items()}

BENT = 4.0                   # a platform that bends less in the survey is laid straight
ROUND = {('6', 'Raspail'), ('6', 'Charles de Gaulle - Étoile'), ('5', "Gare de L'Est"), ('5', "Place d'Italie")}   # laid on its arc all the same: the straight would run into the neighbour
PLATFORM = {('1', 'Bastille'): 91, ('3', 'Gambetta'): 76}   # the part of the platform where trains stop
# Lines pushed aside, so that two that meet at the same level each get their own room: line, from x z to x z, metres east and south
SHIFT = [('4', -482, 1435, -428, 1600, 4.6, -1.2), ('6', -505, 1450, -440, 1590, -3., 1.1),                    # Raspail
         ('3', 1390, -1460, 1480, -1460, 0, -1.9), ('11', 1400, -1440, 1500, -1430, .3, 1.9),                 # Arts et Metiers
         ('2', 4260, 480, 4390, 480, 0, -3.5), ('1', 4270, 495, 4400, 505, 0, 2.5),                           # Nation
         ('8', 1880, -1700, 1990, -1600, 1.9, -2.2), ('9', 1880, -1690, 1985, -1590, -1.9, 2.2), ('9', 1790, -1712, 1880, -1690, -1, 2), ('8', 1790, -1715, 1880, -1700, 0, -1),   # Republique
         ('7', 1440, -2672, 1640, -2665, 0, -3.), ('5', 1440, -2660, 1600, -2650, 0, 3.),                     # Gare de l'Est
         ('6', 1290, 2410, 1400, 2415, 0, 4.), ('5', 1290, 2400, 1420, 2412, 1., -7.),                        # Place d'Italie
         ('6', -3150, -2440, -3030, -2440, -2.2, 5.4), ('1', -3150, -2455, -3010, -2430, 1., -3.2),           # Etoile
         ('5', 2285, 812, 2322, 848, -1.6, 1.4), ('5', 2058, 1147, 2030, 1162, .75, 1.6),                      # the ramp beside the road, the second arch of Austerlitz
         ('10', -4840, 655, -4745, 612, -.64, -1.27)]   # Mirabeau: the survey has the eastbound track there
MOVE = {('6', 'Charles de Gaulle - Étoile'): 92, ('5', "Place d'Italie"): -22}                    # stations moved along their line, metres in its first direction
def axis(tag, l, strip, hall):
    """The axis of a line near the map: l.p points H apart, l.open where it lies in the open, l.plat its platforms."""
    X, lev, w = l.x.copy(), np.array(l.lev), l.w.copy()
    air = lev != 'tunnel'
    if tag in strip and tag in '256':                             # a viaduct stands in the middle of its strip
        S = strip[tag]; t = cKDTree(S[:, :2]); d, j = t.query(l.raw); W = S[:, 4] + S[:, 5]; good = (W > 6) & (W < 32) & (S[:, 6] == 0)
        for i in np.where(air & (d < 3))[0]:
            q = [k for k in t.query_ball_point(l.raw[i], 40) if good[k]]
            if len(q) > 6: X[i] = l.raw[i] + S[j[i], 2:4] * np.median((S[q, 5] - S[q, 4]) / 2); w[i] = 1
    pad = 330
    ins = np.where((np.abs(X[:, 0]) < XM + pad) & (np.abs(X[:, 1]) < ZM + pad))[0]
    X, w, air = X[ins[0]:ins[-1] + 1], w[ins[0]:ins[-1] + 1], air[ins[0]:ins[-1] + 1]
    for e in (0, 1):                                              # the survey ends where the first car stops: straight on from there
        a, b = (X[0], X[6]) if not e else (X[-1], X[-7])
        if abs(a[0]) < XM + 60 and abs(a[1]) < ZM + 60:
            d = (a - b) / math.hypot(*(a - b)); q = a + d * np.arange(H, 260, H)[:, None]; m = len(q)
            X, w, air = (np.concatenate((q[::-1], X)), np.concatenate((np.full(m, .1), w)), np.concatenate((np.zeros(m, bool), air))) if not e else (np.concatenate((X, q)), np.concatenate((w, np.full(m, .1))), np.concatenate((air, np.zeros(m, bool))))
    X0 = X.copy(); l.X = X0
    for t, x0, z0, x1, z1, e, d in SHIFT:
        if t != tag: continue
        a, b = sorted(int(np.argmin(np.hypot(X0[:, 0] - x, X0[:, 1] - z))) for x, z in ((x0, z0), (x1, z1))); s_ = np.concatenate(([0], np.cumsum(np.hypot(*np.diff(X0, axis=0).T)))); q = np.clip(1 - np.maximum(s_[a] - s_, s_ - s_[b]) / 45, 0, 1); X = X + (q * q * (3 - 2 * q))[:, None] * np.array((e, d)); w = np.maximum(w, .6 * (q > .5))
    l.wt = w; tree = cKDTree(X); p = soft(even(X))
    rer = tag == 'A'; kt = 1 / (R_RER if rer else R_TUN); lam = 3e7 if rer else 4e6
    def kmax(q): return np.where(air[tree.query(q)[1]] & (tag != '1'), 1 / R_AIR, kt)
    p = settle(p, X, w, kmax, [], lam)
    l.plat = []
    for n, q, a in l.stn:
        j = tree.query(q)[1]; c = p[cKDTree(p).query(X[j])[1]].mean(0); i = int(np.argmin(np.hypot(*(p - c).T))); c = p[i]
        real, kind, tracks = hall.get((tag, n), (None, 'two sides', '2')); half = min(225 if rer else 120, max(PLATFORM.get((tag, n)) or real or PLAT.get(tag, 75), length(tag) + 1)) / 2
        s = np.concatenate(([0], np.cumsum(np.hypot(*np.diff(p, axis=0).T)))); i = int(np.argmin(np.abs(s - s[i] - MOVE.get((tag, n), 0)))); c = p[i]; f = np.abs(s - s[i]) <= half
        if s[i] < half + 30 or s[-1] - s[i] < half + 30: continue
        e = p[f]
        if np.abs(e[:, 0]).max() > 5080 or np.abs(e[:, 1]).max() > 4376: continue
        b = sag(e); l.plat.append([n, c, half, b >= BENT or (tag, n) in ROUND, b, kind, tracks, s[i], a])
    l.plat.sort(key=lambda q: q[7])
    def kmax(q):
        k = np.where(air[tree.query(q)[1]] & (tag != '1'), 1 / R_AIR, kt)
        for n, c, half, bent, *_ in l.plat:
            if bent: k[np.hypot(*(q - c).T) < half + 6] = 1 / (R_RER if rer else R_PLAT)
        return k
    l.p = settle(p, X, w, kmax, [(q[1], q[2], q[3]) for q in l.plat], lam, rounds=14)
    k, t, L = turnof(l.p); l.k, l.t = k, t; s = np.concatenate(([0], np.cumsum(L)))
    for q in l.plat: i = int(np.argmin(np.hypot(*(l.p - q[1]).T))); q[1] = l.p[i]; q[7] = s[i]
    l.off = beside(l.p, t, cKDTree(X0), X0, None)[0]
    l.air = air[tree.query(l.p)[1]]
    return l

# ======================================================================== 3 arcs
def on(b, d):
    """Place and heading d metres along the arc b = (x, z, heading, length, curvature)."""
    x, z, a, _, k = b; h = k * d / 2; c = d * (1 - h * h / 6 if abs(h) < 1e-3 else math.sin(h) / h); return x + c * math.cos(a + h), z + c * math.sin(a + h), a + k * d
def end(b): return on(b, b[3])
def biarc(p, q):
    """Two arcs from the place and heading p to q, meeting without a kink: [(length, curvature)] * 2."""
    vx, vz = q[0] - p[0], q[1] - p[1]; c0, s0, c1, s1 = math.cos(p[2]), math.sin(p[2]), math.cos(q[2]), math.sin(q[2]); vv = vx * vx + vz * vz
    if vv < 1e-10: return []
    a, b = 2 * (1 - (c0 * c1 + s0 * s1)), 2 * (vx * (c0 + c1) + vz * (s0 + s1))
    d = vv / b if a < 1e-12 and b > 0 else (-b + math.sqrt(max(0, b * b + 4 * a * vv))) / (2 * a) if a >= 1e-12 else 0
    if d <= 0: return None
    ax, az, bx, bz = p[0] + d * c0, p[1] + d * s0, q[0] - d * c1, q[1] - d * s1; mx, mz, tm = (ax + bx) / 2, (az + bz) / 2, math.atan2(bz - az, bx - ax)
    def arc(x0, z0, a0, x1, z1):
        dx, dz = x1 - x0, z1 - z0; cc = dx * dx + dz * dz; k = 2 * (math.cos(a0) * dz - math.sin(a0) * dx) / cc; h = k * math.sqrt(cc) / 2
        return None if abs(h) > .999 else (math.sqrt(cc) * (1 if abs(h) < 1e-6 else math.asin(h) / h), k)
    o = [arc(p[0], p[1], p[2], mx, mz), arc(mx, mz, tm, q[0], q[1])]
    return None if None in o else o
def lay(st, parts, into, near=False):
    """Adds (length, curvature) pieces to a list of arcs from the state st on; returns the new state. What is as good as straight becomes straight, for the game's short numbers give a hole where an arc hardly bends; near: 5 cm off do not matter, the next piece makes up for them."""
    for L, k in parts:
        if L < 1e-6: continue
        if abs(k) < 1.2e-5 and abs(k) * L * L < (.1 if near else .006) or abs(k) < (1.3e-5 if near else 3e-7): k = 0.
        into.append((st[0], st[1], st[2], L, k)); st = end(into[-1])
    return st
def chain(Q, st, into, tol, kcap=1 / 77., near=False):
    """Arcs through a dense course Q (x, z, heading) from the state st to its last point exactly. Each pair of arcs reaches as far as it stays within tol of the course."""
    Q = np.array(Q, float); Q[:, 2] = np.unwrap(Q[:, 2]); Q[:, 2] += 2 * math.pi * round((st[2] - Q[0, 2]) / 2 / math.pi)
    n = len(Q); s = np.concatenate(([0], np.cumsum(np.hypot(*np.diff(Q[:, :2], axis=0).T)))); i = 0
    kq = np.abs(np.diff(np.unwrap(Q[:, 2])) / np.maximum(1e-9, np.diff(s)))
    while i < n - 1:
        good = None; step = 1; j = i + 1; hi = None
        while True:
            o = biarc(st, Q[j]); ok = o is not None
            if ok:
                c = max(kq[i:j]); cap = min(c * 1.1 + 1.5e-3, max(c * 1.02, kcap))
                ok = max(abs(o[0][1]), abs(o[1][1])) <= cap
                if ok and j > i + 1:
                    L = o[0][0] + o[1][0]; m = Q[i + 1:j]; u = (s[i + 1:j] - s[i]) / (s[j] - s[i]) * L
                    b0 = (*st, *o[0]); e0 = end(b0); b1 = (*e0, *o[1]); f = u <= o[0][0]
                    v = np.empty((len(m), 2))
                    for b, g, uu in ((b0, f, u), (b1, ~f, u - o[0][0])):
                        h = b[4] * uu[g] / 2; c = uu[g] * np.sinc(h / np.pi); v[g] = np.stack((b[0] + c * np.cos(b[2] + h), b[1] + c * np.sin(b[2] + h)), 1)
                    e = m[:, :2] - v; ok = np.abs(-e[:, 0] * np.sin(m[:, 2]) + e[:, 1] * np.cos(m[:, 2])).max() <= tol
            if ok: good = (j, o)
            else: hi = j
            if hi is None:
                if j == n - 1: break
                step *= 2; j = min(n - 1, i + step)
            else:
                lo = good[0] if good else i + 1
                if hi - lo <= 1: break
                j = (lo + hi) // 2
        if good is None:                                            # no pair of arcs gentle enough: the gentlest that reaches one of the next points
            o = [(max(abs(b[0][1]), abs(b[1][1])), j, b) for j in range(i + 1, min(n, i + 14)) for b in [biarc(st, Q[j])] if b]; good = min(o, key=lambda q: (max(q[0], kcap), q[1]))[1:]
        st = lay(st, good[1], into, near); i = good[0]
    return st
def total(bits): return sum(b[3] for b in bits)

class Track:
    """Arcs one after the other, looked up by distance."""
    def __init__(t, bits):
        t.b = np.array(bits, float).reshape(-1, 5); t.s = np.concatenate(([0], np.cumsum(t.b[:, 3]))); t.L = t.s[-1]
    def at(t, s):
        s = np.asarray(s, float); i = np.clip(np.searchsorted(t.s, s, 'right') - 1, 0, len(t.b) - 1); b = t.b[i]; d = s - t.s[i]; h = b[..., 4] * d / 2; c = d * np.sinc(h / np.pi)
        return np.stack((b[..., 0] + c * np.cos(b[..., 2] + h), b[..., 1] + c * np.sin(b[..., 2] + h), b[..., 2] + b[..., 4] * d, b[..., 4]), -1)

FORM = {'island': 1}         # platforms between the tracks. All other kinds are laid as side platforms: see the list SIMPLER
ISLAND = 8.0                 # tracks apart there
def ramp(u): u = np.clip(u, 0, 1); return np.where(u < .5, 2 * u * u, 1 - 2 * (1 - u) ** 2)   # over to a parallel course in two equal arcs
def widths(s, base, wide, bend=250.):
    """Distance between the two tracks at the places s. wide: [(from, to, gap)]."""
    s = np.asarray(s, float); g = np.full(s.shape, base)
    for a, b, w in wide: T = 2 * math.sqrt(max(0, (w - base) / 2) * bend); g = np.maximum(g, base + (w - base) * np.minimum(ramp((s - a + T) / T), ramp((b + T - s) / T)))
    return g

def picture(LN, f):
    """What view.py draws: only for looking at."""
    import pickle
    o = []
    for l in LN.values():
        c = next(q[3] for q in LINES if q[0] == l.tag); d = dict(tag=l.tag, col=c, raw=l.X, halls=[], paths=[], box=getattr(l, 'box', []))
        d['paths'].append(l.R.at(np.arange(0, l.R.L + 3, 3.))[:, :2])
        for a, b, q in l.pl:
            w = 9.9 if l.tag == 'A' else 7.5; e = l.A.at(np.linspace(a, b, 12)); n = np.stack((-np.sin(e[:, 2]), np.cos(e[:, 2])), 1) * w
            d['halls'].append(dict(name=q[0], x=q[1][0], z=q[1][1], box=np.concatenate((e[:, :2] + n, (e[:, :2] - n)[::-1])), y=getattr(l, 'depth', {}).get(q[0], '')))
        o.append(d)
    pickle.dump(o, open(f, 'wb'))

# ======================================================================== 4 both tracks, the ends, the ring
def state(l, s):
    """Place and heading at a distance along the worked-out points of an axis."""
    i = min(len(l.p) - 1, int(np.searchsorted(l.s, s))); i -= i > 0 and l.s[i] - s > s - l.s[i - 1]; return on((l.p[i, 0], l.p[i, 1], l.t[i], 0, l.k[i]), s - l.s[i])
def back(bits):
    """The same arcs the other way round."""
    o = []
    for b in reversed(bits): e = end(b); o.append((e[0], e[1], e[2] + math.pi, b[3], -b[4]))
    return o
def platform(m, a, b, k):
    """A platform between two places of a course: exactly on its two ends, straight or on one arc of curvature k. Returns the state at its beginning and its length."""
    p, q = state(m, a), state(m, b); c = math.hypot(q[0] - p[0], q[1] - p[1]); t = math.atan2(q[1] - p[1], q[0] - p[0]); t += 2 * math.pi * round((p[2] - t) / 2 / math.pi); L = c if abs(k) < 1e-7 else 2 / k * math.asin(k * c / 2); return (p[0], p[1], t - k * L / 2), L
def course(l, s0, s1, head=(), tail=()):
    """The axis from s0 to s1 as arcs; head and tail: pieces (length, curvature) that lead on beyond it, both told as from the axis outwards. Sets l.A and the places of the platforms on it."""
    l.s = np.concatenate(([0], np.cumsum(np.hypot(*np.diff(l.p, axis=0).T)))); Q = np.column_stack((l.p, l.t)); rer = l.tag == 'A'; st = state(l, s0); bits = []; at = s0; pl = []
    if head:
        h = []; lay((st[0], st[1], st[2] + math.pi), head, h); bits = back(h); bits.append((*st, 0, 0)); bits.pop()
    for q in [q for q in l.plat if q[7] - q[2] >= s0 - 1e-6 and q[7] + q[2] <= s1 + 1e-6] + [None]:
        to = q[7] - q[2] if q else s1; aim = state(l, to)
        if q: i = np.argmin(np.abs(l.s - q[7])); k = float(np.mean(l.k[max(0, i - 6):i + 7])) if q[3] else 0.; aim, L = platform(l, to, q[7] + q[2], k)
        if to - at > .5:
            m = np.where((l.s > at + 2) & (l.s < to - 2))[0]; st = chain(np.array([[*st], *Q[m], [*aim]]), st, bits, .2, 1 / 127.5 if rer else 1 / 77., True)
        if q: a = total(bits); st = lay(aim if not bits else st, [(L, k)], bits); pl.append((a, a + L, q)); at = q[7] + q[2]
    a = sum(L for L, _ in head); e = total(bits); lay(st, tail, bits); l.A = Track(bits); l.pl = pl; l.ends = (0, s0, s1); l.own = (a, e)
    sA, sP = [0., a], [s0, s0]                                    # places on the axis against places along the worked-out points
    for p0, p1, q in pl: sA += [p0, p1]; sP += [q[7] - q[2], q[7] + q[2]]
    l.s_of_A = (np.array(sA + [e, l.A.L]), np.array(sP + [s1, s1])); return l

def beside_(l, sign):
    """One track: the axis moved sideways by half the distance between the two. Returns arcs in the direction of the axis and, for a fine table of places on the axis, how far along the track they are."""
    A, S = l.A, l.cutg; bits = []; ta, tt = [0.], [0.]
    for a, b, same in S:
        if same is not None:
            e = sign * same / 2; i = max(0, int(np.searchsorted(A.s, a + 1e-7, 'right')) - 1); at = a
            while at < b - 1e-7:
                to = min(b, A.s[i + 1]); q = A.at(at); k = q[3] if to - at > 0 else 0; k = A.b[i, 4]
                bits.append((q[0] - math.sin(q[2]) * e, q[1] + math.cos(q[2]) * e, q[2], (to - at) * (1 - k * e), k / (1 - k * e))); ta.append(to); tt.append(tt[-1] + bits[-1][3]); at = to; i += 1
        else:
            n = max(4, int((b - a) / 1.)); s = np.linspace(a, b, n + 1); q = A.at(s); g = l.gap(s) * sign / 2; d = (l.gap(s + .01) - l.gap(s - .01)) * sign / 2 / .02
            Q = np.column_stack((q[:, 0] - np.sin(q[:, 2]) * g, q[:, 1] + np.cos(q[:, 2]) * g, q[:, 2] + np.arctan2(d, 1 - q[:, 3] * g))); st = end(bits[-1]) if bits else tuple(Q[0]); m0 = len(bits); chain(np.vstack((st, Q[1:])), st, bits, .012)
            L = total(bits[m0:]); c = np.concatenate(([0], np.cumsum(np.hypot(*np.diff(Q[:, :2], axis=0).T)))); ta += list(s[1:]); tt += list(tt[-1] + c[1:] * L / c[-1])
    return bits, np.array(ta), np.array(tt)

def bulb(st, R, gap):
    """Out of one track and back into the one gap to its left: right, round to the left, right again, as RailPath::loop."""
    a = math.acos((R + gap / 2) / (2 * R)); o = []; st = lay(st, [(a * R, 1 / R)], o); st = lay(st, [((math.pi + 2 * a) * R, -1 / R)], o); lay(st, [(a * R, 1 / R)], o); return o

def ring(l, wide, east=None, west=None):
    """Puts the closed track together. east, west: points of a one-way part instead of a loop."""
    base = GAP_A if l.tag == 'A' else GAP; A = l.A; l.wide = wide; l.gap = lambda s: widths(np.asarray(s, float), base, wide)
    s = np.arange(0, A.L, .5); g = l.gap(s); var = np.abs(np.gradient(g)) > 1e-7; cut = []; i = 0       # where the tracks run side by side, and where they draw apart
    e = [0.]
    for a, b, w in wide:
        T = 2 * math.sqrt((w - base) / 2 * 250.); e += [a - T, a, b, b + T]
    e = sorted({min(A.L, max(0., q)) for q in e} | {A.L})
    for a, b in zip(e, e[1:]):
        if b - a < 1e-6: continue
        v = l.gap(np.linspace(a, b, 9)); same = float(v[4]) if np.ptp(v) < 1e-9 else None; cut.append((a, b, same))
    l.cutg = cut
    O, oa, ot = beside_(l, 1); B, ba, bt = beside_(l, -1); LB = total(B); Br = back(B); R = 55. if l.tag == 'A' else 30.
    l.solo = {}
    def way(p, q, make, g, piece):
        if make is None: return bulb(p, R, g)
        m = make(p, q); o = []; st = p; at = 0.; l.solo[piece] = []
        for w in m.plat + [None]:
            to = w[7] - w[2] if w else m.s[-1]; f = (m.s > at + 2) & (m.s < to - 2); aim, L = platform(m, to, w[7] + w[2], w[9]) if w else (q, 0)
            st = chain(np.vstack((st, np.column_stack((m.p[f], m.t[f])), aim)), st, o, .12)
            if w: a = total(o); st = lay(st, [(L, w[9])], o); l.solo[piece].append((a, a + L, w)); at = w[7] + w[2]
        return o
    E = way(end(O[-1]), Br[0][:3], east, float(l.gap(A.L)), 1); W = way(end(Br[-1]), O[0][:3], west, float(l.gap(0)), 2)
    l.ringbits = O + E + Br + W; LO, LE, LW = total(O), total(E), total(W); l.sE, l.sB, l.sW, l.L = LO, LO + LE, LO + LE + LB, LO + LE + LB + LW
    l.out = lambda a: np.interp(a, oa, ot); l.bak = lambda a: l.sB + LB - np.interp(a, ba, bt); l.E, l.W = Track(E), Track(W); l.R = Track(l.ringbits)
    return l
def oneway(tag, V, HL):
    """How the one-way part of line 10 or 7bis runs: gives a function that lays it from the end of one track to the beginning of the other."""
    A_, B_ = (V['10', 'west'], V['10', 'east']) if tag == '10' else (V['7bis', 'outbound'], V['7bis', 'inbound'])
    def make(p, q):
        def part(l, x0, x1): r = l.raw; i, j = (int(np.argmin(np.hypot(r[:, 0] - x[0], r[:, 1] - x[1]))) for x in (x0, x1)); return r[i:j + 1]
        if tag == '10': X = [part(A_, (-4876, 657), (-5116, 554)), np.array([(-5230., 556.), (-5230., 806.)]), part(B_, (-5111, 782), (-4878, 675))]     # out by Eglise d'Auteuil, round beyond the edge of the map, back towards Mirabeau
        else: X = [part(A_, (3877, -2977), (4551, -3075)), part(B_, (4538, -3086), (3878, -3036))]
        go = np.array((math.cos(p[2]), math.sin(p[2]))); to = np.array((math.cos(q[2]), math.sin(q[2]))); n = 5; h = H * np.arange(n)[:, None]; a, b = np.array(p[:2]) + go * h, (np.array(q[:2]) - to * h)[::-1]
        c = np.array(dense(np.vstack([a] + X + [b]), 2.))[:, :2]; c = np.vstack((c, b[-1])); w = np.full(len(c), .25); m = Line(); m.plat = []
        if tag == '10': w[(c[:, 0] < -5114)] = .003
        u = soft(even(c)); u[:n], u[-n:] = a, b; tree = cKDTree(c); fit = lambda pl: settle(u, c, w, lambda z: np.full(len(z), 1 / R_TUN), pl, 4e6, hold=(n, n), rounds=16)
        x = fit([]); pl = []
        for name, at, air in A_.stn + B_.stn:
            if name not in ("Église d'Auteuil", 'Place des Fêtes', 'Danube') and not (name == 'Pré Saint-Gervais' and not any(z[0] == name for z in pl)): continue
            i = int(np.argmin(np.hypot(*(x - np.mean(at, 0)).T))); half = max(HL.get((tag, name), (None,))[0] or 75, length(tag) + 1) / 2; s = np.concatenate(([0], np.cumsum(np.hypot(*np.diff(x, axis=0).T)))); g = sag(x[np.abs(s - s[i]) <= half]); pl.append([name, x[i], half, g >= BENT, g, 'one side', '1', s[i], 'no'])
        pl.sort(key=lambda z: z[7]); u = x; x = fit([(z[1], z[2], z[3]) for z in pl]); m.p = x; m.k, m.t, _ = turnof(x); m.t[0], m.t[-1] = p[2] + 2 * math.pi * round((m.t[0] - p[2]) / 2 / math.pi), q[2] + 2 * math.pi * round((m.t[-1] - q[2]) / 2 / math.pi)
        m.s = np.concatenate(([0], np.cumsum(np.hypot(*np.diff(x, axis=0).T))))
        for z in pl: i = int(np.argmin(np.hypot(*(x - z[1]).T))); z[1] = x[i]; z[7] = m.s[i]; z.append(float(np.mean(m.k[max(0, i - 6):i + 7])) if z[3] else 0.)
        m.plat = pl; return m
    return make
def gapring(l):
    """Largest hole and kink of a ring."""
    b = l.ringbits; g = k = 0
    for p, q in zip(b, b[1:] + b[:1]): e = end(p); g = max(g, math.hypot(e[0] - q[0], e[1] - q[1])); k = max(k, abs(math.remainder(e[2] - q[2], 2 * math.pi)))
    return g, math.degrees(k)

def outside(p): return np.maximum(np.abs(p[..., 0]) - XM, np.abs(p[..., 1]) - ZM)   # metres beyond the edge of the map
def tubes(A, base, wide, halls_, rer, step=5.):
    """A stretch of axis as what it takes in plan: rows x z heading halfwidth hall?"""
    s = np.linspace(0, A.L, max(2, int(A.L / step) + 1)); q = A.at(s); g = widths(s, base, wide); more = .6 if rer else 0; o = []
    hall = np.zeros(len(s), bool)
    for a, b, _ in halls_: hall |= (s >= a - 2) & (s <= b + 2)
    for e in (-1, 0, 1):
        f = (~hall & (g <= 4.5)) if e == 0 else (~hall & (g > 4.5))
        if f.any(): o.append(np.column_stack((q[f, 0] - np.sin(q[f, 2]) * e * g[f] / 2, q[f, 1] + np.cos(q[f, 2]) * e * g[f] / 2, q[f, 2], np.where(e == 0, g[f] / 2, 0) + 1.95 + more, np.zeros(f.sum()))))
    if hall.any(): o.append(np.column_stack((q[hall, :3], np.full(hall.sum(), 9.9 if rer else 7.5), np.ones(hall.sum()))))
    return np.vstack(o)
def loop_search(LN):
    """For each end of a line: how the track goes on beyond the last platform and turns, where it meets as little as possible of the others."""
    T = {t: tubes(l.A, l.base, l.wide, l.pl, t == 'A') for t, l in LN.items()}; made = {}; todo = []
    for t, l in LN.items():
        for e in (0, 1):
            if (t, e) in ONEWAY: continue
            todo.append((t, e))
    def around(own):                                               # all that a loop of this line has to keep clear of
        o, k = [], []
        for t, X in T.items():
            u = t.split('/')[0]
            if t == own or u == 'A' and own != 'A' or UNDER.get((own, u)) == u: continue
            o.append(X); k += [str(t)] * len(X)
        l = LN[own]; X = T[own]; f = np.minimum(np.hypot(*(X[:, :2] - l.go[0]['st'][:2]).T), np.hypot(*(X[:, :2] - l.go[1]['st'][:2]).T)) > 90; o.append(X[f]); k += [own] * int(f.sum())   # its own line further on
        X = np.vstack(o); return cKDTree(X[:, :2]), X, np.array(k)
    def cost(p, tree, X, k):
        d, j = tree.query(p[:, :2], k=5, distance_upper_bound=24); m = d < np.where(j < len(X), X[np.minimum(j, len(X) - 1), 3], 0) + p[:, 3][:, None] + .5; c = 0; hit = collections.Counter()
        for r in np.where(m.any(1))[0]:
            for t in {k[q] for q in j[r][m[r]]}: hit[t] += 1
            c += 3 if (X[j[r][m[r]], 4] > 0).any() else 1
        return c, hit
    for own, e in sorted(todo, key=lambda q: q[0] not in ('1', '2', '6', '3bis', '5', '7bis')):
        l = LN[own]; rer = own == 'A'; R2 = 55 if rer else 30; best = None; go = l.go[e]; near = around(own); w = 1.95 + (.6 if rer else 0)
        for T0 in go['T0']:
            for phi in (0, 15, -15, 30, -30, 45, -45, 60, -60, 80, -80, 100, -100, 130, -130):
                for T1, R1 in [(q, r) for q in ((0, 30, 60, 90) if phi else (0,)) for r in ((127.5,) if rer else (45.,) if go['gap'] > 4.5 else (76.5, 45.) if phi else (45.,))]:
                    tail = [(T0, 0.)] + ([(math.radians(abs(phi)) * R1, math.copysign(1 / R1, phi))] if phi else []) + ([(T1, 0.)] if T1 else [])
                    if (own, e) in LOOP and LOOP[own, e] != (T0, phi, T1, int(R1)): continue
                    b = []; st = lay(go['st'], tail, b); g = go['gap']; q0 = (st[0] - math.sin(st[2]) * g / 2, st[1] + math.cos(st[2]) * g / 2, st[2]); lp = Track(bulb(q0, R2, g)); X = lp.at(np.arange(0, lp.L, 5.)); p = np.column_stack((X[:, :3], np.full(len(X), w), np.zeros(len(X))))
                    if total(b): tr = Track(b); Y = tr.at(np.arange(0, tr.L, 5.)); p = np.vstack((np.column_stack((Y[:, :3], np.full(len(Y), g / 2 + w), np.zeros(len(Y)))), p))
                    od = outside(X) if not b else np.concatenate((outside(X), outside(Y)))
                    if od.max() > 128: continue
                    c, hit = cost(p, *near); c = c * 5 + total(b) * .03 + abs(phi) * .02 + (R1 < 76) * .3 + (max(0, (od < 0).sum()) * 5 * .02 if go['out'] else 0)
                    if best is None or c < best[0]: best = (c, tail, hit, (T0, phi, T1, int(R1)), p)
        if best is None: raise Exception('no room for the loop of %s' % own)
        made[own, e] = best; T[own + '/' + str(e)] = best[4]; say('loop', own, 'far' if e else 'near', best[3], 'cost %.1f' % best[0], dict((str(k), v * 5) for k, v in best[2].items() if v))
    return made
ONEWAY = {('10', 0), ('7bis', 1)}   # line, end
LOOP = {}
def stretch(l):
    """Lays a line between its two ends: inside the map from the last platform on, else as far as the edge. Sets l.go: how it may go on there."""
    l.s = np.concatenate(([0], np.cumsum(np.hypot(*np.diff(l.p, axis=0).T)))); l.base = GAP_A if l.tag == 'A' else GAP; a, b = l.plat[0], l.plat[-1]; od = outside(l.p); lim = []
    out = []
    if l.tag == '7bis': l.plat = [q for q in l.plat if q[1][0] < 3900]; b = l.plat[-1]
    for e, q in ((0, a), (1, b)):
        m = q[7] + (1 if e else -1) * (q[2] + 2); f = np.where((l.s > m) & (od > (-45 if l.tag == 'A' else 5)))[0] if e else np.where((l.s < m) & (od > (-45 if l.tag == 'A' else 5)))[0]
        far = len(f) > 0 and (l.tag, e) not in ONEWAY; out.append(far); lim.append((l.s[f[0]] if e else l.s[f[-1]]) if far else m)
    course(l, *lim); l.wide = [(p0 - 1, p1 + 1, ISLAND) for p0, p1, q in l.pl if FORM.get(q[5])]; l.go = []
    for e in (0, 1):
        q = l.A.at(l.A.L if e else 0.); st = (q[0], q[1], q[2] + (0 if e else math.pi)); g = float(widths(l.A.L if e else 0., l.base, l.wide))
        l.go.append(dict(st=st, gap=g, out=out[e], T0=(0, 25, 50, 75) if out[e] else (2, 12, 25, 40, 60, 80, 100, 130, 160, 200)))
    return l

# ======================================================================== 5 heights
NX, NZ = 2560, 2208
_g = np.fromfile(os.path.join(GND, 'ground.bin'), np.float32, NX * NZ * 2).reshape(2, NZ, NX); LAND, WATER = _g[0], _g[1]
ZONE, FOOT = np.fromfile(os.path.join(GND, 'ground.bin'), np.int8, NX * NZ * 2, offset=NX * NZ * 8).reshape(2, NZ, NX)   # 0 land, 1 lower quay, 2 water, 3 roadway; feet of landmarks
def cell(x, z): return np.clip(((np.asarray(z) + ZM) / 4).astype(int), 0, NZ - 1), np.clip(((np.asarray(x) + XM) / 4).astype(int), 0, NX - 1)
def land(x, z):
    u, v = np.clip((np.asarray(x) + XM) / 4 - .5, 0, NX - 1.001), np.clip((np.asarray(z) + ZM) / 4 - .5, 0, NZ - 1.001); i, j = u.astype(int), v.astype(int); p, q = u - i, v - j
    return (LAND[j, i] * (1 - p) + LAND[j, i + 1] * p) * (1 - q) + (LAND[j + 1, i] * (1 - p) + LAND[j + 1, i + 1] * p) * q
PLACE = collections.defaultdict(list)
for q in open(os.path.join(GND, 'places.txt')): q = q.split(); PLACE[q[0]].append([float(v) for v in q[1:]])
DECK = np.array(PLACE['deck']); BED, QUAY = -9., 0.

# the room things take, from the rail head: see the design
BOT, TOP, TOP_A, HALL, HALL_A = .6, 4.8, 5.7, 6.6, 8.5
COVER, AIR = 1.7, .5         # earth under the street; between two tunnels
WET = 2.                     # under the bed of the river
DEEP, DEEP_A = 10.1, 11.     # rails under the street at an end with a ticket hall and 30 m beyond: that hall lies over the running tunnel, .3 m above its shell
OVER = 5.7                   # rails over a road that a viaduct crosses
GRADE, STEEP = .0392, .0487     # on the axis: a little steeper along the inner track of a bend
KNOWN = {('4', 'Cité'): 26, ('7', 'Maison Blanche'): 15, ('7bis', 'Buttes Chaumont'): 24.9, ('12', 'Abbesses'): 37, ('12', 'Lamarck - Caulaincourt'): 26, ('7bis', 'Place des Fêtes'): 18, ('11', 'Place des Fêtes'): 26, ('11', 'Télégraphe'): 26}   # rail under the street

# which line passes over which where the tables leave it open (see the reports), and what the page about a station says
OPEN = {('1', '4', 'Châtelet'): '1', ('4', '7', 'Châtelet'): '7', ('5', '7', "Gare de L'Est"): '5', ('5', '14', 'Quai de la Rapée'): '5', ('7', '10', 'Jussieu'): '10', ('8', '9', 'République'): '8', ('8', '9', 'Richelieu - Drouot'): '8',
        ('8', '11', 'République'): '8', ('8', '13', 'Invalides'): '13', ('9', '13', 'Miromesnil'): '9', ('6', '14', 'Bercy'): '6', ('2', '14', 'Rome'): '2', ('13', '14', 'Liège'): '13'}
def orders(LN):
    R = collections.defaultdict(list)
    for r in rows('metro2002/crossings.csv'):
        m = re.search(r'^(.*) \((-?[\d.]+), (-?[\d.]+)\)', r['near'])
        if not m or 'Seine' in (r['line_above'], r['line_below']): continue
        a, b = r['line_above'], r['line_below']
        if a == 'unknown': a, b = re.match(r'(\w+) and (\w+)', r['also_crosses']).groups(); up = OPEN[a, b, m[1]]
        else: up = a
        R[frozenset((a, b))].append((up, float(m[2]), float(m[3])))
    R[frozenset(('4', '11'))].append(('11', 770, -650))           # line 4 is already on its way down to the river
    R[frozenset(('5', '6'))].append(('6', 1390, 2400))
    at = {(t, sign(q[0])): q[1] for t, l in LN.items() for _, _, q in l.pl}
    for r in rows('metro2002/depths.csv'):                       # lines that pass each other at a station without crossing there
        for a, b in re.findall(r'(\w+) above (\w+)', r['which_line_is_above']):
            p = [at[t, sign(r['station'])] for t in (a, b) if (t, sign(r['station'])) in at]
            if len(p) == 2 and a != b:
                x, z = (p[0] + p[1]) / 2; k = frozenset((a, b))
                if not any(math.hypot(q[1] - x, q[2] - z) < 250 for q in R[k]): R[k].append((a, x, z))
    for t in LN:
        if t != 'A': R[frozenset((t, 'A'))] = [('A' if t == '14' else t, 0, 0)]    # the RER runs below all the others but line 14
    return R
UNDER = {('5', '7'): '7', ('6', '2'): '2', ('6', '7'): '7', ('2', '9'): '9'}                   # loops: {(line of the loop, other): the one below}; else the loop

class Net:
    """All tunnels, halls and tracks as points about 5 m apart, each with the number of its height."""
def network(LN):
    N = Net(); cols = collections.defaultdict(list); N.seq = []; nv = 0; N.ring = {}; N.stn = []
    def add(x, z, a, w, hall, var, tag, st, piece, s, free=0):
        n = len(x)
        for k, v in dict(x=x, z=z, a=a, w=w, hall=hall, var=var, st=st, s=s).items(): cols[k].append(np.broadcast_to(np.asarray(v), n).copy())
        cols['tag'].append(np.full(n, TAGS[tag])); cols['piece'].append(np.full(n, piece)); cols['free'].append(np.broadcast_to(np.asarray(free if piece == 0 else piece), n).copy())    # piece: 0 both tracks, 1 the far end's own way, 2 the near one's
    for tag, l in LN.items():
        A = l.A; rer = tag == 'A'; more = .6 if rer else 0.; hw = 9.9 if rer else 7.5
        k = [0., A.L] + [v for a, b, _ in l.pl for v in (a - .02, a, b, b + .02)] + [v for a, b, _ in l.cutg for v in (a, b)]
        k = np.unique(np.clip(np.round(k, 4), 0, A.L)); s = np.unique(np.concatenate([np.linspace(a, b, max(2, int(math.ceil((b - a) / 5.)) + 1)) for a, b in zip(k, k[1:]) if b > a])); l.sn = s
        q = A.at(s); g = l.gap(s); st = np.full(len(s), -1); l.first = len(N.stn)
        for i, (a, b, p) in enumerate(l.pl): st[(s >= a - 1e-3) & (s <= b + 1e-3)] = len(N.stn); N.stn.append(dict(tag=tag, name=p[0], a=a, b=b, piece=0, form=1 if FORM.get(p[5]) else 0, half=(b - a) / 2, p=p, line=l))
        var = nv + np.arange(len(s)); nv += len(s); H_ = st >= 0; l.var = var
        flat = np.zeros(len(s), bool)
        for a, b, _ in l.pl: flat |= (s >= a - 25.) & (s <= b + 25.)
        near = np.interp(s, l.s_of_A[0], l.s_of_A[1]); air = l.air[np.clip(np.searchsorted(l.s, near), 0, len(l.s) - 1)]; l.airn = air
        for e in (-1, 0, 1):
            f = ~H_ & ((g <= 4.5) if e == 0 else (g > 4.5))
            if f.any(): add(q[f, 0] - np.sin(q[f, 2]) * e * g[f] / 2, q[f, 1] + np.cos(q[f, 2]) * e * g[f] / 2, q[f, 2], np.where(e == 0, g[f] / 2, 0) + 1.95 + more, 0, var[f], tag, -1, 0, s[f], np.where(s[f] < l.own[0] - .01, 2, np.where(s[f] > l.own[1] + .01, 1, 0)))
        if H_.any(): add(q[H_, 0], q[H_, 1], q[H_, 2], hw, 1, var[H_], tag, st[H_], 0, s[H_])
        N.seq.append((var, np.diff(s), flat[:-1] & flat[1:] & (np.diff(s) < 30)))
        rs, rv = [l.out(s)], [var]
        for piece, T, s0, ends_ in ((1, l.E, l.sE, (len(s) - 1, len(s) - 1)), (2, l.W, l.sW, (0, 0))):
            own = getattr(l, 'solo', {}).get(piece, []); k = np.unique(np.clip([0, T.L] + [v for p in own for v in (p[0] - .02, p[0], p[1], p[1] + .02)], 0, T.L)); u = np.unique(np.concatenate([np.linspace(a, b, max(2, int(math.ceil((b - a) / 5.)) + 1)) for a, b in zip(k, k[1:]) if b > a]))
            q = T.at(u); v = nv + np.arange(len(u)); nv += len(u); v[0], v[-1] = var[ends_[0]], var[ends_[1]]; sst = np.full(len(u), -1); fl = np.zeros(len(u), bool); lone = (tag, 2 - piece) in ONEWAY
            for a, b, p in own: sst[(u >= a - 1e-3) & (u <= b + 1e-3)] = len(N.stn); fl |= (u >= a - 25.) & (u <= b + 25.); N.stn.append(dict(tag=tag, name=p[0], a=a, b=b, piece=piece, form=3, half=(b - a) / 2, p=p, line=l))
            pe = l.pl[-1][1] - A.L if piece == 1 else -l.pl[0][0]; m = 25. + pe                     # what is left of the level stretch beyond the last platform
            m = max(m, 45 if lone else 30); fl |= (u <= m) | (u >= T.L - m); HH = sst >= 0; f = ~HH; f[0] = f[-1] = False
            add(q[f, 0], q[f, 1], q[f, 2], 1.95 + more, 0, v[f], tag, -1, piece, u[f])
            if HH.any(): add(q[HH, 0] + np.sin(q[HH, 2]) * GAP / 2, q[HH, 1] - np.cos(q[HH, 2]) * GAP / 2, q[HH, 2], hw, 1, v[HH], tag, sst[HH], piece, u[HH])
            N.seq.append((v, np.diff(u), fl[:-1] & fl[1:])); setattr(l, 'EW'[piece - 1] + 'n', (u, v))
            if piece == 1: rs += [s0 + u[1:-1], l.bak(s)[::-1]]; rv += [v[1:-1], var[::-1]]
            else: rs.append(s0 + u[1:-1]); rv.append(v[1:-1])
        N.ring[tag] = (np.concatenate(rs), np.concatenate(rv))
    for k, v in cols.items(): setattr(N, k, np.concatenate(v))
    N.nv = nv; N.rer = N.tag == TAGS['A']; N.top = np.where(N.hall > 0, np.where(N.rer, HALL_A, HALL), np.where(N.rer, TOP_A, TOP)); return N
UNDERPASS = [('2', 2443, -2883), ('5', 2096, 562), ('5', 2207, 767), ('6', -3805, -624)]   # roads that an open stretch passes below, at its beginning or end; it crosses all others on its viaduct
LOWER = {('6', 2883, 1521): 4.8, ('6', -3747, -538): 4.5}   # viaducts that cannot be OVER a road where the ramp begins
ARCH = (2089.5, 1132.2, 100, 12.46)   # the station hall of Austerlitz: middle, reach, rails. The track goes in and out through an arch in each long wall, 9.2 m wide, from 11.85 to 19.95
def openkind(tag, x, z):
    """How a stretch that the survey calls open lies in the game: up on a viaduct as soon as it can, level with the ground, or in a cutting."""
    return 'cut' if tag == '1' else 'flat' if tag == '13' or (tag == '6' and x > 4000) else 'via'
def ceilings(N, LN):
    """The highest rail at each point because of what lies above it there, and why."""
    n = len(N.x); across = np.linspace(-1, 1, 9)[:, None] * (N.w + .3); X, Z = N.x - np.sin(N.a) * across, N.z + np.cos(N.a) * across
    j, i = cell(X, Z); L = land(X, Z); low = L.min(0); cov = np.where((FOOT[j, i] > 0).any(0), np.where((FOOT[j, i] == LION).any(0), 2.45, 3.6), COVER); why = np.where(cov > 2, 'landmark', 'street').astype(object); ub = low - cov - N.top
    for r in (N.w + 2.,):
        a2 = np.linspace(-1, 1, 9)[:, None] * r; jj, ii = cell(N.x - np.sin(N.a) * a2, N.z + np.cos(N.a) * a2); zz, ww = ZONE[jj, ii], WATER[jj, ii]
        q = np.where(zz == 1, np.where(ww < 0, QUAY, ww + .6) - COVER - N.top, 1e9).min(0); f = q < ub; ub[f] = q[f]; why[f] = 'quay'
        q = np.where(zz == 2, np.where(ww < 0, BED - WET, ww - 2.6 - 1.2) - N.top, 1e9).min(0); f = q < ub; ub[f] = q[f]; why[f] = 'water'
    t = cKDTree(DECK[:, :2]); dk = np.full(n, -1e9)
    for m, near in enumerate(t.query_ball_point(np.column_stack((N.x, N.z)), 13)):
        for q in near:
            if DECK[q, 3]:
                v = DECK[q, 2] - COVER - N.top[m]
                if v < ub[m]: ub[m] = v; why[m] = 'riverside road'
            else: dk[m] = max(dk[m], DECK[q, 2])
    N.land, N.low, N.deck = land(N.x, N.z), low, dk
    r4 = np.linspace(-1.5, 1.5, 3)[:, None]; jj, ii = cell(N.x - np.sin(N.a) * r4, N.z + np.cos(N.a) * r4); N.road = (ZONE[jj, ii] == 3).any(0); N.roady = np.where(ZONE[jj, ii] == 3, LAND[jj, ii], 1e9).min(0); N.roadt = np.where(ZONE[jj, ii] == 3, LAND[jj, ii], -1e9).max(0)
    return ub, why
LION = 23                    # the Lion of Denfert stands over the platforms of line 4, and right behind them that line has to pass above the vaults of the catacombs
SHALLOW = {('4', 'Denfert-Rochereau'): 8.95, ('6', 'Bercy'): 9.8}   # so there it cannot go as deep as a ticket hall wants; and from Bercy the line has to be up on its viaduct before the road by the river
def deep(st): return DEEP_A if st['tag'] == 'A' else max(9.8, SHALLOW.get((st['tag'], st['name']), DEEP))   # what is needed there: 9.8 still leaves the floor its thickness
VAULT = 24.5                 # rails above the vaults
def vaults():
    o = []
    for q in PLACE['vault']: o.append((np.array(q[:8]).reshape(4, 2), q[8]))
    return o
def inside(poly, p, r=0.):
    """Which of the points p lie in a convex outline, or closer than r to it."""
    c = poly.mean(0); o = np.full(len(p), -1e9)
    for a, b in zip(poly, np.roll(poly, -1, 0)):
        d = b - a; L = math.hypot(*d); v = ((p[:, 0] - a[0]) * d[1] - (p[:, 1] - a[1]) * d[0]) / L; s_ = ((c[0] - a[0]) * d[1] - (c[1] - a[1]) * d[0]) / L; o = np.maximum(o, v if s_ < 0 else -v)
    return o < r

def contacts(N, LN, R):
    """Pairs of points of two tunnels that come over each other: (upper height, lower height, rail to rail). And those whose order nobody knows."""
    T = cKDTree(np.column_stack((N.x, N.z))); P_ = T.query_pairs(21., output_type='ndarray'); a, b = P_[:, 0], P_[:, 1]
    f = ~((N.tag[a] == N.tag[b]) & (N.piece[a] == N.piece[b])); a, b = a[f], b[f]
    dx, dz = N.x[a] - N.x[b], N.z[a] - N.z[b]; la = np.abs(dx * np.cos(N.a[b]) + dz * np.sin(N.a[b])); lt = np.abs(-dx * np.sin(N.a[b]) + dz * np.cos(N.a[b])); lb = np.abs(dx * np.cos(N.a[a]) + dz * np.sin(N.a[a])); lu = np.abs(-dx * np.sin(N.a[a]) + dz * np.cos(N.a[a]))
    need = N.w[a] + N.w[b] + .3; f = ((lt < need) & (la < 2.8)) | ((lu < need) & (lb < 2.8)) | (np.hypot(dx, dz) < need - 2); a, b, d = a[f], b[f], np.hypot(dx, dz)[f]; o = []; lost = collections.Counter(); cache = {}
    for i, j in zip(a, b):
        p, q = TAGN[N.tag[i]], TAGN[N.tag[j]]
        if p == q:                                                 # a loop near its own line
            if N.piece[i] == 0 or N.piece[j] == 0:
                m, k = (i, j) if N.piece[i] else (j, i); l = LN[p]; c = (l.E if N.piece[m] == 1 else l.W).L; away = min(N.s[m], c - N.s[m]) + (l.A.L - N.s[k] if N.piece[m] == 1 else N.s[k])
                if away > 90: o.append((k, m))
            continue
        g = (p, q, N.free[i], N.free[j], int(N.x[i] // 40), int(N.z[i] // 40))
        if g not in cache:
            up = None
            if N.free[i] or N.free[j]:                             # a loop: below, unless the table says otherwise
                m, k, e = (p, q, N.free[i]) if N.free[i] else (q, p, N.free[j]); oneway = (m, 0 if e == 2 else 1) in ONEWAY
                if not oneway: up = p if UNDER.get((m, k), 'A' if 'A' in (m, k) else m) == q else q
            if up is None:
                r = min(R.get(frozenset((p, q)), []), key=lambda r: math.hypot(r[1] - N.x[i], r[2] - N.z[i]), default=None)
                if r and (r[1] == 0 or math.hypot(r[1] - N.x[i], r[2] - N.z[i]) < (1500 if {p, q} == {'8', '9'} else 700 if {p, q} == {'8', '10'} else 420)): up = r[0]
            cache[g] = up
        up = cache[g]
        if up is None: lost[tuple(sorted((p, q))) + (int(N.x[i] // 100) * 100, int(N.z[i] // 100) * 100)] += 1; continue
        o.append((i, j) if up == p else (j, i))
    o = np.array(o, int).reshape(-1, 2); sep = BOT + N.top[o[:, 1]] + AIR; return N.var[o[:, 0]], N.var[o[:, 1]], sep, o, lost

def solve(N, ub, src, hi, lo, sep, step):
    """The highest heights under all limits: a limit is passed along the lines, a slope at a time, and from each line to those below it, until nothing moves any more."""
    y = ub.copy(); s = src.copy(); idx = np.arange(N.nv)
    for r in range(600):
        was = y.copy()
        for (v, d, flat), w in zip(N.seq, step):
            for way in (1, -1):
                vv = v[::way]; c = np.concatenate(([0], np.cumsum(w[::way]))); q = y[vv] - c; m = np.minimum.accumulate(q); new = m + c; f = new < y[vv] - 1e-9
                if f.any(): at = np.maximum.accumulate(np.where(q <= m, np.arange(len(q)), 0)); s[vv[f]] = s[vv][at[f]]; np.minimum.at(y, vv, new)
        v = y[hi] - sep; f = v < y[lo] - 1e-9
        if f.any():
            order = np.argsort(-v[f], kind='stable'); l_, h_, vv = lo[f][order], hi[f][order], v[f][order]; y[l_] = vv; s[l_] = h_ + N.nv    # the lowest is written last. nv + h: held down by the line above, at h
            y = np.minimum(y, was)
        if np.abs(was - y).max() < 1e-5: return y, s, r
        if y.min() < -120: break
    v = int(np.argmin(y)); out = []                                # the lines that chase each other down
    for _ in range(40):
        if s[v] < N.nv: v = s[v]; break
        h = s[v] - N.nv; i = np.where(N.var == h)[0][0]; out.append('%s(%d %d)' % (TAGN[N.tag[i]], N.x[i], N.z[i])); v = h
    print('chased down:', ' < '.join(out)); return y, s, -1
def rails(N, y):
    """What the game makes of the heights: means over 40 m along each ring. Returns the lowest and highest at each height's points."""
    lo, hi = np.full(N.nv, 1e9), np.full(N.nv, -1e9); N.smooth = {}
    for t, (rs, rv) in N.ring.items():
        L = N.L[t]; Y = y[rv]; xs = np.concatenate((rs - L, rs, rs + L)); ys = np.concatenate((Y, Y, Y)); m = np.zeros(len(rs))
        for k in range(-4, 5): m += np.interp(rs + 5. * k, xs, ys)
        m /= 9; N.smooth[t] = m; np.minimum.at(lo, rv, m); np.maximum.at(hi, rv, m)
    return lo, hi
def box_at(st, e, long=26., wide=7.5):
    """The ground beyond an end of a platform (e: 0 the first the outbound train meets, 1 the other): outline and what lies over it."""
    l = st['line']; T = l.A if st['piece'] == 0 else l.E if st['piece'] == 1 else l.W; s0 = st['b'] if e else st['a']
    q = T.at(np.clip(s0, 0, T.L - 1e-6)); a = q[2] + (0 if e else math.pi); off = GAP / 2 if st['piece'] else 0.; x, z = q[0] + math.sin(q[2]) * off, q[1] - math.cos(q[2]) * off; c, s_ = math.cos(a), math.sin(a)
    f = lambda u, v: (x + c * u - s_ * v, z + s_ * u + c * v); return np.array([f(0, -wide), f(long, -wide), f(long, wide), f(0, wide)]), f
def pick_ends(N, LN):
    """Where the ticket halls of each station go: at both ends if that costs little, else at the better one."""
    P_ = np.column_stack((N.x, N.z)); T = cKDTree(P_)
    for i, st in enumerate(N.stn):
        l = st['line']; st['ends'] = []; st['need'] = 1e9; st['open'] = False
        if st['piece'] == 0:
            f = (l.sn >= st['a']) & (l.sn <= st['b']); st['open'] = l.airn[f].mean() > .3
        if st['open']: continue
        o = []
        for e in (0, 1):
            if (st['tag'], st['name'], e) in SHUT: continue
            b, f = box_at(st, e, 30.); u, v = np.meshgrid(np.linspace(0, 30, 9), np.linspace(-7.5, 7.5, 6)); x, z = f(u, v); j, k = cell(x, z); low = float(land(x, z).min())
            if ((ZONE[j, k] == 1) | (ZONE[j, k] == 2)).any() or np.abs(x).max() > XM or np.abs(z).max() > ZM: continue
            m = T.query_ball_point(b.mean(0), 32); m = np.array([q for q in m if N.tag[q] != TAGS[st['tag']]], int); m = m[inside(b, P_[m], N.w[m] + .3)] if len(m) else m
            o.append((low, len(set(N.tag[m])) + (3 if N.hall[m].any() else 0), e, b))
        if not o: continue
        o.sort(key=lambda q: q[1] * 2. - q[0]); best = o[0]; st['ends'] = [best] + [q for q in o[1:] if q[0] > best[0] - 1. and q[1] <= min(1, best[1]) or (st['tag'], sign(st['name'])) in BOTH]
        st['need'] = min(q[0] for q in st['ends']) - SHALLOW.get((st['tag'], st['name']), DEEP_A if st['tag'] == 'A' else DEEP)
BOTH = {('1', 'Châtelet'), ('1', 'Louvre - Rivoli'), ('3', 'Bourse'), ('4', 'Réaumur - Sébastopol'), ('5', 'Oberkampf'), ('6', 'Daumesnil'), ('10', 'Avenue Émile Zola'),
        ('12', 'Notre-Dame des Champs')}   # stations that get a ticket hall at both ends though another line passes there: a few decimetres of depth are enough
SHUT = {('2', 'Villiers', 0)}    # (line, station, end) where no ticket hall can go, or where another line has its only one

def beyond(st, e, long):
    """The track of a line within so many metres beyond an end of a platform: [(heights, which of them)]."""
    l = st['line']; own = {0: (l.sn, l.var, l.A.L), 1: (*l.En, l.E.L), 2: (*l.Wn, l.W.L)}; s, v, L = own[st['piece']]
    d = s - st['b'] if e else st['a'] - s; o = [(v, (d >= 0) & (d <= long))]
    left = long - (L - st['b'] if e else st['a'])
    if left > 0:                                                   # as far as the loop, or from a one-way part back to where the tracks part
        if st['piece'] == 0: s, v, L = own[1 if e else 2]; o.append((v, (s <= left) | (s >= L - left)))
        else: s, v, L = own[0]; o.append((v, s >= L - left if st['piece'] == 1 else s <= left))
    return o

def levels(LN, quiet=False):
    N = network(LN); N.L = {t: l.L for t, l in LN.items()}; R = orders(LN); n = N.nv; N.R = R
    ubp, why = ceilings(N, LN); reason = np.full(n, '', object); ub = np.full(n, 1e9)
    opn = np.zeros(n, bool); typ = np.full(n, '', object)
    for t, l in LN.items():
        x = l.A.at(l.sn); opn[l.var] = l.airn; typ[l.var] = [openkind(t, a, b) if o else '' for a, b, o in zip(x[:, 0], x[:, 1], l.airn)]
        d = np.full(len(l.sn), 1e9)                                # how far it is to the open air: a thin roof next to a portal
        if l.airn.any(): d = np.abs(l.sn[:, None] - l.sn[l.airn][None]).min(1)
        l.dair = d
    dair = np.full(n, 1e9)
    for l in LN.values(): dair[l.var] = l.dair
    N.opn, N.dair = opn, dair; po = opn[N.var]; thin = np.where((N.hall == 0) & (why == 'street'), 1.0 * np.clip(1 - dair[N.var] / 60, 0, 1), 0); base = np.where(po, 0, ubp + thin); over = np.maximum(N.land, N.deck)
    k = typ[N.var]; base = np.where(po, np.where(k == 'via', over + 6.5, np.where(k == 'cut', N.land - 4.5, N.land - 1.)), base)
    for v, b, w in zip(N.var, base, why):
        if b < ub[v]: ub[v] = b; reason[v] = w
    pick_ends(N, LN); byst = collections.defaultdict(list)
    for v, i in zip(N.var, N.st):
        if i >= 0: byst[i].append(v)
    for i, st in enumerate(N.stn):
        v = np.array(byst[i]); st['var'] = v; st['mid'] = v[len(v) // 2]
        if st['need'] < 1e8: f = st['need'] < ub[v]; ub[v[f]] = st['need']; reason[v[f]] = 'ticket hall'
        for e in ({q[2] for q in st['ends']} if st['need'] < 1e8 else ()):
            for w, m in beyond(st, e, 30.): f = m & ~opn[w] & (st['need'] < ub[w]); ub[w[f]] = st['need']; reason[w[f]] = 'ticket hall'
        if (st['tag'], sign(st['name'])) in KN: g = float(land(*st['p'][1])) - KN[st['tag'], sign(st['name'])]; f = g < ub[v]; ub[v[f]] = g; reason[v[f]] = 'known depth'
    P_ = np.column_stack((N.x, N.z)); T = cKDTree(P_)
    for st in N.stn:                                               # nobody runs through a ticket hall
        for low, _, e, b in st['ends']:
            b, f = box_at(st, e); u, v = np.meshgrid(np.linspace(0, 26, 8), np.linspace(-7.5, 7.5, 6)); low = float(land(*f(u, v)).min()); st.setdefault('floor', {})[e] = low - 4.6
            m = T.query_ball_point(b.mean(0), 30); m = np.array([q for q in m if N.tag[q] != TAGS[st['tag']]], int)
            if len(m): m = m[inside(b, P_[m], N.w[m] + .3)]
            for q in m:
                c = low - 5.0 - .4 - N.top[q]; v = N.var[q]
                if c < ub[v] and not opn[v]: ub[v] = c; reason[v] = 'ticket hall of %s %s' % (st['tag'], st['name'])
    hi, lo, sep, pt, lost = contacts(N, LN, R); N.lost = lost; N.pt = pt; step = []
    for v, d, flat in N.seq:
        near = np.minimum(dair[v[1:]], dair[v[:-1]]) < 260; w = np.where(near, STEEP, GRADE) * d; w[flat] = 0; step.append(w)
    N.ground = np.zeros(n); N.ground[N.var] = N.land               # the street over the axis
    N.over = {}; lb = np.full(n, -1e9)                             # where the open line meets a road: over it, but for the first and last ones
    for i in np.where(po & (N.road | (N.deck > -100)))[0]:
        v = N.var[i]; t = TAGN[N.tag[i]]; low = t == '1' or any(q[0] == t and math.hypot(q[1] - N.x[i], q[2] - N.z[i]) < (25 if t != '6' else 8) for q in UNDERPASS)
        if t == '6' and not low and math.hypot(N.x[i] + 3788, N.z[i] + 600) < 23: continue   # the end of the street beside the station Passy: it has to make way
        if low: c = N.roady[i] - TOP - .6; ub[v], reason[v] = min(ub[v], c), 'road' if c < ub[v] else reason[v]
        elif typ[v] == 'via': c = next((h for q, h in LOWER.items() if q[0] == t and math.hypot(q[1] - N.x[i], q[2] - N.z[i]) < 25), OVER); N.over[v] = max(N.over.get(v, -1e9), max(N.roadt[i], N.deck[i])); lb[v] = max(lb[v], N.over[v] + c)
    for (v, d, flat), w in zip(N.seq, step):                       # a viaduct may stand higher than usual where a road beside asks for it
        for way in (1, -1): vv = v[::way]; c = np.concatenate(([0], np.cumsum(w[::way]))); lb[vv] = np.maximum(lb[vv], np.maximum.accumulate(lb[vv] + c) - c)
    f = (typ == 'via') & (lb + .15 > ub) & (reason != 'road'); ub[f] = lb[f] + .15; N.lb = lb
    f = (N.tag == TAGS['5']) & (np.hypot(N.x - ARCH[0], N.z - ARCH[1]) < ARCH[2]); ub[N.var[f]] = ARCH[3]; reason[N.var[f]] = 'station hall'
    src = np.arange(n); u0 = ub.copy(); se = sep.copy(); y = None; tight = ub.copy()
    for turn_ in range(14):
        y, s, r = solve(N, tight, src, hi, lo, se, step)
        if r < 0: raise SystemExit('no solution: the crossings push each other down')
        a, b = rails(N, y)
        if turn_ == 1:                                             # between two stations the line need not climb far above the higher one
            for t, l in LN.items():
                m = [y[l.var[np.searchsorted(l.sn, (p0 + p1) / 2)]] for p0, p1, _ in l.pl]
                for (a0, b0, _), (a1, b1, _), p, q in zip(l.pl, l.pl[1:], m, m[1:]):
                    f = l.var[(l.sn > b0) & (l.sn < a1)]; f = f[~opn[f]]; c = max(p, q) + .4; g = (tight[f] > c) & (y[f] > c); tight[f[g]] = c; u0[f[g]] = c
                for piece, m_ in ((1, m[-1]), (2, m[0])):
                    u, v = l.En if piece == 1 else l.Wn; own = l.solo.get(piece, []); at = [0.] + [(p0 + p1) / 2 for p0, p1, _ in own] + [u[-1]]; h = [m_] + [y[v[np.searchsorted(u, q)]] for q in at[1:-1]] + [m_]
                    for q0, q1, h0, h1 in zip(at, at[1:], h, h[1:]): c = max(h0, h1) + .4; g = (u >= q0) & (u <= q1) & (tight[v] > c) & (y[v] > c); tight[v[g]] = c; u0[v[g]] = c
            continue
        e = b - u0; f = (e > .004) & (u0 < 1e8); tight[f] -= e[f] + .003
        g = sep - (a[hi] - b[lo]); h = g > .004; se[h] += g[h] + .003
        if not f.any() and not h.any(): break
    N.y, N.src, N.reason, N.a, N.b, N.hi, N.lo, N.sep, N.typ, N.rounds, N.step = y, s, reason, a, b, hi, lo, sep, typ, turn_, step
    return N
KN = {(a, sign(b)): v for (a, b), v in KNOWN.items()}
def cause(N, v, depth=0):
    """In words: what holds a height down."""
    s = N.src[v]
    if s >= N.nv:
        h = s - N.nv; i = np.where(N.var == h)[0][0]; return 'under %s' % TAGN[N.tag[i]] + (' (%s)' % cause(N, h, depth + 1) if depth < 3 else '')
    if N.src[s] >= N.nv and s != v: return cause(N, s, depth)
    return str(N.reason[s])
TAGS = {l[0]: i for i, l in enumerate(LINES)}; TAGN = [l[0] for l in LINES]
def turn(l, near, far):
    """Lays the line again with the tails that lead to its loops, then the ring."""
    a, b = l.ends[1:]; course(l, a, b, near, far); l.wide = [(p0 - 1 if i or near == () else -99., p1 + 1 if i < len(l.pl) - 1 or far == () else 1e9, ISLAND) for i, (p0, p1, q) in enumerate(l.pl) if FORM.get(q[5])]
    for s0, b in zip(l.A.s, l.A.b):                                # room for the ends of the cars in a sharp bend, and all along a platform beside it
        if abs(b[4]) > 1 / 74 and l.tag != 'A' and s0 > l.own[0] - .1 and s0 + b[3] < l.own[1] + .1:
            c, d = s0 - 6, s0 + b[3] + 6
            for p0, p1, q in l.pl:
                if p0 < d + 17 and p1 > c - 17: c, d = min(c, p0 - 1), max(d, p1 + 1)
            l.wide.append((c, d, 3.3))
    ring(l, l.wide, *[oneway(l.tag, VV, HLS) if (l.tag, e) in ONEWAY else None for e in (1, 0)]); l.g0 = l.ends[1]; return l

# ======================================================================== 6 the tables
def plain(n): return ''.join(c for c in unicodedata.normalize('NFD', n) if not unicodedata.combining(c)).replace('\u2019', "'").replace('\u0153', 'oe').replace('\u0152', 'OE')
def octal(n): return ''.join(c if 32 <= ord(c) < 127 and c not in '"\\' else ''.join('\\%03o' % b for b in c.encode('utf-8')) for c in n)
FORMS = {('10', 'Mirabeau'): 2}   # two tracks, but trains stop only on the one of the first direction, whose platform is on its right
def cross(p, q):
    """Do two boxes touch in plan?"""
    for r in (p, q):
        for i in (0, 1):
            d = r[i + 1] - r[i]; u, v = p @ d, q @ d
            if u.max() < v.min() or v.max() < u.min(): return False
    return True
def ends(N):
    """Which platform ends can take a ticket hall with the heights as they came out, and what is in the way at the others."""
    P_ = np.column_stack((N.x, N.z)); T = cKDTree(P_)
    for st in N.stn:
        st['bits'] = 0; st['not'] = []
        if st['open']: continue
        for e in (0, 1):
            y = N.y[st['mid']]; b, f = box_at(st, e, 30.); u, v = np.meshgrid(np.linspace(0, 30, 9), np.linspace(-7.5, 7.5, 6)); x, z = f(u, v); j, k = cell(x, z); low = float(land(x, z).min()); bad = ''
            if ((ZONE[j, k] == 1) | (ZONE[j, k] == 2)).any(): bad = 'water'
            elif np.abs(x).max() > XM or np.abs(z).max() > ZM: bad = 'edge'
            elif low - y < deep(st) - .02: bad = 'shallow by %.1f' % (deep(st) - low + y)
            else:
                b, f = box_at(st, e); u, v = np.meshgrid(np.linspace(0, 26, 8), np.linspace(-7.5, 7.5, 6)); low = float(land(*f(u, v)).min())
                m = np.array([q for q in T.query_ball_point(b.mean(0), 32) if N.tag[q] != TAGS[st['tag']]], int); m = m[inside(b, P_[m], N.w[m])] if len(m) else m
                for q in m:
                    if N.b[N.var[q]] + N.top[q] > low - 5.0 - .3 and N.a[N.var[q]] - BOT < low - 1.6 + .3: bad = 'line ' + TAGN[N.tag[q]]
                if max(N.b[w][m].max(initial=-99.) for w, m in beyond(st, e, 26.)) > low - deep(st) + .02: bad = 'its own tunnel rises'
            if bad: st['not'].append(('near ' if not e else 'far ') + bad)
            else: st['bits'] |= 2 - e; st.setdefault('box', {})[e] = box_at(st, e)[0]
    N.shared = []; todo = [(a, e, b, f) for i, a in enumerate(N.stn) for b in N.stn[i + 1:] if a['tag'] != b['tag'] and math.dist(a['p'][1], b['p'][1]) < 300 for e in a.get('box', {}) for f in b.get('box', {}) if cross(a['box'][e], b['box'][f])]
    num = {id(st): i for i, st in enumerate(N.stn)}; free = {(i, e) for i, st in enumerate(N.stn) for e in (0, 1) if st['bits'] & (2 - e)}; near = collections.defaultdict(set)
    for a, e, b, f in todo:
        p, q = (num[id(a)], e), (num[id(b)], f)
        if p in free and q in free: near[p].add(q); near[q].add(p)
    while near:                                                    # those that would stand in the same place: every station keeps one if that can be, and then as many as fit
        K, todo = set(), [next(iter(near))]
        while todo:
            p = todo.pop()
            if p not in K: K.add(p); todo += [q for q in (*near[p], (p[0], 1 - p[1])) if q in free]
        K = sorted(K); best = None
        for m in range(1 << len(K)):
            on_ = {q for i, q in enumerate(K) if m >> i & 1}
            if any(near[q] & on_ for q in on_ if q in near): continue
            s = (len({q[0] for q in on_}), len(on_))
            if best is None or s > best[0]: best = (s, on_)
        for i, e in K:
            near.pop((i, e), None); st = N.stn[i]
            if (i, e) in best[1]: continue
            if any(q[0] == i for q in best[1]): st['bits'] &= ~(2 - e); st['not'].append(('far' if e else 'near') + ' shared')
            else: N.shared.append('%s %s' % (st['tag'], st['name']))
def pairup(T, lim=4.5):
    """A track that turns back on itself: how far its two ends run so close that they share a tunnel. [(place, place of the other straight across, gap)]"""
    o = []; w = 0.; u = 0.
    while u < T.L / 2:
        p = T.at(u)
        for _ in range(9): r = T.at(T.L - w); w -= float((r[0] - p[0]) * math.cos(p[2]) + (r[1] - p[1]) * math.sin(p[2])); w = max(0., w) if u == 0 else w
        r = T.at(T.L - w); g = float((r[0] - p[0]) * math.sin(p[2]) - (r[1] - p[1]) * math.cos(p[2]))
        if g > lim: break
        o.append((u, T.L - w, g)); u += .5
    return o
def tiles(l, N, first):
    """The ring of a line cut up: (kind, s0, s1, gap0, gap1, flags, place of the other track at s0 and at s1)."""
    o = []; A = l.A; sn, air = l.sn, l.airn; q = A.at(sn); typ = N.typ[l.var]; zone = ZONE[cell(q[:, 0], q[:, 1])]
    sunk = N.y[l.var] < N.ground[l.var] + .3; kind = np.where(typ == '', 1, np.where((typ == 'via') & (~sunk | (zone == 1) | (zone == 2)), 6, 9))      # a ramp runs in a cutting until it is up at the level of the street
    for st in N.stn:
        if st['line'] is l and st['piece'] == 0 and st['open']: f = (sn >= st['a'] - .01) & (sn <= st['b'] + .01) & (kind == 1); kind[f] = 9
    hall = np.hypot(q[:, 0] - ARCH[0], q[:, 1] - ARCH[1]) < 54.5 if l.tag == '5' else np.zeros(len(sn), bool)
    mark = np.where(kind == 9, np.where(typ == 'flat', 4, 0), np.where(kind == 6, np.where(hall, 2, 0), 0)); r = (kind == 6) & (zone != 0) & (zone != 3)
    for i in np.where(r)[0]: mark[i] |= 1
    cut = {0., A.L}
    for i in np.where((np.diff(kind) != 0) | (np.diff(mark) != 0))[0]:
        m = (sn[i] + sn[i + 1]) / 2; cut.add(m)
        if kind[i] == 1 != kind[i + 1]: cut.add(max(0., m - 25))
        if kind[i + 1] == 1 != kind[i]: cut.add(min(A.L, m + 25))
    own = [(a, b) for a, b, _ in l.pl]
    for a, b in own: cut |= {a, b}
    g = l.gap(np.arange(0, A.L, .25))                               # where the tracks draw apart: short tiles, and two tunnels from 4.5 m on
    for i in np.where(np.diff(g > 4.5))[0]: cut.add((i + .5) * .25)
    for a, b, same in l.cutg:
        if same is None: cut |= {a, b}
    cut = sorted(cut); c2 = []
    for a, b in zip(cut, cut[1:]):
        if b - a < .02: continue
        v = float(l.gap(a + .01)), float(l.gap((a + b) / 2)), float(l.gap(b - .01)); wid = max(v) - min(v) > .02 and min(v) <= 4.5; n = max(1, math.ceil((b - a) / (8. if wid else 78.))); c2 += [(a + (b - a) * k / n, a + (b - a) * (k + 1) / n) for k in range(n)]
    for a, b in c2:
        m = (a + b) / 2; k = [i for i, (p0, p1) in enumerate(own) if p0 - .01 <= a and b <= p1 + .01]
        if k:
            if own[k[0]][0] >= a - .01: o.append((0, l.out(own[k[0]][0]), l.out(own[k[0]][1]), *[float(l.gap(m))] * 2, first + k[0], l.bak(own[k[0]][0]), l.bak(own[k[0]][1])))
            continue
        i = int(np.argmin(np.abs(sn - m))); K = int(kind[i]); near = K == 1 and air.any() and any(abs(e - x) < .05 for e in (a, b) for x in [(sn[j] + sn[j + 1]) / 2 for j in np.where((kind[1:] == 1) != (kind[:-1] == 1))[0]])
        ga, gb = float(l.gap(a)), float(l.gap(b)); r = (l.out(a), l.out(b)); t = (l.bak(b), l.bak(a))
        if K == 1 and float(l.gap(m)) > 4.5: o += [(2, *r, 0., 0., 0, -1., -1.), (2, *t, 0., 0., 0, -1., -1.)]
        else: o.append((8 if near else K, *r, ga, gb, int(mark[i]), t[1], t[0]))
    for piece, T, s0 in ((1, l.E, l.sE), (2, l.W, l.sW)):
        u0 = 0.; u1 = T.L; g0 = float(l.gap(A.L if piece == 1 else 0.))
        if g0 <= 4.5:
            p = pairup(T, 5.4 if l.tag == 'A' else 4.5); c = sorted({0, len(p) - 1} | {i for i in range(0, len(p), 5)})
            for i, j in zip(c, c[1:]): o.append((8 if i == 0 and kind[-1 if piece == 1 else 0] != 1 else 1, s0 + p[i][0], s0 + p[j][0], p[i][2], p[j][2], 0, s0 + p[i][1], s0 + p[j][1]))
            u0, u1 = p[-1][:2]
        c = sorted({u0, u1} | {v for a, b, _ in l.solo.get(piece, []) for v in (a, b)})
        for a, b in zip(c, c[1:]):
            k = [i for i, st in enumerate(N.stn) if st['line'] is l and st['piece'] == piece and abs(st['a'] - a) < .01 and abs(st['b'] - b) < .01]
            if k: o.append((0, s0 + a, s0 + b, GAP, GAP, k[0], -1., -1.)); continue
            n = max(1, math.ceil((b - a) / 80.))
            for i in range(n): o.append((2, s0 + a + (b - a) * i / n, s0 + a + (b - a) * (i + 1) / n, 0., 0., 0, -1., -1.))
    return sorted(o, key=lambda q: q[1])
def thin(s, y, tol=.004):
    """Leaves out heights that lie on the straight line between their neighbours."""
    keep = np.zeros(len(s), bool); keep[0] = keep[-1] = True; todo = [(0, len(s) - 1)]
    while todo:
        a, b = todo.pop()
        if b - a < 2: continue
        d = np.abs(y[a:b + 1] - np.interp(s[a:b + 1], [s[a], s[b]], [y[a], y[b]])); i = a + int(d.argmax())
        if d.max() > tol: keep[i] = True; todo += [(a, i), (i, b)]
    return s[keep], y[keep]
def write(LN, N, f):
    num = lambda v, d=3: '%s' % (('%.*f' % (d, v)).rstrip('0').rstrip('.') or '0').replace('-0', '-0') if abs(v) >= .5 * 10 ** -d else '0'
    bit, lev, stop, part, stn, line = [], [], [], [], [], []
    for st in N.stn:
        T = {0: st['line'].A, 1: st['line'].E, 2: st['line'].W}[st['piece']]; q = T.at((st['a'] + st['b']) / 2); x, z = (q[0], q[1]) if not st['piece'] else (q[0] + math.sin(q[2]) * GAP / 2, q[1] - math.cos(q[2]) * GAP / 2); l = st['line']
        st['at'] = (x, z, math.remainder(q[2], 2 * math.pi)); st['form'] = FORMS.get((st['tag'], st['name']), st['form']); g = float(l.gap((st['a'] + st['b']) / 2)) if not st['piece'] else GAP; ty = N.typ[st['mid']] if not st['piece'] else ''
        yy = float((N.a[st['mid']] + N.b[st['mid']]) / 2); n = sign(st['name']); st['air'] = 0 if not ty else 6 if ty == 'via' and yy > float(land(x, z)) + .3 else 9
        stn.append('{"%s",%d,%s,%s,%s,%s,%s,%sf,%d,0,%s,"%s",%d,%d},\n' % (plain(n).replace('"', ''), TAGS[st['tag']], num(x), num(z), num(st['at'][2], 6), num(yy + 1.05), num(st['half']), '%.2f' % g, st['form'], num(float(land(x, z)), 2), octal(n), st['bits'], st['air']))
    for t, l in LN.items():
        _, col, ink, car, cars, every, gates = [(q[0], *q[3:]) for q in LINES if q[0] == t][0]; B0, V0, P0, T0 = len(bit), len(lev), len(stop), len(part)
        b = [list(q) for q in l.ringbits]; o = [b[0]]
        for q in b[1:]:                                             # pieces that go on alike become one
            if abs(q[4] - o[-1][4]) < 1e-9: o[-1][3] += q[3]
            else: o.append(q)
        bit += [(q[0], q[1], math.remainder(q[2], 2 * math.pi), q[3], q[4]) for q in o]
        rs, rv = N.ring[t]; i = np.argsort(rs, kind='stable'); s = np.append(rs[i], l.R.L); y = np.append(N.y[rv][i], N.y[rv][i][0]); f_ = np.append(True, np.diff(s) > 1e-3); s, y = s[f_], y[f_]; s[0] = 0.; lev += list(zip(*thin(s, y)))
        for i, st in enumerate(N.stn):
            if st['line'] is not l: continue
            m = (st['a'] + st['b']) / 2
            if st['piece']: stop.append((i, 1, (l.sE if st['piece'] == 1 else l.sW) + m)); continue
            stop.append((i, -1 if st['form'] == 1 else 1, float(l.out(m))))
            if st['form'] != 2: stop.append((i, -1 if st['form'] == 1 else 1, float(l.bak(m))))
        stop[P0:] = sorted(stop[P0:], key=lambda q: q[2]); first = min(i for i, st in enumerate(N.stn) if st['line'] is l); l.tiles = tiles(l, N, first); part += l.tiles
        line.append('{"%s",0x%06x,0x%06x,CK_%s,%d,%s,1.15,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d},\n' % (t, col, ink, car, cars, '25' if t == 'A' else '16.5', every, gates, B0, len(bit), V0, len(lev), P0, len(stop), T0, len(part)))
    rows_ = lambda q, n: ''.join('{%s},%s' % (v, '\n' if i % n == n - 1 else '') for i, v in enumerate(q)) + ('\n' if len(q) % n else '')
    with open(f, 'w', encoding='ascii') as o:
        o.write('// The metro of Paris as metro.py lays it: tracks, heights, stations. Routes and stations: (c) OpenStreetMap contributors, Open Database License 1.0\n// (https://www.openstreetmap.org/copyright). This table is available under the Open Database License.\n')
        o.write('static const RailBitRow RAIL_BIT[] = {\n' + rows_(['%s,%s,%s,%s,%s' % (num(x), num(z), num(a, 6), num(L, 4), num(k, 8)) for x, z, a, L, k in bit], 5) + '};\n')
        o.write('static const RailLevRow RAIL_LEV[] = {\n' + rows_(['%s,%s' % (num(s, 2), num(y)) for s, y in lev], 10) + '};\n')
        o.write('static const RailStopRow RAIL_STOP[] = {\n' + rows_(['%d,%d,%s' % (a, b, num(s, 2)) for a, b, s in stop], 10) + '};\n')
        o.write('static const RailPartRow RAIL_PART[] = {\n' + rows_(['%d,%s,%s,%s,%s,%d,%s,%s' % (k, num(a, 2), num(b, 2), num(g, 2), num(h, 2), m, num(c, 2), num(d, 2)) for k, a, b, g, h, m, c, d in part], 5) + '};\n')
        o.write('static const RailStnRow RAIL_STN[] = {\n' + ''.join(stn) + '};\n'); o.write('static const RailLineRow RAIL_LINE[] = {\n' + ''.join(line) + '};\n')
    say('tables:', len(bit), 'arcs,', len(lev), 'heights,', len(stop), 'stops,', len(part), 'pieces,', len(stn), 'stations,', os.path.getsize(f) // 1024, 'kB')
if __name__ == '__main__':
    V, G, HL = survey(), strips(), halls(); VV, HLS = V, HL; say('survey', len(V)); LN = {}
    for tag, b1, b2, *_ in LINES:
        l = V[tag, b1]; l.tag = tag; axis(tag, l, G, HL); LN[tag] = l
    say('axes')
    for l in LN.values(): stretch(l)
    M = loop_search(LN); say('loops')
    for t, l in LN.items(): turn(l, *[M[t, e][1] if (t, e) in M else () for e in (0, 1)])
    N = levels(LN); say('heights after', N.rounds, 'rounds, points', len(N.x), 'heights', N.nv, 'pairs', len(N.hi), 'lowest %.1f' % N.y.min())
    print('order unknown:', dict(N.lost))
    if N.y.min() > -100:
        for t, l in LN.items(): l.depth = {}
        for st in N.stn:
            v = st['mid']; g = float(land(*st['p'][1])); st['depth'] = g - N.y[v]; st['line'].depth[st['name']] = '%.0f' % st['depth']
        for t, l in LN.items(): print(t, ', '.join('%s %.1f%s [%s]' % (q['name'], q['depth'], ''.join('nf'[z[2]] for z in q['ends']), cause(N, q['mid'])) for q in N.stn if q['tag'] == t))
        g = N.sep - (N.a[N.hi] - N.b[N.lo]); print('worst crossing short by %.3f' % g.max()); w = sorted((round(float(N.a[v] - h), 1), TAGN[N.tag[np.where(N.var == v)[0][0]]], int(N.x[np.where(N.var == v)[0][0]]), int(N.z[np.where(N.var == v)[0][0]])) for v, h in N.over.items()); print('lowest over roads', w[:14])
    ends(N); print('no ticket hall over the tunnel:', '; '.join('%s %s (%s)' % (st['tag'], st['name'], ', '.join(st['not'])) for st in N.stn if not st['bits'] and not st['open']))
    print('one place for the ticket halls of two lines:', N.shared); print('ends: ' + str(collections.Counter('open' if st['open'] else bin(st['bits']).count('1') for st in N.stn)))
    write(LN, N, OUT)
    if PIC: picture(LN, PIC)
