# Puts the city together: junctions, streets, pavements, building lines, water, parks. The result is a plain dictionary that pack.py writes out.
import math, os, time
import numpy as np
from PIL import Image, ImageDraw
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

# Ground at the height of the town where the rule for the quays would make lower ones, in metres, with half its width: the square on the Pont Neuf,
# and the long narrow Ile aux Cygnes.
SOLID = [((307, -496), (295, -474), 7.4), ((295, -474), (314, -485), 7.4), ((307, -492), (311, -488), 7.4),
         ((-3645, -323.5), (-3854, -100), 6), ((-3854, -100), (-3976, 29), 6), ((-3976, 29), (-4103, 166), 6), ((-4103, 166), (-4139, 206), 6)]

# The Voie Georges-Pompidou, open to cars in 2002 and a promenade today: from the Quai des Tuileries down to the lower quay, along the water under
# all the bridges and up again to the Voie Mazas. Metres, a line drawn 6.5 m out from the quay wall; the real one runs through a tunnel at first.
VOIE = [(-1152, -1244), (-1131.2, -1225.9), (-1124.9, -1220.8), (-1118.4, -1215.9), (-1111.5, -1211.2), (-1103.8, -1206.4), (-1095, -1201.5), (-1081, -1194),
        (-1020.4, -1163.6), (-805.5, -1056.9), (-704.9, -1007.7), (-603.8, -959.5), (-586, -950.6), (-572, -943.3), (-561.8, -937.5), (-555.2, -933.5), (-545.7, -927.1),
        (-539.6, -922.6), (-533.7, -917.9), (-525.3, -910.4), (-517.4, -902.4), (-507.3, -891.4), (-504.6, -888.8), (-501.5, -886.7), (-498.1, -885.3), (-494.5, -884.5),
        (-476.1, -883.1), (-465.2, -881.8), (-454.4, -879.8), (-447.3, -878.1), (-440.2, -876.1), (-429.6, -872.6), (-412, -866), (-404.9, -863.6), (-353.3, -848.6),
        (-331.2, -841.5), (-312.9, -834.9), (-287.5, -824.9), (-265.4, -817), (-235.2, -808.3), (-216.4, -802.6), (-193.7, -795.4), (-129.1, -774.2), (-71.7, -756.9),
        (-44.5, -750.3), (-25, -746.1), (-5.3, -742.6), (30.1, -736.9), (53.6, -732.4), (65.3, -729.8), (76.9, -727), (111.5, -717.7), (170.2, -705.5), (205.3, -697.5),
        (220.8, -693.7), (240.1, -688.5), (324.7, -664.6), (359.2, -654.6), (385.9, -646.2), (401, -641), (416.1, -635.6), (445.8, -623.9), (486.4, -606.9),
        (611.4, -553.3), (656.3, -536.6), (686.2, -525.1), (715.8, -512.9), (759.9, -494.1), (829.6, -463.9), (847.9, -455.7), (865.9, -447.2), (880.3, -440.2),
        (897.9, -430.9), (915.4, -421.3), (936.1, -409.5), (956.3, -397.4), (966, -391.2), (972.2, -386.9), (984.3, -377.9), (992.9, -370.8), (1004.1, -361.1),
        (1007.1, -359), (1010.3, -357.3), (1030.8, -349.2), (1040.8, -344.8), (1050.8, -339.7), (1063.8, -332.2), (1076.5, -323.9), (1089, -314.9), (1101, -305.3),
        (1118.7, -290.4), (1125, -285.8), (1141.4, -275.3), (1178.5, -252.6), (1253.4, -207.3), (1260.2, -203.3), (1280.9, -192.1), (1298.2, -182.5), (1377.3, -137.2),
        (1528.1, -55.3), (1601.6, -14.6), (1646.9, 10.8), (1670.9, 24.9), (1687.5, 35.5), (1700.2, 44.5), (1706.3, 49.3), (1712.1, 54.3), (1720.4, 62.2), (1725.5, 67.8),
        (1730.2, 73.7), (1734.5, 79.8), (1738.5, 86.2), (1742, 92.8), (1745.1, 99.7), (1749, 110.3), (1751.1, 117.6), (1752.9, 125.1), (1754.4, 132.7), (1755.6, 140.4),
        (1756.9, 152), (1757.9, 163.8), (1758.9, 179.6), (1760.2, 207.4), (1760.9, 215.3), (1767, 258.8), (1768.5, 266.7), (1771.1, 278.4), (1773.1, 286.1),
        (1776.3, 297.6), (1786.9, 331.8), (1789.5, 339.2), (1791.1, 342.8), (1794.6, 349.7), (1815.3, 386.4), (1817.3, 389.7), (1819.6, 392.9), (1824.8, 398.8),
        (1852.6, 427.5), (2028.7, 607.2), (2034.7, 612.5), (2040.9, 616.5), (2047.1, 619.4), (2066.3, 626.5), (2073, 629.7), (2080, 634)]

# Squares and forecourts that stay open though the data shows no square there: (lon, lat, radius)
OPEN = [(2.32115, 48.86555, 175), (2.36915, 48.85300, 75), (2.36880, 48.85160, 60), (2.28760, 48.86270, 120), (2.39590, 48.84840, 105), (2.34700, 48.85800, 45),
        (2.33170, 48.87110, 60), (2.31370, 48.86050, 130), (2.31300, 48.85830, 130), (2.29450, 48.85820, 110), (2.34880, 48.85330, 70), (2.32960, 48.86750, 62),
        (2.36330, 48.86740, 100), (2.35590, 48.83110, 80), (2.33250, 48.83390, 60), (2.33780, 48.86080, 0)]

# Ground without houses, each named by a point on it: the trees along Cours Albert 1er, the middle of Avenue de Breteuil
BARE = [(-1900, -1365), (-1829, 157)]
# Water that was not there in 2002, with a radius: the pool and the ring round the monument on Place de la Republique, both of 2013
DRY = [(1970, -1660, 110)]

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

def add_voie(E, at):
    k = min(((math.dist(VOIE[0], c), e, i) for e in E for i, c in enumerate(e.pts) if e.name == "QUAI DES TUILERIES"), key=lambda t: t[0])
    j = min(((math.dist(VOIE[-1], p), n) for e in E for n, p in ((e.a, e.pts[0]), (e.b, e.pts[-1]))), key=lambda t: t[0])
    _, e, i = k
    f = S.Edge()
    for s in S.Edge.__slots__: setattr(f, s, getattr(e, s, None))
    n = e.ids[i]
    f.a, f.pts, f.ids = n, e.pts[i:], e.ids[i:]
    e.b, e.pts, e.ids = n, e.pts[:i + 1], e.ids[:i + 1]
    at[n] = e.pts[-1]
    g = S.Edge()
    g.a, g.b = n, j[1]
    g.pts = [at[n]] + VOIE[1:-1] + [at[j[1]]]
    g.ids = [n] + [-7000 - q for q in range(len(VOIE) - 2)] + [j[1]]
    g.name, g.cls, g.one, g.nf, g.nb, g.ring, g.bridge, g.link, g.sett, g.low, g.dead, g.way = "VOIE GEORGES-POMPIDOU", "primary", True, 2, 0, False, True, False, False, True, False, {}
    E += [f, g]

# Roads of 2002 that are missing in the data because no car may use them today: name, class, lanes along (they are one-way), whether paved with setts,
# their course in metres. Both ends are tied to the nearest street.
LOST = [("RUE DU CLOITRE NOTRE-DAME", "residential", 1, False, [(895, -124), (897, -119), (931, -103), (995, -72)]),
        ("RUE DU CLOITRE NOTRE-DAME", "residential", 1, False, [(995, -72), (1042, -50)]),
        ("PLACE DE LA CONCORDE", "primary", 3, True, [(-1141, -1240), (-1139, -1278), (-1128, -1299), (-1116, -1320), (-1077, -1401), (-1034, -1488), (-1022, -1515), (-1019, -1553)]),
        ("QUAI DE L'HORLOGE", "tertiary", 2, False, [(475, -492), (508.6, -474.4), (548, -463), (578.4, -454), (614, -441), (646, -424), (674, -410), (694, -403)]),
        ("PLACE DE LA BASTILLE", "primary", 3, False, [(2303, -43), (2318, -30), (2337, -21), (2358, -19), (2374, -23), (2386, -31)]),
        ("PLACE DU CARROUSEL", "tertiary", 1, True,
         [(-183.8, -1172.1), (-187.9, -1164), (-200.4, -1138.9), (-216.9, -1101.4), (-282.9, -955.2), (-309.4, -907), (-312.6, -897.5), (-319, -863)]), ("PLACE DU CARROUSEL", "tertiary", 1, True,
         [(-300.2, -865.9), (-298.9, -869.6), (-291.2, -892.4), (-279.6, -911.5), (-213.6, -1057.7), (-188, -1124.9), (-184, -1133), (-172.4, -1156.3), (-168.3, -1164.3)])]

def add_road(E, at, name, cls, lanes, sett, line, no):
    ends = []
    for q in (line[0], line[-1]):
        best = None
        for e in E:
            if e.cls == "living_street" or e.low or (e.name == name and "BASTILLE" not in name): continue
            for i, (a, b) in enumerate(zip(e.pts, e.pts[1:])):
                L = math.dist(a, b)
                if L < .1: continue
                t = max(0, min(1, ((q[0] - a[0]) * (b[0] - a[0]) + (q[1] - a[1]) * (b[1] - a[1])) / L / L))
                p = (a[0] + (b[0] - a[0]) * t, a[1] + (b[1] - a[1]) * t)
                if best is None or math.dist(p, q) < best[0]: best = (math.dist(p, q), e, i, t * L, L, p)
        d, e, i, s, L, p = best
        assert d < 40, (name, q, d)
        if s < 7: k = i
        elif L - s < 7: k = i + 1
        else:  # a new corner in the middle of it
            k = i + 1
            e.pts, e.ids = e.pts[:k] + [p] + e.pts[k:], e.ids[:k] + [-9000 - no * 10 - len(ends)] + e.ids[k:]
        if k in (0, len(e.pts) - 1): ends.append(e.a if k == 0 else e.b); continue
        f = S.Edge()
        for w in S.Edge.__slots__: setattr(f, w, getattr(e, w, None))
        n = e.ids[k]
        f.a, f.pts, f.ids = n, e.pts[k:], e.ids[k:]
        e.b, e.pts, e.ids = n, e.pts[:k + 1], e.ids[:k + 1]
        at[n] = e.pts[-1]
        E.append(f); ends.append(n)
    g = S.Edge()
    g.a, g.b = ends
    g.pts = [at[ends[0]]] + [p for p in line[1:-1] if min(math.dist(p, at[n]) for n in ends) > 3] + [at[ends[1]]]
    g.ids = [ends[0]] + [-9500 - no * 20 - k for k in range(len(g.pts) - 2)] + [ends[1]]
    g.name, g.cls, g.one, g.nf, g.nb, g.ring, g.bridge, g.link, g.sett, g.low, g.dead, g.way = name, cls, True, lanes, 0, False, False, False, sett, False, False, {}
    E.append(g)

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
        if e.name == "RUE D'ARCOLE":  # from the quay to the square and on past the cathedral, as nobody can come the other way
            if e.pts[0][1] > e.pts[-1][1]: e.a, e.b, e.pts, e.ids = e.b, e.a, e.pts[::-1], e.ids[::-1]
            e.one, e.nf, e.nb = True, 1, 0
    E = S.stumps(S.join(E, at), at, log)
    for b in BRIDGES: add_bridge(E, at, *b)
    add_voie(E, at)
    for k, r in enumerate(LOST): add_road(E, at, *r, k)
    # Two streets come to the Place des Vosges through a passage under its pavilions, where nobody drives: they end before it.
    for name, back in (("RUE DE BEARN", 8.5), ("RUE DE BIRAGUE", 5.5)):
        for e in [e for e in E if e.name == name and min(math.dist(q, (2095, -350)) for q in (e.pts[0], e.pts[-1])) < 100]:
            if sum(map(math.dist, e.pts, e.pts[1:])) < 20: E.remove(e); continue
            k = 0 if math.dist(e.pts[0], (2095, -350)) < math.dist(e.pts[-1], (2095, -350)) else -1
            a, b = e.pts[k], e.pts[1 if k == 0 else -2]
            assert math.dist(a, b) > back + 5, name
            e.pts[k] = tuple(p + (q - p) * back / math.dist(a, b) for p, q in zip(a, b))
            at[e.a if k == 0 else e.b] = e.pts[k]
    E, J = S.usable(E, at, log)
    for e in E:
        S.widths(e)
        if e.low: e.sw = .5
        if e.name in ("PLACE DU CARROUSEL", "PLACE DE LA CONCORDE", "PLACE DE LA BASTILLE") and e.one and e.nf in (1, 3):  # nobody parks there; the first goes through the gates of the palace, 5.2 m wide
            n, w = len(e.off), 3.2
            e.park, e.hw = 0, 2.3 if n == 1 else n * w / 2 + .35
            e.off = [0] if n == 1 else [round(-e.hw + .35 + w * (i + .5), 2) for i in range(n)]
        if e.ring and e.name == "PLACE CHARLES DE GAULLE": e.hw, e.sw, e.off = 14.0, 9.0, [round(-13.6 + 5.44 * (i + .5), 2) for i in range(5)]  # round the arch without lanes
    seine, canal, lakes = G.water(raw)
    lakes = [q for q in lakes if not any(math.dist(q[0][0][0], (x, z)) < r for x, z, r in DRY)]
    wet = signed(*seine)
    can = signed(*canal, reach=8) if canal[0] else field()
    # A street that is no bridge has ground under it: where the plan lets it reach over the water, the bank does too.
    bank = field()
    for e in E:
        for k in range(1, len(e.pts)):
            a, b = e.pts[k - 1], e.pts[k]
            if e.low or frozenset(e.ids[k - 1:k + 1]) in S.BRIDGED or (e.bridge and len(e.pts) < 3) or min(val(wet, a), val(wet, b), val(can, a), val(can, b)) > 16: continue
            lay(bank, a, b, e.hw, 6)
    ends = Counter(q for e in E for q in (J[e.a], J[e.b]))
    for e in E:
        for q in (e.a, e.b):
            if ends[J[q]] > 2 and not e.low and min(val(wet, at[q]), val(can, at[q])) < 8: lay(bank, at[q], at[q], e.hw, 6)  # nor does a junction hang in the air
    for e in E:  # but where the plan says bridge, the water keeps its way through
        for k in range(1, len(e.pts)):
            a, b = e.pts[k - 1], e.pts[k]
            if e.low or frozenset(e.ids[k - 1:k + 1]) not in S.BRIDGED or math.dist(a, b) < 14 or min(val(wet, ((a[0] + b[0]) / 2, (a[1] + b[1]) / 2)), val(can, ((a[0] + b[0]) / 2, (a[1] + b[1]) / 2))) > 0: continue
            r = e.hw + 9
            i0, i1, j0, j1 = [int(v) for v in (min(a[0], b[0]) - r - X0, max(a[0], b[0]) + r - X0, min(a[1], b[1]) - r - Z0, max(a[1], b[1]) + r - Z0)]
            if i0 < 0 or j0 < 0 or i1 >= NX or j1 >= NZ: continue
            u, v, L2 = (np.arange(i0, i1) + X0 - a[0])[None, :], (np.arange(j0, j1) + Z0 - a[1])[:, None], math.dist(a, b) ** 2
            t, w = (u * (b[0] - a[0]) + v * (b[1] - a[1])) / L2, np.abs(u * (b[1] - a[1]) - v * (b[0] - a[0])) / math.sqrt(L2)
            bank[j0:j1, i0:i1][(t > .22) & (t < .78) & (w < r)] = G.BIG
    low = [q for q in VOIE if -1112 < q[0] < 2036]
    way = field()
    shore = field()
    for a, b in zip(low, low[1:]):
        lay(way, a, b, 4.6, 6)  # the riverside road and what stands beside it
        l = math.dist(a, b)
        u, v = (b[1] - a[1]) / l * 4.5, (a[0] - b[0]) / l * 4.5  # towards the land: no water between the road and the wall
        lay(shore, (a[0] + u, a[1] + v), (b[0] + u, b[1] + v), 4.6, 6)
    np.maximum(wet, np.minimum(2.6 - bank, 6), out=wet)
    np.maximum(can, np.minimum(2.6 - bank, 6), out=can)
    np.maximum(wet, -way, out=wet)
    np.maximum(wet, -shore, out=wet)
    del bank, shore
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
    np.minimum(U, way, out=U)
    rock = field()
    for a, b, r in SOLID: lay(rock, a, b, r, 6)
    np.maximum(U, -rock, out=U)
    np.maximum(wet, -rock, out=wet)
    del way, rock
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
    # nor on an island in the middle of a square: ground with nothing but streets called after the square around it. The strip in the middle of an
    # avenue is such an island too, with one and the same street all round. And nothing stands between the first street along the Seine and the water.
    near = defaultdict(list)
    for e in E:
        for a, b in zip(e.pts, e.pts[1:]):
            for q in along((a, b), 8): near[int(q[0] // 24), int(q[1] // 24)].append((q, e))
    def off(q, e):  # metres from the edge of the roadway
        d = 1e9
        for a, b in zip(e.pts, e.pts[1:]):
            t = max(0, min(1, ((q[0] - a[0]) * (b[0] - a[0]) + (q[1] - a[1]) * (b[1] - a[1])) / max(1e-6, (b[0] - a[0]) ** 2 + (b[1] - a[1]) ** 2)))
            d = min(d, math.hypot(a[0] + (b[0] - a[0]) * t - q[0], a[1] + (b[1] - a[1]) * t - q[1]))
        return d - e.hw
    isles, strips, shore = [], [], 0
    for p, a in pads:
        if a < 250: continue
        n, hit, wetside = 0, 0, []
        by = Counter()
        for q in along(p + p[:1], 4):
            i, j = int(q[0] // 24), int(q[1] // 24)
            best = min(((math.dist(q, w) - e.hw, e.name or "") for u in (-1, 0, 1) for v in (-1, 0, 1) for w, e in near[i + u, j + v]), default=(9, ""))
            n += 1
            hit += best[1].startswith(("PLACE ", "ROND-POINT ", "CARREFOUR ", "PORTE "))
            by[best[1]] += best[1] != ""
            if val(wet, q) < B.QUAY + 6 and all(off(q, e) > .8 for e in {id(e): e for u in (-1, 0, 1) for v in (-1, 0, 1) for w, e in near[i + u, j + v]}.values()):
                wetside.append(q)  # the edge of the quay, not a kerb across a narrow road from it
        c = (round(sum(q[0] for q in p) / len(p)), round(sum(q[1] for q in p) / len(p)), round(a))
        if a < 6000 and hit > .72 * n: loops.append(p); isles.append(c)
        elif by and by.most_common(1)[0][1] > (.74 if a / (n * 4) < 20 else .84) * n and (a / (n * 4) < 7 or by.most_common(1)[0][0].startswith(("AV ", "BD ", "COURS ", "PLACE ", "QUAI ", "VOIE "))): loops.append(p); strips.append((by.most_common(1)[0][0],) + c)
        elif any(S.inside(p, *q) for q in BARE): loops.append(p)
        elif len(wetside) > 6:
            x0, x1, z0, z1 = (int(f(q[k] for q in p) - o) + d for k, o in ((0, X0), (1, Z0)) for f, d in ((min, -1), (max, 2)))
            x0, z0, x1, z1 = max(x0, 0), max(z0, 0), min(x1, NX), min(z1, NZ)
            im, by_ = (Image.new("1", (x1 - x0, z1 - z0)) for _ in range(2))
            ImageDraw.Draw(im).polygon([(q[0] - X0 - x0, q[1] - Z0 - z0) for q in p], fill=1)
            for h, b in pads:  # a pavement right round an island has the streets and houses of the island in its hole
                if b < 0 and S.inside(p, *h[0]): ImageDraw.Draw(im).polygon([(q[0] - X0 - x0, q[1] - Z0 - z0) for q in h], fill=0)
            for h, b in pads:  # a pavement right round an island has the streets and houses of the island in its hole
                if b < 0 and S.inside(p, *h[0]): ImageDraw.Draw(im).polygon([(q[0] - X0 - x0, q[1] - Z0 - z0) for q in h], fill=0)
            for q in wetside: ImageDraw.Draw(by_).ellipse([q[0] - X0 - x0 - 64, q[1] - Z0 - z0 - 64, q[0] - X0 - x0 + 64, q[1] - Z0 - z0 + 64], fill=1)
            cut = np.array(im) & np.array(by_)
            Fb[z0:z1, x0:x1][cut] = np.minimum(Fb[z0:z1, x0:x1][cut], -1)
            shore += 1
    if os.environ.get("ISLES"): say("in squares", isles); say("in avenues", strips)
    say(len(isles), "islands in squares,", len(strips), "strips in avenues,", shore, "pavements by the water")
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
            if any(S.inside(r, *c) for r in loops) and (a < 25000 or any(S.inside(r, *p[k]) for r in loops for k in range(0, len(p), 9))): continue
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
