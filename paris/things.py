#!/usr/bin/env python3
"""Turns the survey of the city of Paris into things.inc: where its street trees, benches, bins, kiosks and so on stand.

  python3 things.py RAW_DIR LOOK_DIR [things.inc]

RAW_DIR holds the csv exports of opendata.paris.fr (les-arbres, plan-de-voirie-mobiliers-urbains-*, kiosques-de-presse, sanisettesparis, bornes-dappel-taxi),
(c) Ville de Paris, Open Database License 1.0. LOOK_DIR holds state_gardens.csv and objects.csv: trees of the state gardens and fountains from
OpenStreetMap, (c) OpenStreetMap contributors, same licence. The result carries that licence; the rest of the game is not touched by it.
Runs next to pack.py, whose coder it uses.
"""
import csv, json, math, os, re, statistics, sys, collections
sys.dont_write_bytecode = True
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from pack import Coder, text
csv.field_size_limit(10 ** 9)
KX, KZ = 73388, 111207
def P(lon, lat): return ((lon - 2.3370) * KX, (48.8525 - lat) * KZ)
X, Z, STEP = 5110, 4406, .25
def inside(p): return abs(p[0]) < X and abs(p[1]) < Z
def rows(f): return csv.DictReader(open(f, encoding="utf-8-sig", errors="replace"), delimiter=";")

# 0 plane 1 chestnut 2 lime 3 maple and others with a round head 4 light, feathery 5 small, of the fruit trees 6 like a column 7 conifer
KIND = {"Platanus": 0, "Aesculus": 1, "Tilia": 2, "Acer": 3, "Quercus": 3, "Fagus": 3, "Celtis": 3, "Ulmus": 3, "Zelkova": 3, "Liquidambar": 3, "Liriodendron": 3, "Paulownia": 1, "Catalpa": 1, "Juglans": 1,
        "Styphnolobium": 4, "Sophora": 4, "Robinia": 4, "Gleditsia": 4, "Fraxinus": 4, "Ailanthus": 4, "Betula": 4, "Koelreuteria": 4, "Pterocarya": 4, "Toona": 4, "Alnus": 2, "Corylus": 2, "Ostrya": 2, "Carpinus": 2,
        "Prunus": 5, "Malus": 5, "Pyrus": 5, "Crataegus": 5, "Sorbus": 5, "Magnolia": 5, "Cercis": 5, "Lagerstroemia": 5, "Amelanchier": 5, "Cornus": 5, "Parrotia": 5, "Ligustrum": 5, "Morus": 5,
        "Pinus": 7, "Cedrus": 7, "Taxus": 7, "Cupressus": 7, "Chamaecyparis": 7, "Picea": 7, "Abies": 7, "Thuja": 7, "Sequoiadendron": 7, "Metasequoia": 7, "Juniperus": 7, "Cryptomeria": 7}
TYPICAL = [13, 12, 10, 9, 10, 5, 14, 11]
LATER = ("MARTIN LUTHER KING", "EOLE", "TRUILLOT", "ROSA LUXEMBURG", "FOLIE TITON", "CHARLES TRENET")  # laid out after 2002

def trees(raw, look):
    out, young, tall = [], [], collections.defaultdict(list)
    lost = collections.Counter()
    for d in rows(raw + "/les-arbres"):
        try: lat, lon = map(float, d["geo_point_2d"].split(","))
        except ValueError: continue
        p = P(lon, lat)
        if not inside(p): lost["outside"] += 1; continue
        where, adr = d["domanialite"], d["adresse"].upper()
        if where in ("DASCO", "DJS", "DFPE", "DAC", "DASES", "PERIPHERIQUE", ""): lost["schools, sport"] += 1; continue
        if any(k in adr for k in LATER) or ("CATALOGNE" in adr and where == "Jardin"): lost["after 2002"] += 1; continue
        k = KIND.get(d["genre"], 3)
        v = (d["varieteoucultivar"] + " " + d["espece"]).lower()
        if re.search("fastigiat|columnar|italica|pyramid", v) and k != 7: k = 6
        h, c = float(d["hauteurenm"] or 0), float(d["circonferenceencm"] or 0)
        if h > 35 or h < 2 and c >= 60 or h < 1 or c > 0 and h / (c / 314) > 120 and h > 12: h = 0
        t = [p, k, h, adr if where == "Alignement" else ""]
        if where == "Alignement" and 0 < c < 40: young.append(t)
        elif where == "Alignement" and h: tall[adr].append(h)
        out.append(t)
    for t in young:  # planted since: what stood there was as tall as its neighbours
        if len(tall[t[3]]) >= 4: t[2] = statistics.median(tall[t[3]])
        elif t[2] < 6: t[2] = 6 if t[1] == 5 else 8
    for t in out:
        if not t[2]: t[2] = TYPICAL[t[1]]
    # the gardens of the state are not in the city's list
    line, wood = collections.defaultdict(list), collections.defaultdict(list)
    for d in csv.DictReader(open(look + "/state_gardens.csv", encoding="utf-8-sig")):
        g = d["garden"]
        if "Invalides" in g: continue
        p = P(float(d["lon"]), float(d["lat"]))
        if d["kind"] == "tree":
            if "Tuileries" in g and 1176 <= int(d["seq"]) <= 1267: continue
            out.append([p, 1 if "Plantes" not in g else 0, 12 if "Royal" not in g else 9, ""])
        elif "row" in d["kind"]: line[(g, d["source"], d["note"])].append((int(d["seq"]), p))
        else: wood[(g, d["source"], d["note"])].append((int(d["seq"]), p))
    for (g, *_), r in line.items():
        if "Royal" in g: continue
        r = [p for _, p in sorted(r)]
        for a, b in zip(r, r[1:]):
            l = math.dist(a, b)
            if l > 160: continue
            for i in range(max(1, round(l / 5))): f = i / max(1, round(l / 5)); out.append([(a[0] + (b[0] - a[0]) * f, a[1] + (b[1] - a[1]) * f), 1, 11, ""])
    for (g, *_), r in wood.items():  # planted in fives, five and a half metres apart
        r = [p for _, p in sorted(r)]
        if len(r) < 3: continue
        x0, x1, z0, z1 = min(p[0] for p in r), max(p[0] for p in r), min(p[1] for p in r), max(p[1] for p in r)
        n = 0
        for j in range(int((z1 - z0) / 4.8) + 1):
            for i in range(int((x1 - x0) / 5.6) + 2):
                q = (x0 + (i + j % 2 * .5) * 5.6, z0 + j * 4.8)
                odd = False
                for a, b in zip(r, r[1:] + r[:1]):
                    if (a[1] > q[1]) != (b[1] > q[1]) and q[0] < a[0] + (b[0] - a[0]) * (q[1] - a[1]) / (b[1] - a[1]): odd = not odd
                if odd: out.append([q, [1, 1, 2, 1, 0, 1, 3][(i * 5 + j * 3) % 7], 11 + (i * 7 + j * 5) % 4, ""]); n += 1
        if n: print(g, len(r), "corners,", n, "trees")
    cell, keep = {}, []
    for t in out:  # none closer than a metre and a half to another
        if not inside(t[0]): continue
        i, j = int(t[0][0] // 1.5), int(t[0][1] // 1.5)
        if any(math.dist(t[0], q) < 1.5 for a in (-1, 0, 1) for b in (-1, 0, 1) for q in cell.get((i + a, j + b), ())): lost["double"] += 1; continue
        cell.setdefault((i, j), []).append(t[0]); keep.append(t)
    print(len(keep), "trees; left out:", dict(lost), "; kinds", sorted(collections.Counter(t[1] for t in keep).items()))
    return [(t[0], t[1], min(7, max(0, round((t[2] - 4) / 3)))) for t in keep]  # heights 4, 7, 10 ... 25

def order(pts):  # so that rows are followed: always to the one that best goes on as the last step went
    q = [(round(x / STEP), round(z / STEP)) for x, z in pts]
    G = 60  # 15 m
    cell = collections.defaultdict(set)
    for i, (x, z) in enumerate(q): cell[x // G, z // G].add(i)
    left, cur, step, out = set(range(len(q))), None, (0, 0), []
    start = sorted(range(len(q)), key=lambda i: (q[i][0] // 800, q[i][1] if (q[i][0] // 800) % 2 else -q[i][1]))
    s = 0
    while left:
        best = None
        if cur:
            for r in (1, 3):
                cx, cz = cur[0] // G, cur[1] // G
                ex, ez = cur[0] + step[0], cur[1] + step[1]
                for a in range(-r, r + 1):
                    for b in range(-r, r + 1):
                        for i in cell.get((cx + a, cz + b), ()):
                            d = abs(q[i][0] - ex) + abs(q[i][1] - ez) + .3 * (abs(q[i][0] - cur[0]) + abs(q[i][1] - cur[1]))
                            if best is None or d < best[0]: best = (d, i)
                if best: break
        if best is None:
            while start[s] not in left: s += 1
            best = (0, start[s])
        i = best[1]
        left.discard(i); cell[q[i][0] // G, q[i][1] // G].discard(i)
        if cur: step = (q[i][0] - cur[0], q[i][1] - cur[1])
        if abs(step[0]) + abs(step[1]) > 160: step = (0, 0)
        cur = q[i]; out.append(i)
    return out, q

def write(c, ctx, pts):  # returns the order they went in; the reader does the same sums
    o, q = order(pts)
    c.num(0, len(o))
    x = z = dx = dz = 0
    for i in o:
        ex, ez = q[i][0] - x, q[i][1] - z
        c.sig(ctx, ex - dx); c.sig(ctx + 1, ez - dz)
        dx, dz = (ex, ez) if abs(ex) + abs(ez) <= 160 else (0, 0)
        x, z = q[i]
        yield i

def furniture(raw, look):
    F = {k: [] for k in ("double", "single", "bin", "column", "kiosk", "toilet", "wallace", "taxi")}
    sticks = []
    for d in rows(raw + "/plan-de-voirie-mobiliers-urbains-jardinieres-bancs-corbeilles-de-rue"):
        g = json.loads(d["geo_shape"])
        if g["type"] != "LineString": continue
        p = [P(*k[:2]) for k in g["coordinates"]]
        if not inside(p[0]): continue
        if len(p) == 73 and math.dist(p[0], p[-1]) < .02:
            w = max(k[0] for k in p) - min(k[0] for k in p)
            if abs(w - .72) < .03: F["bin"].append((sum(k[0] for k in p[:-1]) / 72, sum(k[1] for k in p[:-1]) / 72))
        elif len(p) == 2 and 2.05 < math.dist(*p) < 2.45:
            (a, b), (e, f) = p
            sticks.append(((a + e) / 2, (b + f) / 2, math.atan2(f - b, e - a) % math.pi))
    cell = collections.defaultdict(list)
    for i, s in enumerate(sticks): cell[int(s[0] // 1), int(s[1] // 1)].append(i)
    used = set()
    for i, (x, z, a) in enumerate(sticks):
        if i in used: continue
        grp, todo = [i], [i]
        used.add(i)
        while todo:
            j = todo.pop()
            for u in (-1, 0, 1):
                for v in (-1, 0, 1):
                    for k in cell.get((int(sticks[j][0] // 1) + u, int(sticks[j][1] // 1) + v), ()):
                        t = sticks[k]
                        da = abs((t[2] - a + math.pi / 2) % math.pi - math.pi / 2)
                        if k in used or da > .06 or math.hypot(t[0] - x, t[1] - z) > .95 or abs((t[0] - x) * math.cos(a) + (t[1] - z) * math.sin(a)) > .2: continue
                        used.add(k); grp.append(k); todo.append(k)
        off = [-(sticks[k][0] - x) * math.sin(a) + (sticks[k][1] - z) * math.cos(a) for k in grp]
        w = max(off) - min(off)
        m = (sum(sticks[k][0] for k in grp) / len(grp), sum(sticks[k][1] for k in grp) / len(grp), a)
        if len(grp) >= 4 and .62 < w < .95: F["double"].append(m)
        elif len(grp) in (3, 4) and .32 < w < .62: F["single"].append(m)
    for d in rows(raw + "/plan-de-voirie-mobiliers-urbains-kiosques-toilettes-publiques-panneaux-publicita"):
        g = json.loads(d["geo_shape"])
        if g["type"] != "LineString": continue
        p = [P(*k[:2]) for k in g["coordinates"]]
        if len(p) != 73 or not inside(p[0]): continue
        w = max(k[0] for k in p) - min(k[0] for k in p)
        if abs(w - 1.6) < .03: F["column"].append((sum(k[0] for k in p[:-1]) / 72, sum(k[1] for k in p[:-1]) / 72))
    def points(f, to, keep=lambda d: True):
        for d in rows(raw + "/" + f):
            if not keep(d) or not d["geo_point_2d"]: continue
            lat, lon = map(float, d["geo_point_2d"].split(","))
            if inside(P(lon, lat)): F[to].append(P(lon, lat))
    points("kiosques-de-presse", "kiosk"); points("sanisettesparis", "toilet", lambda d: "anisette" in d["type"]); points("bornes-dappel-taxi", "taxi")
    for d in csv.DictReader(open(look + "/../city2002/objects.csv", encoding="utf-8-sig")):
        if d["kind"] == "Wallace fountain":
            p = P(float(d["lon"]), float(d["lat"]))
            if inside(p): F["wallace"].append(p)
    for k in F:  # no two of a kind on one spot
        far = []
        c_ = collections.defaultdict(list)
        lim = {"bin": 6, "kiosk": 5, "column": 5, "toilet": 6}.get(k, 1)
        for p in F[k]:
            i, j = int(p[0] // lim), int(p[1] // lim)
            if any(math.dist(p[:2], q[:2]) < lim for a in (-1, 0, 1) for b in (-1, 0, 1) for q in c_.get((i + a, j + b), ())): continue
            c_[i, j].append(p); far.append(p)
        print("%-8s %6d of %d" % (k, len(far), len(F[k])))
        F[k] = far
    return F

def main(raw, look, dst):
    c = Coder()
    T = trees(raw, look)
    kind = high = 0
    for i in write(c, 1, [t[0] for t in T]):
        c.num(10 + kind, T[i][1]); kind = T[i][1]
        c.num(20 + high, T[i][2]); high = T[i][2]
    F = furniture(raw, look)
    for n, k in enumerate(F):
        for i in write(c, 30 + n * 2, [p[:2] for p in F[k]]):
            if k in ("double", "single"): c.num(50, round(F[k][i][2] / math.pi * 32) % 32)
    data = c.end()
    s = text(data)
    with open(dst, "w") as f:
        f.write("// What stands in the streets of Paris, packed by things.py. Trees, benches, bins, columns, kiosks, toilets and taxi ranks: (c) Ville de Paris,\n"
                "// opendata.paris.fr; trees of the state gardens and fountains: (c) OpenStreetMap contributors. Open Database License 1.0, and so is this table.\n"
                "static const char PARIS_THINGS[] =\n")
        for i in range(0, len(s), 150): f.write('"' + s[i:i + 150] + '"\n')
        f.write(";\n")
    print(len(data), "bytes,", os.path.getsize(dst), "as text")

if __name__ == "__main__": main(sys.argv[1], sys.argv[2], sys.argv[3] if len(sys.argv) > 3 else "things.inc")
