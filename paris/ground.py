# Land, water and heights: polygons and distance fields on a grid of one metre, from which pavements and building lines are drawn. Used by pack.py.
import json, math, os
from collections import defaultdict
import numpy as np
import streets as S

X0, X1, Z0, Z1 = S.X0, S.X1, S.Z0, S.Z1
NX, NZ = X1 - X0 + 1, Z1 - Z0 + 1
BIG = 60.0

def rings(e):  # the closed outlines of a way or a relation: (outer, inner)
    if e["type"] == "way":
        g = e.get("geometry") or []
        p = [S.P(q["lon"], q["lat"]) for q in g if q]
        return ([p[:-1]] if len(p) > 3 and p[0] == p[-1] else []), []
    out = {"outer": [], "inner": []}
    for role in out:
        parts = [[S.P(q["lon"], q["lat"]) for q in m["geometry"] if q] for m in e.get("members", []) if m["type"] == "way" and (m.get("role") or "outer") == role and m.get("geometry")]
        while parts:
            r = parts.pop()
            again = True
            while r[0] != r[-1] and again:
                again = False
                for i, q in enumerate(parts):
                    if q[0] == r[-1]: r = r + q[1:]
                    elif q[-1] == r[-1]: r = r + q[::-1][1:]
                    elif q[-1] == r[0]: r = q + r[1:]
                    elif q[0] == r[0]: r = q[::-1] + r[1:]
                    else: continue
                    parts.pop(i); again = True
                    break
            if len(r) > 3: out[role].append(r[:-1] if r[0] == r[-1] else r)
    return out["outer"], out["inner"]

def mask(outer, inner=()):  # 1 inside, on the points of the grid. Row by row between the exact crossings: rounded corners would leave teeth along the shores
    m = np.zeros((NZ, NX), bool)
    for rs, v in ((outer, True), (inner, False)):
        for r in rs:
            row = defaultdict(list)
            for (ax, az), (bx, bz) in zip(r, r[1:] + r[:1]):
                if az == bz: continue
                if az > bz: ax, az, bx, bz = bx, bz, ax, az
                k = (bx - ax) / (bz - az)
                for q in range(max(0, math.ceil(az - Z0)), min(NZ, math.ceil(bz - Z0))): row[q].append(ax + (q + Z0 - az) * k - X0)
            for q, c in row.items():
                c.sort()
                for a, b in zip(c[::2], c[1::2]):
                    a, b = max(0, math.ceil(a)), min(NX, math.floor(b) + 1)
                    if a < b: m[q, a:b] = v
    return m

def lay(F, a, b, off, reach):  # F = min(F, distance to the segment a b - off), where that is below reach
    r = reach + off
    i0, i1 = max(0, int(math.floor(min(a[0], b[0]) - r - X0))), min(NX, int(math.ceil(max(a[0], b[0]) + r - X0)) + 1)
    j0, j1 = max(0, int(math.floor(min(a[1], b[1]) - r - Z0))), min(NZ, int(math.ceil(max(a[1], b[1]) + r - Z0)) + 1)
    if i0 >= i1 or j0 >= j1: return
    ex, ez = b[0] - a[0], b[1] - a[1]
    L2 = ex * ex + ez * ez
    if L2 > 3600:  # long ones in pieces, their boxes are mostly empty
        n = int(math.sqrt(L2) / 45) + 1
        p = [(a[0] + ex * k / n, a[1] + ez * k / n) for k in range(n + 1)]
        for k in range(n): lay(F, p[k], p[k + 1], off, reach)
        return
    x = (np.arange(i0, i1, dtype=np.float32) + (X0 - a[0]))[None, :]
    z = (np.arange(j0, j1, dtype=np.float32) + (Z0 - a[1]))[:, None]
    t = np.clip((x * ex + z * ez) / max(L2, 1e-6), 0, 1)
    d = np.sqrt((x - t * ex) ** 2 + (z - t * ez) ** 2) - off
    w = F[j0:j1, i0:i1]
    np.minimum(w, d, out=w)

def field(): return np.full((NZ, NX), BIG, np.float32)

def signed(outer, inner=(), reach=16):  # distance to the outline, negative inside
    F = field()
    for r in list(outer) + list(inner):
        for i in range(len(r)): lay(F, r[i - 1], r[i], 0, reach)
    m = mask(outer, inner)
    np.negative(F, out=F, where=m)
    return F

def water(raw):
    seine, canal, lakes = ([], []), ([], []), []
    for e in S.load(raw, "water"):
        t = e.get("tags", {})
        if t.get("natural") != "water": continue
        if t.get("tunnel") == "yes" or (t.get("layer") or "0").startswith("-"): continue
        o, i = rings(e)
        big = lambda r: abs(area(r))
        if t.get("water") == "river" and "Arsenal" not in t.get("name", ""):
            seine[0].extend(o); seine[1].extend(i)
        elif t.get("water") in ("canal", "river", "lock") : canal[0].extend(o); canal[1].extend(i)
        else:
            for r in o:
                if big(r) > 150: lakes.append(([r], [q for q in i if S.inside(r, *q[0])], t.get("name", "")))
    return seine, canal, lakes

def area(p): return sum(p[i - 1][0] * p[i][1] - p[i][0] * p[i - 1][1] for i in range(len(p))) * .5

def heights(raw, wet):
    """Heights of the town in metres above the sea every 100 m, as if there were no river: what lies in or beside the water is filled in from the banks."""
    d = json.load(open(os.path.join(raw, "heights.json")))
    nx, nz = d["nx"], d["nz"]
    z = np.array(d["z"], float).reshape(nz, nx)[::-1]                     # north at the top
    lon0, lat1 = d["lon0"], d["lat0"] + (nz - 1) * 100 / 111210.0
    x_, z_ = S.P(lon0, lat1)
    dx, dz = 100 / 73170.0 * S.KX, 100 / 111210.0 * S.KZ
    bad = np.zeros_like(z, bool)
    for j in range(nz):
        for i in range(nx):
            x, y = x_ + i * dx, z_ + j * dz
            a, b = int(round(x - X0)), int(round(y - Z0))
            if 0 <= a < NX and 0 <= b < NZ and wet[b, a] < 14: bad[j, i] = True
            elif z[j, i] < 29.2 and z[j, i] < np.median(z[max(0, j - 2):j + 3, max(0, i - 2):i + 3]) - 1.5: bad[j, i] = True
    f = z.copy()
    f[bad] = 33.5
    for _ in range(3000):
        p = np.pad(f, 1, mode="edge")
        f[bad] = ((p[:-2, 1:-1] + p[2:, 1:-1] + p[1:-1, :-2] + p[1:-1, 2:]) / 4)[bad]
    # cuttings of railways and pits: a single low point among higher ones is no hill
    p = np.pad(f, 1, mode="edge")
    n = np.stack([p[:-2, 1:-1], p[2:, 1:-1], p[1:-1, :-2], p[1:-1, 2:]])
    lo, hi = np.sort(n, 0)[1], np.sort(n, 0)[2]
    f = np.where(f < lo - 3.5, (lo + f) / 2, np.where(f > hi + 5, (hi + f) / 2, f))
    for _ in range(1):
        p = np.pad(f, 1, mode="edge")
        s = (p[:-2, 1:-1] + p[2:, 1:-1] + p[1:-1, :-2] + p[1:-1, 2:]) / 4
        f = f * .72 + s * .28
    return f, x_, z_, dx, dz
