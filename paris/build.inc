// ============================================================================
//  PARIS: THE BUILDER
//     Turns the plan into meshes and solids, one tile at a time, in three
//     looks: near (what one walks on, 128 m square), far (the same square from
//     beyond the reach of the near look) and shell (512 m square, for the view
//     over the roofs). All three stand on the same heights.
// ============================================================================
static void moorings(Kit &k, vec2 lo, vec2 hi);  // paris/boats.inc
struct CityKit {
  enum Look { NEAR, FAR, SHELL };
  Kit &k;
  const Look look;
  const bool nr;
  MB m;
  const Paris &P = paris();
  const City &C = city();
  float x0 = 0, z0 = 0, x1 = 0, z1 = 0;
  std::vector<int> dug;  // the openings of the metro that reach into it
  static constexpr float STEP = Paris::STEP;
  CityKit(Kit &kit, Look l) : k(kit), look(l), nr(l == NEAR), m(&kit.mesh) {}

  static Finish asphalt() { return S(0x3c3c3e, M_ASPHALT, .92f); }
  static Finish paint() { return S(0xe4e4de, M_PAINT, .7f); }
  static Finish flags() { return S(0xa39d92, M_SIDEWALK, .88f); }
  static Finish granite(float v = 1) { return S(rgb(0x9a948b) * v, M_STONE, .7f, 0, .9f); }
  static Finish lime(float v = 1) { return S(rgb(0xc9bda2) * v, M_STONE, .82f, 0, .8f); }
  static Finish river() { return S(0x2c3f36, M_RIVER, .2f, 0, .22f); }

  bool mine(vec2 p) const { return p.x >= x0 && p.x < x1 && p.y >= z0 && p.y < z1; }
  vec3 on(vec2 p, float lift = 0) const { return {p.x, P.land(p.x, p.y) + lift, p.y}; }

  // ---- laying things on the land, which is made of flat triangles ----
  struct Shape {
    vec2 p[14];
    int n = 0;
    void put(vec2 v) {
      if (n < 14) p[n++] = v;
    }
  };
  static void clip(const Shape &in, float a, float b, float c, Shape &out) {  // keeps a x + b z >= c
    out.n = 0;
    float d = in.n ? a * in.p[in.n - 1].x + b * in.p[in.n - 1].y - c : 0;
    for (int i = 0; i < in.n; i++) {
      const vec2 u = in.p[(i + in.n - 1) % in.n], v = in.p[i];
      const float e = a * v.x + b * v.y - c;
      if ((d >= 0) != (e >= 0)) out.put(u + (v - u) * (d / (d - e)));
      if (e >= 0) out.put(v);
      d = e;
    }
  }
  void fan(const Shape &s, float lift, vec3 n, const std::function<float(vec2)> *flat_ = nullptr) {
    if (s.n < 3) return;
    float a = 0;
    for (int i = 1; i + 1 < s.n; i++) a += (s.p[i].x - s.p[0].x) * (s.p[i + 1].y - s.p[0].y) - (s.p[i].y - s.p[0].y) * (s.p[i + 1].x - s.p[0].x);
    if (fabsf(a) < .002f) return;
    uint32_t b = 0;
    for (int i = 0; i < s.n; i++) {
      const vec2 p = s.p[i];
      const uint32_t v = m.vert({p.x, flat_ ? (*flat_)(p) : P.land(p.x, p.y) + lift, p.y}, n, p);
      if (!i) b = v;
    }
    for (int i = 1; i + 1 < s.n; i++) m.tri(b, b + i, b + i + 1);
  }
  // A convex outline laid on the land; within: only the part inside this tile.
  void drape(const Shape &s, float lift, bool within) {
    vec2 lo{1e9f, 1e9f}, hi{-1e9f, -1e9f};
    for (int i = 0; i < s.n; i++) lo = {std::min(lo.x, s.p[i].x), std::min(lo.y, s.p[i].y)}, hi = {std::max(hi.x, s.p[i].x), std::max(hi.y, s.p[i].y)};
    if (within) lo = {std::max(lo.x, x0), std::max(lo.y, z0)}, hi = {std::min(hi.x, x1 - .001f), std::min(hi.y, z1 - .001f)};
    const int a0 = (int)floorf((lo.x - Paris::X0) / STEP), a1 = (int)floorf((hi.x - Paris::X0) / STEP), b0 = (int)floorf((lo.y - Paris::Z0) / STEP), b1 = (int)floorf((hi.y - Paris::Z0) / STEP);
    Shape u, v, w;
    for (int b = b0; b <= b1; b++) {
      const float zb = Paris::Z0 + b * STEP;
      clip(s, 0, 1, zb, u), clip(u, 0, -1, -zb - STEP, w);
      if (w.n < 3) continue;
      for (int a = a0; a <= a1; a++) {
        const float xa = Paris::X0 + a * STEP;
        clip(w, 1, 0, xa, u), clip(u, -1, 0, -xa - STEP, v);
        if (v.n < 3) continue;
        for (float sg : {1.f, -1.f}) {  // the two halves of the square
          clip(v, sg, -sg, sg * (xa - zb), u);
          if (u.n < 3) continue;
          float sx, sz;
          P.tilt(xa + STEP * (sg > 0 ? .7f : .3f), zb + STEP * (sg > 0 ? .3f : .7f), &sx, &sz);
          fan(u, lift, norm(vec3{-sx, 1, -sz}));
        }
      }
    }
  }
  void without(const Shape &s, size_t from, float lift) {  // the same, but not over the stairs that lead below the street
    for (size_t i = from; i < dug.size(); i++) {
      const StairMouth &q = gMetro.mouth[dug[i]];
      const vec2 c{(q.x0 + q.x1) * .5f, (q.z0 + q.z1) * .5f};
      const float hx = (q.x1 - q.x0) * .5f, hz = (q.z1 - q.z0) * .5f;
      Shape rest = s;
      for (int k = 0; k < 4 && rest.n > 2; k++) {  // cut off what lies beyond each of its sides, go on with what is left
        const vec2 n = k == 0 ? vec2{q.cs, q.sn} : k == 1 ? vec2{-q.sn, q.cs} : k == 2 ? vec2{-q.cs, -q.sn} : vec2{q.sn, -q.cs};
        const float d = dot(n, c) + (k & 1 ? hz : hx);
        Shape o, in;
        clip(rest, n.x, n.y, d, o), clip(rest, -n.x, -n.y, -d, in);
        if (o.n > 2) without(o, i + 1, lift);
        rest = in;
      }
      return;
    }
    drape(s, lift, true);
  }
  void quadOn(vec2 a, vec2 b, vec2 c, vec2 d, float lift) {
    Shape s;
    s.put(a), s.put(b), s.put(c), s.put(d);
    drape(s, lift, false);
  }
  static std::vector<float> folds(vec2 a, vec2 b) {  // where a line crosses the edges of the triangles, 0 and 1 included
    std::vector<float> t{0};
    const vec2 o{Paris::X0, Paris::Z0}, p = (a - o) * (1 / STEP), q = (b - o) * (1 / STEP);
    auto add = [&](float u, float v) {
      for (float n = floorf(std::min(u, v)) + 1; n < std::max(u, v); n++) t.push_back((n - u) / (v - u));
    };
    add(p.x, q.x), add(p.y, q.y), add(p.x - p.y, q.x - q.y);
    t.push_back(1);
    std::sort(t.begin(), t.end());
    return t;
  }

  // ---- the ground ----
  void sheet() {  // the roads, or seen from afar the whole land with its pattern printed on
    const float sub = nr ? 1.6f : look == FAR ? 3.2f : 6.4f, base = nr ? STEP : look == FAR ? STEP * 2 : STEP * 4, tol = look == FAR ? .07f : .3f;
    m.st = nr ? asphalt() : S(0x808080, M_PLAN, .92f);
    auto patch = [&](float xs, float zs, float w) {
      const vec2 c[4] = {{xs, zs}, {xs, zs + w}, {xs + w, zs + w}, {xs + w, zs}};
      uint32_t v0 = 0;
      for (int i = 0; i < 4; i++) {
        float sx, sz;
        const float y = P.tilt(c[i].x, c[i].y, &sx, &sz);
        const uint32_t v = m.vert({c[i].x, y, c[i].y}, norm(vec3{-sx, 1, -sz}), c[i]);
        if (!i) v0 = v;
      }
      m.tri(v0, v0 + 1, v0 + 2), m.tri(v0, v0 + 2, v0 + 3);  // along the diagonal the heights are split by
    };
    auto plain = [&](float xs, float zs, float w) {  // would one patch do for this square, seen from afar?
      const float a = P.land(xs, zs), b = P.land(xs, zs + w), c = P.land(xs + w, zs + w), d = P.land(xs + w, zs);
      const int n = (int)roundf(w / STEP);
      for (int j = 0; j <= n; j++)
        for (int i = 0; i <= n; i++) {
          const float u = (float)i / n, v = (float)j / n;
          if (fabsf((u > v ? a + (d - a) * u + (c - d) * v : a + (b - a) * v + (c - b) * u) - P.land(xs + u * w, zs + v * w)) > tol) return false;
        }
      return true;
    };
    int z[(16 + 1) * (16 + 1)];
    auto lay = [&](auto &self, float xa, float zb, float cell) -> void {
      const int q = (int)roundf(cell / sub);
      bool wet = false, road = false, one = true;
      for (int j = 0; j <= q; j++)
        for (int i = 0; i <= q; i++) {
          const int c = z[j * (q + 1) + i] = P.zone(xa + i * sub, zb + j * sub);
          wet |= c < Paris::ROAD, road |= c == Paris::ROAD, one &= c == z[0];
        }
      if (nr && one && !road && !wet) return;  // all pavement
      if (wet ? cell > base * 1.5f : cell > STEP * 1.5f && !plain(xa, zb, cell)) {
        for (int k = 0; k < 4; k++) self(self, xa + (k & 1) * cell * .5f, zb + (k >> 1) * cell * .5f, cell * .5f);
      } else if (!wet)
        patch(xa, zb, cell);
      else
        for (int j = 0; j < q; j++)
          for (int i = 0; i < q; i++) {
            const int *c = &z[j * (q + 1) + i];
            if (std::min({c[0], c[1], c[q + 1], c[q + 2]}) >= Paris::ROAD) patch(xa + i * sub, zb + j * sub, sub);
          }
    };
    const float top = nr ? base : base * 2;
    const int n = (int)roundf((x1 - x0) / top);
    for (int b = 0; b < n; b++)
      for (int a = 0; a < n; a++) lay(lay, x0 + a * top, z0 + b * top, top);
  }
  void soft() {  // pavements, parks, quays, ponds
    static const std::function<float(vec2)> no;
    std::vector<int> tiles;
    if (look == SHELL) {
      for (float z = z0 + 64; z < z1; z += City::TILE)
        for (float x = x0 + 64; x < x1; x += City::TILE)
          if (const int t = City::tileOf(x, z); t >= 0) tiles.push_back(t);
    } else if (const int t = City::tileOf(x0 + 64, z0 + 64); t >= 0)
      tiles.push_back(t);
    const Finish sand = S(0xa59882, M_SIDEWALK, .95f, 0, 1), grass = S(0x5c6f35, M_GRASS, .95f), court = S(0x9b958a, M_PAVER, .85f), pond = S(0x33463c, M_RIVER, .2f, 0, .1f);
    for (int t : tiles)
      for (auto &q : C.tri[t]) {
        if (q.kind != 10 && !nr && q.kind != 11) continue;
        Shape s;
        s.put(q.a), s.put(q.b), s.put(q.c);
        if (q.kind == 10 || q.kind == 11) {
          const float cx = (q.a.x + q.b.x + q.c.x) / 3, cz = (q.a.y + q.b.y + q.c.y) / 3, bx = Paris::X0 + (t % City::TX) * City::TILE, bz = Paris::Z0 + (t / City::TX) * City::TILE;
          Shape u;
          clip(s, 1, 0, bx, u), clip(u, -1, 0, -bx - City::TILE, s), clip(s, 0, 1, bz, u), clip(u, 0, -1, -bz - City::TILE, s);
          if (q.kind == 11) {
            m.st = pond;
            const uint32_t v0 = (uint32_t)m.out->v.size();
            const float y = C.lakeY[q.of];
            for (int i = 0; i < s.n; i++) m.vert({s.p[i].x, y, s.p[i].y}, {0, 1, 0}, {99, 0});
            for (int i = 1; i + 1 < s.n; i++) m.tri(v0, v0 + i, v0 + i + 1);
            continue;
          }
          m.st = court;
          const std::function<float(vec2)> y = [w = Paris::bank(P.level(cx, cz))](vec2) { return w; };
          fan(s, 0, {0, 1, 0}, &y);
          continue;
        }
        float lift = CURB;
        switch (q.kind) {
          case -1: m.st = flags(); break;
          case Paris::PARK: m.st = sand, lift += .02f; break;
          case Paris::GRAVES: m.st = sand, lift += .02f; break;
          case Paris::LAWN: case Paris::WOOD: m.st = grass, lift += .05f; break;
          case Paris::SQUARE: m.st = court, lift += .035f; break;
          case Paris::TRACKS: m.st = S(0x6b6259, M_ROCK, .95f), lift += .03f; break;
          case 12: m.st = grass; break;
          case 13: m.st = grass, lift += .02f; break;
        }
        if (nr) without(s, 0, lift);
        else drape(s, lift, true);
      }
    if (nr)
      for (int t : tiles)
        for (auto &e : C.path[t]) {  // a gravel path round a lawn
          const float L = len(e.b - e.a);
          if (L < .05f) continue;
          const vec2 u = (e.b - e.a) * (1 / L), out{u.y, -u.x}, h = (e.a + e.b) * .5f;
          float w = 0;
          for (float v : {3.6f, 2.4f, 1.4f}) {
            bool ok = true;
            for (float f : {-.5f, 0.f, .5f})
              for (float g : {.5f, 1.f}) {
                const vec2 q = h + u * (L * f) + out * (v * g + .8f);
                ok &= P.zone(q.x, q.y) >= 0 && C.green(q.x, q.y);
              }
            if (ok) { w = v; break; }
          }
          if (w <= 0) continue;
          m.st = sand;
          const vec2 a = e.a - u * (w * .45f), b = e.b + u * (w * .45f);
          quadOn(b, a, a + out * w, b + out * w, CURB + .035f);
        }
  }
  void basins() {  // the rim of a pond, up to the level of its water
    for (int i = 0; i < (int)P.lake.size(); i++) {
      const auto &a = P.lake[i];
      if (a.hi.x < x0 || a.lo.x > x1 || a.hi.y < z0 || a.lo.y > z1) continue;
      const float y = C.lakeY[i] + .07f, sg = Paris::size(a.p) > 0 ? 1.f : -1.f;
      std::vector<vec3> run;
      for (size_t j = 0, n = a.p.size(); j < n; j++) {
        const vec2 p = a.p[j], q = a.p[(j + 1) % n], d = q - p;
        const float L = len(d);
        if (L < .05f || !mine((p + q) * .5f)) continue;
        const vec2 out = vec2{d.y, -d.x} * (sg / L * .32f);
        const vec3 A{p.x, y, p.y}, B{q.x, y, q.y}, Ao{p.x + out.x, y, p.y + out.y}, Bo{q.x + out.x, y, q.y + out.y};
        const float lo = std::min(P.land(p.x, p.y), P.land(q.x, q.y)) - .1f;
        auto dn = [](vec3 v, float h) { return vec3{v.x, h, v.z}; };
        m.st = granite();
        if (sg > 0)
          m.quad(B, A, Ao, Bo), m.quad(dn(Bo, lo), dn(Ao, lo), Ao, Bo), m.quad(dn(A, y - .3f), dn(B, y - .3f), B, A);
        else
          m.quad(A, B, Bo, Ao), m.quad(dn(Ao, lo), dn(Bo, lo), Bo, Ao), m.quad(dn(B, y - .3f), dn(A, y - .3f), A, B);
      }
    }
  }
  void kerbs(int t) {
    std::vector<vec3> run;
    int pad = -1;
    auto end = [&] {
      if (run.size() > 1) {
        float L = 0;
        for (size_t i = 1; i < run.size(); i++) L += len(run[i] - run[i - 1]);
        if (L > 4) k.rail(run, SF_CONCRETE, "KERB");
      }
      run.clear();
    };
    for (auto &e : C.kerb[t]) {
      const vec2 d = e.b - e.a;
      const float L = len(d);
      if (L < .02f) continue;
      const vec2 u = d * (1 / L), in{-u.y, u.x}, mid = (e.a + e.b) * .5f;
      if (P.zone(mid.x - in.x * .25f, mid.y - in.y * .25f) != Paris::ROAD) {  // the edge of a quay wall is no kerb
        end();
        continue;
      }
      const auto f = folds(e.a, e.b);
      if (pad != e.pad || run.empty() || len(vec2{run.back().x, run.back().z} - e.a) > .05f || run.size() > 40) end(), run.push_back(on(e.a, CURB));
      pad = e.pad;
      for (size_t i = 1; i < f.size(); i++) {
        if (f[i] - f[i - 1] < 1e-4f) continue;
        const vec2 a = e.a + d * f[i - 1], b = e.a + d * f[i];
        m.st = granite(.95f);
        m.quad(on(b, -.08f), on(a, -.08f), on(a, CURB + .004f), on(b, CURB + .004f));
        m.quad(on(b, CURB + .012f), on(a, CURB + .012f), on(a + in * .26f, CURB + .012f), on(b + in * .26f, CURB + .012f));
        if (C.outer[e.pad]) {  // the pavement in front of the open land
          m.st = flags();
          quadOn(b + in * .26f, a + in * .26f, a + in * 2.8f, b + in * 2.8f, CURB + .012f);
        }
        if (i + 1 == f.size()) run.push_back(on(b, CURB));
      }
    }
    end();
  }
  bool atBridge(vec2 p, float more) const {
    for (auto &b : P.span) {
      const Paris::Street &q = P.street[b.street];
      const vec2 c = q.at((b.s0 + b.s1) * .5f);
      if (fabsf(c.x - p.x) > (b.s1 - b.s0) + 40 || fabsf(c.y - p.y) > (b.s1 - b.s0) + 40) continue;
      for (float s = b.s0; s <= b.s1; s += 2) {
        if (b.low && s > b.s0 + b.d0 + 3 && s < b.s1 - b.d1 - 5) s = b.s1 - b.d1 - 5;  // it crosses the wall at its ends only
        if (len(q.at(s) - p) < q.hw + q.sw + more) return true;
      }
    }
    return false;
  }
  bool opened(vec2 p) const {  // does a bridge, or an end of the riverside road, lead over the quay wall there? As far as the middle of the parapets
    for (auto &b : P.span) {
      const Paris::Street &q = P.street[b.street];
      const float r = b.low ? q.hw + .2f : q.hw + q.sw + .2f;
      const vec2 m = q.at((b.s0 + b.s1) * .5f);
      if (len(m - p) > b.s1 - b.s0 + r) continue;
      for (size_t k = 1; k < q.p.size(); k++) {
        const vec2 e = q.p[k] - q.p[k - 1], w = p - q.p[k - 1];
        const float l = std::max(.01f, len(e)), s = q.d[k - 1] + clampf(dot(w, e) / l, 0, l);
        if (s < b.s0 || s > b.s1 || (b.low && s > b.s0 + b.d0 + 1 && s < b.s1 - b.d1 - 1)) continue;
        if (len(q.at(s) - p) < r && (s > b.s0 + .01f || dot(w, e) >= 0) && (s < b.s1 - .01f || dot(w, e) <= l * l)) return true;
      }
    }
    return false;
  }
  void quays(int t) {
    for (auto &e : C.wall[t]) {
      const vec2 mid = (e.a + e.b) * .5f, d = e.b - e.a;
      const float L = len(d);
      if (L < .02f) continue;
      const vec2 u = d * (1 / L), out{u.y, -u.x};  // out: towards the land
      const float w = P.level(mid.x + u.y * -1.5f, mid.y + u.x * 1.5f), foot = std::min(Paris::bank(w), w) - 1.5f;
      std::vector<vec2> gap;  // where stairs go down
      std::vector<float> cut{0, 1};
      if (look != SHELL)
        for (auto &f : C.flight) {
          const vec2 o = f.a - e.a, o1 = f.at(City::Flight::LAND, 0) - e.a;
          const float s0 = dot(o, u), s1 = dot(o1, u);
          if (fabsf(dot(o, out)) > .05f || fabsf(dot(o1, out)) > .05f || std::max(s0, s1) < 0 || std::min(s0, s1) > L) continue;
          gap.push_back({std::min(s0, s1), std::max(s0, s1)});
          for (float s : {s0, s1})
            if (s > .01f && s < L - .01f) cut.push_back(s / L);
        }
      if (nr)
        for (int i = 1, n = (int)ceilf(L / 6); i < n; i++) cut.push_back((float)i / n);
      if (look != SHELL)
        for (int i = 0, n = (int)ceilf(L); i < n; i++) {  // and just where a bridge begins
          float s0 = (float)i / n, s1 = (i + 1.f) / n;
          const bool on0 = opened(e.a + d * s0);
          if (on0 == opened(e.a + d * s1)) continue;
          for (int j = 0; j < 6; j++) {
            const float s = (s0 + s1) * .5f;
            (opened(e.a + d * s) == on0 ? s0 : s1) = s;
          }
          cut.push_back(s0);
        }
      std::sort(cut.begin(), cut.end());
      const int parts = (int)cut.size() - 1;
      for (int i = 0; i < parts; i++) {
        if (cut[i + 1] - cut[i] < 1e-4f) continue;
        const vec2 a = e.a + d * cut[i], b = e.a + d * cut[i + 1], c = (a + b) * .5f;
        const float mid_ = (cut[i] + cut[i + 1]) * .5f * L;
        bool way = false;
        for (vec2 g : gap) way |= mid_ > g.x && mid_ < g.y;
        const float ya = P.land(a.x, a.y) + CURB, yb = P.land(b.x, b.y) + CURB;
        const vec3 A{a.x, foot, a.y}, B{b.x, foot, b.y};
        m.st = lime(.86f);
        const bool open = way || opened(c);
        const float sink = open && !way ? CURB + .16f : 0;  // under the road that leads over it
        m.quadUV(A, B, {b.x, yb - sink, b.y}, {a.x, ya - sink, a.y}, {L * cut[i], foot, L * cut[i + 1], (ya + yb) * .5f});
        if (!nr) {  // hides the edge of the coarse ground
          m.st = S(0x808080, M_PLAN, .92f);
          const float r = look == FAR ? 5 : 9;
          const vec2 a2 = a + out * r, b2 = b + out * r;
          const uint32_t v = m.vert({a.x, ya, a.y}, {0, 1, 0}, a);
          m.vert({b.x, yb, b.y}, {0, 1, 0}, b), m.vert(on(b2, .05f), {0, 1, 0}, b2), m.vert(on(a2, .05f), {0, 1, 0}, a2);
          m.tri(v, v + 1, v + 2), m.tri(v, v + 2, v + 3);
          if (look == SHELL) continue;
        }
        const float T = .42f, H = .92f, yaw = atan2f(u.y, u.x), hl = L * (cut[i + 1] - cut[i]) * .5f + (gap.empty() ? .1f : 0);
        const vec2 o = c + out * (T * .5f);
        if (nr) k.solid(SOL_BOX, {o.x, 0, o.y}, {hl, 0, T * .5f}, yaw, foot, std::min(ya, yb) + (open ? -.02f - sink : H), std::min(ya, yb) + (open ? -.02f - sink : H), SF_CONCRETE, false);
        if (open) continue;
        m.st = lime(.98f);
        const vec3 up{0, H, 0}, a0{a.x, ya, a.y}, b0{b.x, yb, b.y}, a1{a.x + out.x * T, ya, a.y + out.y * T}, b1{b.x + out.x * T, yb, b.y + out.y * T};
        m.quad(a0, b0, b0 + up, a0 + up), m.quad(b1, a1, a1 + up, b1 + up);
        const vec3 lip{out.x * .06f, 0, out.y * .06f};
        m.st = granite(1.05f);
        m.quad(a0 + up - lip, b0 + up - lip, b1 + up + lip, a1 + up + lip);
        if (nr) {
          auto by = [&](float s) {
            for (vec2 g : gap)
              if (fabsf(g.x - s) < .02f || fabsf(g.y - s) < .02f) return true;
            return false;
          };
          if (i == 0 || by(L * cut[i]) || opened(a - u * .1f)) m.quad(a1, a0, a0 + up, a1 + up);
          if (i == parts - 1 || by(L * cut[i + 1]) || opened(b + u * .1f)) m.quad(b0, b1, b1 + up, b0 + up);
          k.rail({a0 + up, b0 + up}, SF_CONCRETE, "PARAPET");
        }
      }
    }
    if (look == SHELL) return;
    for (auto &e : C.shore[t]) {  // the edge of the lower quay
      const vec2 mid = (e.a + e.b) * .5f, d = e.b - e.a;
      const float L = len(d);
      if (L < .02f) continue;
      const vec2 u = d * (1 / L), out{u.y, -u.x};
      if (P.zone(mid.x + out.x * .3f, mid.y + out.y * .3f) != Paris::QUAYSIDE) continue;
      const float w = P.level(mid.x, mid.y), y = Paris::bank(w);
      const vec3 A{e.a.x, w - 1.5f, e.a.y}, B{e.b.x, w - 1.5f, e.b.y}, up{0, y - w + 1.5f, 0};
      m.st = lime(.7f);
      m.quad(A, B, B + up, A + up);
      if (!nr) continue;
      m.st = granite(.9f);
      const vec3 o{out.x * .5f, .012f, out.y * .5f}, l{0, .012f, 0};
      m.quad(A + up + l, B + up + l, B + up + o, A + up + o);
    }
  }
  void gates() {  // of the locks: timber and iron from bank to bank, a way across on top
    for (auto &l : P.lock) {
      if (!mine(l.c)) continue;
      const float hi = P.river[l.up].level, lo = P.river[l.low].level, top = hi + .75f, W = l.w + .3f, yaw = atan2f(l.d.y, l.d.x);
      const mat4 X = m.X;
      m.X = mAt({l.c.x, 0, l.c.y}, yaw);  // +x down the canal
      m.st = S(0x2f3a34, M_WOOD, .8f, 0, .8f);
      m.bbox({-.55f, lo - 1.5f, -W}, {.55f, top - .08f, W});
      m.st = S(0x202824, M_METAL, .55f, 0, .6f);
      const int ribs = std::max(2, (int)roundf(W / .9f));
      for (int i = 0; i <= ribs * 2; i++) {
        const float z = -W + .1f + (W * 2 - .2f) * i / (ribs * 2);
        if (i == ribs) m.bbox({.5f, lo - 1, z - .22f}, {.74f, top - .1f, z + .22f}); else m.bbox({.5f, lo - 1, z - .07f}, {.66f, top - .1f, z + .07f});
      }
      for (float y = lo + .8f; y < top - .4f; y += 1.5f) m.bbox({.5f, y - .09f, -W}, {.7f, y + .09f, W});
      m.st = S(0xc9c5b8, M_METAL, .6f, 0, .5f);  // the white edge of the footway
      m.bbox({-.75f, top - .08f, -W}, {.75f, top, W});
      m.st = S(0x22332a, M_METAL, .5f, 0, .5f);
      for (float x : {-.7f, .7f}) {
        m.cyl({x, top + 1, -W}, {x, top + 1, W}, .025f, .025f, 6), m.cyl({x, top + .5f, -W}, {x, top + .5f, W}, .018f, .018f, 5);
        for (int i = 0; i <= ribs; i++) {
          const float z = -W + .05f + (W * 2 - .1f) * i / ribs;
          m.cyl({x, top, z}, {x, top + 1, z}, .022f, .022f, 5);
        }
      }
      m.X = X;
      if (nr) k.solid(SOL_BOX, {l.c.x, 0, l.c.y}, {.75f, 0, W}, yaw, lo - 3, top, top, SF_CONCRETE);
    }
  }
  void stairs() {  // down to the lower quay
    typedef City::Flight F;
    for (auto &f : C.flight) {
      const vec2 mid = f.at(F::LAND, .5f);
      if (!mine(mid)) continue;
      const float W = F::WIDE, T = .28f, H = .92f, end = F::LAND + f.L;
      auto at = [&](float s, float v, float y) { const vec2 p = f.at(s, v); return vec3{p.x, y, p.y}; };
      const bool right_ = f.u.x * f.w.y - f.u.y * f.w.x > 0;  // which way round the faces go
      auto face = [&](vec3 a, vec3 b, vec3 c, vec3 d) {
        if (right_) m.quad(a, b, c, d); else m.quad(d, c, b, a);
      };
      auto y = [&](float s) { return s < F::LAND ? f.y1 : lerp(f.y1, f.y0, (s - F::LAND) / f.L); };
      m.st = lime(.92f);
      face(at(0, W, f.y1), at(F::LAND, W, f.y1), at(F::LAND, 0, f.y1), at(0, 0, f.y1));  // landing
      if (nr)
        for (int i = 0; i < f.n; i++) {
          const float s0 = F::LAND + i * F::TREAD, s1 = s0 + F::TREAD, h = lerp(f.y1, f.y0, (i + 1.f) / f.n), g = lerp(f.y1, f.y0, (float)i / f.n);
          m.st = lime(.80f);
          face(at(s0, W, h), at(s0, 0, h), at(s0, 0, g), at(s0, W, g));
          m.st = lime(.96f);
          face(at(s0, W, h), at(s1, W, h), at(s1, 0, h), at(s0, 0, h));
        }
      else
        face(at(F::LAND, W, f.y1), at(end, W, f.y0), at(end, 0, f.y0), at(F::LAND, 0, f.y1));
      // the low wall on the side of the water and across the head of the landing
      const vec3 up{0, H, 0};
      m.st = lime(.88f);
      for (int i = 0; i < 2; i++) {
        const float s0 = i ? F::LAND : 0, s1 = i ? end : F::LAND;
        const vec3 a = at(s0, W, y(s0)) + up, b = at(s1, W, y(s1)) + up, a1 = at(s0, W + T, y(s0)) + up, b1 = at(s1, W + T, y(s1)) + up;
        m.st = lime(.88f);
        face(a, b, at(s1, W, y(s1) - .2f), at(s0, W, y(s0) - .2f));
        face(at(s0, W + T, f.y0 - .1f), at(s1, W + T, f.y0 - .1f), b1, a1);
        m.st = granite(1.05f);
        face(a1, b1, b, a);
      }
      m.st = lime(.88f);
      face(at(end, W + T, f.y0 - .1f), at(end, W, f.y0 - .1f), at(end, W, f.y0 + H), at(end, W + T, f.y0 + H));
      face(at(0, 0, f.y0 - .1f), at(0, W + T, f.y0 - .1f), at(0, W + T, f.y1 + H), at(0, 0, f.y1 + H));
      face(at(T, W, f.y1), at(T, 0, f.y1), at(T, 0, f.y1 + H), at(T, W, f.y1 + H));
      m.st = granite(1.05f);
      face(at(0, W + T, f.y1 + H), at(T, W + T, f.y1 + H), at(T, 0, f.y1 + H), at(0, 0, f.y1 + H));
      if (!nr) continue;
      const float yaw = atan2f(f.u.y, f.u.x), back = yaw + PI;
      auto c = [&](float s, float v) { const vec2 p = f.at(s, v); return vec3{p.x, 0, p.y}; };
      k.solid(SOL_BOX, c(F::LAND * .5f, W * .5f), {F::LAND * .5f, 0, W * .5f}, yaw, f.y0 - .3f, f.y1, f.y1, SF_CONCRETE);
      k.solid(SOL_WEDGE, c(F::LAND + f.L * .5f, W * .5f), {f.L * .5f, 0, W * .5f}, back, f.y0 - .3f, f.y0, f.y1, SF_CONCRETE);
      k.solid(SOL_BOX, c(F::LAND * .5f, W + T * .5f), {F::LAND * .5f, 0, T * .5f}, yaw, f.y0 - .3f, f.y1 + H, f.y1 + H, SF_CONCRETE);
      k.solid(SOL_WEDGE, c(F::LAND + f.L * .5f, W + T * .5f), {f.L * .5f, 0, T * .5f}, back, f.y0 - .3f, f.y0 + H, f.y1 + H, SF_CONCRETE);
      k.solid(SOL_BOX, c(T * .5f, W * .5f), {T * .5f, 0, W * .5f}, yaw, f.y0 - .3f, f.y1 + H, f.y1 + H, SF_CONCRETE);
      k.rail({at(F::LAND, W, f.y1 + H), at(end, W, f.y0 + H)}, SF_CONCRETE, "QUAY STAIRS");
    }
  }
  void water() {
    const float cell = nr ? 6.4f : STEP;
    const int n = (int)roundf((x1 - x0) / cell);
    m.st = river();
    auto lay = [&](float xa, float zb, float w, float y, const float *sh) {
      const uint32_t v = m.vert({xa, y, zb}, {0, 1, 0}, {sh ? sh[0] : 99, 0});
      m.vert({xa, y, zb + w}, {0, 1, 0}, {sh ? sh[1] : 99, 0}), m.vert({xa + w, y, zb + w}, {0, 1, 0}, {sh ? sh[2] : 99, 0}), m.vert({xa + w, y, zb}, {0, 1, 0}, {sh ? sh[3] : 99, 0});
      m.tri(v, v + 1, v + 2), m.tri(v, v + 2, v + 3);
    };
    bool seine = false;
    for (int b = 0; b < n; b++)
      for (int a = 0; a < n; a++) {
        const float xa = x0 + a * cell, zb = z0 + b * cell;
        bool wet = false;
        float y = 0;
        for (int j = 0; j <= 4 && !wet; j++)
          for (int i = 0; i <= 4 && !wet; i++)
            if (const float x = xa + i * cell / 4, z = zb + j * cell / 4; P.zone(x, z) == Paris::WATER) wet = true, y = P.level(x, z);
        if (!wet) continue;
        if (!nr && y < 0) {
          seine = true;
          continue;
        }
        bool step = false;
        for (auto &l : P.lock) step |= len(vec2{xa + cell * .5f, zb + cell * .5f} - l.c) < l.w + cell;
        if (step) {  // two levels meet here
          const float w = cell / 8;
          for (int j = 0; j < 8; j++)
            for (int i = 0; i < 8; i++) lay(xa + i * w, zb + j * w, w, P.level(xa + (i + .5f) * w, zb + (j + .5f) * w), nullptr);
          continue;
        }
        float sh[4] = {99, 99, 99, 99};
        if (nr)
          for (int i = 0; i < 4; i++) {
            const vec2 c{xa + (i > 1 ? cell : 0), zb + (i == 1 || i == 2 ? cell : 0)};
            const bool in = P.zone(c.x, c.y) == Paris::WATER;
            float d = 12;
            for (float r : {1.5f, 4.f, 8.f})
              for (int s = 0; s < 8 && d > r; s++)
                if ((P.zone(c.x + cosf(s * TAU / 8) * r, c.y + sinf(s * TAU / 8) * r) == Paris::WATER) != in) d = r;
            sh[i] = in ? d : -d;
          }
        lay(xa, zb, cell, y, sh);
      }
    if (seine) lay(x0, z0, x1 - x0, Paris::RIVER, nullptr);  // all the land lies higher
  }

  // ---- bridges: a stone deck on low arches ----
  bool onRoad(const Paris::Span &b, vec2 p) const {  // does a street, or the roadway of another bridge, lead through there?
    float y;
    return P.zone(p.x, p.y) == Paris::ROAD || P.deck(p, y, &b, -.1f);
  }
  void bridge(const Paris::Span &b) {
    const Paris::Street &q = P.street[b.street];
    const float L = b.s1 - b.s0, w = b.dry ? P.land(q.at((b.s0 + b.s1) * .5f).x, q.at((b.s0 + b.s1) * .5f).y) : P.level(q.at((b.s0 + b.s1) * .5f).x, q.at((b.s0 + b.s1) * .5f).y), clear_ = std::min(b.y0, b.y1) - w;
    const bool arched = clear_ > 4.5f && L > 24 && !b.dry;
    const float hw = q.hw, W = q.hw + q.sw;
    float A0 = b.s0, A1 = b.s1, Q0 = b.s0, Q1 = b.s1;  // the arches stand in the water, from A0 to A1; over the quays, before Q0 and behind Q1, the deck lies flat
    if (arched && w < 0) {
      auto river_ = [&](float s) {
        vec2 d;
        const vec2 c = q.at(s, &d);
        for (float v : {-W, 0.f, W})
          if (P.zone(c.x - d.y * v, c.y + d.x * v) != Paris::WATER) return false;
        return true;
      };
      while (Q0 < b.s0 + L * .4f && !river_(Q0)) Q0 += .5f;
      while (Q1 > b.s1 - L * .4f && !river_(Q1)) Q1 -= .5f;
      if (Q0 - b.s0 < 4 || Q0 >= b.s0 + L * .4f) Q0 = b.s0; else A0 = Q0 + 1.5f;
      if (b.s1 - Q1 < 4 || Q1 <= b.s1 - L * .4f) Q1 = b.s1; else A1 = Q1 - 1.5f;
    }
    const int arcs = arched ? std::max(1, (int)roundf((A1 - A0) / 34)) : 1;
    std::vector<float> cuts;
    for (int i = 0, n = std::max(1, (int)ceilf(L / (nr ? b.dry ? 1.f : 4.f : look == FAR ? 6.f : 14.f))); i <= n; i++) cuts.push_back(b.s0 + L * i / n);
    if (look != SHELL)
      for (float s : {Q0, A0, Q1, A1})
        if (A0 > Q0 ? s <= A0 || s >= A1 : s > A0)
          if (s > b.s0 + .1f && s < b.s1 - .1f) cuts.push_back(s - .01f), cuts.push_back(s + .01f);
    if (nr)
      for (float s = 1; s < std::min(12.f, L * .3f); s += 1) cuts.push_back(b.s0 + s), cuts.push_back(b.s1 - s);  // finer where it meets other streets
    for (size_t k = 1; k + 1 < q.p.size(); k++) {  // one at every bend, and none so close to it that the pieces would fold
      const float v = q.d[k], t = dot(norm(q.p[k] - q.p[k - 1]), norm(q.p[k + 1] - q.p[k])), room = (W + .4f) * sqrtf(std::max(0.f, (1 - t) / std::max(.05f, 1 + t))) + .02f;
      if (v < b.s0 + .1f || v > b.s1 - .1f) continue;
      cuts.erase(std::remove_if(cuts.begin(), cuts.end(), [&](float s) { return fabsf(s - v) < room && s > b.s0 + .02f && s < b.s1 - .02f; }), cuts.end());
      cuts.push_back(v);
    }
    std::sort(cuts.begin(), cuts.end());
    const int parts = (int)cuts.size() - 1;
    const float spring = std::max(w + .8f, std::min(b.y0, b.y1) - 6.f);
    auto under = [&](float s) {  // the curve of the arches
      const float top = b.y(s) - .95f;
      if (!arched || s < Q0 || s > Q1) return top;
      if (s < A0 || s > A1) return w - 3;  // the pier at the edge of the quay
      const float u = (s - A0) / (A1 - A0) * arcs, f = (u - floorf(std::min(u, arcs - 1e-4f))) * 2 - 1;
      return lerp(spring, top, sqrtf(std::max(0.f, 1 - f * f)));
    };
    struct Cut {
      vec2 c, n;
      float y, lo;
    } prev{};
    for (int i = 0; i <= parts; i++) {
      const float s = cuts[i];
      vec2 d;
      Cut c;
      c.c = q.at(s, &d), c.n = {-d.y, d.x}, c.y = b.y(s), c.lo = under(s);
      vec2 d0, d1;
      q.at(s - .02f, &d0), q.at(s + .02f, &d1);
      if (const vec2 u = d0 + d1; i && i < parts && dot(d0, d1) < .9999f && dot(d0, d1) > -.5f) c.n = vec2{-u.y, u.x} * (2 / dot(u, u));  // in a bend the pieces are mitred
      const bool own = i && mine((c.c + prev.c) * .5f);
      if (own) {
        auto at = [](const Cut &c, float x, float y) { return vec3{c.c.x + c.n.x * x, y, c.c.y + c.n.y * x}; };
        auto strip = [&](float a, float b_, float ha, float hb) {  // from a to b across, ha and hb above the road
          const vec3 p = at(prev, a, prev.y + ha), r = at(prev, b_, prev.y + hb), t = at(c, b_, c.y + hb), v = at(c, a, c.y + ha);
          const vec3 no = norm(cross(r - p, v - p)) * -1.f;
          const uint32_t e = m.vert(p, no, {p.x, p.z});
          m.vert(v, no, {v.x, v.z}), m.vert(t, no, {t.x, t.z}), m.vert(r, no, {r.x, r.z});
          m.tri(e, e + 1, e + 2), m.tri(e, e + 2, e + 3);
        };
        m.st = asphalt();
        strip(hw, -hw, .02f, .02f);
        m.st = flags();
        float none, half[2] = {0, 0};  // beside another bridge: half the gap between the two roadways
        bool road[2], edge[2];  // where the end of the deck lies over the street it meets it has no footpath and no parapet
        for (int e = 0; e < 2; e++) {
          const float g = e ? -1.f : 1.f;
          auto mid = [&](float x) { return (prev.c + prev.n * (g * x) + c.c + c.n * (g * x)) * .5f; };
          road[e] = onRoad(b, mid((hw + W) * .5f));
          for (const Cut *u : {(const Cut *)&prev, (const Cut *)&c})
            for (float x : {hw + .4f, (hw + W) * .5f}) road[e] |= onRoad(b, u->c + u->n * (g * x));
          edge[e] = false;
          for (vec2 p : {prev.c + prev.n * (g * (W + .2f)), mid(W + .2f), c.c + c.n * (g * (W + .2f))}) edge[e] |= onRoad(b, p) || (road[e] && P.deck(p, none, &b, 3));
          const float up = road[e] ? -.03f : CURB + .02f;
          if (road[e]) m.st = asphalt();
          strip(g > 0 ? W : -hw, g > 0 ? hw : -W, up, up);
          m.st = flags();
          if (const vec2 h = mid(hw + .1f); edge[e] && P.zone(h.x, h.y) != Paris::ROAD) {
            half[e] = 9;
            for (const Cut *u : {(const Cut *)&prev, (const Cut *)&c}) {  // none where the two run together
              float x = hw, y;
              for (; x < W; x += .1f)
                if (P.deck(u->c + u->n * (g * x), y, &b)) break;
              half[e] = std::min(half[e], x < W && x > hw ? (x + .5f - hw) * .5f : 0);
            }
            if (road[e] && half[e] > .06f) strip(g > 0 ? hw + half[e] : -hw, g > 0 ? hw : -hw - half[e], CURB + .02f, CURB + .02f);
          }
        }
        const float yp = 1.0f, T = .34f;
        for (float g : {1.f, -1.f}) {
          const Cut &u = g > 0 ? prev : c, &v = g > 0 ? c : prev;  // so that the outside faces away
          if (nr && (!road[g < 0] || half[g < 0] > .06f)) m.st = granite(1.05f), m.quad(at(v, g * hw, v.y - .05f), at(u, g * hw, u.y - .05f), at(u, g * hw, u.y + CURB + .02f), at(v, g * hw, v.y + CURB + .02f));
          if (edge[g < 0]) continue;
          m.st = b.dry ? S(0x4d6f7a, M_METAL, .55f, 0, .5f) : lime(.95f);
          // outside, inside and top of the parapet; below it the face of the bridge down to its arches
          shut(at(v, g * (W + T), v.lo), at(u, g * (W + T), u.lo), at(u, g * (W + T), u.y + yp), at(v, g * (W + T), v.y + yp), at(u, 0, u.y));
          if (look == SHELL) continue;
          const vec3 in = at(u, g * (W + T * .5f), u.y + yp * .5f);
          shut(at(u, g * W, u.y), at(v, g * W, v.y), at(v, g * W, v.y + yp), at(u, g * W, u.y + yp), in);
          m.st = granite(1.05f);
          shut(at(v, g * (W + T + .05f), v.y + yp), at(u, g * (W + T + .05f), u.y + yp), at(u, g * (W - .05f), u.y + yp), at(v, g * (W - .05f), v.y + yp), in);
        }
        for (int e = 0; e < 2; e++)  // where the town ends at a slant, the footpath ends over the quay: a wall across it
          if (const Cut &o = e ? c : prev; look != SHELL && (e ? i == parts : i == 1)) {
            const vec2 on_ = norm(vec2{o.n.y, -o.n.x}) * (e ? 1.f : -1.f);
            for (float g : {1.f, -1.f}) {
              auto drop = [&](float x) {
                const vec2 p = o.c + o.n * (g * x) + on_ * .3f;
                return P.zone(p.x, p.y) < Paris::ROAD && !P.deck(p, none, &b, 3);
              };
              float x0 = W + T;
              while (x0 > hw && drop(x0 - .1f)) x0 -= .1f;
              if (x0 > W - .1f) continue;
              const float a = std::max(hw, x0 - .15f), z = W + T, y = o.y;
              auto wall = [&](float x, float in, float h) { return at(o, g * x, y + h) - vec3{on_.x * in, 0, on_.y * in}; };
              const vec3 mid_ = wall((a + z) * .5f, T * .5f, .5f);
              m.st = lime(.95f);
              shut(wall(a, 0, o.lo - y), wall(z, 0, o.lo - y), wall(z, 0, yp), wall(a, 0, yp), mid_), shut(wall(a, T, 0), wall(z, T, 0), wall(z, T, yp), wall(a, T, yp), mid_);
              shut(wall(a, 0, 0), wall(a, T, 0), wall(a, T, yp), wall(a, 0, yp), mid_);
              m.st = granite(1.05f);
              shut(wall(a - .05f, -.05f, yp), wall(z + .05f, -.05f, yp), wall(z + .05f, T + .05f, yp), wall(a - .05f, T + .05f, yp), mid_);
              if (nr) k.solid(SOL_BOX, {mid_.x, 0, mid_.z}, {(z - a) * .5f, 0, T * .5f}, atan2f(o.n.y, o.n.x), o.lo, y + yp, y + yp, SF_CONCRETE), k.rail({wall(a, T, yp), wall(z, T, yp)}, SF_CONCRETE, "PARAPET");
            }
          }
        m.st = b.dry ? S(0x3c5761, M_METAL, .6f, 0, .5f) : lime(.62f);
        if (b.dry && look != SHELL)
          for (int e = 0; e < 2; e++)
            if (const Cut &o = e ? c : prev; e ? i == parts : i == 1) shut(at(o, -W - T, o.lo), at(o, W + T, o.lo), at(o, W + T, o.y), at(o, -W - T, o.y), at(e ? prev : c, 0, o.y));
        if (look != SHELL) shut(at(prev, W + T, prev.lo), at(c, W + T, c.lo), at(c, -W - T, c.lo), at(prev, -W - T, prev.lo), at(c, 0, std::max(c.lo, prev.lo) + 50));
        if (nr) {
          const vec2 e = c.c - prev.c, mid = (c.c + prev.c) * .5f;
          const float hl = len(e) * .5f + .05f, yaw = atan2f(e.y, e.x);
          const vec2 n = vec2{-e.y, e.x} * (1 / std::max(1e-4f, len(e)));
          const float lo = len(e) < .1f ? std::max(c.lo, prev.lo) : std::min(c.lo, prev.lo);
          k.solid(SOL_WEDGE, {mid.x, 0, mid.y}, {hl, 0, hw}, yaw, lo, prev.y, c.y, SF_ASPHALT);
          if (const float r = hw * sqrtf(std::max(0.f, dot(c.n, c.n) - 1)) + .05f; r > .08f)  // in a bend the pieces gape on the outside
            k.solid(SOL_WEDGE, {c.c.x, 0, c.c.y}, {r, 0, hw}, atan2f(-c.n.x, c.n.y), lo, b.y(std::max(b.s0, s - r)) - .01f, b.y(std::min(b.s1, s + r)) - .01f, SF_ASPHALT);
          const vec2 along = vec2{n.y, -n.x};
          auto side = [&](float x0, float x1, float up, int surf) {  // a piece beside the roadway, from x0 to x1 across, as long as the bends at its ends make it
            float lo_ = 1e9f, hi = -1e9f;
            for (float x : {x0, x1}) lo_ = std::min(lo_, dot(prev.c + prev.n * x - mid, along)), hi = std::max(hi, dot(c.c + c.n * x - mid, along));
            if (const vec2 p = mid + along * ((lo_ + hi) * .5f) + n * ((x0 + x1) * .5f); hi > lo_) k.solid(SOL_WEDGE, {p.x, 0, p.y}, {(hi - lo_) * .5f + .03f, 0, fabsf(x1 - x0) * .5f}, yaw, lo, prev.y + up, c.y + up, surf);
          };
          for (float g : {1.f, -1.f}) {
            if (const float o = half[g < 0]; road[g < 0] && o > .06f) side(g * hw, g * (hw + o), CURB, SF_CONCRETE);
            side(g * hw, g * W, road[g < 0] ? -.03f : CURB, road[g < 0] ? SF_ASPHALT : SF_CONCRETE);
            if (edge[g < 0]) continue;
            side(g * W, g * (W + T), yp, SF_CONCRETE);
            k.rail({at(prev, g * W, prev.y + yp), at(c, g * W, c.y + yp)}, SF_CONCRETE, "PARAPET");
          }
        }
      }
      prev = c;
    }
    if (b.dry && look != SHELL)  // a steel viaduct: rows of iron columns under a cross beam
      for (int i = 1, rows = std::max(2, (int)roundf(L / 15)); i < rows; i++) {
        vec2 d;
        const float s = b.s0 + L * i / rows;
        const vec2 c = q.at(s, &d), n{-d.y, d.x};
        if (!mine(c)) continue;
        const float yaw = atan2f(d.y, d.x), top = b.y(s) - .95f;
        if (top - P.land(c.x, c.y) < 1.6f) continue;
        const mat4 X = m.X;
        m.X = mAt({c.x, 0, c.y}, yaw);
        m.st = S(0x3c5761, M_METAL, .6f, 0, .5f);
        m.bbox({-.22f, top - .55f, -W - .2f}, {.22f, top + .05f, W + .2f}, 4);
        m.X = X;
        for (int g = -1; g <= 1; g++) {
          const vec2 p = c + n * (g * (W - .6f));
          const float y = P.land(p.x, p.y) + CURB;
          m.st = S(0x4d6f7a, M_METAL, .55f, 0, .5f);
          m.cyl({p.x, y + .5f, p.y}, {p.x, top - .5f, p.y}, .2f, .16f, nr ? 10 : 6);
          m.cyl({p.x, top - .85f, p.y}, {p.x, top - .5f, p.y}, .17f, .34f, nr ? 10 : 6);
          m.st = granite(.95f);
          m.bbox({p.x - .45f, y - .5f, p.y - .45f}, {p.x + .45f, y + .5f, p.y + .45f}, 4);
          if (nr) k.solid(SOL_BOX, {p.x, 0, p.y}, {.4f, 0, .4f}, 0, y - .5f, top, top, SF_CONCRETE);
        }
      }
    if (arched && look != SHELL)
      for (int i = 1; i < arcs; i++) {
        vec2 d;
        const float s = A0 + (A1 - A0) * i / arcs;
        const vec2 c = q.at(s, &d), n{-d.y, d.x};
        if (!mine(c)) continue;
        const float yaw = atan2f(d.y, d.x), lo = w < 0 ? w - 3 : w - 1.5f;
        const mat4 X = m.X;
        m.X = mAt({c.x, 0, c.y}, yaw);
        m.st = lime(.8f);
        m.bbox({-1.5f, lo, -W - .3f}, {1.5f, spring + .5f, W + .3f}, 4);
        for (float g : {1.f, -1.f}) {  // cutwaters
          const vec3 a{-1.5f, lo, g * (W + .3f)}, t{0, lo, g * (W + 2.6f)}, e{1.5f, lo, g * (W + .3f)}, up{0, spring + .9f - lo, 0};
          if (g > 0) m.quad(a, t, t + up, a + up), m.quad(t, e, e + up, t + up); else m.quad(t, a, a + up, t + up), m.quad(e, t, t + up, e + up);
          shut(a + up, t + up, e + up, e + up, a);
        }
        m.X = X;
        if (nr) k.solid(SOL_BOX, {c.x, 0, c.y}, {1.5f, 0, W + 1.2f}, yaw, lo, spring + .5f, spring + .5f, SF_CONCRETE);
        (void)n;
      }
  }

  void voie(const Paris::Span &b) {  // the riverside road: ramps on walls at its ends, between them a roadway on the lower quay
    const Paris::Street &q = P.street[b.street];
    const float hw = q.hw, T = .3f, step = nr ? 3.f : look == FAR ? 8.f : 16.f, foot = Paris::QUAY + .06f;
    auto at = [](vec2 c, vec2 n, float x, float y) { return vec3{c.x + n.x * x, y, c.y + n.y * x}; };
    const int parts = (int)ceilf((b.s1 - b.s0) / step);
    vec2 c0{}, n0{};
    for (int i = 0; i <= parts; i++) {
      const float s = lerp(b.s0, b.s1, (float)i / parts), y1 = b.y(s), y0 = i ? b.y(lerp(b.s0, b.s1, (i - 1.f) / parts)) : y1;
      vec2 d;
      const vec2 c1 = q.at(s, &d), n1{-d.y, d.x}, c = (c0 + c1) * .5f;
      if (i && mine(c)) {
        m.st = asphalt();
        auto flat_ = [&](float a, float e, float h) { m.quad(at(c0, n0, a, y0 + h), at(c1, n1, a, y1 + h), at(c1, n1, e, y1 + h), at(c0, n0, e, y0 + h)); };
        flat_(hw + .02f, -hw - .02f, .02f);
        if (nr) m.st = paint(), flat_(hw - .2f, hw - .32f, .035f), flat_(-hw + .32f, -hw + .2f, .035f);
        const float up = (y0 + y1) * .5f - foot;
        if (look != SHELL)
          for (float g : {1.f, -1.f}) {
            float t0 = 1, t1 = 0;  // the part of it that is not up on the land
            auto mix = [](vec2 a, vec2 b, float t) { return a + (b - a) * t; };
            for (int j = 0; j <= 12; j++) {
              const float t = j / 12.f;
              if (const vec2 e = mix(c0 + n0 * (g * (hw + T * .5f)), c1 + n1 * (g * (hw + T * .5f)), t); P.zone(e.x, e.y) < Paris::ROAD) t0 = std::min(t0, t), t1 = std::max(t1, t);
            }
            if (t1 <= t0) continue;
            const vec2 c0_ = c0, c1_ = c1;
            const float y0_ = y0, y1_ = y1;
            const vec2 c0 = mix(c0_, c1_, t0), c1 = mix(c0_, c1_, t1);
            const float y0 = lerp(y0_, y1_, t0), y1 = lerp(y0_, y1_, t1);
            const float H = up > .25f ? .92f : g > 0 ? .46f : .02f, x0 = g * hw, x1 = g * (hw + T);
            const vec3 in = at((c0 + c1) * .5f, n1, g * (hw + T * .5f), (y0 + y1) * .5f + H * .5f);
            m.st = lime(.92f);
            shut(at(c0, n0, x1, -.1f), at(c1, n1, x1, -.1f), at(c1, n1, x1, y1 + H), at(c0, n0, x1, y0 + H), in);
            shut(at(c0, n0, x0, y0), at(c1, n1, x0, y1), at(c1, n1, x0, y1 + H), at(c0, n0, x0, y0 + H), in);
            m.st = granite(1.05f);
            shut(at(c0, n0, x0, y0 + H), at(c1, n1, x0, y1 + H), at(c1, n1, x1, y1 + H), at(c0, n0, x1, y0 + H), in);
            if (nr && H > .1f) {
              const vec2 a = c0 + n0 * (g * (hw + T * .5f)), z = c1 + n1 * (g * (hw + T * .5f)), o = (a + z) * .5f, u = z - a;
              k.solid(SOL_WEDGE, {o.x, 0, o.y}, {len(u) * .5f + .03f, 0, T * .5f}, atan2f(u.y, u.x), -.3f, y0 + H, y1 + H, SF_CONCRETE);
              k.rail({at(c0, n0, x0, y0 + H), at(c1, n1, x0, y1 + H)}, SF_CONCRETE, "QUAY WALL");
            }
          }
        if (nr) {
          const vec2 u = c1 - c0;
          k.solid(SOL_WEDGE, {c.x, 0, c.y}, {len(u) * .5f + .05f, 0, hw + .02f}, atan2f(u.y, u.x), -.3f, y0, y1, SF_ASPHALT);
          const vec2 f0 = norm(u), f1 = i < parts ? norm(q.at(lerp(b.s0, b.s1, (i + 1.f) / parts)) - c1) : f0;
          if (const float r = hw * .5f * len(f1 - f0) * 1.1f + .05f; r > .08f) k.solid(SOL_WEDGE, {c1.x, 0, c1.y}, {r, 0, hw + .02f}, atan2f(f0.y + f1.y, f0.x + f1.x), -.3f, b.y(s - r) - .01f, b.y(s + r) - .01f, SF_ASPHALT);
        }
      }
      if (nr && i % 11 == 5 && y1 < foot + .05f) {  // lamps on the side of the wall, none under a bridge
        const vec2 p = c1 - n1 * (hw + .62f);
        if (mine(p) && !atBridge(p, 3)) k.prop(PR_OLDLAMP, {p.x, Paris::QUAY, p.y}, atan2f(n1.y, n1.x));
      }
      c0 = c1, n0 = n1;
    }
  }

  // ---- houses ----
  static vec3 up(vec2 p, float y) { return {p.x, y, p.y}; }
  static float low(vec2 p) { return paris().land(p.x, p.y) - .2f; }
  static Finish front(vec3 col, int style, int flags = 0, int floors = 0, int bal = 0, int lay = 64) {  // see house.glsl
    Finish s;
    s.col = col, s.mat = M_HOUSE, s.rough = lay / 255.f, s.emis = (std::min(floors, 15) | bal << 4) / 255.f, s.param = (style | flags) / 255.f;
    return s;
  }
  enum { AFAR = 16, BLANK = 32, YARD_ = 64 };
  void face(vec3 a, vec3 b, vec3 c, vec3 d, vec2 ua, vec2 ub, vec2 uc, vec2 ud) {
    const vec3 n = norm(cross(c - a, d - b));
    const uint32_t i = m.vert(a, n, ua);
    m.vert(b, n, ub), m.vert(c, n, uc), m.vert(d, n, ud);
    m.tri(i, i + 1, i + 2), m.tri(i, i + 2, i + 3);
  }
  void sheetOf(const std::vector<vec3> &p, vec3 from) {  // a flat convex sheet, seen from the side that `from` lies on
    if (p.size() < 3) return;
    vec3 n{0, 0, 0};
    for (size_t i = 1; i + 1 < p.size(); i++) n = n + cross(p[i] - p[0], p[i + 1] - p[0]);
    if (dot(n, n) < 1e-6f) return;
    n = norm(n);
    if (dot(n, from - p[0]) < 0) n = n * -1.f;
    const vec3 t = fabsf(n.y) > .9f ? vec3{1, 0, 0} : norm(cross(vec3{0, 1, 0}, n)), w = cross(n, t);
    uint32_t v = 0;
    for (size_t i = 0; i < p.size(); i++)
      if (const uint32_t q = m.vert(p[i], n, {dot(p[i], t), dot(p[i], w)}); !i) v = q;
    for (uint32_t i = 1; i + 1 < p.size(); i++) m.tri(v, v + i, v + i + 1);
  }
  struct Run {  // a stretch of the front without a corner, left to right as seen from the street, in whole bays
    int a, b, nb, lay;
    float L, W, u0;
    bool blank;
    std::vector<float> at;  // metres along it at each point
  };
  static vec2 spot(const std::vector<City::Pt> &c, const Run &q, float x, vec2 *r = nullptr) {  // x: along it, in the metres the bays are counted in
    const float s = clampf(x * q.L / q.W, 0, q.L);
    int k = 1;
    while (q.a + k < q.b && q.at[k] < s) k++;
    const vec2 p = c[q.a + k - 1].out, e = c[q.a + k].out - p;
    const float l = std::max(1e-4f, q.at[k] - q.at[k - 1]);
    if (r) *r = len(e) > 1e-3f ? norm(e) : vec2{1, 0};
    return p + e * ((s - q.at[k - 1]) / l);
  }
  static mat4 frameAt(vec2 p, float y, vec2 r) {  // x to the right along the wall, y up, z out to the street
    mat4 X = mat4();
    for (int i = 0; i < 16; i++) X.m[i] = 0;
    X.m[0] = r.x, X.m[2] = r.y, X.m[5] = 1, X.m[8] = -r.y, X.m[10] = r.x, X.m[12] = p.x, X.m[13] = y, X.m[14] = p.y, X.m[15] = 1;
    return X;
  }
  static vec3 between(unsigned a, unsigned b, float t) { return rgb(a) * (1 - t) + rgb(b) * t; }

  void house(const City::House &h) {
    static const unsigned WALL[HOUSE_STYLES][2] = {{0xd9c6a7, 0xe5d8bf}, {0xe4d6ba, 0xcdbea4}, {0xe3d7c2, 0xd3c8b3}, {0xe5dac6, 0xd8cbb4}, {0xd6c6ad, 0xe9ddc7}, {0xe1d2b7, 0xede2cd}, {0xe8dcc6, 0xd6c3a6}, {0x994f39, 0xbc7855}, {0xdfd8c6, 0xc2b9a5}, {0xcac6b9, 0xa2a29e}, {0xb6b4ae, 0x837f78}, {0xece8dd, 0xa9a9a2}},
                          SLATE[4] = {0x68727c, 0x5b646e, 0x737b82, 0x626a70}, ZINC[4] = {0x8a939b, 0x7e8890, 0x98a0a6, 0x878d92}, TILE[4] = {0x865442, 0x7a4c3c, 0x8e6250, 0x6c4638};
    const Facade &f = Facade::of(h.style);
    const int style = h.style, n = h.floors - 1;
    Rng r(h.seed * 7 + 3);
    r.f();
    const float first = h.y1 - n * f.F;
    const vec3 wall = between(WALL[style][0], WALL[style][1], r.f()) * (r.chance(.14f) ? r.r(.74f, .84f) : r.r(.90f, 1.03f)), bareCol = rgb(0xb4a894) * r.r(.72f, 1.02f);
    const Finish bare = S(bareCol, M_STONE, .9f, 0, .5f);
    const unsigned skinCol = f.skin == HS_SLATE ? SLATE[(h.seed >> 5) % 4] : f.skin == HS_ZINC ? ZINC[(h.seed >> 5) % 4] : TILE[(h.seed >> 5) % 4];
    const bool cut = style == HS_STONE || style == HS_HAUSSMANN || style == HS_BOWS, plaster = style == HS_NARROW || (style >= HS_RENTAL && style <= HS_FAUBOURG), modern = style >= HS_STEPPED;
    // the points, left to right as the street sees them
    std::vector<City::Pt> c(C.chain.begin() + h.first, C.chain.begin() + h.first + h.n);
    std::reverse(c.begin(), c.end());
    if (look == SHELL) {  // corners only
      std::vector<City::Pt> o{c[0]};
      for (size_t i = 1; i + 1 < c.size(); i++) {
        const vec2 a = c[i].out - o.back().out, b = c[i + 1].out - c[i].out;
        if ((len(a) > 1 && fabsf(a.x * b.y - a.y * b.x) > .3f * len(a) * len(b)) || fabsf(c[i].d - o.back().d) > 2 || fabsf(c[i].d - c[i + 1].d) > 2) o.push_back(c[i]);
      }
      o.push_back(c.back());
      c.swap(o);
    }
    const int N = (int)c.size();
    // stretches: the windows run on round gentle bends and start afresh at a corner
    std::vector<Run> run;
    for (int a = 0; a + 1 < N;) {
      int b = a + 1;
      Run q{};
      q.a = a, q.at = {0, len(c[b].out - c[a].out)};
      while (b + 1 < N) {
        const vec2 d = c[b].out - c[b - 1].out, e = c[b + 1].out - c[b].out;
        if (len(d) > .05f && len(e) > .05f && fabsf(d.x * e.y - d.y * e.x) > .45f * len(d) * len(e)) break;
        b++, q.at.push_back(q.at.back() + len(e));
      }
      q.b = b, q.L = q.at.back();
      if (q.L > .05f) {
        q.nb = std::max(1, (int)roundf(q.L / f.bay)), q.W = q.nb * f.bay, q.blank = q.L < f.bay * .62f, q.u0 = (float)(((h.seed % 29) + 29 * (run.size() % 4)) * 64);
        run.push_back(std::move(q));
      }
      a = b;
    }
    if (run.empty()) return;
    // the ground floor: one door, on the longest stretch, and shops
    size_t main = 0;
    for (size_t i = 1; i < run.size(); i++)
      if (run[i].L > run[main].L) main = i;
    for (size_t i = 0; i < run.size(); i++) {
      Run &q = run[i];
      const bool shops = r.i(255) < h.trade && q.nb > (i == main);
      q.lay = r.i(64) | (shops ? 128 : 0);
      if (i == main) {
        const int most = std::min(4, q.nb);
        q.lay = (q.lay & ~3) | (r.chance(.5f) || !shops ? r.i(most) : r.chance(.5f) ? 0 : most - 1);
      } else
        q.lay |= 64;
      if (h.ward >= 0) q.lay |= 64;  // it has an entrance of its own, see ward()
    }
    // which way whatever stands out from the wall goes at each point, so that it meets at the corners
    std::vector<vec2> jut(N);
    for (int i = 0; i < N; i++) {
      vec2 s[2] = {};
      for (int j = i; j > 0 && dot(s[0], s[0]) == 0; j--)
        if (const vec2 e = c[j].out - c[j - 1].out; len(e) > .05f) s[0] = norm(vec2{-e.y, e.x});
      for (int j = i; j + 1 < N && dot(s[1], s[1]) == 0; j++)
        if (const vec2 e = c[j + 1].out - c[j].out; len(e) > .05f) s[1] = norm(vec2{-e.y, e.x});
      for (int e : {0, 1})
        if (dot(s[e], s[e]) == 0) s[e] = s[1 - e];
      jut[i] = (s[0] + s[1]) * (1 / std::max(.35f, 1 + dot(s[0], s[1])));
    }
    // the section of the roof at each point: its edge or ridge, and what is behind
    std::vector<vec2> crest(N);
    std::vector<float> top(N), back(N);
    for (int i = 0; i < N; i++) {
      const City::Pt &p = c[i];
      const vec2 e = p.rim - p.out;
      const float w = len(e), slant = w > .01f ? std::min(1.f, 1.3f * p.h / w) : 1;
      switch (f.roof) {
        case Facade::GABLE:
          crest[i] = (p.out + p.in) * .5f, top[i] = h.y1 + std::min(4.f, len(p.in - p.out) * .5f * slant * f.rise), back[i] = h.y1;
          break;
        case Facade::FLAT:
          crest[i] = p.out, top[i] = back[i] = h.y1;
          break;
        default:
          crest[i] = p.out + e * (std::min(f.run, p.d * .6f) / std::max(.05f, 1.3f * p.h)), top[i] = back[i] = h.y1 + f.rise * std::min(1.f, p.d * .6f / f.run);
      }
    }
    const float parapet = f.roof == Facade::FLAT ? n < 15 ? .95f : .72f : 0;  // the shader counts fifteen floors at most: no sills of a next one
    const int skirt = nr ? 0 : AFAR;
    const float pitch = f.roof == Facade::GABLE ? sqrtf(1 + f.rise * f.rise) : 1;
    const bool dorm = f.roof == Facade::MANSARD && n > 1;
    // the front, one sheet from the pavement to the cornice; the roof behind it
    for (size_t j = 0; j < run.size(); j++) {
      const Run &q = run[j];
      const float k = q.W / q.L;
      for (int i = q.a + 1; i <= q.b; i++) {
        vec2 a = c[i - 1].out, b = c[i].out;
        const float ua = q.u0 + q.at[i - 1 - q.a] * k, ub = q.u0 + q.at[i - q.a] * k;
        if (len(b - a) > .05f) {
          const vec2 lap = norm(b - a) * .02f;  // neighbours overlap a little: light would show through the joint
          if (i == 1) a = a - lap;
          if (i == N - 1) b = b + lap;
          m.st = front(wall, style, skirt | (q.blank ? BLANK : 0), n, h.bal, q.lay);
          const float la = low(a), lb = low(b), t = h.y1 + parapet;
          face(up(a, la), up(b, lb), up(b, t), up(a, t), {ua, la - first}, {ub, lb - first}, {ub, t - first}, {ua, t - first});
        }
        const vec2 ca = crest[i - 1], cb = crest[i];
        const vec2 oa = c[i - 1].out, ob = c[i].out;
        const float va = std::max(.1f, len(vec2{len(ca - oa), top[i - 1] - h.y1})), vb = std::max(.1f, len(vec2{len(cb - ob), top[i] - h.y1}));
        if (look == SHELL) {
          m.st = f.skin ? front(rgb(skinCol), f.skin, AFAR, 0, 0) : S(0x8a8a86, M_ROOF, .8f);
          face(up(oa, h.y1), up(ob, h.y1), up(c[i].in, top[i]), up(c[i - 1].in, top[i - 1]), {ua, 0}, {ub, 0}, {ub, vb}, {ua, va});
        } else if (f.roof == Facade::FLAT) {
          m.st = S(0x85837c, M_ROOF, .9f);
          sheetOf({up(oa, h.y1), up(ob, h.y1), up(c[i].in, h.y1), up(c[i - 1].in, h.y1)}, up(oa, h.y1 + 50));
        } else if (f.roof == Facade::SETBACK) {
          m.st = S(0x9a948a, M_ROOF, .9f);
          sheetOf({up(oa, h.y1), up(ob, h.y1), up(cb, h.y1), up(ca, h.y1)}, up(oa, h.y1 + 50));
          sheetOf({up(ca, top[i - 1]), up(cb, top[i]), up(c[i].in, back[i]), up(c[i - 1].in, back[i - 1])}, up(oa, h.y1 + 50));
          if (len(cb - ca) > .05f) {
            m.st = front(wall * 1.03f, style, skirt | (q.blank || top[i] - h.y1 < f.rise - .1f ? BLANK : 0), 1, 0);
            face(up(ca, h.y1), up(cb, h.y1), up(cb, top[i]), up(ca, top[i - 1]), {ua, 0}, {ub, 0}, {ub, top[i] - h.y1}, {ua, top[i - 1] - h.y1});
          }
        } else {
          const int bay = !dorm || q.blank ? 0 : style == HS_STONE ? 1 : 2;
          m.st = front(rgb(skinCol), f.skin, skirt, 0, bay);
          face(up(oa, h.y1), up(ob, h.y1), up(cb, top[i]), up(ca, top[i - 1]), {ua, 0}, {ub, 0}, {ub, vb}, {ua, va});
          if (len(c[i].in - cb) > .02f || len(c[i - 1].in - ca) > .02f) {
            m.st = front(f.skin == HS_SLATE ? rgb(ZINC[(h.seed >> 5) % 4]) : rgb(skinCol) * .96f, f.skin == HS_SLATE ? (int)HS_ZINC : f.skin, 0);
            const vec3 A = up(ca, top[i - 1]), B = up(cb, top[i]), D = up(c[i].in, back[i]), E = up(c[i - 1].in, back[i - 1]);
            vec3 no = cross(D - A, E - B);
            no = no.y > 1e-3f ? norm(no) : no.y < -1e-3f ? norm(no * -1.f) : vec3{0, 1, 0};
            const uint32_t v = m.vert(A, no, {ua, 9}), ve = v;
            m.vert(B, no, {ub, 9}), m.vert(D, no, {ub, 9 - len(D - B)}), m.vert(E, no, {ua, 9 - len(E - A)});
            m.tri(ve, ve + 1, ve + 2), m.tri(ve, ve + 2, ve + 3);
          }
        }
        if (len(c[i].in - c[i - 1].in) > .05f) {  // the back: windows only on to a yard. Where it stands back to back with another house the wall is bare
          const bool yard = c[i - 1].d > City::DEEP - .3f && c[i].d > City::DEEP - .3f && look != SHELL;
          const vec2 p = c[i].in, s = c[i - 1].in;
          const float l = std::min(low(p), low(s)), edge = h.y1 + (n < 15 ? .5f : .38f), tp = f.roof == Facade::FLAT ? edge : back[i], ts = f.roof == Facade::FLAT ? edge : back[i - 1];
          if (yard) {
            const Facade &y = Facade::of(HS_RENTAL);
            const float kx = std::max(1.f, roundf(q.L / y.bay)) * y.bay / q.L, ky = y.F / f.F, u1 = q.u0 + (q.L - q.at[i - q.a]) * kx, u2 = q.u0 + (q.L - q.at[i - 1 - q.a]) * kx;
            m.st = front(bareCol * 1.08f, HS_RENTAL, YARD_, f.roof == Facade::FLAT ? std::min(n, 15) : 15, 0);
            face(up(p, l), up(s, l), up(s, ts), up(p, tp), {u1, (l - first) * ky}, {u2, (l - first) * ky}, {u2, (ts - first) * ky}, {u1, (tp - first) * ky});
          } else {
            m.st = bare;
            m.quad(up(p, l), up(s, l), up(s, ts), up(p, tp));
          }
        }
        if (nr) solids(c[i - 1], c[i], h.y0 - 1.5f, std::max(top[i - 1], top[i]) + parapet);
      }
    }
    // the walls at its two ends, where they rise over the neighbour
    for (int e = 0; e < 2; e++) {
      const int g = e ? h.prev : h.next, i = e ? N - 1 : 0;
      const City::House *o = g >= 0 && g < (int)C.house.size() && &C.house[g] != &h ? &C.house[g] : nullptr;
      if (&C.house[std::max(0, g)] == &h) continue;
      const float tall = std::max(top[i], h.y1 + parapet);
      if (o && (tall < o->y1 || (o->style == h.style && fabsf(o->y1 - h.y1) < .05f))) continue;
      const float b = (o ? std::min(h.y1, o->y1) : low(c[i].out)) - .1f;
      int j = e ? i - 1 : 1;  // the next point of the front that is another place: at an inner corner two of them coincide
      while (j > 0 && j < N - 1 && len(c[j].out - c[i].out) < .05f) j += e ? -1 : 1;
      const vec2 in = c[j].out;
      std::vector<vec3> p{up(c[i].out, b), up(c[i].out, h.y1 + parapet)};
      if (f.roof == Facade::SETBACK) p.push_back(up(crest[i], h.y1));
      if (f.roof != Facade::FLAT && look != SHELL) p.push_back(up(crest[i], top[i]));
      p.push_back(up(c[i].in, look == SHELL ? top[i] : f.roof == Facade::FLAT ? h.y1 + parapet : back[i])), p.push_back(up(c[i].in, b));
      m.st = bare;
      if (f.roof == Facade::SETBACK && look != SHELL)
        sheetOf({p[0], p[1], p[2], up(crest[i], b)}, up(c[i].out * 2.f - in, h.y1)), sheetOf({up(crest[i], b), p[3], p[4], p[5]}, up(c[i].out * 2.f - in, h.y1));
      else
        sheetOf(p, up(c[i].out * 2.f - in, h.y1));
    }
    if (look == SHELL) return;
    // chimneys on the wall it shares with the house to its left, a row of clay pots on each
    if (h.next >= 0 && C.house[h.next].mid.x != h.mid.x && !modern && c[0].d > 6 && h.seed % 7) {
      const vec2 in = norm(c[0].in - c[0].out), side{in.y, -in.x};
      const float D = len(c[0].in - c[0].out), l = std::min(D * .5f, r.r(2.2f, 4.6f)), s = f.roof == Facade::GABLE ? D * .5f - l * r.r(.2f, .9f) : std::min(D - l, f.run + r.r(.3f, 1.6f)), t = std::max(top[0], h.y1 + 1) + r.r(1.0f, 1.7f), y = h.y1 - .3f;
      const vec2 o = c[0].out + in * s;
      const vec3 A = up(o, y), I = up(in * l, 0), W = up(side * .27f, 0), H{0, t - y, 0};
      m.st = style == HS_BRICK || h.seed % 5 == 0 ? S(rgb(0x9a6a50) * r.r(.8f, 1), M_BRICK, .9f) : S(bareCol * 1.05f, M_STONE, .9f, 0, .3f);
      m.quad(A + W, A - W, A - W + H, A + W + H);
      m.quad(A - W, A - W + I, A - W + I + H, A - W + H);
      m.quad(A + W + I, A + W, A + W + H, A + W + I + H);
      if (nr) {
        m.quad(A - W + I, A + W + I, A + W + I + H, A - W + I + H);
        m.st = S(bareCol * .9f, M_PLAIN, .9f);
        m.X = frameAt(o, 0, in);
        m.bbox({-.06f, t - .04f, -.33f}, {l + .06f, t + .10f, .33f}, 4);
        const int pots = std::max(2, (int)(l / .46f));
        for (int i = 0; i < pots; i++) {
          const float x = (i + .5f) * l / pots, H2 = r.r(.42f, .72f);
          if (r.chance(.1f)) continue;
          m.st = S(rgb(r.chance(.75f) ? 0xb0603c : 0x8c8a84) * r.r(.8f, 1.1f), M_PLAIN, .85f);
          m.cyl({x, t + .10f, 0}, {x, t + .10f + H2, 0}, .125f, .10f, 6, false);
        }
        m.X = mat4();
      } else
        m.quad(A - W + H, A - W + I + H, A + W + I + H, A + W + H);
    }
    if (nr) dressing(h, f, c, run, jut, top, wall, first, r);
    if (nr && h.ward >= 0) ward(h, c, run, first, h.y1 + parapet);
  }
  void solids(const City::Pt &a, const City::Pt &b, float lo, float hi) {
    Poly q{b.out, a.out, a.in, b.in};
    for (size_t j = 0; j < q.size() && q.size() > 2;)
      if (len(q[j] - q[(j + 1) % q.size()]) < .05f) q.erase(q.begin() + j); else j++;
    if (q.size() < 3) return;
    const float sg = polyArea(q);
    bool ok = fabsf(sg) > .2f;
    for (size_t j = 0; j < q.size(); j++) {
      const vec2 A = q[j], B = q[(j + 1) % q.size()], D = q[(j + 2) % q.size()];
      ok &= ((B.x - A.x) * (D.y - B.y) - (B.y - A.y) * (D.x - B.x)) * sg > -.01f;
    }
    if (ok) k.solidPoly(q, lo, hi, SF_CONCRETE);
    else {  // folded over: two triangles
      k.solidPoly({b.out, a.out, a.in}, lo, hi, SF_CONCRETE);
      k.solidPoly({b.out, a.in, b.in}, lo, hi, SF_CONCRETE);
    }
  }
  // What stands out from the walls of a house close by: cornice, balconies, bow windows, dormers, shop fronts.
  void dressing(const City::House &h, const Facade &f, const std::vector<City::Pt> &c, const std::vector<Run> &run, const std::vector<vec2> &jut, const std::vector<float> &top, vec3 wall, float first, Rng &r) {
    const int N = (int)c.size(), n = h.floors - 1, style = h.style;
    const bool cut = style == HS_STONE || style == HS_HAUSSMANN || style == HS_BOWS;
    const Finish trim = S(wall * 1.04f, M_PLAIN, .88f), iron = S(0x17191b, M_FENCE, .5f, 0, style == HS_HAUSSMANN || style == HS_BOWS || style == HS_STONE ? .8f : 1);
    // a moulding all along the front; prof: metres out and up from the wall, from its foot to its top
    auto course = [&](float y, std::initializer_list<vec2> prof, float in = 0) {
      std::vector<vec2> p(prof);
      auto at = [&](int i, vec2 q) {
        vec2 o = c[i].out;
        if (in > 0 && !i) o = o + norm(c[1].out - c[0].out) * in;
        if (in > 0 && i == N - 1) o = o + norm(c[N - 2].out - c[N - 1].out) * in;
        return up(o + jut[i] * q.x, y + q.y);
      };
      for (int i = 1; i < N; i++) {
        if (len(c[i].out - c[i - 1].out) < .05f) continue;
        for (size_t j = 1; j < p.size(); j++) m.quad(at(i - 1, p[j - 1]), at(i, p[j - 1]), at(i, p[j]), at(i - 1, p[j]));
      }
      for (int e : {0, N - 1}) {  // its two ends
        std::vector<vec3> w;
        for (vec2 q : p) w.push_back(at(e, q));
        int j = e ? N - 2 : 1;
        while (j > 0 && j < N - 1 && len(c[j].out - c[e].out) < .05f) j += e ? -1 : 1;
        sheetOf(w, up(c[e].out * 2.f - c[j].out, y));
      }
    };
    m.st = trim;
    if (cut) {
      course(h.y1, {{0, -.36f}, {.12f, -.34f}, {.16f, -.16f}, {.42f, -.10f}, {.46f, .04f}, {0, .10f}});
      course(first, {{0, -.20f}, {.13f, -.16f}, {.17f, .02f}, {0, .06f}});
    } else if (style == HS_BRICK)
      course(h.y1, {{0, -.30f}, {.26f, -.26f}, {.30f, .02f}, {0, .06f}});
    else if (style < HS_BRICK)
      course(h.y1, {{0, -.22f}, {.20f, -.16f}, {.24f, 0}, {0, .04f}}), course(first, {{0, -.10f}, {.07f, -.08f}, {.07f, .04f}, {0, .06f}});
    if (f.roof != Facade::FLAT && f.roof != Facade::SETBACK) {  // the gutter
      m.st = S(0x6f777c, M_METAL, .5f, 0, .4f);
      const float o = cut ? .40f : .20f;
      course(h.y1, {{o, .05f}, {o + .10f, .08f}, {o + .10f, .17f}, {o - .02f, .15f}});
    }
    // balconies all along
    const bool own = style != HS_SLAB && (style != HS_FRESH || (h.bal & 8));
    for (int k_ = 0; k_ < n && own; k_++) {
      if (!((k_ == 1 && (h.bal & 1)) || (k_ == n - 1 && (h.bal & 2)) || (k_ == 0 && (h.bal & 4)) || ((h.bal & 8) && k_ % 2 == 1))) continue;
      const float y = first + k_ * f.F, out = cut ? .80f : style == HS_FRESH ? 1.25f : .55f, in = .16f;
      m.st = trim;
      course(y, {{0, -.20f}, {out - .10f, -.17f}, {out - .04f, -.10f}, {out, -.04f}, {out, 0}, {0, .02f}}, in);
      m.st = iron;
      const float g = out - .07f;
      auto at = [&](int i, float v) {
        vec2 o = c[i].out;
        if (!i) o = o + norm(c[1].out - c[0].out) * (in + .04f);
        if (i == N - 1) o = o + norm(c[N - 2].out - c[N - 1].out) * (in + .04f);
        return o + jut[i] * v;
      };
      float s = 0;
      for (int i = 1; i < N; i++) {
        const vec2 a = at(i - 1, g), b = at(i, g);
        const float l = len(b - a);
        if (l < .05f) continue;
        m.quadUV(up(a, y), up(b, y), up(b, y + .98f), up(a, y + .98f), {s, 0, s + l, .84f});
        s += l;
      }
      for (int e : {0, N - 1}) m.quadUV(up(at(e, 0), y), up(at(e, g), y), up(at(e, g), y + .98f), up(at(e, 0), y + .98f), {0, 0, g, .84f});
      if (cut) {  // on stone brackets, one between every two windows
        m.st = trim;
        for (auto &q : run)
          for (int j = q.blank ? 99 : 0; j <= q.nb; j++) {
            vec2 u;
            const float x = clampf(j * f.bay, .32f, q.W - .32f);
            const vec2 p = spot(c, q, x, &u);
            m.X = frameAt(p, y, u);
            m.bbox({-.09f, -.34f, 0}, {.09f, -.19f, .60f}, 8 | 16), m.bbox({-.08f, -.52f, 0}, {.08f, -.34f, .34f}, 8 | 16);
            m.X = mat4();
          }
      }
    }
    for (auto &q : run) {
      if (q.blank) continue;
      const float shrink = q.L / q.W;
      // bow windows
      if (style == HS_BOWS && n >= 4 && q.nb >= 3) {
        const float y0 = first + f.F, y1 = first + (n - 1) * f.F - .12f, w = std::min(1.32f, f.bay * shrink * .5f), w1 = w - .38f, d = .66f;
        for (int j : {q.nb >= 5 ? 1 : q.nb / 2, q.nb >= 5 ? q.nb - 2 : -1}) {
          if (j < 0) continue;
          vec2 u;
          const vec2 p = spot(c, q, (j + .5f) * f.bay, &u);
          const mat4 X = frameAt(p, 0, u);
          const float uc = q.u0 + (j + .5f) * f.bay;
          m.X = X;
          m.st = front(wall * 1.02f, style, 0, n, 0);
          face({-w1, y0, d}, {w1, y0, d}, {w1, y1, d}, {-w1, y1, d}, {uc - w1, y0 - first}, {uc + w1, y0 - first}, {uc + w1, y1 - first}, {uc - w1, y1 - first});
          m.st = front(wall * 1.02f, style, BLANK, n, 0);
          face({-w, y0, 0}, {-w1, y0, d}, {-w1, y1, d}, {-w, y1, 0}, {uc, y0 - first}, {uc + .7f, y0 - first}, {uc + .7f, y1 - first}, {uc, y1 - first});
          face({w1, y0, d}, {w, y0, 0}, {w, y1, 0}, {w1, y1, d}, {uc, y0 - first}, {uc + .7f, y0 - first}, {uc + .7f, y1 - first}, {uc, y1 - first});
          m.st = trim;
          m.quad({-w * .5f, y0 - .75f, .02f}, {w * .5f, y0 - .75f, .02f}, {w1, y0, d}, {-w1, y0, d});
          m.quad({-w * .5f, y0 - .75f, .02f}, {-w1, y0, d}, {-w, y0, 0}, {-w, y0, 0}), m.quad({w1, y0, d}, {w * .5f, y0 - .75f, .02f}, {w, y0, 0}, {w, y0, 0});
          for (int e = 0; e < n - 2; e++) m.bbox({-w1 - .06f, y0 + e * f.F - .07f, d - .1f}, {w1 + .06f, y0 + e * f.F + .07f, d + .07f}, 16);
          m.quad({-w1, y1, d}, {w1, y1, d}, {w, y1 + .1f, 0}, {-w, y1 + .1f, 0});
          m.X = mat4();
        }
      }
      // dormers
      if (f.roof == Facade::MANSARD && n > 1) {
        const vec3 cheek = rgb(0x7c868e);
        const float w = style == HS_BOWS ? .66f : .60f, y0 = h.y1 + .22f, y1 = h.y1 + 2.12f, sl = f.run / f.rise;
        for (int j = 0; j < q.nb; j++) {
          vec2 u;
          const vec2 p = spot(c, q, (j + .5f) * f.bay, &u);
          float t = 1e9f;
          for (int i = q.a; i <= q.b; i++)
            if (len(c[i].out - p) < 3 || i == q.a || i == q.b) t = std::min(t, len(c[i].out - p) < 3 ? top[i] : t);
          if (t < h.y1 + f.rise - .2f) continue;
          m.X = frameAt(p, 0, u);
          const float zf = -.06f, zb = -(y1 - h.y1) * sl;
          m.st = S(wall * (style == HS_BOWS ? 1.f : .98f), M_PLAIN, .85f);
          m.bbox({-w, y0, zf - .12f}, {-.40f, y1, zf}, 4 | 8 | 16), m.bbox({.40f, y0, zf - .12f}, {w, y1, zf}, 4 | 8 | 16), m.bbox({-.40f, y1 - .24f, zf - .12f}, {.40f, y1, zf}, 8 | 16 | 1 | 2);
          m.st = S(0xffffff, M_WINDOW, .1f);
          const float uw = (h.seed % 89 + j * 5) * 3.1f + 1.55f;
          m.quadUV({-.40f, y0, zf - .08f}, {.40f, y0, zf - .08f}, {.40f, y1 - .24f, zf - .08f}, {-.40f, y1 - .24f, zf - .08f}, {uw - .68f, .9f, uw + .68f, 2.7f});
          m.st = S(0xe9e6dc, M_PLAIN, .6f);
          m.bbox({-.03f, y0, zf - .08f}, {.03f, y1 - .24f, zf - .04f}, 4 | 8 | 16), m.bbox({-.40f, y0 + 1.0f, zf - .08f}, {.40f, y0 + 1.05f, zf - .045f}, 1 | 2 | 4 | 16);
          m.st = S(cheek, M_METAL, .55f, 0, .25f);
          for (float g : {-1.f, 1.f}) sheetOf({{g * w, y0, zf}, {g * w, y1, zf}, {g * w, y1, zb}}, {g * 9, y1, zf});
          m.bbox({-w - .10f, y1, zb - .1f}, {w + .10f, y1 + .11f, zf + .10f}, 16);
          m.X = mat4();
        }
      }
      if (q.lay & 128)  // shops
        for (int j = 0; j < q.nb;) {
          if (Facade::kind(q.lay, j) != 2) {
            j++;
            continue;
          }
          int e = j + 1;
          while (e < q.nb && Facade::kind(q.lay, e) == 2 && Facade::unit(q.lay, e) == Facade::unit(q.lay, j)) e++;
          shop(h, f, c, q, j, e, first);
          j = e;
        }
      if (!(q.lay & 64) && f.bay * q.nb > 2) {  // the number beside the door
        vec2 u;
        const vec2 p = spot(c, q, ((q.lay & 3) + .5f) * f.bay, &u);
        m.X = frameAt(p, P.land(p.x, p.y) + CURB, u);
        ParisSigns::plate(m, h.seed % ParisSigns::NUMBERS, {cut ? 1.32f : .84f, 2.42f, .012f});
        m.X = mat4();
      }
    }
  }
  // The entrance and the signs of a hospital or a police station, on the house in the middle of it.
  void ward(const City::House &h, const std::vector<City::Pt> &c, const std::vector<Run> &run, float first, float roof) {
    const City::Ward &w = C.ward[h.ward];
    if (w.house < 0 || &C.house[w.house] != &h) return;
    const vec2 f{cosf(w.yaw), sinf(w.yaw)};
    const Run *q = nullptr;
    for (auto &e : run) {
      const vec2 d = c[e.b].out - c[e.a].out;
      if (dot(vec2{-d.y, d.x}, f) > .5f * len(d) && (!q || e.L > q->L)) q = &e;
    }
    if (!q || q->L < 3) return;
    vec2 u;
    float best = 1e9f, x = 0;
    const float W = std::min(w.law ? 1.9f : 6.4f, q->L - .5f), k_ = q->W / q->L;
    for (float s = W * .5f + .2f; s <= q->L - W * .5f - .2f + 1e-3f; s += .25f)
      if (const float d = len(spot(c, *q, s * k_) - w.p); d < best) best = d, x = s;
    if (best > 1e8f) x = q->L * .5f;
    const vec2 p = spot(c, *q, x * k_, &u), out{-u.y, u.x};
    const float y = P.land(p.x + out.x, p.y + out.y) + CURB, H = std::min(3.0f, first - y - .7f), a = W * .5f;
    float room = 0;  // how deep the pavement is
    while (room < 5 && P.zone(p.x + out.x * (room + .4f), p.y + out.y * (room + .4f)) >= 0) room += .2f;
    m.X = frameAt(p, y, u);
    const Finish white = S(0xe9e9e4, M_PLAIN, .45f), steel = S(0xb4babd, M_METAL, .35f, 0, .5f), blue = S(0x1c4b96, M_PLAIN, .35f), glow = S(0xfff3dc, M_GLOW, .4f, .5f);
    auto print = [&](vec4 uv, vec3 o, vec3 r, float wide, float tall, float lit, vec3 col = {1, 1, 1}) {  // o: its middle, r: to the right as one reads it
      m.st = S(col, M_SIGN, .35f, lit);
      const vec3 e = r * (wide * .5f), t{0, tall * .5f, 0};
      m.quadUV(o - e - t, o + e - t, o + e + t, o - e + t, uv);
    };
    const bool law = w.law;
    if (law) {
      m.st = blue;
      for (float g : {-1.f, 1.f}) m.bbox({g * a - .14f, -.3f, 0}, {g * a + .14f, H, .16f}, 4);
      m.bbox({-a - .14f, H - .2f, 0}, {a + .14f, H, .16f}, 0);
      m.bbox({-a - .7f, H + .05f, 0}, {a + .7f, H + .67f, .22f}, 16);
      print(ParisSigns::police, {0, H + .36f, .232f}, {1, 0, 0}, 3.0f, .48f, .25f);
      m.st = S(0x20303f, M_PLAIN, .4f);
      m.quad({-a + .14f, 0, .03f}, {a - .14f, 0, .03f}, {a - .14f, H - .2f, .03f}, {-a + .14f, H - .2f, .03f});
      m.st = S(0xffffff, M_WINDOW, .1f);
      for (float g : {-1.f, 1.f}) m.quadUV({g * .37f - .27f, .9f, .045f}, {g * .37f + .27f, .9f, .045f}, {g * .37f + .27f, 2.1f, .045f}, {g * .37f - .27f, 2.1f, .045f}, {1.1f, 1.0f, 1.6f, 2.2f});
      m.st = steel;
      for (float g : {-1.f, 1.f}) m.bbox({g * .10f - .02f, .85f, .05f}, {g * .10f + .02f, 1.35f, .10f}, 0);
      // the flag over the door
      const vec3 A{-a - .4f, H + .9f, .05f}, B = A + vec3{0, 1.25f, 1.25f};
      m.st = S(0xd8d4c8, M_METAL, .4f, 0, .6f);
      m.cyl(A, B, .022f, .018f, 6, true);
      static const unsigned TRI[3] = {0x1c3f94, 0xf2f2ee, 0xd02430};
      for (int i = 0; i < 3; i++) {
        m.st = S(TRI[i], M_CLOTH, .85f);
        const vec3 s = lerp(B, A, .02f + i * .22f), e = lerp(B, A, .02f + (i + 1) * .22f), d{0, -.95f, 0};
        for (int g = 0; g < 2; g++) g ? m.quad(s + d, e + d, e, s) : m.quad(e + d, s + d, s, e);
      }
      m.st = steel;
      m.bbox({a + .55f, H + 1.0f, 0}, {a + .61f, H + 1.06f, .3f}, 16);
      m.st = S(0x1c3fa8, M_GLOW, .3f, .02f);  // the blue lantern
      m.bbox({a + .43f, H + .84f, .29f}, {a + .73f, H + 1.28f, .59f}, 0);
      m.st = S(0x202428, M_METAL, .5f);
      m.bbox({a + .40f, H + 1.28f, .26f}, {a + .76f, H + 1.34f, .62f}, 0), m.bbox({a + .40f, H + .80f, .26f}, {a + .76f, H + .84f, .62f}, 0);
      for (float x_ : {a + .41f, a + .72f})
        for (float z_ : {.27f, .58f}) m.bbox({x_, H + .84f, z_}, {x_ + .03f, H + 1.28f, z_ + .03f}, 4 | 8);
      k.lights.push_back({up(p + out * .8f, y + H + 1.1f), vec3{.25f, .45f, 1} * 2.2f, 7, {0, 0, 0}, 0});
    } else {
      const float D = clampf(room - .9f, 1.2f, 2.6f);
      m.st = white;
      for (float g : {-1.f, 1.f}) m.bbox({g * (a - .16f) - .16f, -.4f, 0}, {g * (a - .16f) + .16f, H, .30f}, 4);
      m.st = S(0xffffff, M_SHOPWIN, .1f);  // the hall behind the glass
      m.quadUV({-a + .32f, .02f, .12f}, {a - .32f, .02f, .12f}, {a - .32f, H, .12f}, {-a + .32f, H, .12f}, {13 * 25.2f + 3.1f, .02f, 13 * 25.2f + 3.1f + W - .64f, H});
      m.st = steel;
      const float dw = std::min(1.15f, a * .4f);  // sliding doors
      for (float s : {-dw, 0.f, dw}) m.bbox({s - .035f, 0, .10f}, {s + .035f, H, .19f}, 4 | 8 | 16);
      for (float s = dw + 1.2f; s < a - .5f; s += 1.2f)
        for (float g : {-1.f, 1.f}) m.bbox({g * s - .025f, 0, .10f}, {g * s + .025f, H, .17f}, 4 | 8 | 16);
      m.bbox({-a + .32f, 2.2f, .10f}, {a - .32f, 2.28f, .19f}, 16 | 1 | 2);
      m.st = S(0x1c4b96, M_PLAIN, .4f);
      m.bbox({-a + .32f, 1.02f, .12f}, {a - .32f, 1.10f, .135f}, 16 | 1 | 2);
      m.st = white;  // the canopy, hung from two rods
      m.bbox({-a - .25f, H, 0}, {a + .25f, H + .16f, D}, 16);
      m.st = glow;
      for (float s : {-a * .55f, a * .55f}) m.quad({s - .7f, H - .004f, .55f}, {s + .7f, H - .004f, .55f}, {s + .7f, H - .004f, .75f}, {s - .7f, H - .004f, .75f});
      m.st = steel;
      for (float g : {-1.f, 1.f}) m.cyl({g * (a - .3f), H + 1.9f, .02f}, {g * (a - .3f), H + .7f, D - .2f}, .02f, .02f, 5, false);
      m.st = blue;
      m.bbox({-a - .3f, H - .04f, D}, {a + .3f, H + .68f, D + .12f}, 0);
      const float tw = std::min(W + .3f, 5.6f);
      print(ParisSigns::care[h.ward], {0, H + .32f, D + .132f}, {1, 0, 0}, tw, tw * 52 / 512, .22f);
      k.lights.push_back({up(p + out * (D * .5f), y + H - .35f), vec3{1, .93f, .80f} * 5.f, 9, {0, 0, 0}, 0});
      // the red board of the emergency entrance
      const float side = x + a + 3.6f < q->L ? 1.f : x - a - 3.6f > 0 ? -1.f : 0;
      if (side) {
        const float s = side * (a + 2.0f);
        m.st = S(0xb8141c, M_PLAIN, .35f);
        m.bbox({s - 1.45f, H - .55f, 0}, {s + 1.45f, H + .05f, .12f}, 16);
        print(ParisSigns::urgent, {s, H - .25f, .132f}, {1, 0, 0}, 2.7f, .46f, .3f);
      }
      // a lit square with a white cross out over the pavement, to be seen from both ends of the street
      const float bx = x - a - .8f > 0 ? -a - .55f : a + .3f, by = first + 1.1f - y;
      m.st = steel;
      for (float t : {.25f, 1.05f}) m.bbox({bx - .03f, by + t, 0}, {bx + .03f, by + t + .06f, .32f}, 16);
      m.st = blue;
      m.bbox({bx - .09f, by - .05f, .27f}, {bx + .09f, by + 1.73f, 1.60f}, 0);
      print(ParisSigns::cross, {bx + .094f, by + .84f, .935f}, {0, 0, -1}, 1.25f, 1.67f, .35f);
      print(ParisSigns::cross, {bx - .094f, by + .84f, .935f}, {0, 0, 1}, 1.25f, 1.67f, .35f);
      k.lights.push_back({up(p + u * bx + out * 1.2f, y + by + .8f), vec3{.55f, .72f, 1} * 2.4f, 8, {0, 0, 0}, 0});
      // letters along the edge of the roof
      const float L = std::min(q->L - .6f, 8.4f), hy = roof - y;
      if (L > 4) {
        m.st = S(0x3a3f44, M_METAL, .5f, 0, .4f);
        const float t = L * 60 / 420;
        const float cx = clampf(q->L * .5f, L * .5f, q->L - L * .5f) - x;  // over the middle of the front, wherever the entrance is
        m.X = frameAt(spot(c, *q, (x + cx) * k_), y, u);
        for (float s = -L * .5f + .4f; s < L * .5f; s += 1.4f) m.bbox({s - .03f, hy - .1f, -.10f}, {s + .03f, hy + .35f + t, -.04f}, 4);
        m.bbox({-L * .5f, hy + .30f, -.09f}, {L * .5f, hy + .35f, -.03f}, 0), m.bbox({-L * .5f, hy + .33f + t, -.09f}, {L * .5f, hy + .38f + t, -.03f}, 0);
        print(ParisSigns::hospital, {0, hy + .34f + t * .5f, 0}, {1, 0, 0}, L, t, .16f, rgb(0x2f6fd8));
      }
    }
    m.X = mat4();
  }
  void stall(float s, float y, bool flowers, Rng &r) {
    static const unsigned FRUIT[8] = {0xc8342a, 0xe08a1c, 0xd8c23a, 0x5a8a34, 0x7a2c50, 0x8ab04a, 0xe06a28, 0xb8a070}, BLOOM[6] = {0xe0406a, 0xf0d040, 0xf4f0ea, 0xb060c0, 0xe87830, 0xd02838};
    if (flowers) {
      for (float z : {.42f, .74f}) {
        const float x = s + r.r(-.06f, .06f), h = z < .5f ? .34f : .02f;
        m.st = S(0x6a7074, M_METAL, .5f, 0, .5f);
        m.cyl({x, y + h, z}, {x, y + h + .32f, z}, .12f, .15f, 8, false);
        const vec3 col = rgb(BLOOM[r.i(6)]);
        for (int i = 0; i < 9; i++) {
          const float a = r.r(0, TAU), q = r.r(0, .15f);
          m.st = S(i < 3 ? vec3{.12f, .26f, .08f} : col * r.r(.8f, 1.1f), M_LEAF, .8f);
          const vec3 c{x + cosf(a) * q, y + h + .40f + r.r(0, .16f), z + sinf(a) * q}, u = norm(vec3{cosf(a * 3), .3f, sinf(a * 3)}) * .11f, v = norm(cross(u, vec3{sinf(a), .4f, cosf(a)})) * .11f;
          const uint32_t b = m.vert(c - u - v, {0, 1, 0}, {(float)i, 0});
          m.vert(c + u - v, {0, 1, 0}, {i + 1.f, 0}), m.vert(c + u + v, {0, 1, 0}, {i + 1.f, 1}), m.vert(c - u + v, {0, 1, 0}, {(float)i, 1});
          m.tri(b, b + 1, b + 2), m.tri(b, b + 2, b + 3);
        }
      }
      return;
    }
    m.st = S(0x9a7a50, M_WOOD, .8f);
    m.bbox({s - .33f, y, .22f}, {s + .33f, y + .42f, .34f}, 4), m.bbox({s - .33f, y, .72f}, {s + .33f, y + .26f, .84f}, 4);
    m.quad({s - .34f, y + .30f, .98f}, {s + .34f, y + .30f, .98f}, {s + .34f, y + .62f, .22f}, {s - .34f, y + .62f, .22f});
    m.quad({s - .34f, y + .20f, .98f}, {s + .34f, y + .20f, .98f}, {s + .34f, y + .38f, .98f}, {s - .34f, y + .38f, .98f});
    const int a = r.i(8), b = (a + 1 + r.i(6)) % 8;
    for (int i = 0; i < 12; i++) {
      const float v = (i / 4 + .5f) / 3, x = s - .25f + (i % 4) * .165f;
      m.st = S(rgb(FRUIT[i / 4 == 1 ? b : a]) * r.r(.85f, 1.1f), M_PLAIN, .45f);
      m.box({x, y + lerp(.335f, .625f, v), lerp(.94f, .26f, v)}, {.075f, .055f, .11f}, 4);
    }
  }
  // A shop on the bays from b0 up to b1 of a stretch: painted wood round a pane, its name above, a blind out over the pavement.
  void shop(const City::House &h, const Facade &f, const std::vector<City::Pt> &c, const Run &q, int b0, int b1, float first) {
    const int un = Facade::unit(q.lay, b0);
    Rng r(h.seed * 31 + (int)q.u0 + un * 7 + 5);
    r.f();
    const vec2 A = spot(c, q, b0 * f.bay + (b0 ? .05f : .10f)), B = spot(c, q, b1 * f.bay - (b1 < q.nb ? .05f : .10f)), d = B - A;
    const float w = len(d);
    if (w < 1.7f) return;
    const vec2 u = d * (1 / w), o{-u.y, u.x};
    float bulge = 0, hi = -1e9f, lo = 1e9f;
    for (int i = q.a; i <= q.b; i++)
      if (const float s = dot(c[i].out - A, u); s > 0 && s < w) bulge = std::max(bulge, dot(c[i].out - A, o));
    for (float s : {0.f, w * .5f, w}) {
      const vec2 p = A + u * s + o * .3f;
      const float y = P.land(p.x, p.y) + CURB;
      hi = std::max(hi, y), lo = std::min(lo, y);
    }
    const float y = hi + .02f, room = first - .10f - y;
    if (room < 2.3f) return;
    const float H = std::min(3.28f, room), F = H - .56f, D = -(y - lo) - .2f;  // top of the front, foot of its name board, foot of it all
    m.X = frameAt(A + o * (bulge + .015f), y, u);
    const vec3 col = Facade::paint(q.lay, un);
    const int trade = ShopTrade::pick(r);
    const ShopTrade &t = ShopTrade::of(trade);
    const bool closed = r.chance(.07f), cafe = trade < 2, blind = Facade::awning(q.lay, un) || cafe;
    const Finish wood = S(col * r.r(.95f, 1.08f), M_PLAIN, .45f), dark = S(col * .72f, M_PLAIN, .5f);
    const bool rightDoor = r.chance(.5f);
    const float dw = .96f, dx = w < 3 ? (rightDoor ? w - .18f - dw : .18f) : r.chance(.4f) ? (w - dw) * .5f : rightDoor ? w - .18f - dw : .18f;
    m.st = wood;
    m.bbox({0, D, 0}, {.16f, F, .15f}, 4 | 8 | 16), m.bbox({w - .16f, D, 0}, {w, F, .15f}, 4 | 8 | 16);
    m.bbox({0, F, 0}, {w, H - .06f, .19f}, 16);
    m.bbox({-.03f, H - .06f, 0}, {w + .03f, H, .27f}, 16);
    m.st = dark;
    if (dx > .3f) m.bbox({.16f, D, 0}, {dx - .05f, .52f, .11f}, 4 | 16);
    if (dx + dw < w - .3f) m.bbox({dx + dw + .05f, D, 0}, {w - .16f, .52f, .11f}, 4 | 16);
    m.st = wood;
    for (float x : {dx - .05f, dx + dw - .02f}) m.bbox({x, D, 0}, {x + .07f, F, .12f}, 4 | 8 | 16);
    if (closed) {
      m.st = S(0x9aa0a2, M_CORRUGATE, .6f);
      m.quad({.16f, .02f, .08f}, {w - .16f, .02f, .08f}, {w - .16f, F, .08f}, {.16f, F, .08f});
    } else {
      m.st = S(0xffffff, M_SHOPWIN, .1f);
      const float u0 = t.inside * 25.2f + 2.8f + r.r(0, 6);
      m.quadUV({.16f, .52f, .04f}, {w - .16f, .52f, .04f}, {w - .16f, F, .04f}, {.16f, F, .04f}, {u0, .52f, u0 + w - .32f, F});
      m.quadUV({dx, .02f, .04f}, {dx + dw, .02f, .04f}, {dx + dw, .52f, .04f}, {dx, .52f, .04f}, {u0 + dx - .16f, .02f, u0 + dx + dw - .16f, .52f});
      m.st = wood;
      m.bbox({dx, .02f, .03f}, {dx + dw, .24f, .08f}, 16), m.bbox({dx, 2.04f, .03f}, {dx + dw, 2.12f, .09f}, 16), m.bbox({dx, .24f, .03f}, {dx + .08f, 2.04f, .08f}, 4 | 8 | 16), m.bbox({dx + dw - .09f, .24f, .03f}, {dx + dw - .02f, 2.04f, .08f}, 4 | 8 | 16);
      m.st = S(0xb8a060, M_METAL, .35f, 0, .8f);
      m.bbox({dx + dw - .16f, .85f, .08f}, {dx + dw - .13f, 1.25f, .12f}, 16);
      m.st = wood;
      for (float s : {.16f, dx + dw + .05f}) {  // glazing bars
        const float e = s < dx ? dx - .05f : w - .16f;
        for (int i = 1, k_ = (int)((e - s) / 1.5f + .5f); i < k_; i++) m.bbox({s + (e - s) * i / k_ - .025f, .52f, .03f}, {s + (e - s) * i / k_ + .025f, F, .09f}, 4 | 8 | 16);
      }
    }
    const bool pale = dot(col, vec3{.3f, .6f, .1f}) > .5f;
    if (blind && !closed) {
      const vec3 cl = Facade::cloth(q.lay, un);
      const bool stripes = r.chance(.35f);
      const int k_ = stripes ? std::max(3, (int)(w / .5f)) | 1 : 1;
      const float yo = 2.24f, zo = r.r(1.0f, 1.35f), a = .06f, b = w - .06f;
      for (int i = 0; i < k_; i++) {
        const float p = lerp(a, b, (float)i / k_), s = lerp(a, b, (i + 1.f) / k_);
        m.st = S(i & 1 ? vec3{.80f, .77f, .70f} : cl, M_CLOTH, .85f);
        m.quad({p, yo, zo}, {s, yo, zo}, {s, F + .02f, .2f}, {p, F + .02f, .2f});
        m.quad({p, yo - .22f, zo}, {s, yo - .22f, zo}, {s, yo, zo}, {p, yo, zo});
      }
    }
    ParisSigns::name(m, trade, r, {w * .5f, (F + H - .06f) * .5f, .196f}, w - .3f, H - .06f - F, pale);
    if (!closed) {
      auto open = [&](float s, float out, float &g) {  // is this spot on the pavement, with room to walk past?
        const vec2 p = A + u * s + o * (bulge + out), e = p + o * 2.0f;
        g = P.land(p.x, p.y) + CURB;
        return P.zone(p.x, p.y) >= 0 && P.zone(e.x, e.y) >= 0 && C.soilAt(e.x, e.y) == City::PAVED && !plants().treeBy(p, 1.1f) && !plants().itemBy(p, 1.6f);
      };
      const float yaw = atan2f(o.y, o.x);
      float g;
      if (cafe || (trade == 2 && r.chance(.35f))) {
        const bool shade = !cafe && r.chance(.6f);
        for (float s = .75f; s < w - .6f; s += shade ? 1.9f : 1.35f)
          if (fabsf(s - dx - dw * .5f) > 1.05f && open(s, 1.0f, g)) {
            const vec2 p = A + u * s + o * (bulge + 1.0f);
            k.prop(shade ? PR_PARASOL : PR_CAFESET, {p.x, g, p.y}, yaw);
          }
      }
      if ((trade == 2 || trade == 3) && r.chance(.5f) && open(dx + (dx > w * .5f ? -.5f : dw + .5f), .75f, g)) {
        const vec2 p = A + u * (dx + (dx > w * .5f ? -.5f : dw + .5f)) + o * (bulge + .75f);
        k.prop(PR_AFRAME, {p.x, g, p.y}, yaw + PI / 2);
      }
      if (trade == 5 || trade == 16)  // crates of fruit, buckets of flowers
        for (float s = .45f; s < w - .4f; s += .72f)
          if (fabsf(s - dx - dw * .5f) > .85f && open(s, .5f, g)) {
            stall(s, g - y, trade == 16, r);
            const vec2 q = A + u * s + o * (bulge + .6f);
            k.solid(SOL_BOX, {q.x, 0, q.y}, {.34f, 0, .38f}, atan2f(u.y, u.x), g - .1f, g + .6f, g + .6f, SF_WOOD, true);
          }
    }
    if (t.blade && !closed) ParisSigns::blade(m, t.blade, {r.chance(.5f) ? .05f : w - .05f, std::min(H + .42f, room + .5f), 0});
    m.X = mat4();
  }
  static Finish setts() { return S(0x8f897f, M_PAVER, .85f, 0, 1); }
  // One side of something closed: seen from outside, wherever its corners begin. in: any point inside.
  void shut(vec3 a, vec3 b, vec3 c, vec3 d, vec3 in) {
    if (dot(cross(c - a, d - b), (a + b + c + d) * .25f - in) < 0) m.quad(d, c, b, a); else m.quad(a, b, c, d);
  }
  void alley(int i) {
    const Paris::Walk &w = P.walk[i];
    std::vector<vec2> p;
    for (vec2 q : w.p)
      if (p.empty() || len(q - p.back()) > .3f) p.push_back(q);
    if (p.size() < 2) return;
    std::vector<float> d{0};
    for (size_t k = 1; k < p.size(); k++) d.push_back(d[k - 1] + len(p[k] - p[k - 1]));
    auto at = [&](float s, vec2 *u) {
      size_t k = 1;
      while (k + 1 < p.size() && d[k] < s) k++;
      const vec2 e = (p[k] - p[k - 1]) * (1 / (d[k] - d[k - 1]));
      if (u) *u = e;
      return p[k - 1] + e * (s - d[k - 1]);
    };
    std::vector<vec2> side(p.size());  // across, at the bends halfway between the two parts
    for (size_t k = 0; k < p.size(); k++) {
      const vec2 a = k ? norm(p[k] - p[k - 1]) : norm(p[1] - p[0]), b = k + 1 < p.size() ? norm(p[k + 1] - p[k]) : a, n = a + b;
      const float L = len(n);
      side[k] = L < .5f ? vec2{-a.y, a.x} : vec2{-n.y, n.x} * (1 / L * std::min(1.6f, 2 / L));
    }
    const float H = w.park && !w.steps ? 1.6f : w.half(), L = d.back();
    auto free = [&](float s, float margin) {  // is it all pavement here, and the kerb some way off?
      vec2 u;
      const vec2 c = at(clampf(s, 0, L), &u), n = vec2{-u.y, u.x} * H;
      for (vec2 q : {c + n, c - n, c + u * margin, c - u * margin})
        if (P.zone(q.x, q.y) < 0) return false;
      return true;
    };
    auto across = [&](float s, float v) {
      size_t k = 1;
      while (k + 1 < p.size() && d[k] < s) k++;
      const float t = (s - d[k - 1]) / (d[k] - d[k - 1]);
      return p[k - 1] + (p[k] - p[k - 1]) * t + (side[k - 1] + (side[k] - side[k - 1]) * t) * v;
    };
    const float margin = w.steps ? 1.3f : 2.4f;
    if (!w.steps) {
      m.st = w.park ? S(0xa59882, M_SIDEWALK, .95f, 0, 1) : setts();
      for (size_t k = 1; k < p.size(); k++) {  // runs of open pavement within each straight part
        float from = -1;
        const int n = std::max(1, (int)ceilf((d[k] - d[k - 1]) / 1.2f));
        for (int j = 0; j <= n; j++) {
          const float a = lerp(d[k - 1], d[k], (float)j / n), b = lerp(d[k - 1], d[k], (j + 1.f) / n);
          const vec2 mid = at((a + b) * .5f, nullptr);
          const bool ok = j < n && free((a + b) * .5f, margin) && mine(mid) && (!w.park || C.soilAt(mid.x, mid.y) == City::COVER + Paris::PARK);
          if (ok && from < 0) from = a;
          if (!ok && from >= 0) quadOn(across(from, -H), across(from, H), across(a, H), across(a, -H), CURB + .065f), from = -1;
        }
      }
      return;
    }
    // Stairs: a riser wherever the land has gone up or down by one step, so that the treads are as deep as the slope wants them.
    const float R = .16f;
    auto land = [&](float s) { const vec2 q = at(s, nullptr); return P.land(q.x, q.y); };
    auto box = [&](float a, float b, float top, float h) {
      const vec2 A = across(a, -h), B = across(a, h), C_ = across(b, h), D = across(b, -h), mid = (A + C_) * .5f;
      if (!mine(mid)) return;
      const float lo = std::min({P.land(A.x, A.y), P.land(B.x, B.y), P.land(C_.x, C_.y), P.land(D.x, D.y)}) + CURB - .05f;
      auto v = [](vec2 q, float y) { return vec3{q.x, y, q.y}; };
      m.st = lime(.95f);
      const vec3 in = v(mid, (lo + top) * .5f);
      shut(v(B, top), v(C_, top), v(D, top), v(A, top), in);
      m.st = lime(.78f);
      shut(v(B, lo), v(A, lo), v(A, top), v(B, top), in), shut(v(D, lo), v(C_, lo), v(C_, top), v(D, top), in);
      m.st = lime(.84f);
      shut(v(C_, lo), v(B, lo), v(B, top), v(C_, top), in), shut(v(A, lo), v(D, lo), v(D, top), v(A, top), in);
      vec2 u;
      at((a + b) * .5f, &u);
      if (nr) k.solid(SOL_BOX, {mid.x, 0, mid.y}, {(b - a) * .5f, 0, h}, atan2f(u.y, u.x), lo - .2f, top, top, SF_CONCRETE);
    };
    for (float s = 0; s < L;) {  // each stretch between two kerbs
      while (s < L && !free(s, margin)) s += .25f;
      const float s0 = s;
      while (s < L && free(s, margin)) s += .25f;
      const float s1 = std::min(s, L);
      if (s1 - s0 < 1.5f) continue;
      float level = land(s0), from = s0, climb = 0;
      for (float t = s0; t < s1; t += .05f) {
        const float y = land(t);
        if (const float e = y - level; fabsf(e) >= R * .5f) {
          if (t - from > .04f && climb > 0) box(from, t, level + CURB + R * .5f + .02f, H);
          level += e > 0 ? R : -R, from = t, climb += R;
        }
      }
      if (climb < .9f) continue;
      // a handrail down the middle, in straight pieces
      std::function<void(float, float, int)> rail = [&](float a, float b, int deep) {
        if (b - a < 1.6f) return;
        float off = 0;
        vec2 ua, ub;
        const vec2 A = at(a, &ua), B = at(b, &ub);
        const float ya = land(a), yb = land(b);
        for (int j = 1; j < 8; j++) {
          const vec2 q = at(lerp(a, b, j / 8.f), nullptr);
          off = std::max({off, fabsf(land(lerp(a, b, j / 8.f)) - lerp(ya, yb, j / 8.f)), len(q - (A + (B - A) * (j / 8.f)))});
        }
        if (off > .10f && deep < 5) return rail(a, (a + b) * .5f - .1f, deep + 1), rail((a + b) * .5f + .1f, b, deep + 1);
        if (off > .16f || !mine((A + B) * .5f)) return;
        const vec3 lo{A.x, ya + CURB + 1.04f, A.y}, hi{B.x, yb + CURB + 1.04f, B.y};
        k.pipeRail(ya > yb ? lo : hi, ya > yb ? hi : lo, .03f, S(0x2c4034, M_METAL, .5f, 0, .5f), "Handrail", 2.2f);
      };
      const int n = std::max(1, (int)roundf((s1 - s0 - 1) / 13));
      if (nr)
        for (int j = 0; j < n; j++) rail(lerp(s0 + .5f, s1 - .5f, (float)j / n) + (j ? .7f : 0), lerp(s0 + .5f, s1 - .5f, (j + 1.f) / n) - (j + 1 < n ? .7f : 0), 0);
    }
  }
  void railings(int t) {  // round a park: a low stone wall, iron bars on it, a post every few metres
    for (auto &e : C.fence[t]) {
      const vec2 d = e.b - e.a;
      const float L = len(d), H = 1.75f, W = .09f, PL = .32f;
      const vec2 u = d * (1 / L), n = vec2{-u.y, u.x} * W;
      const float ya = P.land(e.a.x, e.a.y) + CURB, yb = P.land(e.b.x, e.b.y) + CURB;
      auto v = [](vec2 p, float y) { return vec3{p.x, y, p.y}; };
      if (nr) {
        const vec3 in = v((e.a + e.b) * .5f, (ya + yb) * .5f);
        m.st = lime(.86f);
        shut(v(e.b + n, yb - .3f), v(e.a + n, ya - .3f), v(e.a + n, ya + PL), v(e.b + n, yb + PL), in);
        shut(v(e.a - n, ya - .3f), v(e.b - n, yb - .3f), v(e.b - n, yb + PL), v(e.a - n, ya + PL), in);
        shut(v(e.a - n, ya + PL), v(e.b - n, yb + PL), v(e.b + n, yb + PL), v(e.a + n, ya + PL), in);
        shut(v(e.a + n, ya - .3f), v(e.a - n, ya - .3f), v(e.a - n, ya + PL), v(e.a + n, ya + PL), in);
        shut(v(e.b - n, yb - .3f), v(e.b + n, yb - .3f), v(e.b + n, yb + PL), v(e.b - n, yb + PL), in);
        m.st = S(0x22332a, M_METAL, .5f, 0, .5f);
        for (vec2 p : {e.a, e.b}) {
          const float y = P.land(p.x, p.y) + CURB + PL;
          m.cyl(v(p, y), v(p, y + H + .08f), .03f, .03f, 6);
          m.ball(v(p, y + H + .11f), {.045f, .055f, .045f}, 6, 4);
        }
        k.solid(SOL_BOX, v((e.a + e.b) * .5f, 0), {L * .5f, 0, W}, atan2f(u.y, u.x), std::min(ya, yb) - .3f, std::max(ya, yb) + PL + H, std::max(ya, yb) + PL + H, SF_METAL, true);
      }
      m.st = S(0x22332a, M_FENCE, .5f, 0, 1);
      m.quadUV(v(e.a, ya + PL), v(e.b, yb + PL), v(e.b, yb + PL + H), v(e.a, ya + PL + H), {0, 0, L, .84f});
    }
  }
  void graves(int t) {
    static const unsigned STONE[6] = {0x9c9a94, 0x86857f, 0xb1aa9b, 0x6f706e, 0xa39a88, 0x5c5f60};
    if (nr) {
      m.st = setts();
      for (auto &e : C.aisle[t]) {
        const vec2 u = norm(e.b - e.a), n = vec2{-u.y, u.x} * e.w;
        quadOn(e.a - n, e.a + n, e.b + n, e.b - n, CURB + (e.w > 2 ? .05f : .035f));
      }
    }
    const mat4 was = m.X;
    for (auto &o : C.tomb[t]) {
      if (!nr && o.kind != 3) continue;
      const vec3 p = on(o.p, CURB);
      const vec3 col = rgb(STONE[o.tone]);
      m.X = mAt(p, o.yaw);  // +x to the feet
      m.st = S(col, M_STONE, .8f, 0, .9f);
      const float w = .52f;
      if (o.kind == 3) {  // a chapel: four walls, a door, a steep roof with a cross
        const float H = 1.95f * o.h, W = .68f, D = .88f;
        m.bbox({-D, -.4f, -W}, {D, H, W}, 4 | 8);
        m.st = S(col * .72f, M_STONE, .75f, 0, .6f);
        const float top = H + .62f;
        shut({D + .06f, H, W + .06f}, {-D - .06f, H, W + .06f}, {-D - .06f, top, 0}, {D + .06f, top, 0}, {0, H * .5f, 0});
        shut({-D - .06f, H, -W - .06f}, {D + .06f, H, -W - .06f}, {D + .06f, top, 0}, {-D - .06f, top, 0}, {0, H * .5f, 0});
        m.st = S(col, M_STONE, .8f, 0, .9f);
        for (float g : {1.f, -1.f}) {
          const uint32_t i = m.vert({g * D, H, -g * W}, {g, 0, 0}, {0, 0});
          m.vert({g * D, H, g * W}, {g, 0, 0}, {1, 0}), m.vert({g * D, top, 0}, {g, 0, 0}, {.5f, 1});
          m.tri(i, i + 2, i + 1);
        }
        if (nr) {
          m.st = S(0x2c3a33, M_METAL, .6f, 0, .4f);
          m.bbox({D - .02f, .1f, -.34f}, {D + .02f, H * .82f, .34f}, 4 | 8);
          m.st = S(col, M_STONE, .8f, 0, .9f);
          m.bbox({-.05f, top - .05f, -.05f}, {.05f, top + .5f, .05f}, 4 | 8), m.bbox({-.04f, top + .22f, -.17f}, {.04f, top + .31f, .17f}, 4);
          k.solid(SOL_BOX, p, {D, 0, W}, o.yaw, p.y - .4f, p.y + H, p.y + H, SF_CONCRETE);
        }
        continue;
      }
      const float hs = .22f + .16f * (o.tone % 3), L = .98f;
      m.bbox({-L, -.6f, -w}, {L, hs, w}, 4 | 8);
      k.solid(SOL_BOX, p, {L, 0, w}, o.yaw, p.y - .6f, p.y + hs, p.y + hs, SF_CONCRETE);
      const vec3 head = p + yawDir(o.yaw) * (-L + .1f);
      if (o.kind == 1) {
        const float H = hs + .72f * o.h;
        m.st = S(col * .92f, M_STONE, .7f, 0, .9f);
        m.bbox({-L, hs, -w * .92f}, {-L + .16f, H, w * .92f}, 4 | 8);
        m.bbox({-L, H, -w * .6f}, {-L + .16f, H + .12f, w * .6f}, 4 | 8);
        k.solid(SOL_BOX, head, {.08f, 0, w * .92f}, o.yaw, p.y, p.y + H, p.y + H, SF_CONCRETE, true);
      } else if (o.kind == 2) {
        const float H = hs + 1.0f * o.h;
        m.bbox({-L + .02f, hs, -.075f}, {-L + .16f, H, .075f}, 4 | 8), m.bbox({-L + .03f, H - .42f, -.30f}, {-L + .15f, H - .28f, .30f}, 4 | 8);
        k.solid(SOL_BOX, head, {.08f, 0, .12f}, o.yaw, p.y, p.y + H, p.y + H, SF_CONCRETE, true);
      } else if (o.kind == 4) {
        m.cyl({-L + .3f, hs, 0}, {-L + .3f, hs + 1.1f * o.h, 0}, .17f, .14f, 9);
        k.solid(SOL_BOX, p + yawDir(o.yaw) * (-L + .3f), {.13f, 0, .13f}, o.yaw, p.y, p.y + hs + 1.1f * o.h, p.y + hs + 1.1f * o.h, SF_CONCRETE, true);
      }
    }
    m.X = was;
    auto v = [](vec2 p, float y) { return vec3{p.x, y, p.y}; };
    for (auto &e : C.gwall[t]) {  // rubble stone under a coping
      const vec2 d = e.b - e.a;
      const float L = len(d), W = .19f, H = 2.45f;
      const vec2 u = d * (1 / L), n = vec2{-u.y, u.x} * W, o = n * 1.35f;
      const float ya = P.land(e.a.x, e.a.y) + CURB, yb = P.land(e.b.x, e.b.y) + CURB;
      const vec3 in = v((e.a + e.b) * .5f, (ya + yb) * .5f + .5f);
      m.st = lime(.74f);
      shut(v(e.b + n, yb - 1), v(e.a + n, ya - 1), v(e.a + n, ya + H), v(e.b + n, yb + H), in);
      shut(v(e.a - n, ya - 1), v(e.b - n, yb - 1), v(e.b - n, yb + H), v(e.a - n, ya + H), in);
      shut(v(e.a + n, ya - 1), v(e.a - n, ya - 1), v(e.a - n, ya + H), v(e.a + n, ya + H), in);
      shut(v(e.b - n, yb - 1), v(e.b + n, yb - 1), v(e.b + n, yb + H), v(e.b - n, yb + H), in);
      m.st = granite(.95f);
      shut(v(e.a - o, ya + H), v(e.b - o, yb + H), v(e.b, yb + H + .16f), v(e.a, ya + H + .16f), in);
      shut(v(e.b + o, yb + H), v(e.a + o, ya + H), v(e.a, ya + H + .16f), v(e.b, yb + H + .16f), in);
      if (nr) k.solid(SOL_BOX, v((e.a + e.b) * .5f, 0), {L * .5f, 0, W}, atan2f(u.y, u.x), std::min(ya, yb) - 1, std::max(ya, yb) + H, std::max(ya, yb) + H, SF_CONCRETE);
    }
    for (vec2 q : C.pillar[t]) {
      const vec3 p = on(q, CURB);
      m.st = lime(.9f);
      m.bbox(p + vec3{-.4f, -.6f, -.4f}, p + vec3{.4f, 3.1f, .4f}, 4 | 8);
      m.st = granite(1.05f);
      m.bbox(p + vec3{-.5f, 3.1f, -.5f}, p + vec3{.5f, 3.28f, .5f});
      m.ball(p + vec3{0, 3.5f, 0}, {.24f, .24f, .24f}, 10, 6);
      if (nr) k.solid(SOL_BOX, p, {.4f, 0, .4f}, 0, p.y - .6f, p.y + 3.3f, p.y + 3.3f, SF_CONCRETE);
    }
    Rng r(t * 91 + 13);
    for (vec2 q : C.yew[t]) {
      const float turn = r.r(0, 6), w = r.r(2.6f, 3.6f), h = r.r(8, 11);
      const int kind = r.chance(.5f) ? 7 : 2;
      const vec3 p = on(q, CURB);
      if (plants().treeBy(q, 6)) continue;
      if (nr) k.treeAt(kind, p, turn, w * (kind == 7 ? .7f : 1), h); else tree(p, w * (kind == 7 ? .7f : 1), h, kind, turn);
    }
  }
  void posts(const Paris::Mouth &o) {  // a row of iron posts behind the kerb
    const Paris::Walk &w = P.walk[o.walk];
    if (w.steps) return;
    const vec2 n{-o.d.y, o.d.x};
    for (float v : {-2.1f, -.7f, .7f, 2.1f}) {
      vec2 q = o.p + n * v - o.d * 2.f;
      bool ok = false;
      for (float s = 0; s < 4.5f && !ok; s += .1f)
        if (const vec2 e = q + o.d * s; P.zone(e.x, e.y) >= 0) q = e + o.d * .4f, ok = true;
      if (!ok || !mine(q) || P.zone(q.x, q.y) < 0) continue;
      const vec3 b = on(q, CURB);
      m.st = S(0x3a2f28, M_METAL, .55f, 0, .6f);
      m.cyl(b, b + vec3{0, .74f, 0}, .038f, .038f, 8);
      m.cyl(b, b + vec3{0, .10f, 0}, .055f, .045f, 8);
      m.ball(b + vec3{0, .77f, 0}, {.05f, .05f, .05f}, 8, 6);
      k.solid(SOL_BOX, b, {.05f, 0, .05f}, 0, b.y - .1f, b.y + .8f, b.y + .8f, SF_METAL, true);
    }
  }

  // ---- lines on the road, lamps, trees, lights ----
  void street(int i) {
    const Paris::Street &q = P.street[i];
    const Paris::Span *b = P.spanOf[i] >= 0 ? &P.span[P.spanOf[i]] : nullptr;
    const float L = q.len();
    auto over = [&](float s) { return b && s > b->s0 - 1 && s < b->s1 + 1; };
    auto line = [&](float s0, float s1, float off, float w) {  // a painted line along the street
      for (float s = s0; s < s1 - .05f;) {
        const float e = std::min(s1, s + 6);
        vec2 d0, d1;
        const vec2 a = q.at(s + .01f, &d0), c = q.at(e - .01f, &d1);
        const vec2 na{-d0.y, d0.x}, nc{-d1.y, d1.x}, mid = (a + c) * .5f;
        if (mine(mid)) {
          if (over((s + e) * .5f)) {
            auto at = [&](vec2 p, float y) { return vec3{p.x, y + .035f, p.y}; };
            m.quad(at(a + na * (off + w), b->y(s)), at(c + nc * (off + w), b->y(e)), at(c + nc * (off - w), b->y(e)), at(a + na * (off - w), b->y(s)));
          } else
            quadOn(a + na * (off - w), a + na * (off + w), c + nc * (off + w), c + nc * (off - w), .018f);
        }
        s = e;
      }
    };
    m.st = paint();
    const RoadMap::Plan pl = RoadMap::plan(q);
    const float s0 = q.cut[0], s1 = L - q.cut[1];
    const bool z0_ = RoadMap::zebra(i, 0), z1_ = RoadMap::zebra(i, 1);
    const int n = q.nf + q.nb;
    if (q.cls <= 4 && n > 1 && (!q.sett || q.cls <= 3) && !q.ring && !RoadMap::inner(i))  // none in a roundabout or on a square: they would come and go with every street
      for (int e = 1; e < n; e++) {
        const float off = pl.left(e);
        const bool mid = e == q.nb;
        const float a = s0 + (z0_ ? 5.f : .5f), c = s1 - (z1_ ? 5.f : .5f);
        if (mid && n > 3) line(a, c, off, .07f);
        else
          for (float s = a; s + 3 < c; s += mid ? 4.5f : 8.f) line(s, s + 3, off, .06f);
      }
    for (int e = 0; e < 2; e++) {
      if (!(e ? z1_ : z0_)) continue;
      const float c0 = (e ? s1 - RoadMap::ZEB1 : s0 + RoadMap::ZEB0), c1 = c0 + RoadMap::ZEB1 - RoadMap::ZEB0;
      if (!over((c0 + c1) * .5f)) {
        vec2 d;
        const vec2 c = q.at((c0 + c1) * .5f, &d), nn{-d.y, d.x};
        if (mine(c)) {
          const int k_ = std::max(2, (int)roundf(q.hw * 2 / 1.05f));
          const float w = q.hw * 2 / k_, half = (c1 - c0) * .5f;
          for (int j = 0; j < k_; j++) {
            const vec2 o = c + nn * (-q.hw + (j + .25f) * w), x = nn * (w * .5f), y = d * half;
            quadOn(o - y, o - y + x, o + y + x, o + y, .018f);
          }
        }
      }
      const int in = e ? q.nf : q.nb;  // the lanes that arrive here
      if (in && P.node[e ? q.b : q.a].signal) {
        const float s = e ? s1 - RoadMap::STOP + .35f : s0 + RoadMap::STOP - .35f, a = e ? pl.left(q.nb) : pl.left(0), c = e ? pl.left(n) : pl.left(q.nb);
        vec2 d;
        const vec2 p = q.at(s, &d), nn{-d.y, d.x};
        if (mine(p) && !over(s)) quadOn(p + nn * a - d * .15f, p + nn * a + d * .15f, p + nn * c + d * .15f, p + nn * c - d * .15f, .018f);
      }
    }
    // parking spaces
    auto stripe = [&](vec2 a, vec2 c, float w) {
      const vec2 d = norm(c - a), nn{-d.y, d.x};
      quadOn(a - nn * w, a + nn * w, c + nn * w, c - nn * w, .018f);
    };
    const ParisBay *last = nullptr;
    for (const ParisBay &p : parisBays()[i]) {
      const vec2 c{p.p.x, p.p.z}, u{cosf(p.yaw), sinf(p.yaw)}, o = vec2{u.y, -u.x} * p.side;  // o: from the kerb to the road
      const bool joined = last && last->side == p.side && len(vec2{last->p.x, last->p.z} - c) < ParisBay::L + .4f;
      const float before = joined ? (dot(vec2{last->p.x, last->p.z} - c, u) < 0 ? -1.f : 1.f) : 0;
      last = &p;
      if (!mine(c)) continue;
      const vec2 edge = c + o * ParisBay::OUT;
      for (float e : {-1.f, 1.f}) {  // a line between two of them ends in a T
        const vec2 z = u * (e * ParisBay::L * .5f);
        if (e != before) stripe(c + z - o * ParisBay::IN, edge + z, .05f);
        stripe(edge + z - u * (e * .7f), edge + z, .05f);
      }
      stripe(edge - u * .55f, edge + u * .55f, .05f);
      const int id = i * 4096 + (int)(&p - parisBays()[i].data());
      if (const auto it = std::lower_bound(wardBays().begin(), wardBays().end(), std::make_pair(id, -1)); it != wardBays().end() && it->first == id) {  // kept for an ambulance or the police
        const bool medic = it->second == 0;
        const vec2 L = u * (ParisBay::L * .5f - .12f), w = vec2{-u.y, u.x} * .84f, z = c + o * .06f;
        m.st = S(medic ? 0x1f54a8 : 0x23406c, M_PAINT, .7f);
        quadOn(z - L - w, z - L + w, z + L + w, z + L - w, .014f);
        const vec4 q = medic ? ParisSigns::bay : ParisSigns::police;
        const vec2 a = vec2{o.y, -o.x} * 2.3f, e = o * (medic ? .40f : .37f);  // to be read from the road
        m.st = S(0xe8e8e2, M_SIGN, .7f);
        m.quadUV(on(z - a + e, .024f), on(z + a + e, .024f), on(z + a - e, .024f), on(z - a - e, .024f), q);
        m.st = paint();
      }
    }
    // lamps by the kerb, trees along the broad ones
    if (q.sw < 1.3f || q.cls > 6) return;
    Rng r(i * 31 + 7);
    const bool wide = q.hw > 5 && q.sw >= 3.2f;
    auto put = [&](int kind, float s, float g, float in, float yaw) {
      vec2 d;
      const vec2 c = q.at(s, &d), nn{-d.y, d.x}, p = c + nn * (g * (q.hw + in));
      if (!mine(p)) return;
      const bool deck = over(s);
      if (!deck && P.byMouth(p, 3.2f)) return;  // clear of a street for walkers
      if (!deck && (P.zone(p.x, p.y) < 0 || P.zone(p.x + nn.x * g * .5f, p.y + nn.y * g * .5f) < 0)) return;
      if (deck && onRoad(*b, p)) return;
      const vec2 o = nn * -g;
      k.prop(kind, {p.x, deck ? b->y(s) + CURB : P.land(p.x, p.y) + CURB, p.y}, atan2f(o.y, o.x) + yaw);
    };
    const float gap = wide ? 27 : 31, a = s0 + (z0_ ? 6.5f : 2.f), e = s1 - (z1_ ? 6.5f : 2.f);
    int j = r.i(2);
    auto spot = [&](float s, float g, float in) {
      vec2 d;
      const vec2 c = q.at(s, &d);
      return c + vec2{-d.y, d.x} * (g * (q.hw + in));
    };
    const int lamp = !wide && (q.sett || q.hw < 3.4f || !over((s0 + s1) * .5f) && i % 3 == 0) ? PR_OLDLAMP : PR_LAMP;
    const float step = lamp == PR_OLDLAMP ? gap * .66f : wide ? gap : gap * .8f;
    for (float s = a + 3; s < e; s += step, j++)
      for (int w = 0; w < (wide ? 2 : 1); w++) {
        const float g = (j + w) & 1 ? 1.f : -1.f;
        float to = s;
        for (float o : {0.f, 1.7f, -1.7f, 3.f})
          if (to = s + o; !plants().treeBy(spot(to, g, .55f), 1.2f) && !plants().itemBy(spot(to, g, .55f), 1.1f) && !plants().cabinBy(spot(to, g, .55f), .3f)) break;
        put(lamp, to, g, .55f, 0);
      }
    furnish(i, a, e, over);
  }

  // What the survey does not have: post boxes, telephones, electric cabinets, bins put out for the dustmen, and posts against parking.
  template <class F> void furnish(int i, float a, float e, F over) {
    const Paris::Street &q = P.street[i];
    if (q.cls > 5) return;
    Rng r(i * 53 + 11);
    r.f();
    auto put = [&](int kind, float s, float g, float in, float yaw, float room) {
      vec2 d;
      const vec2 c = q.at(s, &d), nn = vec2{-d.y, d.x} * g, p = c + nn * (q.hw + in);
      if (!mine(p) || over(s) || keepClear(p) || P.byMouth(p, 3.4f) || P.zone(p.x, p.y) < 0 || P.zone(p.x + nn.x * room, p.y + nn.y * room) < 0) return;
      const Plants &T = plants();
      if (T.treeBy(p, 1.2f) || T.itemBy(p, 1.6f) || T.cabinBy(p, kind == PR_WHEELIE || kind == PR_BOLLARDS ? 1.6f : .8f)) return;
      const int g_ = C.soilAt(p.x, p.y);
      if (g_ > City::COVER) return;
      for (auto &o : k.props)
        if (fabsf(o.p.x - p.x) < 1.7f && fabsf(o.p.z - p.y) < 1.7f) return;
      k.prop(kind, {p.x, P.land(p.x, p.y) + CURB, p.y}, atan2f(-nn.y, -nn.x) + yaw);
    };
    const bool broad = q.sw >= 2.6f, narrow = q.sw < 3 && q.hw < 5.2f;
    for (float g : {-1.f, 1.f}) {
      float at[6];
      for (float &v : at) v = r.r(4, 60);
      const float len_ = e - a, pick[4] = {r.f(), r.f(), r.f(), r.f()};
      if (broad)
        for (float s = a + at[0]; s < e; s += 104) put(PR_CABINET, s, g, .46f, 0, 1);
      if (broad && pick[0] < len_ / 330) put(PR_POSTBOX, a + r.r(.1f, .9f) * len_, g, .52f, PI, 1.4f);
      if (broad && pick[1] < len_ / 260) {
        const float s = a + r.r(.1f, .9f) * len_;
        put(PR_PHONEBOX, s, g, .72f, PI, 1.5f);
        if (pick[2] < .4f) put(PR_PHONEBOX, s + 1.75f, g, .72f, PI, 1.5f);
      }
      if (q.sw > 3.4f && pick[3] < len_ / 700) put(PR_BOTTLES, a + r.r(.1f, .9f) * len_, g, 1.05f, 0, 1.8f);
      for (float s = a + at[1]; s < e; s += r.r(38, 80)) put(PR_WHEELIE, s, g, .52f, 0, .8f);
      if (narrow && r.chance(.45f))  // three to a prop, a metre and a half apart
        for (float s = a + 2.6f; s < e - 1.5f; s += 4.5f) {
          vec2 d;
          const vec2 c = q.at(s, &d), p = c + vec2{-d.y, d.x} * (g * (q.hw + .28f));
          bool bay = false;
          for (const ParisBay &b : parisBays()[i]) bay |= fabsf(b.p.x - p.x) < 4.6f && fabsf(b.p.z - p.y) < 4.6f;
          if (!bay) put(PR_BOLLARDS, s, g, .28f, 0, .5f);
        }
    }
  }

  // ---- the edge of the map: a wall, and behind it houses or trees that nobody gets to ----
  struct Border {
    vec2 a, u, in;  // its corner, the way along it with the map on the left hand, into the map
    float L;
  };
  static Border border(int side) {
    const float X0 = Paris::X0, X1 = Paris::X1, Z0 = Paris::Z0, Z1 = Paris::Z1;
    switch (side) {
      case 0: return {{X0, Z0}, {1, 0}, {0, 1}, X1 - X0};
      case 1: return {{X1, Z0}, {0, 1}, {-1, 0}, Z1 - Z0};
      case 2: return {{X1, Z1}, {-1, 0}, {0, -1}, X1 - X0};
      default: return {{X0, Z1}, {0, -1}, {1, 0}, Z1 - Z0};
    }
  }
  static constexpr float WALLED = 24;  // metres from the edge to the wall
  void fence() {
    for (int side = 0; side < 4; side++) {
      const Border b = border(side);
      const vec2 c{(x0 + x1) * .5f, (z0 + z1) * .5f}, o = b.a + b.in * WALLED;
      const float d = dot(c - o, b.in), half = (x1 - x0) * .5f, m0 = dot(c - o, b.u) - half, s0 = std::max(m0, WALLED), s1 = std::min(m0 + 2 * half, b.L - WALLED);
      if (d - half > .1f || d + half < 0 || s1 <= s0) continue;
      const float step = look == SHELL ? 32 : 8;
      auto at = [&](float s, float v, float y) { const vec2 p = o + b.u * s + b.in * v; return vec3{p.x, y, p.y}; };
      auto top = [&](float s) { const vec2 p = o + b.u * s; return (P.zone(p.x, p.y) < Paris::ROAD ? P.level(p.x, p.y) + 1.4f : P.land(p.x, p.y) + 2.8f); };
      float lo = 1e9f, hi = -1e9f;  // lo: the lowest ground along it, or the bed of the river
      for (float s = s0; s < s1 - .1f; s += step) {
        const float e = std::min(s1, s + step), ya = top(s + .1f), yb = top(e - .1f), f = std::min(ya, yb) - 6;
        for (float q : {s + .1f, (s + e) * .5f, e - .1f}) lo = std::min(lo, P.y((o + b.u * q).x, (o + b.u * q).y));
        if (const vec2 h = o + b.u * ((s + e) * .5f); P.zone(h.x, h.y) == Paris::WATER) {  // open to the boats
          hi = std::max({hi, ya, yb});
          continue;
        }
        m.st = lime(.84f);
        m.quad(at(s, .3f, f), at(e, .3f, f), at(e, .3f, yb), at(s, .3f, ya));
        m.st = granite();
        m.quad(at(s, .38f, ya), at(e, .38f, yb), at(e, -.3f, yb), at(s, -.3f, ya));
        hi = std::max({hi, ya, yb});
      }
      if (nr) k.solid(SOL_BOX, at((s0 + s1) * .5f, -.2f, 0), {(s1 - s0) * .5f, 0, .5f}, atan2f(b.u.y, b.u.x), lo - 1, hi + 40, hi + 40, SF_CONCRETE);  // no deeper: the metro turns round beyond it
    }
  }
  static const int RIMS = 40;
  static void rimBox(int i, float &ax, float &bx, float &az, float &bz) {
    const Border b = border(i / 10);
    const vec2 p = b.a + b.u * (b.L * (i % 10) / 10), q = b.a + b.u * (b.L * (i % 10 + 1) / 10) + b.in * -340.f;
    ax = std::min(p.x, q.x), bx = std::max(p.x, q.x), az = std::min(p.y, q.y), bz = std::max(p.y, q.y);
  }
  void tree(vec3 p, float r, float h, int kind, float turn) {  // to look at from afar
    const Kit::TreeLook &l = Kit::treeLook(kind);
    const float foot = l.foot * h * .1f;
    if (look != SHELL) {
      m.st = S(l.bark, M_WOOD, .95f, 0, 1);
      m.cyl(p, p + vec3{0, foot + h * .15f, 0}, h * .02f, h * .014f, 3, false);
    }
    m.st = S((rgb(l.leaf[0]) + rgb(l.leaf[1]) + rgb(l.leaf[2])) * (1 / 3.f), M_LEAF, .9f, 0, .5f);
    const vec3 c = p + vec3{0, (foot + h) * .5f, 0}, w{0, (h - foot) * .58f, 0};
    for (int i = 0; i < (look == SHELL ? 1 : 2); i++) {
      const vec3 u = vec3{cosf(turn + i * PI * .5f), 0, sinf(turn + i * PI * .5f)} * (r * 1.12f);
      const vec3 a = norm(u) * .75f, up_{0, .45f, 0};
      const uint32_t v = m.vert(c - u - w, norm(up_ - a), {(float)i, 0});
      m.vert(c + u - w, norm(up_ + a), {i + 1.f, 0}), m.vert(c + u + w, norm(up_ * 2.4f + a), {i + 1.f, 1}), m.vert(c - u + w, norm(up_ * 2.4f - a), {(float)i, 1});
      m.tri(v, v + 1, v + 2), m.tri(v, v + 2, v + 3);
    }
  }
  void planted(int t) {  // the trees and whatever else stands where the city's survey says
    for (auto &q : plants().tree[t]) {
      if (!nr) {
        tree(q.p, q.wide, q.tall, q.kind, q.turn);
        continue;
      }
      k.treeAt(q.kind, q.p, q.turn, q.wide, q.tall);
      if (!q.pit) continue;
      float w = 0;
      if (vec2 g, u; plants().kerb.near({q.p.x, q.p.z}, 9, g, &u)) w = atan2f(u.y, u.x);
      const float co = cosf(w), si = sinf(w);  // a square of earth in an iron frame, lying as the pavement does and along its kerb
      auto v = [&](float x, float z, float lift) { return on({q.p.x + x * co - z * si, q.p.z + x * si + z * co}, CURB + lift); };
      m.st = S(0x4a3b2c, M_ROOF, .95f);
      m.quad(v(-.62f, .62f, .012f), v(.62f, .62f, .012f), v(.62f, -.62f, .012f), v(-.62f, -.62f, .012f));
      m.st = S(0x24282a, M_METAL, .6f);
      m.quad(v(-.72f, .72f, .018f), v(.72f, .72f, .018f), v(.60f, .60f, .018f), v(-.60f, .60f, .018f));
      m.quad(v(.72f, .72f, .018f), v(.72f, -.72f, .018f), v(.60f, -.60f, .018f), v(.60f, .60f, .018f));
      m.quad(v(.72f, -.72f, .018f), v(-.72f, -.72f, .018f), v(-.60f, -.60f, .018f), v(.60f, -.60f, .018f));
      m.quad(v(-.72f, -.72f, .018f), v(-.72f, .72f, .018f), v(-.60f, .60f, .018f), v(-.60f, -.60f, .018f));
    }
    if (nr)
      for (auto &q : plants().item[t]) k.prop(q.kind, q.p, q.yaw);
  }
  void woods(int t) {  // trees on the open land outside the last streets, and in the parks of which the plan says little
    const float bx = Paris::X0 + (t % City::TX) * City::TILE, bz = Paris::Z0 + (t / City::TX) * City::TILE;
    Rng r(t * 77 + 5);
    const bool edge = [&] { const int p = P.zone(bx + 64, bz + 64); return p >= 0 && p < (int)C.outer.size() && C.outer[p]; }();
    const int N = edge ? 5 : 8;
    for (int i = 0; i < N * N; i++) {
      const float x = bx + (i % N + r.r(.1f, .9f)) * City::TILE / N, z = bz + (i / N + r.r(.1f, .9f)) * City::TILE / N, h = r.r(7.5f, 11), w = r.r(2.6f, 3.8f), turn = r.r(0, 6);
      static const uint8_t WILD[8] = {1, 3, 0, 4, 2, 7, 3, 1};
      const int kind = WILD[r.i(8)];
      bool ok = x > Paris::X0 + WALLED + 5 && x < Paris::X1 - WALLED - 5 && z > Paris::Z0 + WALLED + 5 && z < Paris::Z1 - WALLED - 5;
      const float far = edge ? 8 : 3;
      for (int k = 0; k < 9 && ok; k++) {
        const int g = C.soilAt(x + (k % 3 - 1) * far, z + (k / 3 - 1) * far);
        ok = g == City::COVER + Paris::LAWN || g == City::COVER + Paris::WOOD;
      }
      if (!edge && ok && r.chance(C.soilAt(x, z) == City::COVER + Paris::WOOD ? 0 : .35f)) ok = false;  // lawns to lie on
      const int pad = ok ? P.zone(x, z) : -1;
      if (pad < 0 || pad >= (int)C.outer.size() || (!C.outer[pad] && !C.groveAt(x, z))) continue;
      bool stand = siteAt({x, z}, true) < 0;
      for (auto &l : P.lake)
        if (stand && x > l.lo.x - 2 && x < l.hi.x + 2 && z > l.lo.y - 2 && z < l.hi.y + 2) stand = !Paris::inside(l.p, {x, z}) && Paris::toEdge(l.p, {x, z}) > 2;
      for (auto &e : C.path[t])
        if (stand && fabsf(e.a.x - x) < 28 && fabsf(e.a.y - z) < 28) stand = Paris::toLine({e.a, e.b}, {x, z}) > 1.7f;
      if (!stand || plants().treeBy({x, z}, 11)) continue;
      const vec3 p{x, P.land(x, z) + CURB, z};
      if (nr) k.treeAt(kind, p, turn, w, h); else tree(p, w, h, kind, turn);
    }
  }
  void rim(int seg) {
    static const unsigned WALL[4] = {0xd9ccb0, 0xcbbd9f, 0xe0d5bd, 0xc6b89c};
    const Border b = border(seg / 10);
    const float from = b.L * (seg % 10) / 10, to = b.L * (seg % 10 + 1) / 10;
    Rng r(seg * 131 + 17);
    auto at = [&](float s, float d, float y) { const vec2 p = b.a + b.u * s - b.in * d; return vec3{p.x, y, p.y}; };  // d: metres beyond the edge
    auto inside = [&](float s) { return b.a + b.u * clampf(s, 2, b.L - 2) + b.in * 2.f; };
    auto wet = [&](float s) { const vec2 p = inside(s); return P.zone(p.x, p.y) < Paris::ROAD; };
    auto green = [&](float s) {
      const vec2 p = inside(s);
      return C.green(p.x, p.y);
    };
    auto land = [&](float s) { const vec2 p = inside(s); return P.land(p.x, p.y); };
    const float cell = (to - from) / 32;
    for (int i = 0; i < 32; i++) {
      const float s = from + i * cell, e = s + cell;
      const bool w = wet((s + e) * .5f);
      const float ya = w ? Paris::RIVER : land(s) + .02f, yb = w ? Paris::RIVER : land(e) + .02f;
      m.st = w ? river() : green((s + e) * .5f) ? S(0x5c6f35, M_GRASS, .95f) : S(0x8d877c, M_SIDEWALK, .95f);
      m.quad(at(s, 0, ya), at(e, 0, yb), at(e, 330, yb), at(s, 330, ya));
    }
    for (int row = 0; row < 3; row++) {
      const float d0 = 5 + row * 52.f;
      for (float s = from; s < to - 6;) {
        if (green(s) || green(s + 8)) {
          if (!wet(s + 4)) {
            const int kind = r.i(5);
            const vec3 p = at(s + 4, d0 - 2 + r.r(0, 14), land(s));
            tree(p, r.r(4, 6), r.r(10, 15), kind, r.r(0, 6));
          }
          s += r.r(6, 9);
          continue;
        }
        const float w = std::min(r.r(15, 27), to - s), D = d0 + r.r(0, 5), e = s + w;
        if (w < 6 || wet(s) || wet(s + w * .5f) || wet(e) || r.chance(.08f)) {
          s = e;
          continue;
        }
        const int floors = 4 + r.i(4) + (r.chance(.1f) ? 4 : 0), style = floors > 7 ? HS_SLAB : r.chance(.5f) ? HS_BOWS : HS_PHILIPPE;
        const Facade &f = Facade::of(style);
        const float y0 = std::min(land(s), land(e)) - 1, y1 = land(s + w * .5f) + f.G + (floors - 1) * f.F, top = y1 + 2.9f, seed = (r.i(28) + 1) * 64.f, first = y1 - (floors - 1) * f.F;
        const vec3 col = rgb(WALL[r.i(4)]) * r.r(.88f, 1.03f);
        auto wide = [&](vec3 A, vec3 B, float len_) {  // a front with windows from A to B, both given at the top of the wall
          const float ua = seed, ub = seed + std::max(1.f, roundf(len_ / f.bay)) * f.bay, v0 = y0 - first, v1 = y1 - first;
          m.quadUV({A.x, y0, A.z}, {B.x, y0, B.z}, B, A, {ua, v0, ub, v1});
        };
        const float deep = 12;
        m.st = front(col, style, AFAR, floors - 1, style == HS_BOWS ? 2 : 0, r.i(64) | 64);
        wide(at(s, D, y1), at(e, D, y1), w);
        wide(at(e, D, y1), at(e, D + deep, y1), deep);
        wide(at(s, D + deep, y1), at(s, D, y1), deep);
        m.st = S(0x6f7a84, M_ROOF, .7f);
        m.quad(at(s, D, y1), at(e, D, y1), at(e, D + 1.8f, top), at(s, D + 1.8f, top));
        m.quad(at(s, D + 1.8f, top), at(e, D + 1.8f, top), at(e, D + deep, top), at(s, D + deep, top));
        m.st = S(col * .85f, M_STONE, .9f, 0, .6f);
        m.quad(at(e, D, y1), at(e, D + deep, y1), at(e, D + deep, top), at(e, D + 1.8f, top));
        m.quad(at(s, D + deep, y1), at(s, D, y1), at(s, D + 1.8f, top), at(s, D + deep, top));
        s = e;
      }
    }
  }

  // ---- whole tiles ----
  void frame(int a) {
    const float w = look == SHELL ? City::TILE * 4 : City::TILE;
    const int n = look == SHELL ? City::TX / 4 : City::TX;
    x0 = Paris::X0 + (a % n) * w, z0 = Paris::Z0 + (a / n) * w, x1 = x0 + w, z1 = z0 + w;
    for (size_t i = 0; nr && i < gMetro.mouth.size(); i++) {
      const StairMouth &q = gMetro.mouth[i];
      const float R = (q.x1 - q.x0 + q.z1 - q.z0) * .5f, x = (q.x0 + q.x1) * .5f, z = (q.z0 + q.z1) * .5f;
      if (x + R >= x0 && x - R <= x1 && z + R >= z0 && z - R <= z1) dug.push_back((int)i);
    }
  }
  void build(int a) {
    frame(a);
    std::vector<int> tiles;
    for (float z = z0 + 64; z < std::min(z1, Paris::Z1); z += City::TILE)
      for (float x = x0 + 64; x < x1; x += City::TILE)
        if (const int t = City::tileOf(x, z); t >= 0) tiles.push_back(t);
    sheet();
    soft();
    if (nr) basins();
    if (look != SHELL) stairs();
    fence();
    for (int t : tiles) planted(t), woods(t);
    water();
    if (look != SHELL) gates();
    for (int t : tiles) {
      if (nr) kerbs(t);
      if (look != SHELL) railings(t), graves(t);
      quays(t);
      for (int h : C.own[t]) house(C.house[h]);
    }
    for (auto &b : P.span) {
      if (b.low) {
        voie(b);
        continue;
      }
      const Paris::Street &q = P.street[b.street];
      const vec2 c = q.at((b.s0 + b.s1) * .5f);
      const float r = (b.s1 - b.s0) * .5f + 30;
      if (c.x > x0 - r && c.x < x1 + r && c.y > z0 - r && c.y < z1 + r) bridge(b);
    }
    if (!nr) return;
    moorings(k, {x0, z0}, {x1, z1});
    std::vector<int> seen;
    const int tx = (a % City::TX), tz = a / City::TX;
    for (int j = std::max(0, tz - 1); j <= std::min(City::TZ - 1, tz + 1); j++)
      for (int i = std::max(0, tx - 1); i <= std::min(City::TX - 1, tx + 1); i++) seen.insert(seen.end(), C.way[j * City::TX + i].begin(), C.way[j * City::TX + i].end());
    std::sort(seen.begin(), seen.end());
    seen.erase(std::unique(seen.begin(), seen.end()), seen.end());
    for (int s : seen) street(s);
    std::vector<int> foot;
    for (int j = std::max(0, tz - 1); j <= std::min(City::TZ - 1, tz + 1); j++)
      for (int i = std::max(0, tx - 1); i <= std::min(City::TX - 1, tx + 1); i++) {
        foot.insert(foot.end(), C.lane[j * City::TX + i].begin(), C.lane[j * City::TX + i].end());
        foot.insert(foot.end(), C.stroll[j * City::TX + i].begin(), C.stroll[j * City::TX + i].end());
        for (int o : P.mouthIn[j * Paris::MX + i]) posts(P.mouth[o]);
      }
    std::sort(foot.begin(), foot.end());
    foot.erase(std::unique(foot.begin(), foot.end()), foot.end());
    for (int s : foot) alley(s);
    std::vector<RoadMap::Post> posts;
    for (int j = 0; j < (int)P.node.size(); j++)
      if (const vec2 p = P.node[j].p; P.node[j].signal && p.x > x0 - 60 && p.x < x1 + 60 && p.y > z0 - 60 && p.y < z1 + 60) {
        gMap.posts(j, posts);
        for (auto &q : posts)
          if (mine({q.p.x, q.p.z})) k.prop(q.way == 2 ? PR_WALKPOLE : q.way > 0 ? PR_SIGNAL : q.way < 0 ? PR_SIGNAL_B : PR_SIGPOLE, q.p, q.yaw);
      }
  }
};
