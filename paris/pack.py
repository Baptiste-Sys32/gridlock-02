#!/usr/bin/env python3
"""Turns the real street plan of Paris into data.inc, the table the game is built with.

  python3 pack.py RAW_DIR [data.inc]

RAW_DIR holds answers of the OpenStreetMap Overpass service (streets, junctions, water, green, places: *.json) and heights.json (heights of the
ground every 100 m from the French mapping agency IGN, RGE ALTI, Licence Ouverte 2.0). Needs numpy, contourpy and Pillow.
The table is a database derived from OpenStreetMap: (c) OpenStreetMap contributors, available under the Open Database License 1.0,
https://www.openstreetmap.org/copyright. The rest of the game is not touched by that licence.
"""
import math, os, sys
import numpy as np
sys.dont_write_bytecode = True
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import streets as S, layout as L, blocks as B
from ground import area

DIG = "0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ.-:+=^!/*#&<>()[]{}@%$~"
assert len(set(DIG)) == 85

class Coder:  # adaptive binary range coder, bytes through a tree of 255 probabilities for each kind of byte
    def __init__(self): self.low, self.rng, self.cache, self.n, self.out, self.p = 0, 0xFFFFFFFF, 0, 1, bytearray(), {}
    def shift(self):
        if self.low < 0xFF000000 or self.low >= 1 << 32:
            c = self.cache
            while self.n:
                self.out.append((c + (self.low >> 32)) & 255); c = 255; self.n -= 1
            self.cache = (self.low >> 24) & 255
        self.n += 1
        self.low = (self.low & 0x00FFFFFF) << 8
    def byte(self, ctx, b):
        t = self.p.setdefault(ctx, [2048] * 256)
        m = 1
        for i in range(7, -1, -1):
            bit = b >> i & 1
            bound = (self.rng >> 12) * t[m]
            if bit: self.low += bound; self.rng -= bound; t[m] -= t[m] >> 5
            else: self.rng = bound; t[m] += (4096 - t[m]) >> 5
            while self.rng < 1 << 24: self.rng = self.rng << 8 & 0xFFFFFFFF; self.shift()
            m = m * 2 + bit
    def num(self, ctx, v):  # 0, 1, 2 ... in groups of seven bits
        k = 0
        while v > 127: self.byte(ctx * 2 + min(k, 1), v & 127 | 128); v >>= 7; k += 1
        self.byte(ctx * 2 + min(k, 1), v)
    def sig(self, ctx, v): self.num(ctx, v * 2 if v >= 0 else -v * 2 - 1)
    def end(self):
        for _ in range(5): self.shift()
        return bytes(self.out)

def text(b):  # four bytes in five characters
    b += b"\0" * (-len(b) % 4)
    o = []
    for i in range(0, len(b), 4):
        v = int.from_bytes(b[i:i + 4], "big")
        o.append("".join(DIG[v // 85 ** k % 85] for k in (4, 3, 2, 1, 0)))
    return "".join(o)

def keyhole(outer, holes):  # one closed line for an area with holes: a slit leads to each of them
    r = list(outer)
    if area(r) < 0: r.reverse()
    for h in sorted(holes, key=lambda h: min(p[0] for p in h)):
        h = list(h)
        if area(h) > 0: h.reverse()
        k = min(range(len(h)), key=lambda i: h[i][0])
        def free(a, b):
            for q in (r, h):
                for i in range(len(q)):
                    c, d = q[i - 1], q[i]
                    if a in (c, d) or b in (c, d): continue
                    o = lambda p, q, s: (q[0] - p[0]) * (s[1] - p[1]) - (q[1] - p[1]) * (s[0] - p[0])
                    if o(a, b, c) * o(a, b, d) < 0 and o(c, d, a) * o(c, d, b) < 0: return False
            return True
        for j in sorted(range(len(r)), key=lambda j: math.dist(r[j], h[k])):
            if free(r[j], h[k]): break
        r = r[:j + 1] + h[k:] + h[:k + 1] + r[j:]
    return r

def group(loops):  # [(points, area)] -> [(outer, holes)]
    out = [(p, a, []) for p, a in loops if a > 0]
    for p, a in loops:
        if a >= 0: continue
        best = min((o for o in out if o[1] > -a and S.inside(o[0], *p[0])), key=lambda o: o[1], default=None)
        if best: best[2].append(p)
    return [(p, h) for p, a, h in out]

def main(raw, dst):
    D = L.build(raw)
    E, J, at = D["E"], D["J"], D["at"]
    c = Coder()
    q = lambda v: int(round(v * 10))
    pen = [0, 0]
    def poly(ctx, p, closed=True):
        P = [(q(x), q(z)) for x, z in p]
        o = [P[0]]
        for a in P[1:]:
            if a != o[-1]: o.append(a)
        if closed and len(o) > 1 and o[0] == o[-1]: o.pop()
        c.num(ctx + 1, len(o))
        for i, (x, z) in enumerate(o):
            k = ctx + (2 if i == 0 else 3)
            c.sig(k, x - pen[0]); c.sig(k, z - pen[1])
            pen[0], pen[1] = x, z
        return len(o)
    def order(l, key):  # neighbours follow each other, so that the steps between them are short
        def z(p):
            a, b = int((p[0] + 6000) / 100), int((p[1] + 6000) / 100)
            return sum(((a >> i & 1) << 2 * i) | ((b >> i & 1) << 2 * i + 1) for i in range(8))
        return sorted(l, key=lambda e: z(key(e)))
    size = lambda: len(c.out) + c.n
    log = []
    def done(what, n): log.append((what, n, size() - sum(l[2] for l in log)))

    names = [""]
    idx = {"": 0}
    def name(s):
        if s not in idx: idx[s] = len(names); names.append(s)
        return idx[s]
    # places
    H, x_, z_, dx, dz = D["H"]
    # junctions
    net = [e for e in E if J[e.a] != J[e.b]]
    jid = {}
    mem = {}
    for n in at:
        if n in J: mem.setdefault(J[n], []).append(n)
    js = order(sorted({J[e.a] for e in net} | {J[e.b] for e in net}), lambda j: at[j])
    ring = {J[k] for e in net if e.ring for k in (e.a, e.b)}
    c.num(1, len(js))
    px = pz = 0
    for i, j in enumerate(js):
        jid[j] = i
        m = mem[j]
        x, z = q(sum(at[k][0] for k in m) / len(m)), q(sum(at[k][1] for k in m) / len(m))
        c.sig(2, x - px); c.sig(2, z - pz); px, pz = x, z
        c.num(3, (j in D["signal"]) + 2 * (j in ring))
    done("junctions", len(js))
    # streets
    net.sort(key=lambda e: (jid[J[e.a]], jid[J[e.b]]))
    c.num(1, len(net))
    last = 0
    pts = 0
    for i, e in enumerate(net):
        a, b = jid[J[e.a]], jid[J[e.b]]
        c.num(4, a - last); last = a
        c.sig(5, b - a)
        n = name(e.name)
        c.num(6, n)
        c.num(7, S.CLASS.index(e.cls) + 8 * e.one + 16 * e.ring + 32 * e.bridge + 64 * e.sett)
        c.num(8, e.nf * 8 + e.nb); c.num(9, int(round(e.hw * 20))); c.num(10, int(round(e.sw * 10))); c.num(11, e.park + 4 * e.link)
        pts += poly(20, B.thin_open(e.pts, .12), False)
    done("streets", len(net))
    print(pts, "points of streets")
    # turns that the plan does not allow at junctions of several nodes
    reach = S.within(E, J)
    ins, outs = {}, {}
    for i, e in enumerate(net):
        outs.setdefault(J[e.a], []).append((i, e.a)); ins.setdefault(J[e.b], []).append((i, e.b))
        if not e.one: outs.setdefault(J[e.b], []).append((i, e.b)); ins.setdefault(J[e.a], []).append((i, e.a))
    ban = [(i, k) for j in js if len(mem[j]) > 1 for i, u in ins.get(j, []) for k, v in outs.get(j, []) if i != k and u != v and v not in reach(u)]
    c.num(1, len(ban))
    pi = 0
    for i, k in sorted(ban): c.num(12, i - pi); c.sig(13, k - i); pi = i
    done("turns not allowed", len(ban))
    # streets for walkers, and paths
    W = order([(p, n, 1 if s else 0) for p, n, s in D["walks"]] + [(p, n, 2 + s) for p, n, s in D["paths"]], lambda w: w[0][0])
    c.num(1, len(W))
    for p, n, k in W: c.num(6, name(n)); c.num(14, k); poly(24, B.thin_open(p, .2), False)
    done("walks", len(W))
    # areas: kind, name, outline. Pavements, the river bed, water, quays, building lines, parks, lawns, squares, tracks, lakes
    def areas(kind, l):
        l = order(l, lambda w: w[0][0])
        c.num(1, len(l)); n = 0
        for p, nm, k in l:
            if nm is not None: c.num(6, name(nm))
            c.num(15, k)
            n += poly(28 + 4 * kind, p)
        done(("pavements", "river bed", "water", "quays", "building lines", "covers", "lakes")[kind] + " %d points" % n, len(l))
    areas(0, [(keyhole(p, h), None, 0) for p, h in group(D["pads"])])
    areas(1, [(p, None, a < 0) for p, a in D["trench"]])
    areas(2, [(p, None, a < 0) for p, a in D["river"]])
    areas(3, [(keyhole(p, h), None, 0) for p, h in group(D["quays"])])
    areas(4, [(p, None, a < 0) for p, a in D["fronts"]])
    areas(5, [(keyhole(p, h), None, k) for k, n in enumerate(("parks", "graves", "lawns", "woods", "squares", "tracks")) for p, h in group(D["cover"][n])])
    areas(6, [(B.thin(keyhole(o[0], i), .3), None, 0) for o, i, n in D["lakes"]])
    # parks by name, for the map: the middle and the size
    named = [(p[0], p[2], abs(area(p[0]))) for p in D["parks"] if p[2] and abs(area(p[0])) > 1500]
    c.num(1, len(named))
    for p, n, a in named: c.num(6, name(n)); c.sig(1, q(sum(k[0] for k in p) / len(p))); c.sig(1, q(sum(k[1] for k in p) / len(p))); c.num(1, int(a))
    done("park names", len(named))
    # heights
    c.num(1, H.shape[1]); c.num(1, H.shape[0])
    for v in (x_, z_, dx * 100, dz * 100): c.sig(1, q(v))
    prev = 0
    for j in range(H.shape[0]):
        for i in range(H.shape[1]):
            v = q(H[j, i])
            g = 0 if not i and not j else q(H[j, i - 1]) if not j else q(H[j - 1, i]) if not i else q(H[j, i - 1]) + q(H[j - 1, i]) - q(H[j - 1, i - 1])
            c.sig(16, v - g)
    done("heights", H.size)
    # hospitals and police
    P = []
    for e in S.load(raw, "places"):
        t = e.get("tags", {})
        if t.get("amenity") not in ("hospital", "police") or not t.get("name"): continue
        g = [e] if e["type"] == "node" else e.get("geometry") or [m for r in e.get("members", []) for m in r.get("geometry", [])]
        g = [x for x in g if x]
        if not g: continue
        x, z = S.P(sum(k["lon"] for k in g) / len(g), sum(k["lat"] for k in g) / len(g))
        if S.inside(S.LIMIT, x, z): P.append(((x, z), S.clean(t["name"]), t["amenity"] == "police"))
    c.num(1, len(P))
    for (x, z), n, k in P: c.num(6, name(n)); c.num(17, k); c.sig(1, q(x)); c.sig(1, q(z))
    done("places", len(P))
    b = "\n".join(names).encode("ascii")
    c.num(1, len(b))
    prev = 0
    for x in b: c.byte(200 + prev, x); prev = x
    done("names", len(names))
    data = c.end()
    for l in log: print("%-34s %6d  %7d bytes" % l)
    s = text(data)
    with open(dst, "w") as f:
        f.write("// The street plan of Paris, packed by pack.py. Streets, water, parks and names: (c) OpenStreetMap contributors, Open Database License 1.0\n"
                "// (https://www.openstreetmap.org/copyright). Heights: IGN, RGE ALTI, Licence Ouverte 2.0. This table is available under the Open Database License.\n"
                "static const char PARIS_DATA[] =\n")
        for i in range(0, len(s), 150): f.write('"' + s[i:i + 150] + '"\n')
        f.write(";\n")
    print(len(data), "bytes,", os.path.getsize(dst), "as text")

if __name__ == "__main__": main(sys.argv[1], sys.argv[2] if len(sys.argv) > 2 else os.path.join(os.path.dirname(os.path.abspath(__file__)), "data.inc"))
