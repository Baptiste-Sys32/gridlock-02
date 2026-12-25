// ============================================================================
//  PARIS: THE BUILDER
//     Turns the plan into meshes and solids, one tile at a time, in three
//     looks: near (what one walks on, 128 m square), far (the same square from
//     beyond the reach of the near look) and shell (512 m square, for the view
//     over the roofs). All three stand on the same heights.
// ============================================================================
struct CityKit {
  enum Look { NEAR, FAR, SHELL };
  Kit &k;
  const Look look;
  const bool nr;
  MB m;
  const Paris &P = paris();
  const City &C = city();
  float x0 = 0, z0 = 0, x1 = 0, z1 = 0;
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
        drape(s, lift, true);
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
        if (mine(p) && !atBridge(p, 3)) k.prop(PR_LAMP, {p.x, Paris::QUAY, p.y}, atan2f(n1.y, n1.x));
      }
      c0 = c1, n0 = n1;
    }
  }

  // ---- houses ----
  static constexpr float ATTIC = 2.9f, STOREY = 3.2f;
  void house(const City::House &h) {
    static const unsigned WALL[8] = {0xd9ccb0, 0xd2c4a6, 0xe0d5bd, 0xcbbd9f, 0xd6cbb6, 0xe2dac8, 0xc6b89c, 0xdcd0b8}, ROOF[5] = {0x6f7a84, 0x78828b, 0x66717b, 0x7f878d, 0x5d666f};
    Rng r(h.seed * 7 + 3);
    const float shade = r.r(.90f, 1.05f), first = h.y1 - (h.floors - 1) * STOREY, seed = (h.seed % 29 + 1) * 64.f;
    const vec3 wall = rgb(WALL[h.seed % 8]) * shade;
    const bool modern = h.floors > 8;
    const Finish face = S(wall, M_FACADE, .85f, 0, (modern ? 4 : 1) / 8.f), base = S(wall * .93f, M_STONE, .8f, 0, .9f), roof = S(ROOF[(h.seed >> 5) % 5], M_ROOF, .7f), back = S(wall * .9f, M_FACADE, .88f, 0, (modern ? 4 : 2) / 8.f);
    const Finish bare = S(rgb(0xb9ad98) * (.8f + .2f * (h.seed % 97) / 97.f), M_STONE, .9f, 0, .5f);
    std::vector<City::Pt> c(C.chain.begin() + h.first, C.chain.begin() + h.first + h.n);
    if (look == SHELL) {  // corners only
      std::vector<City::Pt> o{c[0]};
      for (size_t i = 1; i + 1 < c.size(); i++) {
        const vec2 a = c[i].out - o.back().out, b = c[i + 1].out - c[i].out;
        if ((len(a) > 1 && fabsf(a.x * b.y - a.y * b.x) > .3f * len(a) * len(b)) || fabsf(c[i].d - o.back().d) > 2 || fabsf(c[i].d - c[i + 1].d) > 2) o.push_back(c[i]);
      }
      o.push_back(c.back());
      c.swap(o);
    }
    const int n = (int)c.size();
    auto up = [](vec2 p, float y) { return vec3{p.x, y, p.y}; };
    auto low = [&](vec2 p) { return P.land(p.x, p.y) - .2f; };
    // the windows run on round gentle bends and start afresh at a corner; each stretch gets whole bays
    struct Stretch {
      float a = 0, b = 0;
    };
    std::vector<Stretch> u(n), v(n);  // of the piece that ends at each point
    for (int side = 0; side < 2; side++) {
      std::vector<Stretch> &w = side ? v : u;
      auto pt = [&](int i) { return side ? c[i].in : c[i].out; };
      for (int a = 0, k = 0; a + 1 < n; k++) {
        int b = a + 1;
        float L = len(pt(b) - pt(a));
        while (b + 1 < n) {
          const vec2 d = pt(b) - pt(b - 1), e = pt(b + 1) - pt(b);
          if (len(d) > .05f && len(e) > .05f && fabsf(d.x * e.y - d.y * e.x) > .45f * len(d) * len(e)) break;
          L += len(e), b++;
        }
        const float whole = std::max(1.f, roundf(L / 3.2f)) * 3.2f, more = L > .1f ? whole / L : 1;
        float s = seed + k % 4 * 64 * 40;
        for (int i = a + 1; i <= b; i++) w[i].a = s, w[i].b = s += len(pt(i) - pt(i - 1)) * more;
        a = b;
      }
    }
    auto ridge = [&](const City::Pt &p) { return h.y1 + ATTIC * p.h; };
    // which way string course and cornice stand out at each point, so that they meet at the corners
    std::vector<vec2> jut(n);
    for (int i = 0; i < n; i++) {
      vec2 s[2] = {};
      for (int j = i; j > 0 && dot(s[0], s[0]) == 0; j--)
        if (const vec2 e = c[j].out - c[j - 1].out; len(e) > .05f) s[0] = norm(vec2{e.y, -e.x});
      for (int j = i; j + 1 < n && dot(s[1], s[1]) == 0; j++)
        if (const vec2 e = c[j + 1].out - c[j].out; len(e) > .05f) s[1] = norm(vec2{e.y, -e.x});
      for (int e : {0, 1})
        if (dot(s[e], s[e]) == 0) s[e] = s[1 - e];
      jut[i] = (s[0] + s[1]) * (1 / std::max(.35f, 1 + dot(s[0], s[1])));
    }
    auto vv = [&](float y) { return (y - first) * (3.4f / STOREY); };
    for (int i = 1; i < n; i++) {
      City::Pt a = c[i - 1], b = c[i];
      const float ua = u[i].a, ub = u[i].b;
      if (len(b.out - a.out) > .05f) {
        const vec2 lap = norm(b.out - a.out) * .02f;  // neighbours overlap a little: their storeys do not meet, and light would show through the joint
        if (i == 1) a.out = a.out - lap;
        if (i == n - 1) b.out = b.out + lap;
        if (nr) {
          m.st = base;
          m.quad(up(b.out, low(b.out)), up(a.out, low(a.out)), up(a.out, first), up(b.out, first));
          m.st = face;
          m.quadUV(up(b.out, first), up(a.out, first), up(a.out, h.y1), up(b.out, h.y1), {ub, 0, ua, vv(h.y1)});
          m.st = base;
          for (float y : {first - .12f, h.y1 - .22f}) {  // string course and cornice
            const float s = y > first ? .34f : .16f, t = y > first ? .3f : .2f;
            const vec3 p = up(b.out + jut[i] * s, y), q = up(a.out + jut[i - 1] * s, y), z{0, t, 0};
            m.quad(p, q, q + z, p + z);
            m.quad(p + z, q + z, up(a.out, y + t), up(b.out, y + t));
            m.quad(up(b.out, y), up(a.out, y), q, p);
          }
        } else {
          m.st = face;
          const float la = low(a.out), lb = low(b.out);
          const uint32_t w = m.vert(up(b.out, lb), norm(cross(up(a.out, 0) - up(b.out, 0), vec3{0, 1, 0})), {ub, vv(lb)});
          const vec3 no = norm(cross(up(a.out, 0) - up(b.out, 0), vec3{0, 1, 0}));
          m.vert(up(a.out, la), no, {ua, vv(la)}), m.vert(up(a.out, h.y1), no, {ua, vv(h.y1)}), m.vert(up(b.out, h.y1), no, {ub, vv(h.y1)});
          m.tri(w, w + 1, w + 2), m.tri(w, w + 2, w + 3);
        }
      }
      m.st = roof;
      const float ya = ridge(a), yb = ridge(b);
      if (look == SHELL)
        m.quad(up(b.out, h.y1), up(a.out, h.y1), up(a.in, ya), up(b.in, yb));
      else {
        m.quad(up(b.out, h.y1), up(a.out, h.y1), up(a.rim, ya), up(b.rim, yb));
        if (len(b.in - b.rim) > .02f || len(a.in - a.rim) > .02f) flatTop(a, b, ya, yb);
      }
      if (len(b.in - a.in) > .05f) {  // windows only on to a yard: where it stands back to back with another house the wall is bare
        const bool yard = a.d > City::DEEP - .3f && b.d > City::DEEP - .3f;
        m.st = look == SHELL ? S(wall * .8f, M_STONE, .85f, 0, .8f) : yard ? back : bare;
        const float l = std::min(low(a.in), low(b.in)), va = v[i].a, vb = v[i].b;
        const vec3 A = up(a.in, l), B = up(b.in, l), Bt = up(b.in, yb), At = up(a.in, ya);
        if (yard) m.quadUV(A, B, Bt, At, {va, vv(l), vb, vv(yb)}); else m.quad(A, B, Bt, At);
      }
      if (nr) {
        Poly q{a.out, b.out, b.in, a.in};
        for (size_t j = 0; j < q.size() && q.size() > 2;)
          if (len(q[j] - q[(j + 1) % q.size()]) < .05f) q.erase(q.begin() + j); else j++;
        if (q.size() < 3) continue;
        bool ok = fabsf(polyArea(q)) > .2f;
        const float sg = polyArea(q);
        for (size_t j = 0; j < q.size(); j++) {
          const vec2 A = q[j], B = q[(j + 1) % q.size()], D = q[(j + 2) % q.size()];
          ok &= ((B.x - A.x) * (D.y - B.y) - (B.y - A.y) * (D.x - B.x)) * sg > -.01f;
        }
        if (ok) k.solidPoly(q, h.y0 - 1.5f, h.y1 + ATTIC, SF_CONCRETE);
        else {  // folded over: two triangles
          k.solidPoly({a.out, b.out, b.in}, h.y0 - 1.5f, h.y1 + ATTIC, SF_CONCRETE);
          k.solidPoly({a.out, b.in, a.in}, h.y0 - 1.5f, h.y1 + ATTIC, SF_CONCRETE);
        }
      }
    }
    // the bare wall that rises beside a lower neighbour
    if (h.next < 0) return;
    const City::House &g = C.house[h.next];
    if (fabsf(g.y1 - h.y1) < .3f) return;
    const bool tall = h.y1 > g.y1;
    const City::Pt &e = tall ? c.back() : C.chain[g.first];
    const float lo = std::min(h.y1, g.y1), hi = std::max(h.y1, g.y1);
    m.st = bare;
    auto wallTo = [&](vec2 a, vec2 b, float a0, float b0, float a1, float b1) {
      if (len(a - b) < .05f) return;
      if (tall) m.quad(up(b, b0), up(a, a0), up(a, a1), up(b, b1)); else m.quad(up(a, a0), up(b, b0), up(b, b1), up(a, a1));
    };
    const float at = ATTIC * e.h;
    if (look == SHELL) return wallTo(e.out, e.in, lo, lo + at, hi, hi + at);
    wallTo(e.out, e.rim, lo, lo + at, hi, hi + at);
    wallTo(e.rim, e.in, lo + at, lo + at, hi + at, hi + at);
  }
  void flatTop(const City::Pt &a, const City::Pt &b, float ya, float yb) {
    const vec3 p[4] = {{b.rim.x, yb, b.rim.y}, {a.rim.x, ya, a.rim.y}, {a.in.x, ya, a.in.y}, {b.in.x, yb, b.in.y}};
    vec3 n = cross(p[2] - p[0], p[3] - p[1]);
    n = n.y > 1e-3f ? norm(n) : vec3{0, 1, 0};
    const uint32_t v = m.vert(p[0], n, b.rim);
    m.vert(p[1], n, a.rim), m.vert(p[2], n, a.in), m.vert(p[3], n, b.in);
    m.tri(v, v + 1, v + 2), m.tri(v, v + 2, v + 3);
  }

  // ---- streets for walkers: setts, stairs with a handrail, posts that keep the cars out ----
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
    const float H = w.half(), L = d.back();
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
      m.st = setts();
      for (size_t k = 1; k < p.size(); k++) {  // runs of open pavement within each straight part
        float from = -1;
        const int n = std::max(1, (int)ceilf((d[k] - d[k - 1]) / 1.2f));
        for (int j = 0; j <= n; j++) {
          const float a = lerp(d[k - 1], d[k], (float)j / n), b = lerp(d[k - 1], d[k], (j + 1.f) / n);
          const bool ok = j < n && free((a + b) * .5f, margin) && mine(at((a + b) * .5f, nullptr));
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
      const int kind = r.i(3);
      const vec3 leaf = leaves(r), p = on(q, CURB);
      if (nr) k.prop(PR_TREE_A + kind, p, turn); else tree(p, w, h, leaf, turn);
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
      if (!deck && P.byMouth(p, kind == PR_LAMP ? 3.2f : 4.2f)) return;  // clear of a street for walkers
      if (!deck && (P.zone(p.x, p.y) < 0 || P.zone(p.x + nn.x * g * .5f, p.y + nn.y * g * .5f) < 0)) return;
      if (deck && (kind != PR_LAMP || onRoad(*b, p))) return;
      const vec2 o = nn * -g;
      k.prop(kind, {p.x, deck ? b->y(s) + CURB : P.land(p.x, p.y) + CURB, p.y}, atan2f(o.y, o.x) + yaw);
    };
    const float gap = wide ? 27 : 31, a = s0 + (z0_ ? 6.5f : 2.f), e = s1 - (z1_ ? 6.5f : 2.f);
    int j = r.i(2);
    for (float s = a + 3; s < e; s += wide ? gap : gap * .8f, j++) {
      put(PR_LAMP, s, j & 1 ? 1.f : -1.f, .55f, 0);
      if (wide) put(PR_LAMP, s, j & 1 ? -1.f : 1.f, .55f, 0);
    }
    if (wide)
      for (float s = a + 8; s < e - 2; s += 9)
        if (fabsf(fmodf(s - a - 3 + gap * .5f, gap) - gap * .5f) > 2.2f)
          for (float g : {1.f, -1.f}) put(PR_TREE_A + r.i(3), s, g, 1.1f, r.r(0, 6));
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
      float lo = 1e9f, hi = -1e9f;
      for (float s = s0; s < s1 - .1f; s += step) {
        const float e = std::min(s1, s + step), ya = top(s + .1f), yb = top(e - .1f), f = std::min(ya, yb) - 6;
        m.st = lime(.84f);
        m.quad(at(s, .3f, f), at(e, .3f, f), at(e, .3f, yb), at(s, .3f, ya));
        m.st = granite();
        m.quad(at(s, .38f, ya), at(e, .38f, yb), at(e, -.3f, yb), at(s, -.3f, ya));
        lo = std::min({lo, ya, yb}), hi = std::max({hi, ya, yb});
      }
      if (nr) k.solid(SOL_BOX, at((s0 + s1) * .5f, -.2f, 0), {(s1 - s0) * .5f, 0, .5f}, atan2f(b.u.y, b.u.x), lo - 14, hi + 40, hi + 40, SF_CONCRETE);
    }
  }
  static const int RIMS = 40;
  static void rimBox(int i, float &ax, float &bx, float &az, float &bz) {
    const Border b = border(i / 10);
    const vec2 p = b.a + b.u * (b.L * (i % 10) / 10), q = b.a + b.u * (b.L * (i % 10 + 1) / 10) + b.in * -340.f;
    ax = std::min(p.x, q.x), bx = std::max(p.x, q.x), az = std::min(p.y, q.y), bz = std::max(p.y, q.y);
  }
  void tree(vec3 p, float r, float h, vec3 leaf, float turn) {  // to look at from afar
    m.st = S(0x51443a, M_WOOD, .95f, 0, 1);
    m.cyl(p, p + vec3{0, h * .5f, 0}, h * .03f, h * .02f, 3, false);
    m.crown(p + vec3{0, h * .62f, 0}, {r, h * .38f, r}, leaf, turn);
  }
  static vec3 leaves(Rng &r) {
    static const unsigned C[5] = {0xb8892c, 0x8f8a34, 0xa8632a, 0x74803a, 0xc79a36};
    return rgb(C[r.i(5)]) * r.r(.8f, 1.1f);
  }
  void woods(int t) {  // trees on the open land outside the last streets, and in the parks of which the plan says little
    const float bx = Paris::X0 + (t % City::TX) * City::TILE, bz = Paris::Z0 + (t / City::TX) * City::TILE;
    Rng r(t * 77 + 5);
    const bool edge = [&] { const int p = P.zone(bx + 64, bz + 64); return p >= 0 && p < (int)C.outer.size() && C.outer[p]; }();
    const int N = edge ? 5 : 8;
    for (int i = 0; i < N * N; i++) {
      const float x = bx + (i % N + r.r(.1f, .9f)) * City::TILE / N, z = bz + (i / N + r.r(.1f, .9f)) * City::TILE / N, h = r.r(7.5f, 11), w = r.r(2.6f, 3.8f), turn = r.r(0, 6);
      const int kind = r.i(3);
      const vec3 leaf = leaves(r);
      bool ok = x > Paris::X0 + WALLED + 5 && x < Paris::X1 - WALLED - 5 && z > Paris::Z0 + WALLED + 5 && z < Paris::Z1 - WALLED - 5;
      const float far = edge ? 8 : 3;
      for (int k = 0; k < 9 && ok; k++) {
        const int g = C.soilAt(x + (k % 3 - 1) * far, z + (k / 3 - 1) * far);
        ok = g == City::COVER + Paris::LAWN || g == City::COVER + Paris::WOOD;
      }
      if (!edge && ok && r.chance(C.soilAt(x, z) == City::COVER + Paris::WOOD ? 0 : .35f)) ok = false;  // lawns to lie on
      const int pad = ok ? P.zone(x, z) : -1;
      if (pad < 0 || pad >= (int)C.outer.size() || (!C.outer[pad] && !C.groveAt(x, z))) continue;
      bool stand = true;
      for (auto &l : P.lake)
        if (stand && x > l.lo.x - 2 && x < l.hi.x + 2 && z > l.lo.y - 2 && z < l.hi.y + 2) stand = !Paris::inside(l.p, {x, z}) && Paris::toEdge(l.p, {x, z}) > 2;
      for (auto &e : C.path[t])
        if (stand && fabsf(e.a.x - x) < 28 && fabsf(e.a.y - z) < 28) stand = Paris::toLine({e.a, e.b}, {x, z}) > 1.7f;
      if (!stand) continue;
      const vec3 p{x, P.land(x, z) + CURB, z};
      if (nr) k.prop(PR_TREE_A + kind, p, turn); else tree(p, w, h, leaf, turn);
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
            const vec3 leaf = leaves(r), p = at(s + 4, d0 - 2 + r.r(0, 14), land(s));
            tree(p, r.r(4, 6), r.r(10, 15), leaf, r.r(0, 6));
          }
          s += r.r(6, 9);
          continue;
        }
        const float w = std::min(r.r(15, 27), to - s), D = d0 + r.r(0, 5), e = s + w;
        if (w < 6 || wet(s) || wet(s + w * .5f) || wet(e) || r.chance(.08f)) {
          s = e;
          continue;
        }
        const int floors = 4 + r.i(4) + (r.chance(.1f) ? 4 : 0);
        const float y0 = std::min(land(s), land(e)) - 1, y1 = land(s + w * .5f) + 4.2f + (floors - 1) * STOREY, top = y1 + ATTIC, seed = (r.i(28) + 1) * 64.f, first = y1 - (floors - 1) * STOREY;
        const vec3 col = rgb(WALL[r.i(4)]) * r.r(.88f, 1.03f);
        auto face = [&](vec3 A, vec3 B, float len_) {  // a front with windows from A to B, both given at the top of the wall
          const float ua = seed, ub = seed + std::max(1.f, roundf(len_ / 3.2f)) * 3.2f, v0 = (y0 - first) * (3.4f / STOREY), v1 = (y1 - first) * (3.4f / STOREY);
          m.quadUV({A.x, y0, A.z}, {B.x, y0, B.z}, B, A, {ua, v0, ub, v1});
        };
        const float deep = 12;
        m.st = S(col, M_FACADE, .85f, 0, 1 / 8.f);
        face(at(s, D, y1), at(e, D, y1), w);
        face(at(e, D, y1), at(e, D + deep, y1), deep);
        face(at(s, D + deep, y1), at(s, D, y1), deep);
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
    for (int t : tiles) woods(t);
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
