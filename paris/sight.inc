// ============================================================================
//  PARIS: TOOLS TO BUILD LANDMARKS WITH
//     Everything is given in the frame of the landmark: x to the right of
//     somebody who looks at its front, y up from the pavement, z out of the
//     front towards him, in metres. A landmark is built twice: near (nr), with
//     all that one sees standing before it and with its solids, shown within
//     about 150 m; and far, seen from there to the horizon, with nothing smaller
//     than half a metre and as few triangles as its outline allows.
//     Corners go counter-clockwise as seen from outside; walls of stone show
//     only that side.
// ============================================================================
struct SightKit {
  Kit &k;
  const Site &s;
  const int part;
  const bool nr;
  MB m, g;  // everything; panes of glass one looks through (near only)
  float base, yaw;
  mat4 X;
  SightKit(Kit &kit, int id, int part_, bool near_) : k(kit), s(sites()[id]), part(part_), nr(near_), m(kit.mb()), g(&kit.glass) {
    base = paris().land(s.at.x, s.at.y) + CURB, yaw = atan2f(s.r.y, s.r.x);
    X = CityKit::frameAt(s.at, base, s.r);
    m.X = g.X = X;
  }
  // ---- places ----
  vec3 at(vec3 l) const { const vec2 w = s.world({l.x, l.z}); return {w.x, base + l.y, w.y}; }
  float ground(float x, float z) const { const vec2 w = s.world({x, z}); return paris().land(w.x, w.y) + CURB - base; }  // the pavement there, in the frame
  // ---- finishes. flood: 0 to .05, how strongly it is lit up at night ----
  static Finish stone(vec3 c, float course = .45f, float flood = .02f) { return S(c, M_MONUMENT, .86f, flood, course); }
  static Finish stone(unsigned c, float course = .45f, float flood = .02f) { return stone(rgb(c), course, flood); }
  static Finish carved(unsigned c, float flood = .02f) { return stone(rgb(c), 0, flood); }  // mouldings, statues
  static Finish slate(unsigned c = 0x565f6b) { return CityKit::front(rgb(c), HS_SLATE); }
  static Finish zinc(unsigned c = 0xa9afb4) { return CityKit::front(rgb(c), HS_ZINC); }
  static Finish tiles(unsigned c = 0x9c5a40) { return CityKit::front(rgb(c), HS_TILES); }
  static Finish lead(unsigned c = 0x7c858c) { return S(c, M_METAL, .55f, 0, .25f); }
  static Finish copper(unsigned c = 0x6fa58c) { return S(c, M_METAL, .75f, 0, .05f); }  // gone green
  static Finish bronze(unsigned c = 0x2f3a30) { return S(c, M_METAL, .5f, 0, .5f); }
  static Finish gold(float flood = 0) { return S(vec3{.86f, .62f, .22f}, M_METAL, .28f, flood, .9f); }
  static Finish dark(unsigned c = 0x20262c) { return S(c, M_METAL, .12f, 0, .9f); }  // a window seen from outside, by day
  static Finish wood(unsigned c = 0x4a3020) { return S(c, M_WOOD, .6f); }
  static Finish iron(unsigned c = 0x1c2022) { return S(c, M_METAL, .5f, 0, .3f); }
  static Finish lattice(unsigned c, float bar = .09f, float flood = 0) { return S(c, M_LATTICE, .6f, flood, bar * 2); }  // bar: half its width as a share of the panel

  // ---- solids, near only. A roof that nobody can get to needs none; no steps of .4 to 2.7 m that would let him climb up from the street ----
  void solid(vec3 lo, vec3 hi, int surf = SF_CONCRETE, bool thin = false) {
    if (!nr) return;
    const vec3 c = at((lo + hi) * .5f);
    k.solid(SOL_BOX, {c.x, 0, c.z}, {fabsf(hi.x - lo.x) * .5f, 0, fabsf(hi.z - lo.z) * .5f}, yaw, base + lo.y, base + hi.y, base + hi.y, surf, thin);
  }
  void solidTurned(vec3 c, float hx, float hz, float turn, float y0, float y1, int surf = SF_CONCRETE, bool thin = false) {  // turn: from +x towards +z
    if (!nr) return;
    const vec3 w = at(c);
    k.solid(SOL_BOX, {w.x, 0, w.z}, {hx, 0, hz}, yaw + turn, base + y0, base + y1, base + y1, surf, thin);
  }
  void solidRound(vec3 c, float r, float y0, float y1, int surf = SF_CONCRETE, bool thin = false) {
    if (!nr) return;
    const vec3 w = at(c);
    k.solid(SOL_CYL, {w.x, 0, w.z}, {r, 0, r}, 0, base + y0, base + y1, base + y1, surf, thin);
  }
  void solidPrism(const std::vector<vec2> &p, float y0, float y1, int surf = SF_CONCRETE) {  // convex, up to six corners (x, z)
    if (!nr) return;
    Poly q;
    for (vec2 v : p) q.push_back(s.world(v));
    k.solidPoly(q, base + y0, base + y1, surf);
  }
  // Stairs one can walk up: from z1 (low, y0) to z0 (high, y1) if along is 0, from x0 (low) to x1 (high) if 1, from x1 (low) to x0 (high) if 2, from z0 (low) to z1 (high) if 3.
  void steps(float x0, float x1, float z0, float z1, float y0, float y1, int along, Finish st, bool draw = true) {
    const int n = std::max(1, (int)roundf((y1 - y0) / .16f));
    if (draw) {
      m.st = st;
      const int N = nr ? n : std::max(1, n / 6);
      for (int i = 0; i < N; i++) {
        const float a = (float)i / N, b = 1, h0 = nr || i == 0 ? y0 + (y1 - y0) * i / N : y0 + (y1 - y0) * i / N, h1 = y0 + (y1 - y0) * (i + 1) / N;
        vec3 lo{x0, h0, z0}, hi{x1, h1, z1};
        if (along == 0) lo.z = z0, hi.z = lerp(z1, z0, a);
        if (along == 1) lo.x = lerp(x0, x1, a), hi.x = lerp(x0, x1, b);
        if (along == 2) lo.x = x0, hi.x = lerp(x1, x0, a);
        if (along == 3) lo.z = lerp(z0, z1, a), hi.z = z1;
        m.bbox(lo, hi, 4);
      }
    }
    if (!nr) return;
    const vec3 c = at({(x0 + x1) * .5f, 0, (z0 + z1) * .5f});
    const float hx = fabsf(x1 - x0) * .5f, hz = fabsf(z1 - z0) * .5f, turn = along == 0 ? -PI / 2 : along == 1 ? 0 : along == 2 ? PI : PI / 2;
    const bool side = along == 0 || along == 3;
    const int i = k.solid(SOL_STEPS, {c.x, 0, c.z}, {side ? hz : hx, 0, side ? hx : hz}, yaw + turn, base + y0 - .5f, base + y0, base + y1, SF_CONCRETE);
    k.sol[i].R = (float)n;
  }

  // ---- flat and round things ----
  void box(vec3 lo, vec3 hi, int skip = 0) { m.bbox(lo, hi, skip); }                                     // skip: 1 -x, 2 +x, 4 -y, 8 +y, 16 -z, 32 +z
  void block(vec3 lo, vec3 hi, int skip = 4) { m.bbox(lo, hi, skip), solid(lo, hi); }                    // the same, and one bumps into it
  void sheet(const std::vector<vec3> &p) {  // a flat convex face, counter-clockwise from outside, with uv in metres
    if (p.size() < 3) return;
    vec3 n = norm(cross(p[1] - p[0], p[2] - p[0])), t, w;
    if (fabsf(n.y) > .75f) t = norm(vec3{1, 0, 0} - n * n.x), w = cross(t, n);
    else t = norm(cross(vec3{0, 1, 0}, n)), w = cross(n, t);
    const uint32_t i = m.vert(p[0], n, {dot(p[0], t), dot(p[0], w)});
    for (size_t j = 1; j < p.size(); j++) m.vert(p[j], n, {dot(p[j], t), dot(p[j], w)});
    for (uint32_t j = 1; j + 1 < p.size(); j++) m.tri(i, i + j, i + j + 1);
  }
  void panel(vec3 a, vec3 b, vec3 c, vec3 d, float u0, float v0, float u1, float v1) { m.quadUV(a, b, c, d, {u0, v0, u1, v1}); }  // a bottom left, b bottom right, c top right, d top left: for lattice()
  void prism(const std::vector<vec2> &p, float y0, float y1, bool top = true, bool walls = true) {  // over any outline without holes (x, z); either way round
    const int n = (int)p.size();
    const bool ccw = Paris::size(p) > 0;  // x to z: seen from above this runs clockwise
    auto q = [&](int i) { return p[ccw ? (n - 1 - i % n) : i % n]; };
    if (walls)
      for (int i = 0; i < n; i++) {
        const vec2 a = q(i), b = q(i + 1);
        m.quad({a.x, y0, a.y}, {b.x, y0, b.y}, {b.x, y1, b.y}, {a.x, y1, a.y});
      }
    if (!top) return;
    std::vector<std::array<int, 3>> t;
    City::cut(p, t);
    for (auto &c : t) {
      vec3 A{p[c[0]].x, y1, p[c[0]].y}, B{p[c[1]].x, y1, p[c[1]].y}, C{p[c[2]].x, y1, p[c[2]].y};
      if (cross(B - A, C - A).y < 0) std::swap(B, C);
      sheet({A, B, C});
    }
  }
  // A body of revolution round the upright through c: profile of (radius, height above c), from bottom to top. a0, a1: only this part of the turn.
  void lathe(vec3 c, const std::vector<vec2> &p, int seg, float a0 = 0, float a1 = TAU) {
    const int n = (int)p.size();
    for (int j = 0; j + 1 < n; j++) {  // each band by itself: edges stay sharp where the profile bends by more than 40 degrees
      auto dir = [&](int i) { return i < 0 || i + 1 >= n ? vec2{0, 0} : norm(p[i + 1] - p[i]); };
      const vec2 d = dir(j);
      if (len(p[j + 1] - p[j]) < 1e-4f) continue;
      auto normal = [&](int i, int o) { const vec2 e = dir(o), q = dot(d, e) > .76f ? norm(d + e) : d; return vec2{q.y, -q.x}; };
      const vec2 na = normal(j, j - 1), nb = normal(j + 1, j + 1);
      uint32_t base_ = 0;
      const float r_ = std::max(p[j].x, p[j + 1].x);
      for (int i = 0; i <= seg; i++) {
        const float t = a0 + (a1 - a0) * i / seg, x = cosf(t), z = sinf(t);
        const uint32_t v = m.vert({c.x + x * p[j].x, c.y + p[j].y, c.z + z * p[j].x}, norm(vec3{x * na.x, na.y, z * na.x}), {t * r_, p[j].y});
        m.vert({c.x + x * p[j + 1].x, c.y + p[j + 1].y, c.z + z * p[j + 1].x}, norm(vec3{x * nb.x, nb.y, z * nb.x}), {t * r_, p[j + 1].y});
        if (!i) base_ = v;
      }
      for (int i = 0; i < seg; i++) {
        const uint32_t v = base_ + i * 2;
        m.tri(v, v + 1, v + 3), m.tri(v, v + 3, v + 2);
      }
    }
  }
  static std::vector<vec2> bowl(float r, float h, int n, float r1 = 0, float pointed = 1) {  // the profile of a dome: radius r at its foot, h high, cut off at radius r1 (for a lantern). pointed < 1: slimmer towards the top
    std::vector<vec2> p;
    const float a1 = acosf(clampf(r1 / r, 0, 1));
    for (int i = 0; i <= n; i++) {
      const float a = a1 * i / n;
      p.push_back({r * powf(std::max(0.f, cosf(a)), pointed), h * sinf(a) / std::max(.05f, sinf(a1))});
    }
    return p;
  }
  // A moulding along an outline (x, z): its profile is (out from the wall, height), from bottom to top. Not a ring: the way goes from left to right as seen from outside.
  void mould(std::vector<vec2> p, const std::vector<vec2> &prof, bool ring = true) {
    if (ring && Paris::size(p) > 0) std::reverse(p.begin(), p.end());
    const int n = (int)p.size();
    auto miter = [&](int i, float out) {
      const vec2 a = ring || i > 0 ? norm(p[i] - p[(i + n - 1) % n]) : norm(p[i + 1] - p[i]), b = ring || i + 1 < n ? norm(p[(i + 1) % n] - p[i]) : a;
      const vec2 na{-a.y, a.x}, nb{-b.y, b.x}, q = na + nb;
      return p[i] + q * (out / std::max(.35f, dot(q, na)));
    };
    for (int i = 0; i < (ring ? n : n - 1); i++) {
      if (len(p[(i + 1) % n] - p[i]) < .02f) continue;
      for (size_t j = 0; j + 1 < prof.size(); j++) {
        const vec2 a = miter(i, prof[j].x), b = miter((i + 1) % n, prof[j].x), c = miter((i + 1) % n, prof[j + 1].x), d = miter(i, prof[j + 1].x);
        m.quad({a.x, prof[j].y, a.y}, {b.x, prof[j].y, b.y}, {c.x, prof[j + 1].y, c.y}, {d.x, prof[j + 1].y, d.y});
      }
    }
  }
  void cornice(const std::vector<vec2> &p, float y, float out, float h, bool ring = true) {  // the usual one: y is its top
    if (nr) mould(p, {{0, y - h}, {out * .22f, y - h * .94f}, {out * .28f, y - h * .62f}, {out * .85f, y - h * .42f}, {out * .88f, y - h * .12f}, {out, y - h * .06f}, {out, y}, {0, y + .02f}}, ring);
    else mould(p, {{0, y - h}, {out, y - h * .3f}, {out, y}, {0, y + .02f}}, ring);
  }

  // ---- walls with openings ----
  static vec2 arch(float t, float w, bool gothic) {  // the head of an opening w wide, t from its left foot (0) to its right one (1): sideways from the middle, and up from the spring
    if (!gothic) return {-cosf(PI * t) * w * .5f, sinf(PI * t) * w * .5f};
    const float a = (t < .5f ? t * 2 : 2 - t * 2) * (PI / 3), x = w * .5f - w * (1 - cosf(a));  // two arcs of radius w
    return {t < .5f ? -x : x, w * sinf(a)};
  }
  int fine() const { return nr ? 10 : 6; }  // parts of an arch
  // Only the face of a wall, at depth z and seen from +z, from x0 to x1 and y0 to y1, with n arched holes of width w that stand on `sill` and have straight sides up to `spring`.
  void pierced(float x0, float x1, float y0, float y1, float z, int n, float w, float sill, float spring, bool gothic = false) {
    const float P = (x1 - x0) / n;
    const int seg = fine();
    auto q = [&](float ax, float ay, float bx, float by, float cx, float cy, float dx, float dy) { m.quad({ax, ay, z}, {bx, by, z}, {cx, cy, z}, {dx, dy, z}); };
    for (int i = 0; i < n; i++) {
      const float a = x0 + P * i, b = a + P, c = (a + b) * .5f, l = c - w * .5f, r = c + w * .5f;
      q(a, y0, l, y0, l, y1, a, y1), q(r, y0, b, y0, b, y1, r, y1);
      if (sill > y0 + .01f) q(l, y0, r, y0, r, sill, l, sill);
      for (int j = 0; j < seg; j++) {
        const vec2 u = arch((float)j / seg, w, gothic), v = arch((j + 1.f) / seg, w, gothic);
        q(c + u.x, spring + u.y, c + v.x, spring + v.y, c + v.x, y1, c + u.x, y1);
      }
    }
  }
  // The inside of one arched hole with its middle at x = c, from the depth z1 back to z0: its two sides (jambs), the vault over it, its sill if it has one.
  void reveal(float c, float w, float sill, float spring, float z0, float z1, bool gothic = false, bool jambs = true, bool ledge = false) {
    const float l = c - w * .5f, r = c + w * .5f;
    const int seg = fine();
    if (jambs) m.quad({l, sill, z1}, {l, sill, z0}, {l, spring, z0}, {l, spring, z1}), m.quad({r, sill, z0}, {r, sill, z1}, {r, spring, z1}, {r, spring, z0});
    if (ledge) m.quad({l, sill, z1}, {r, sill, z1}, {r, sill, z0}, {l, sill, z0});
    for (int j = 0; j < seg; j++) {
      const vec2 u = arch((float)j / seg, w, gothic), v = arch((j + 1.f) / seg, w, gothic);
      m.quad({c + u.x, spring + u.y, z0}, {c + v.x, spring + v.y, z0}, {c + v.x, spring + v.y, z1}, {c + u.x, spring + u.y, z1});
    }
  }
  void archPane(float c, float w, float sill, float spring, float z, Finish fill, bool gothic = false) {  // what fills such a hole: glass, a door, darkness
    const Finish wall = m.st;
    m.st = fill;
    std::vector<vec3> p{{c - w * .5f, sill, z}, {c + w * .5f, sill, z}};
    for (int j = fine(); j >= 0; j--) { const vec2 u = arch((float)j / fine(), w, gothic); p.push_back({c + u.x, spring + u.y, z}); }
    sheet(p);
    m.st = wall;
  }
  // A whole wall from x0 to x1 and y0 to y1, its face at z1 and its back at z0, with n such openings. through: one sees and walks through them; else they are recesses `deep` deep,
  // closed by `fill`. Its solids come with it.
  void arcade(float x0, float x1, float y0, float y1, float z0, float z1, int n, float w, float sill, float spring, bool through, Finish fill, bool gothic = false, float deep = .6f) {
    const float P = (x1 - x0) / n;
    pierced(x0, x1, y0, y1, z1, n, w, sill, spring, gothic);
    if (through) {
      Turned t(*this, {0, 0, 0}, PI);
      pierced(-x1, -x0, y0, y1, -z0, n, w, sill, spring, gothic);
    }
    for (int i = 0; i < n; i++) {
      const float c = x0 + P * (i + .5f);
      reveal(c, w, sill, spring, through ? z0 : z1 - deep, z1, gothic, true, sill > y0 + .01f);
      if (!through) archPane(c, w, sill, spring, z1 - deep, fill, gothic);
      else if (sill <= y0 + 2.6f) solid({c - P * .5f, y0, z0}, {c - w * .5f, y1, z1}), solid({c + w * .5f, y0, z0}, {c + P * .5f, y1, z1});
    }
    m.quad({x0, y1, z1}, {x1, y1, z1}, {x1, y1, z0}, {x0, y1, z0}), m.quad({x1, y0, z1}, {x1, y0, z0}, {x1, y1, z0}, {x1, y1, z1}), m.quad({x0, y0, z0}, {x0, y0, z1}, {x0, y1, z1}, {x0, y1, z0});
    if (!through || sill > y0 + 2.6f) solid({x0, y0, z0}, {x1, y1, z1});
  }
  // Rows of tall windows painted by the house shader, for palaces: one face from a to b (left to right as seen from outside), y0 to y1, `floors` of them with a ground floor a little
  // higher, a window about every `bay` metres. No depth but correct at any distance; put pilasters and cornices in front of it when near.
  void windows(vec3 a, vec3 b, float y0, float y1, int floors, float bay, vec3 col, int seed = 0, int style = HS_HAUSSMANN) {
    const Facade &f = Facade::of(style);
    const float L = len(flat(b - a)), H = f.G + (floors - 1) * f.F, ky = H / (y1 - y0);
    const int nb = std::max(1, (int)roundf(L / bay)), max_ = (int)(64 / f.bay);
    const Finish keep = m.st;
    for (int i = 0, k_ = 0; i < nb; i += max_, k_++) {
      const int e = std::min(nb, i + max_);
      const vec3 p = lerp(a, b, (float)i / nb), q = lerp(a, b, (float)e / nb);
      const float u = (float)((seed * 7 + 3) * 64);  // the same look for the whole of it
      m.st = CityKit::front(col, style, nr ? 0 : CityKit::AFAR, floors - 1, 0, 64);
      m.quadUV({p.x, y0, p.z}, {q.x, y0, q.z}, {q.x, y1, q.z}, {p.x, y1, p.z}, {u + .0001f, -f.G, u + (e - i) * f.bay - .0001f, (y1 - y0) * ky - f.G});
    }
    m.st = keep;
  }
  // One window or door: a frame of stone round a dark pane, on a wall whose face lies at z = 0 of the present frame. arch: its head is round.
  void opening(vec3 c, float w, float h, bool arch = false, Finish pane = dark(), float frame = .28f, float out = .10f) {  // c: middle of its sill, on the face of the wall
    const Finish wall = m.st;
    const int seg = nr ? 10 : 6;
    const float top = arch ? h - w * .5f : h;
    if (frame > 0) {
      box({c.x - w * .5f - frame, c.y, c.z}, {c.x - w * .5f, c.y + top, c.z + out}, 16 | 4), box({c.x + w * .5f, c.y, c.z}, {c.x + w * .5f + frame, c.y + top, c.z + out}, 16 | 4);
      if (!arch) box({c.x - w * .5f - frame, c.y + h, c.z}, {c.x + w * .5f + frame, c.y + h + frame, c.z + out}, 16);
      else
        for (int i = 0; i < seg; i++) {
          const float a = PI * i / seg, b = PI * (i + 1) / seg, r = w * .5f, R = r + frame;
          auto p = [&](float t, float q, float z) { return vec3{c.x + cosf(t) * q, c.y + top + sinf(t) * q, c.z + z}; };
          m.quad(p(a, r, out), p(a, R, out), p(b, R, out), p(b, r, out)), m.quad(p(a, R, 0), p(b, R, 0), p(b, R, out), p(a, R, out)), m.quad(p(b, r, 0), p(a, r, 0), p(a, r, out), p(b, r, out));
        }
    }
    m.st = pane;
    std::vector<vec3> p{{c.x - w * .5f, c.y, c.z + .03f}, {c.x + w * .5f, c.y, c.z + .03f}};
    if (arch) for (int i = 0; i <= seg; i++) p.push_back({c.x + cosf(PI * i / seg) * w * .5f, c.y + top + sinf(PI * i / seg) * w * .5f, c.z + .03f});
    else p.push_back({c.x + w * .5f, c.y + h, c.z + .03f}), p.push_back({c.x - w * .5f, c.y + h, c.z + .03f});
    sheet(p);
    m.st = wall;
  }

  // ---- classical members ----
  void column(vec3 p, float r, float h, bool rich = true) {  // p: middle of its foot. rich: a leafy capital, else a plain round one
    const float b = r * .55f, c = rich ? r * 2.1f : r * .8f;
    if (!nr) {
      m.cyl({p.x, p.y, p.z}, {p.x, p.y + h, p.z}, r, r * .9f, 8, false);
      return;
    }
    box({p.x - r * 1.35f, p.y, p.z - r * 1.35f}, {p.x + r * 1.35f, p.y + b * .5f, p.z + r * 1.35f}, 4);
    lathe({p.x, p.y + b * .5f, p.z}, {{r * 1.3f, 0}, {r * 1.32f, b * .25f}, {r * 1.08f, b * .5f}, {r, b}, {r * .98f, h * .4f}, {r * .86f, h - c - b * .5f}, {r * .98f, h - c - b * .5f + r * .1f}, {r * .88f, h - c - b * .5f + r * .22f}}, 12);
    if (rich) lathe({p.x, p.y + h - c, p.z}, {{r * .9f, 0}, {r * 1.12f, c * .30f}, {r * 1.0f, c * .34f}, {r * 1.25f, c * .66f}, {r * 1.1f, c * .7f}, {r * 1.45f, c * .88f}}, 12);
    else lathe({p.x, p.y + h - c, p.z}, {{r * .88f, 0}, {r * 1.2f, c * .6f}, {r * 1.3f, c * .75f}}, 12);
    box({p.x - r * 1.42f, p.y + h - c * .16f, p.z - r * 1.42f}, {p.x + r * 1.42f, p.y + h, p.z + r * 1.42f});
  }
  void columns(vec3 a, vec3 b, int n, float r, float h, bool rich = true, bool solids = true) {  // n of them from a to b, both included
    for (int i = 0; i < n; i++) {
      const vec3 p = n > 1 ? lerp(a, b, (float)i / (n - 1)) : a;
      column(p, r, h, rich);
      if (solids) solidRound(p, r * 1.2f, p.y, p.y + h);
    }
  }
  void pilaster(vec3 p, float w, float h, float out) {  // flat against a wall whose face is at z = p.z; p: middle of its foot
    box({p.x - w * .5f, p.y, p.z}, {p.x + w * .5f, p.y + h, p.z + out}, 16 | 4);
    if (!nr) return;
    box({p.x - w * .6f, p.y, p.z}, {p.x + w * .6f, p.y + w * .5f, p.z + out * 1.4f}, 16 | 4), box({p.x - w * .62f, p.y + h - w * .9f, p.z}, {p.x + w * .62f, p.y + h, p.z + out * 1.5f}, 16);
  }
  void pediment(float x0, float x1, float y, float rise, float z0, float z1, float t = .5f) {  // a flat gable on columns: its field, and mouldings of thickness t round it
    const float c = (x0 + x1) * .5f;
    sheet({{x0, y, z1 - t}, {x1, y, z1 - t}, {c, y + rise, z1 - t}}), sheet({{x1, y, z0}, {x0, y, z0}, {c, y + rise, z0}});
    const vec3 L{x0 - t, y, 0}, R{x1 + t, y, 0}, T{c, y + rise + t * .3f, 0}, U{0, t, 0};
    auto at_ = [](vec3 p, float z) { return vec3{p.x, p.y, z}; };
    for (int e = 0; e < 2; e++) {
      const vec3 a = e ? T : L, b = e ? R : T;
      m.quad(at_(a, z1), at_(b, z1), at_(b + U, z1), at_(a + U, z1)), m.quad(at_(b, z0), at_(a, z0), at_(a + U, z0), at_(b + U, z0));
      m.quad(at_(a + U, z1), at_(b + U, z1), at_(b + U, z0), at_(a + U, z0)), m.quad(at_(a, z0), at_(b, z0), at_(b, z1), at_(a, z1));
    }
  }
  void balustrade(vec3 a, vec3 b, float h = 1.0f, float every = .42f) {  // along a line; needs no solid of its own on a roof
    const vec3 d = b - a, u = norm(flat(d));
    const float L = len(flat(d));
    if (L < .2f) return;
    const mat4 keep = m.X;
    m.X = m.X * mAt(a, atan2f(u.z, u.x));
    box({0, 0, -.16f}, {L, h * .16f, .16f}, 4), box({0, h * .84f, -.18f}, {L, h, .18f});
    if (!nr) box({0, h * .16f, -.05f}, {L, h * .84f, .05f}, 4 | 8);
    else {
      const int n = std::max(1, (int)(L / every));
      for (int i = 0; i < n; i++) m.cyl({(i + .5f) * L / n, h * .16f, 0}, {(i + .5f) * L / n, h * .84f, 0}, .10f, .07f, 5, false);
      const int q = std::max(1, (int)roundf(L / 5));
      for (int i = 0; i <= q; i++) box({i * L / q - .2f, 0, -.2f}, {i * L / q + .2f, h * 1.05f, .2f}, 4);
    }
    m.X = keep;
  }

  // ---- roofs over a rectangle (x0, z0) to (x1, z1) at height y ----
  void hip(float x0, float z0, float x1, float z1, float y, float run, float rise, Finish top) {  // slopes on all four sides, `run` deep, then flat with `top`; run half the width: a ridge or a point
    const float r = std::min(run, std::min(x1 - x0, z1 - z0) * .5f), Y = y + rise * r / run;
    const vec3 a{x0, y, z1}, b{x1, y, z1}, c{x1, y, z0}, d{x0, y, z0}, A{x0 + r, Y, z1 - r}, B{x1 - r, Y, z1 - r}, C{x1 - r, Y, z0 + r}, D{x0 + r, Y, z0 + r};
    m.quad(a, b, B, A), m.quad(b, c, C, B), m.quad(c, d, D, C), m.quad(d, a, A, D);
    if (len(A - B) > .05f && len(B - C) > .05f) { const Finish keep = m.st; m.st = top, m.quad(A, B, C, D), m.st = keep; }
  }
  void gable(float x0, float z0, float x1, float z1, float y, float rise, bool alongX, Finish end) {  // a ridge along x or z; its two ends in `end`
    const Finish keep = m.st;
    if (alongX) {
      const float c = (z0 + z1) * .5f;
      m.quad({x0, y, z1}, {x1, y, z1}, {x1, y + rise, c}, {x0, y + rise, c}), m.quad({x1, y, z0}, {x0, y, z0}, {x0, y + rise, c}, {x1, y + rise, c});
      m.st = end, sheet({{x1, y, z1}, {x1, y, z0}, {x1, y + rise, c}}), sheet({{x0, y, z0}, {x0, y, z1}, {x0, y + rise, c}});
    } else {
      const float c = (x0 + x1) * .5f;
      m.quad({x1, y, z1}, {x1, y, z0}, {c, y + rise, z0}, {c, y + rise, z1}), m.quad({x0, y, z0}, {x0, y, z1}, {c, y + rise, z1}, {c, y + rise, z0});
      m.st = end, sheet({{x0, y, z1}, {x1, y, z1}, {c, y + rise, z1}}), sheet({{x1, y, z0}, {x0, y, z0}, {c, y + rise, z0}});
    }
    m.st = keep;
  }
  void ribs(vec3 c, const std::vector<vec2> &p, int n, float w, float out, float a0 = 0) {  // raised bands up the outside of a lathe with the same profile
    for (int i = 0; i < n; i++) {
      const float t = a0 + TAU * i / n;
      const vec3 e{cosf(t), 0, sinf(t)}, q{-e.z * w * .5f, 0, e.x * w * .5f};
      for (size_t j = 0; j + 1 < p.size(); j++) {
        const vec3 a = c + e * (p[j].x + out) + vec3{0, p[j].y, 0}, b = c + e * (p[j + 1].x + out) + vec3{0, p[j + 1].y, 0}, a_ = a - e * (out * 1.5f), b_ = b - e * (out * 1.5f);
        const float s0 = std::min(1.f, p[j].x / std::max(.01f, p[0].x) + .25f), s1 = std::min(1.f, p[j + 1].x / std::max(.01f, p[0].x) + .25f);
        m.quad(a + q * s0, a - q * s0, b - q * s1, b + q * s1), m.quad(a_ + q * s0, a + q * s0, b + q * s1, b_ + q * s1), m.quad(a - q * s0, a_ - q * s0, b_ - q * s1, b - q * s1);
      }
    }
  }

  // ---- figures ----
  enum Pose { STAND, RAISE, WINGS, SEATED, RIDER };
  void figure(vec3 p, float h, float turn, Pose pose = STAND) {  // a statue in the present finish, h high with its head; it looks along +z turned by `turn` from there towards +x. RIDER: h is that of horse and man
    const mat4 keep = m.X;
    m.X = m.X * mAt(p, -turn) * mStretch({h, h, h});
    const int n = nr ? 9 : 5;
    auto limb = [&](vec3 a, vec3 b, float r0, float r1) { m.cyl(a, b, r0, r1, nr ? 7 : 4, false); };
    if (pose == RIDER) {
      m.ball({0, .50f, 0}, {.13f, .14f, .30f}, n, nr ? 7 : 4);
      limb({0, .56f, .22f}, {0, .84f, .40f}, .09f, .06f), limb({0, .86f, .38f}, {0, .74f, .54f}, .06f, .035f), limb({0, .54f, -.26f}, {0, .30f, -.42f}, .045f, .02f);
      for (float x : {-.08f, .08f}) limb({x, .44f, .20f}, {x, x > 0 ? .30f : .22f, x > 0 ? .36f : .22f}, .045f, .03f), limb({x, x > 0 ? .30f : .22f, x > 0 ? .36f : .22f}, {x, x > 0 ? .16f : 0, x > 0 ? .28f : .22f}, .03f, .025f), limb({x, .44f, -.20f}, {x, 0, -.24f}, .05f, .025f);
      limb({0, .60f, 0}, {0, .86f, -.02f}, .09f, .08f), m.ball({0, .94f, 0}, {.05f, .06f, .055f}, n, nr ? 6 : 4);
      for (float x : {-1.f, 1.f}) limb({x * .10f, .62f, 0}, {x * .17f, .40f, .08f}, .05f, .035f), limb({x * .09f, .82f, 0}, {x * .12f, .70f, .16f}, .035f, .025f);
      m.X = keep;
      return;
    }
    const float sit = pose == SEATED ? .22f : 0;
    if (pose == SEATED) limb({0, .30f, -.02f}, {0, .32f, .24f}, .15f, .12f), limb({0, .32f, .24f}, {0, 0, .28f}, .12f, .15f), box({-.2f, 0, -.2f}, {.2f, .3f, .1f}, 4);
    else lathe({0, 0, 0}, {{.17f, 0}, {.15f, .12f}, {.115f, .38f}, {.105f, .52f}}, n);  // a long robe
    const float y = pose == SEATED ? .30f : .52f;
    lathe({0, y, 0}, {{.105f, 0}, {.10f, .10f}, {.13f, .24f}, {.12f, .29f}, {.045f, .32f}, {.04f, .36f}}, n);
    m.ball({0, y + .41f - sit * 0, .01f}, {.055f, .068f, .062f}, n, nr ? 7 : 4);
    limb({-.12f, y + .27f, 0}, {-.16f, y + .08f, .05f}, .04f, .032f), limb({-.16f, y + .08f, .05f}, {-.06f, y + .05f, .16f}, .032f, .025f);
    if (pose == RAISE) limb({.12f, y + .27f, 0}, {.20f, y + .42f, .04f}, .04f, .032f), limb({.20f, y + .42f, .04f}, {.17f, y + .62f, .06f}, .03f, .022f);
    else limb({.12f, y + .27f, 0}, {.17f, y + .09f, .04f}, .04f, .032f), limb({.17f, y + .09f, .04f}, {.13f, y - .06f, .12f}, .032f, .025f);
    if (pose == WINGS)
      for (float x : {-1.f, 1.f}) {
        const vec3 a{x * .04f, y + .26f, -.08f}, b{x * .34f, y + .52f, -.24f}, c{x * .46f, y + .10f, -.30f}, d{x * .10f, y - .14f, -.14f};
        m.quad(a, b, c, d), m.quad(d, c, b, a);
      }
    m.X = keep;
  }
  // ---- the ground, and lights ----
  void floor(float x0, float z0, float x1, float z1, Finish st, float lift = .09f, float cell = 3.2f) {  // paving laid on the land; lawns lie .05 above the pavement
    m.st = st;
    const int nx = std::max(1, (int)ceilf((x1 - x0) / cell)), nz = std::max(1, (int)ceilf((z1 - z0) / cell));
    for (int j = 0; j < nz; j++)
      for (int i = 0; i < nx; i++) {
        const float a = lerp(x0, x1, (float)i / nx), b = lerp(x0, x1, (i + 1.f) / nx), c = lerp(z0, z1, (float)j / nz), d = lerp(z0, z1, (j + 1.f) / nz);
        m.quad({a, ground(a, d) + lift, d}, {b, ground(b, d) + lift, d}, {b, ground(b, c) + lift, c}, {a, ground(a, c) + lift, c});
      }
  }
  void lamp(vec3 p, vec3 col, float reach) { if (nr) k.lights.push_back({at(p), col, reach, {0, 0, 0}, 0}); }  // a real light at night, seen within 150 m; few of them
  void flag(vec3 p, float h, float turn = 0) {  // the French one, on a pole h high
    m.st = S(0xe8e6de, M_METAL, .4f);
    m.cyl(p, p + vec3{0, h, 0}, .05f, .035f, nr ? 6 : 4, false);
    const vec3 u{cosf(turn), 0, sinf(turn)}, w{-u.z, 0, u.x};
    static const unsigned C[3] = {0x20409a, 0xf0ece4, 0xc82a30};
    const float H = h * .24f, L = H * 1.5f / 3;
    for (int i = 0; i < 3; i++) {
      m.st = S(C[i], M_CLOTH, .8f);
      auto q = [&](float x, float y) { return p + vec3{0, h - .1f - H + y * H - x * .10f, 0} + u * (.05f + x * L) + w * (.12f * sinf(x * 2.1f)); };
      m.quad(q((float)i, 0), q(i + 1.f, 0), q(i + 1.f, 1), q((float)i, 1)), m.quad(q(i + 1.f, 0), q((float)i, 0), q((float)i, 1), q(i + 1.f, 1));
    }
  }
  struct Turned {  // moves the frame for as long as it lives: Turned t(*this, {10, 0, 5}, PI / 2);  drawing only, solids do not follow
    MB &m;
    mat4 keep;
    Turned(SightKit &q, vec3 p, float turn = 0) : m(q.m), keep(q.m.X) { m.X = m.X * mAt(p, turn); }  // turn: from +x towards +z
    ~Turned() { m.X = keep; }
  };
#include "sights/eiffel.inc"
#include "sights/arc.inc"
#include "sights/notredame.inc"
#include "sights/louvre.inc"
#include "sights/concorde.inc"
#include "sights/sacrecoeur.inc"
#include "sights/opera.inc"
#include "sights/invalides.inc"
#include "sights/pantheon.inc"
#include "sights/pompidou.inc"
#include "sights/grandpalais.inc"
#include "sights/montparnasse.inc"
#include "sights/bastille.inc"
#include "sights/republique.inc"
#include "sights/garenord.inc"
#include "sights/gareest.inc"
#include "sights/garelyon.inc"
#include "sights/trocadero.inc"
#include "sights/funicular.inc"
#include "sights/denfert.inc"
#include "sights/garemontparnasse.inc"
#include "sights/vosges.inc"
#include "sights/bercy.inc"
#include "sights/saintlazare.inc"
#include "sights/austerlitz.inc"
#include "sights/institut.inc"
#include "sights/palaisroyal.inc"
#include "sights/sainteustache.inc"
#include "sights/assembly.inc"
#include "sights/saintsulpice.inc"
#include "sights/windmill.inc"
#include "sights/vendome.inc"
#include "sights/saintjacques.inc"
#include "sights/library.inc"
#include "sights/orsay.inc"
#include "sights/justice.inc"
#include "sights/madeleine.inc"
#include "sights/hoteldeville.inc"
#include "sights/lachaise.inc"
#include "sights/tuileries.inc"
#include "sights/luxembourg.inc"
};
static void landmark(Kit &k, int id, int part, bool nr) {
  SightKit q(k, id, part, nr);
  switch (id) {
    case Site::EIFFEL: q.eiffel(); break;
    case Site::ARC: q.arc(); break;
    case Site::NOTRE_DAME: q.notredame(); break;
    case Site::LOUVRE: q.louvre(); break;
    case Site::CONCORDE: q.concorde(); break;
    case Site::SACRE_COEUR: q.sacrecoeur(); break;
    case Site::OPERA: q.opera(); break;
    case Site::INVALIDES: q.invalides(); break;
    case Site::PANTHEON: q.pantheon(); break;
    case Site::POMPIDOU: q.pompidou(); break;
    case Site::GRAND_PALAIS: q.grandpalais(); break;
    case Site::MONTPARNASSE: q.montparnasse(); break;
    case Site::BASTILLE: q.bastille(); break;
    case Site::REPUBLIQUE: q.republique(); break;
    case Site::GARE_NORD: q.garenord(); break;
    case Site::GARE_EST: q.gareest(); break;
    case Site::GARE_LYON: q.garelyon(); break;
    case Site::TROCADERO: q.trocadero(); break;
    case Site::FUNICULAR: q.funicular(); break;
    case Site::DENFERT: q.denfert(); break;
    case Site::GARE_MONTPARNASSE: q.garemontparnasse(); break;
    case Site::VOSGES: q.vosges(); break;
    case Site::BERCY: q.bercy(); break;
    case Site::SAINT_LAZARE: q.saintlazare(); break;
    case Site::AUSTERLITZ: q.austerlitz(); break;
    case Site::INSTITUT: q.institut(); break;
    case Site::PALAIS_ROYAL: q.palaisroyal(); break;
    case Site::SAINT_EUSTACHE: q.sainteustache(); break;
    case Site::ASSEMBLY: q.assembly(); break;
    case Site::SAINT_SULPICE: q.saintsulpice(); break;
    case Site::WINDMILL: q.windmill(); break;
    case Site::VENDOME: q.vendome(); break;
    case Site::SAINT_JACQUES: q.saintjacques(); break;
    case Site::LIBRARY: q.library(); break;
    case Site::ORSAY: q.orsay(); break;
    case Site::JUSTICE: q.justice(); break;
    case Site::MADELEINE: q.madeleine(); break;
    case Site::HOTEL_DE_VILLE: q.hoteldeville(); break;
    case Site::LACHAISE: q.lachaise(); break;
    case Site::TUILERIES: q.tuileries(); break;
    case Site::LUXEMBOURG: q.luxembourg(); break;
    default: break;
  }
}
