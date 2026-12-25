# Pavements, squares, quays and building lines, drawn from the widths of the real streets. Used by pack.py.
import math, os
import numpy as np
import contourpy
import streets as S, ground as G
from ground import X0, Z0, NX, NZ, BIG, lay, field, signed, rings, area

QUAY = 10.0      # how wide the lower quay along the Seine is, where the street leaves room for it
KERB_FOOT = 2.3  # half width of a street for walkers

def thin(p, tol):  # Douglas-Peucker on a closed line
    n = len(p)
    if n < 5: return p
    P = np.asarray(p, float)
    i0 = 0
    i1 = int(np.argmax(((P - P[0]) ** 2).sum(1)))
    keep = np.zeros(n, bool); keep[[i0, i1]] = True
    todo = [(i0, i1), (i1, n)]
    Q = np.vstack([P, P[:1]])
    while todo:
        a, b = todo.pop()
        if b - a < 2: continue
        A, B = Q[a], Q[b]
        d = B - A; L = math.hypot(*d)
        R = Q[a + 1:b] - A
        h = np.abs(R[:, 0] * d[1] - R[:, 1] * d[0]) / L if L > 1e-9 else np.hypot(R[:, 0], R[:, 1])
        k = int(np.argmax(h))
        if h[k] > tol:
            keep[a + 1 + k] = True
            todo += [(a, a + 1 + k), (a + 1 + k, b)]
    return [tuple(q) for q in P[keep]]

def thin_open(p, tol):  # the same for a line with two ends
    if len(p) < 3: return list(p)
    a, b = p[0], p[-1]
    dx, dz = b[0] - a[0], b[1] - a[1]
    L = math.hypot(dx, dz)
    h = [abs((q[0] - a[0]) * dz - (q[1] - a[1]) * dx) / L if L > .01 else math.dist(q, a) for q in p]
    k = max(range(len(p)), key=lambda i: h[i])
    if h[k] <= tol: return [a, b]
    return thin_open(p[:k + 1], tol)[:-1] + thin_open(p[k:], tol)

def sharpen(p, most=2.2):  # the grid cuts corners by up to a metre: puts them back where the long sides meet
    again = True
    while again and len(p) > 3:
        again = False
        for i in range(len(p)):
            a, b, c, d = p[i - 1], p[i], p[(i + 1) % len(p)], p[(i + 2) % len(p)]
            s, l0, l1 = math.dist(b, c), math.dist(a, b), math.dist(c, d)
            if s > most or l0 < s * 1.6 or l1 < s * 1.6: continue
            u, v = (b[0] - a[0], b[1] - a[1]), (d[0] - c[0], d[1] - c[1])
            cr = u[0] * v[1] - u[1] * v[0]
            if abs(cr) < .3 * l0 * l1 or u[0] * v[0] + u[1] * v[1] < -.62 * l0 * l1: continue  # a narrow tip stays blunt
            t = ((c[0] - a[0]) * v[1] - (c[1] - a[1]) * v[0]) / cr
            x = (a[0] + u[0] * t, a[1] + u[1] * t)
            if math.dist(x, b) > 2.4 or math.dist(x, c) > 2.4 or t < .3: continue
            p = [q for k, q in enumerate(p) if k != (i + 1) % len(p)]
            p[p.index(b)] = x
            again = True
            break
    return p

def outlines(F, tol, least=0.0, sharp=True):
    """Closed lines round the places where F > 0: [(points, area)], area > 0 for outer lines and < 0 for holes."""
    o = []
    F[0, :] = F[-1, :] = -1; F[:, 0] = F[:, -1] = -1
    step = 2048
    gen = contourpy.contour_generator(z=F, name="serial", line_type=contourpy.LineType.Separate)
    for l in gen.lines(0.0):
        if len(l) < 5 or abs(l[0][0] - l[-1][0]) + abs(l[0][1] - l[-1][1]) > 1e-6: continue
        p = [(x + X0, z + Z0) for x, z in l[:-1]]
        a = area(p)
        if abs(a) < least: continue
        # is the inside of the line land?
        q = thin(p, tol)
        if len(q) < 3: continue
        if sharp: q = sharpen(q)
        o.append((q, a))
    return o

def green(raw):
    parks, rail, lawns = [], [], []
    for e in S.load(raw, "green"):
        t = e.get("tags", {})
        o, i = rings(e)
        k = t.get("leisure") or t.get("landuse")
        for r in o:
            a = abs(area(r))
            holes = [q for q in i if S.inside(r, *q[0])]
            if k in ("park", "garden") and a > 250: parks.append((r, holes, S.clean(t.get("name", "")), 0))
            elif k == "cemetery" and a > 400: parks.append((r, holes, S.clean(t.get("name", "")), 1))
            elif k == "railway" and a > 1500: rail.append((r, holes))
            elif k in ("grass", "forest") and a > 45: lawns.append((r, holes, k == "forest"))
    return parks, rail, lawns
