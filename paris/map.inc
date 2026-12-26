// ============================================================================
//  PARIS: THE PLAN
//     The real street plan at true scale: junctions, streets, pavements, water,
//     parks and heights, read once from the packed table in data.inc. x runs
//     east, z south, y up, metres; the origin lies near the Odeon. y = 0 is the
//     lower quay along the Seine, 28.5 m above the sea. No geometry is made here.
// ============================================================================
#include "data.inc"

struct Paris {
  static constexpr float X0 = -5120, X1 = 5120, Z0 = -4416, Z1 = 4416;  // the frame of the map
  static constexpr float SEA = 28.5f, QUAY = 0, RIVER = -2.2f, BED = -9;  // SEA: metres above the sea at y = 0
  enum Zone { ROAD = -1, QUAYSIDE = -2, WATER = -3 };                     // what lies at a point, or the number of the pavement

  struct Node {
    vec2 p;
    bool signal, ring;
    std::vector<int> arm;  // streets that end here, * 2, + 1 when it is their far end
  };
  struct Street {
    int a, b, name, cls, nf, nb, park;  // cls: 2 primary, 3 secondary, 4 tertiary, 5 other, 6 residential, 7 shared. park: 1 cars stand on the right, 2 on the left
    bool one, ring, bridge, sett, link;
    float hw, sw;  // half width of the roadway; the pavement beside it
    std::vector<vec2> p;
    std::vector<float> d;  // metres along it at each point
    float cut[2] = {0, 0};  // where the junctions at its ends begin
    float len() const { return d.back(); }
    vec2 at(float s, vec2 *dir = nullptr) const {
      s = clampf(s, 0, d.back());
      size_t k = std::upper_bound(d.begin() + 1, d.end() - 1, s) - d.begin();
      const vec2 e = p[k] - p[k - 1];
      const float L = std::max(1e-4f, d[k] - d[k - 1]);
      if (dir) *dir = e * (1 / L);
      return p[k - 1] + e * ((s - d[k - 1]) / L);
    }
  };
  struct Walk {
    int name;
    bool steps, park;
    std::vector<vec2> p;
    float wide = 0;  // where a stair is broader than most
    float half() const { return wide > 0 ? wide : park ? 1.1f : steps ? 1.6f : 2.2f; }  // of what is paved or stepped
  };
  struct Mouth {  // where a street for walkers begins: on the kerb of a road, d leads into it
    vec2 p, d;
    int walk;
  };
  struct Area {
    std::vector<vec2> p;
    int kind = 0;
    vec2 lo, hi;
    float level = RIVER;  // of the water
  };
  enum Cover { PARK, GRAVES, LAWN, WOOD, SQUARE, TRACKS };
  struct Place {
    vec2 p;
    int name;
    float size;
  };
  struct Span {  // where a street leaves the land: from s0 to s1 it lies on a bridge
    int street;
    float s0, s1, y0, y1, rise;
    bool dry = false;  // it leads over land
    float d0 = 0, d1 = 0;  // how far from its ends it begins to climb
    bool low = false;  // the riverside road: not a bridge, it runs down to the lower quay, along it and up again
    float y(float s) const {
      if (low) {
        const float q = QUAY + .06f;
        return q + (y0 - q) * (1 - smooth(0, (y0 - q) * 17, s - s0 - d0)) + (y1 - q) * (1 - smooth(0, (y1 - q) * 17, s1 - d1 - s));
      }
      const float u = sat((s - s0 - d0) / (s1 - d1 - s0 - d0)), e = .012f;  // almost level as far as a bend close to its end
      return lerp(y0 + e * std::min(d0, s - s0), y1 + e * std::min(d1, s1 - s), u) + 4 * u * (1 - u) * rise;
    }
  };

  std::vector<std::string> name;
  std::vector<Node> node;
  std::vector<Street> street;
  std::vector<std::pair<int, int>> ban;  // from one street into another at a junction where the plan allows no such turn
  std::vector<Walk> walk;
  std::vector<Mouth> mouth;
  std::vector<std::vector<int>> mouthIn;  // per square of 128 m
  std::vector<Area> pad, trench, river, quay, front, cover, lake;
  std::vector<Place> park, hospital, police;
  std::vector<Span> span;
  std::vector<int> spanOf;  // per street, or -1

  // ---- unpacking ----
  struct Reader {
    std::vector<uint8_t> b;
    size_t at = 0;
    uint32_t rng = 0xffffffffu, code = 0;
    std::vector<std::vector<uint16_t>> p{512};
    explicit Reader(const char *s) {
      static const char *D = "0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ.-:+=^!/*#&<>()[]{}@%$~";
      int8_t v[128] = {};
      for (int i = 0; D[i]; i++) v[(int)D[i]] = (int8_t)i;
      const size_t n = strlen(s) / 5;
      b.resize(n * 4 + 8);
      for (size_t i = 0; i < n; i++) {
        uint32_t w = 0;
        for (int k = 0; k < 5; k++) w = w * 85 + v[s[i * 5 + k] & 127];
        for (int k = 0; k < 4; k++) b[i * 4 + k] = (uint8_t)(w >> (24 - 8 * k));
      }
      at = 1;
      for (int i = 0; i < 4; i++) code = code << 8 | b[at++];
    }
    int byte(int ctx) {
      auto &t = p[ctx];
      if (t.empty()) t.assign(256, 2048);
      int m = 1;
      while (m < 256) {
        const uint32_t bound = (rng >> 12) * t[m];
        const bool bit = code >= bound;
        if (bit)
          code -= bound, rng -= bound, t[m] = (uint16_t)(t[m] - (t[m] >> 5));
        else
          rng = bound, t[m] = (uint16_t)(t[m] + ((4096 - t[m]) >> 5));
        while (rng < 1u << 24) rng <<= 8, code = code << 8 | (at < b.size() ? b[at] : 0), at++;
        m = m * 2 + bit;
      }
      return m & 255;
    }
    int num(int ctx) {
      int v = 0;
      for (int k = 0, sh = 0;; k = 1, sh += 7) {
        const int c = byte(ctx * 2 + k);
        v |= (c & 127) << sh;
        if (c < 128 || sh > 21) return v;
      }
    }
    int sig(int ctx) {
      const int v = num(ctx);
      return v & 1 ? -(v + 1) / 2 : v / 2;
    }
  };

  // ---- the ground ----
  // Heights every 6.4 m, each square split along the same diagonal, so that what is drawn and what is stood on are one and the same.
  static constexpr float STEP = 6.4f;
  static const int GX = 1601, GZ = 1381;
  std::vector<float> g;
  std::vector<char> still;  // these points lie at the edge of a pond and must not move any more
  float tilt(float x, float z, float *sx, float *sz) const {
    const float u = clampf((x - X0) / STEP, 0, GX - 1.001f), v = clampf((z - Z0) / STEP, 0, GZ - 1.001f);
    const int i = (int)u, j = (int)v;
    const float p = u - i, q = v - j, *r = &g[(size_t)j * GX + i], a = r[0], b = r[1], c = r[GX], d = r[GX + 1], dx = p > q ? b - a : d - c, dz = p > q ? d - b : c - a;
    if (sx) *sx = dx / STEP, *sz = dz / STEP;
    return a + dx * p + dz * q;
  }
  float land(float x, float z) const { return tilt(x, z, nullptr, nullptr); }  // the level of the streets, also over the river as if it were not there

  // ---- what lies where ----
  // Cells of 8 m. Most lie wholly in one piece; the others list the sides of the outlines that pass through them.
  static constexpr float CELL = 8;
  static const int CX = 1280, CZ = 1104;
  struct Cell {
    int16_t pad = -1;
    uint8_t wet = 0, n = 0;  // wet: 1 in the bed between the quay walls, 2 in the water
    int8_t body = -1;        // which water it is, there and round about
    uint32_t first = 0;
  };
  struct Side {
    vec2 a, b;
    int of;  // pavement, or -1 quay wall, -2 water's edge
  };
  std::vector<Cell> cell;
  std::vector<int> list;
  std::vector<Side> side;
  int zone(float x, float z) const {
    const int i = (int)floorf((x - X0) / CELL), j = (int)floorf((z - Z0) / CELL);
    if (i < 0 || j < 0 || i >= CX || j >= CZ) return 0x7000;  // beyond the frame: a pavement without end
    const Cell &c = cell[(size_t)j * CX + i];
    int wet = c.wet, pad = c.pad;
    if (c.n) {
      const vec2 r{X0 + i * CELL + .003f, Z0 + j * CELL + .0017f}, p{x, z};
      auto turn = [](vec2 a, vec2 b, vec2 c) { return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x); };
      int of = -9;
      bool odd = false;
      int in = -1;
      for (int k = 0; k <= c.n; k++) {
        const Side *s = k < c.n ? &side[list[c.first + k]] : nullptr;
        if (!s || s->of != of) {
          if (of >= 0) {
            if ((c.pad == of) != odd) in = of;
          } else if (of > -9 && odd)
            wet ^= of == -1 ? 1 : 2;
          if (!s) break;
          of = s->of, odd = false;
        }
        if ((turn(r, p, s->a) >= 0) != (turn(r, p, s->b) >= 0) && (turn(s->a, s->b, r) >= 0) != (turn(s->a, s->b, p) >= 0)) odd = !odd;
      }
      bool listed = false;
      for (int k = 0; k < c.n && !listed; k++) listed = side[list[c.first + k]].of == c.pad;
      pad = in >= 0 ? in : listed ? -1 : c.pad;
    }
    return wet & 2 ? WATER : wet & 1 ? QUAYSIDE : pad;
  }
  // The Canal Saint-Martin goes down to the Seine in steps. Where the plan shows it six metres wide there are locks: its water is cut in two there.
  struct Lock {
    vec2 c, d;    // the middle, the way the water goes
    float w;      // half as wide as the canal there
    int up, low;  // the water above and below
  };
  std::vector<Lock> lock;
  float level(float x, float z) const {  // of the water there
    const int i = (int)floorf((x - X0) / CELL), j = (int)floorf((z - Z0) / CELL);
    const int b = i < 0 || j < 0 || i >= CX || j >= CZ ? -1 : cell[(size_t)j * CX + i].body;
    if (b < 0) return RIVER;
    for (const Lock &l : lock)
      if (b == l.up || b == l.low)
        if (const vec2 w = vec2{x, z} - l.c; dot(w, w) < 400) return river[dot(w, l.d) < 0 ? l.up : l.low].level;
    return river[b].level;
  }
  static float bank(float water) { return water < 0 ? QUAY : water + .6f; }  // the lower quay beside water of this level
  float y(float x, float z) const {
    const int k = zone(x, z);
    if (k == ROAD) return land(x, z);
    if (k >= 0) return land(x, z) + CURB;
    const float w = level(x, z);
    return k == QUAYSIDE ? bank(w) : w < 0 ? BED : w - 2.6f;
  }
  static bool inside(const std::vector<vec2> &p, vec2 q) {
    bool in = false;
    for (size_t i = 0, j = p.size() - 1; i < p.size(); j = i++)
      if ((p[i].y > q.y) != (p[j].y > q.y) && q.x < (p[j].x - p[i].x) * (q.y - p[i].y) / (p[j].y - p[i].y) + p[i].x) in = !in;
    return in;
  }
  static float size(const std::vector<vec2> &p) {
    double a = 0;
    for (size_t i = 0, j = p.size() - 1; i < p.size(); j = i++) a += (double)p[j].x * p[i].y - (double)p[i].x * p[j].y;
    return (float)(a * .5);
  }

  Paris() {
    Reader r(PARIS_DATA);
    auto q = [](int v) { return v * .1f; };
    int px = 0, pz = 0;
    auto line = [&](int ctx, std::vector<vec2> &p) {
      p.resize(r.num(ctx + 1));
      for (size_t i = 0; i < p.size(); i++) {
        const int k = ctx + (i ? 3 : 2);
        px += r.sig(k), pz += r.sig(k);
        p[i] = {q(px), q(pz)};
      }
    };
    node.resize(r.num(1));
    int x = 0, z = 0;
    for (auto &n : node) {
      x += r.sig(2), z += r.sig(2);
      const int f = r.num(3);
      n.p = {q(x), q(z)}, n.signal = f & 1, n.ring = f & 2;
    }
    street.resize(r.num(1));
    int last = 0;
    for (auto &s : street) {
      s.a = last += r.num(4);
      s.b = s.a + r.sig(5);
      s.name = r.num(6);
      const int f = r.num(7), n = r.num(8);
      s.cls = f & 7, s.one = f & 8, s.ring = f & 16, s.bridge = f & 32, s.sett = f & 64;
      s.nf = n >> 3, s.nb = n & 7;
      s.hw = r.num(9) * .05f, s.sw = r.num(10) * .1f;
      const int k = r.num(11);
      s.park = k & 3, s.link = k & 4;
      line(20, s.p);
      s.d.assign(s.p.size(), 0);
      for (size_t i = 1; i < s.p.size(); i++) s.d[i] = s.d[i - 1] + len(s.p[i] - s.p[i - 1]);
    }
    ban.resize(r.num(1));
    last = 0;
    for (auto &b : ban) b.first = last += r.num(12), b.second = b.first + r.sig(13);
    walk.resize(r.num(1));
    for (auto &w : walk) {
      w.name = r.num(6);
      const int k = r.num(14);
      w.steps = k & 1, w.park = k & 2;
      line(24, w.p);
    }
    std::vector<Area> *all[] = {&pad, &trench, &river, &quay, &front, &cover, &lake};
    for (int k = 0; k < 7; k++) {
      all[k]->resize(r.num(1));
      for (auto &a : *all[k]) {
        a.kind = r.num(15);
        line(28 + 4 * k, a.p);
        a.lo = {1e9f, 1e9f}, a.hi = {-1e9f, -1e9f};
        for (vec2 v : a.p) a.lo = {std::min(a.lo.x, v.x), std::min(a.lo.y, v.y)}, a.hi = {std::max(a.hi.x, v.x), std::max(a.hi.y, v.y)};
      }
    }
    park.resize(r.num(1));
    for (auto &p : park) {
      p.name = r.num(6);
      const int a = r.sig(1), b = r.sig(1);
      p.p = {q(a), q(b)}, p.size = (float)r.num(1);
    }
    heights(r);
    suburbs();
    bends();
    corners();
    quarry();
    ponds();
    for (int n = r.num(1); n > 0; n--) {
      Place p;
      p.name = r.num(6);
      const bool law = r.num(17);
      const int a = r.sig(1), b = r.sig(1);
      p.p = {q(a), q(b)}, p.size = 0;
      (law ? police : hospital).push_back(p);
    }
    name.emplace_back();
    int prev = 0;
    for (int n = r.num(1); n > 0; n--) {
      const int c = r.byte(200 + prev);
      prev = c;
      if (c == '\n')
        name.emplace_back();
      else
        name.back() += (char)c;
    }
    for (int i = 0; i < (int)street.size(); i++) node[street[i].a].arm.push_back(i * 2), node[street[i].b].arm.push_back(i * 2 + 1);
    for (auto &w : walk)  // the two great stairs beside the garden below the Sacre-Coeur
      if (w.steps && (name[w.name].find("Foyatier") != std::string::npos || name[w.name].find("Maurice Utrillo") != std::string::npos)) w.wide = 2.9f;
    locks();
    hash();
    grade();
    waters();
    bridges();
    junctions();
    mouths();
  }
  static constexpr float MS = 128;
  static const int MX = 80, MZ = 69;
  void mouths() {
    mouthIn.resize((size_t)MX * MZ);
    for (int i = 0; i < (int)walk.size(); i++) {
      const auto &w = walk[i];
      if (w.park) continue;
      for (size_t k = 1; k < w.p.size(); k++) {
        const vec2 e = w.p[k] - w.p[k - 1];
        const float L = len(e);
        if (L < .1f) continue;
        const vec2 u = e * (1 / L);
        auto road = [&](float s) { const vec2 q = w.p[k - 1] + u * s; return zone(q.x, q.y) == ROAD; };
        bool was = road(0);
        for (float s = .5f; s < L + .5f; s += .5f) {
          const bool now = road(std::min(s, L));
          if (now != was) {
            float a = s - .5f, b = std::min(s, L);
            for (int n = 0; n < 5; n++) (road((a + b) * .5f) == was ? a : b) = (a + b) * .5f;
            const Mouth m{w.p[k - 1] + u * b, was ? u : u * -1.f, i};
            const vec2 in = m.p + m.d * 1.5f, out = m.p - m.d * 1.5f;
            if (zone(in.x, in.y) >= 0 && zone(out.x, out.y) == ROAD && fabsf(m.p.x) < X1 && fabsf(m.p.y) < Z1) {
              mouthIn[(size_t)clampf((m.p.y - Z0) / MS, 0, MZ - 1) * MX + (size_t)clampf((m.p.x - X0) / MS, 0, MX - 1)].push_back((int)mouth.size());
              mouth.push_back(m);
            }
          }
          was = now;
        }
      }
    }
  }
  bool byMouth(vec2 p, float r) const {  // is there one within r of p?
    const int i0 = (int)floorf((p.x - r - X0) / MS), i1 = (int)floorf((p.x + r - X0) / MS), j0 = (int)floorf((p.y - r - Z0) / MS), j1 = (int)floorf((p.y + r - Z0) / MS);
    for (int j = std::max(0, j0); j <= std::min(MZ - 1, j1); j++)
      for (int i = std::max(0, i0); i <= std::min(MX - 1, i1); i++)
        for (int k : mouthIn[(size_t)j * MX + i])
          if (len(mouth[k].p - p) < r) return true;
    return false;
  }
  void heights(Reader &r) {
    const int nx = r.num(1), nz = r.num(1);
    const float x0 = r.sig(1) * .1f, z0 = r.sig(1) * .1f, dx = r.sig(1) * .001f, dz = r.sig(1) * .001f;
    std::vector<int> h(nx * nz);
    for (int j = 0; j < nz; j++)
      for (int i = 0; i < nx; i++) {
        const int e = !i && !j ? 0 : !j ? h[i - 1] : !i ? h[(j - 1) * nx] : h[j * nx + i - 1] + h[(j - 1) * nx + i] - h[(j - 1) * nx + i - 1];
        h[j * nx + i] = e + r.sig(16);
      }
    g.resize((size_t)GX * GZ);
    auto w = [](float t, float *k) {
      const float u = 1 - t;
      k[0] = u * u * u / 6, k[1] = (3 * t * t * t - 6 * t * t + 4) / 6, k[2] = (-3 * t * t * t + 3 * t * t + 3 * t + 1) / 6, k[3] = t * t * t / 6;
    };
    for (int j = 0; j < GZ; j++)
      for (int i = 0; i < GX; i++) {  // a smooth sheet through the measured points
        const float u = (X0 + i * STEP - x0) / dx, v = (Z0 + j * STEP - z0) / dz;
        const int a = (int)floorf(u), b = (int)floorf(v);
        float p[4], s[4], y = 0;
        w(u - a, p), w(v - b, s);
        for (int m = 0; m < 4; m++)
          for (int n = 0; n < 4; n++) y += p[n] * s[m] * h[std::max(0, std::min(nz - 1, b + m - 1)) * nx + std::max(0, std::min(nx - 1, a + n - 1))];
        g[(size_t)j * GX + i] = std::max(4.2f, y * .1f - SEA);
      }
  }
  // Where two streets meet at a narrow angle the building line runs out into a blade. Paris cuts such corners off: here with a front
  // a few metres wide, always inside the old line. What the street leaves on the tip stays open pavement; strips too thin for any house go.
  static constexpr float TIP = 5;  // how wide the new front is
  struct Blunt {
    int cut = 0, left = 0, gone = 0;  // corners cut, corners that had no room for it, strips left out
  } blunt;
  static float mean(const std::vector<vec2> &p) {  // width of a strip of this shape
    float r = 0;
    for (size_t i = 0; i < p.size(); i++) r += len(p[(i + 1) % p.size()] - p[i]);
    return fabsf(size(p)) * 2 / std::max(.1f, r);
  }
  // Finds the sharpest corner of the outline that is still to do and cuts it; false when there is none.
  bool trim(std::vector<vec2> &p, std::vector<vec2> &skip, std::vector<vec2> &fresh) {
    static constexpr float ARM = 6, SHARP = 6.6f;  // sharp: two points 6 m from the corner lie closer together than this, below 67 degrees
    const int n = (int)p.size();
    std::vector<float> at(n + 1, 0), turn(n);
    for (int i = 0; i < n; i++) at[i + 1] = at[i] + len(p[(i + 1) % n] - p[i]);
    const float all = at[n];
    if (n < 3 || all < 4 * ARM) return false;
    for (int i = 0; i < n; i++) {
      const vec2 a = p[i] - p[(i + n - 1) % n], b = p[(i + 1) % n] - p[i];
      turn[i] = atan2f(a.x * b.y - a.y * b.x, dot(a, b));
    }
    auto spot = [&](float s) {
      s = fmodf(s + 2 * all, all);
      const int i = std::max(0, std::min(n - 1, (int)(std::upper_bound(at.begin(), at.end(), s) - at.begin()) - 1));
      return p[i] + (p[(i + 1) % n] - p[i]) * ((s - at[i]) / std::max(1e-4f, at[i + 1] - at[i]));
    };
    const bool solid = size(p) > 0;
    float best = SHARP, c = -1;
    auto test = [&](float s) {
      const vec2 v = spot(s), a = spot(s - ARM), b = spot(s + ARM);
      for (vec2 q : skip)
        if (len(q - v) < 4) return;
      for (vec2 q : fresh)  // a front that was made here is not a corner to cut
        if (len(q - v) < 2.7f) return;
      if (const float w = len(a - b); w < best && inside(p, v + (a + b - v * 2) * .02f) == solid) best = w, c = s;
    };
    for (int i = 0; i < n; i++) {
      if (turn[i] > .25f) test(at[i]);
      if (at[i + 1] - at[i] < 3.2f && turn[i] > .2f && turn[(i + 1) % n] > .2f) test((at[i] + at[i + 1]) * .5f);
    }
    if (c < 0) return false;
    for (float w : {TIP, 3.6f, 2.6f})
      for (float e = .25f; e < std::min(60.f, all * .4f); e += .25f) {
        const vec2 a = spot(c - e), b = spot(c + e);
        if (len(a - b) < w) continue;
        auto in = [&](int i) {  // does this point go?
          const float d = fabsf(fmodf(at[i] - c + 2.5f * all, all) - .5f * all);
          return d < e + .3f;
        };
        bool ok = inside(p, (a + b) * .5f) == solid;
        auto side = [](vec2 a, vec2 b, vec2 c) { return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x); };
        for (int i = 0; i < n && ok; i++) {
          const vec2 u = p[i], v = p[(i + 1) % n];
          if (in(i) || in((i + 1) % n)) continue;
          ok = (side(a, b, u) > 0) == (side(a, b, v) > 0) || (side(u, v, a) > 0) == (side(u, v, b) > 0);
        }
        if (!ok) break;
        std::vector<vec2> o;
        int i = 0;
        while (i < n && !in(i)) i++;
        while (i < 2 * n && in(i % n)) i++;  // the first that stays, after the corner
        o.push_back(b);
        for (int k = 0; k < n; k++)
          if (const int j = (i + k) % n; !in(j)) o.push_back(p[j]);
        o.push_back(a);
        if (o.size() < 3) break;
        p.swap(o);
        fresh.push_back(a), fresh.push_back(b);
        blunt.cut++;
        return true;
      }
    skip.push_back(spot(c));
    blunt.left++;
    return true;
  }
  void corners() {
    for (Area &f : front) {
      std::vector<vec2> skip, fresh;
      for (int g = 0; g < 40 && trim(f.p, skip, fresh);) g++;
      f.lo = {1e9f, 1e9f}, f.hi = {-1e9f, -1e9f};
      for (vec2 v : f.p) f.lo = {std::min(f.lo.x, v.x), std::min(f.lo.y, v.y)}, f.hi = {std::max(f.hi.x, v.x), std::max(f.hi.y, v.y)};
    }
    const size_t n = front.size();
    front.erase(std::remove_if(front.begin(), front.end(), [](const Area &f) { return size(f.p) > 0 && mean(f.p) < 2.4f; }), front.end());
    front.erase(std::remove_if(front.begin(), front.end(), [](const Area &f) {  // a landmark stands there instead
      size_t n = 0;
      for (vec2 q : f.p) n += siteAt(q, false) >= 0;
      return n == f.p.size(); }), front.end());
    blunt.gone = (int)(n - front.size());
  }
  // The streets end with the city, the plan of the parks and squares does not: those out there, in the middle of nowhere, are left out.
  void suburbs() {
    static constexpr float C = 64;
    static const int NX = 160, NZ = 138, NEAR = 2;
    enum { FREE, TOWN, OUT };
    std::vector<char> g(NX * NZ, FREE);
    auto at = [&](vec2 p) { return std::max(0, std::min(NZ - 1, (int)((p.y - Z0) / C))) * NX + std::max(0, std::min(NX - 1, (int)((p.x - X0) / C))); };
    for (const Street &q : street)
      for (float s = 0, L = q.len(); s <= L; s += 24) {
        const int k = at(q.at(s)), i = k % NX, j = k / NX;
        for (int b = std::max(0, j - NEAR); b <= std::min(NZ - 1, j + NEAR); b++)
          for (int a = std::max(0, i - NEAR); a <= std::min(NX - 1, i + NEAR); a++) g[b * NX + a] = TOWN;
      }
    std::vector<int> todo;  // from the edge of the map inwards, as far as there is no street
    auto go = [&](int i, int j) {
      if (i >= 0 && j >= 0 && i < NX && j < NZ && g[j * NX + i] == FREE) g[j * NX + i] = OUT, todo.push_back(j * NX + i);
    };
    for (int i = 0; i < NX; i++) go(i, 0), go(i, NZ - 1);
    for (int j = 0; j < NZ; j++) go(0, j), go(NX - 1, j);
    while (!todo.empty()) {
      const int k = todo.back();
      todo.pop_back();
      go(k % NX - 1, k / NX), go(k % NX + 1, k / NX), go(k % NX, k / NX - 1), go(k % NX, k / NX + 1);
    }
    auto far_ = [&](const Area &a) {
      int n = 0;
      for (vec2 v : a.p) n += g[at(v)] == OUT;
      return n * 2 > (int)a.p.size();
    };
    cover.erase(std::remove_if(cover.begin(), cover.end(), far_), cover.end());
    lake.erase(std::remove_if(lake.begin(), lake.end(), far_), lake.end());
    park.erase(std::remove_if(park.begin(), park.end(), [&](const Place &a) { return g[at(a.p)] == OUT; }), park.end());
  }
  // The plan keeps a point of the kerb every few metres. Round an island or the edge of a roundabout the corners would show: there the kerb runs in arcs.
  void bends() {
    static constexpr float C = 32;
    static const int NX = 320, NZ = 276;
    std::vector<char> near(NX * NZ, 0);
    auto at = [&](vec2 p) { return std::max(0, std::min(NZ - 1, (int)((p.y - Z0) / C))) * NX + std::max(0, std::min(NX - 1, (int)((p.x - X0) / C))); };
    std::vector<std::pair<vec2, float>> ring;
    for (const Street &q : street)
      if (q.ring)
        for (float s = 0, L = q.len(); s <= L; s += 2) {
          const vec2 p = q.at(s);
          ring.push_back({p, q.hw + 3});
          for (int k = 0; k < 9; k++) near[at(p + vec2{(k % 3 - 1) * C, (k / 3 - 1) * C})] = 1;
        }
    auto by = [&](vec2 p) {
      if (near[at(p)])
        for (auto &q : ring)
          if (const vec2 d = p - q.first; dot(d, d) < q.second * q.second) return true;
      return false;
    };
    for (Area &a : pad) {
      const std::vector<vec2> p = a.p;
      const int n = (int)p.size();
      std::vector<float> turn(n, 0);  // 0: a real corner, a slit to an island, or not at a roundabout
      std::map<std::pair<int, int>, int> times;
      for (vec2 v : p) times[{(int)lrintf(v.x * 10), (int)lrintf(v.y * 10)}]++;
      bool any = false;
      for (int i = 0; i < n; i++) {
        const vec2 u = p[i] - p[(i + n - 1) % n], v = p[(i + 1) % n] - p[i];
        const float t = atan2f(u.x * v.y - u.y * v.x, dot(u, v));
        if (fabsf(t) > .03f && fabsf(t) < .8f && times[{(int)lrintf(p[i].x * 10), (int)lrintf(p[i].y * 10)}] == 1 && by(p[i])) turn[i] = t, any = true;
      }
      if (!any) continue;
      a.p.clear();
      for (int i = 0; i < n; i++) {
        const vec2 u = p[i], v = p[(i + 1) % n], e = v - u;
        const float L = len(e), s = turn[i], t = turn[(i + 1) % n];
        a.p.push_back(u);
        if (L < 1.5f || L > 16 || s * t <= 0) continue;
        const float bow = std::min(.4f, L * tanf(std::min(fabsf(s), fabsf(t)) * .25f) * .5f) * (s > 0 ? 1.f : -1.f);
        const int m = std::min(6, (int)ceilf(L / 1.1f));
        for (int k = 1; k < m; k++) {
          const float f = (float)k / m;
          a.p.push_back(u + e * f + vec2{e.y, -e.x} * (4 * bow * f * (1 - f) / L));
        }
      }
    }
  }
  // The measured heights are 100 m apart and know nothing of streets. A street is cut into its hillside: level from kerb to kerb, without sudden
  // changes along its way. The land is pulled that way under every street and runs back to what was measured between them.
  void grade() {
    static constexpr float LEVEL = .8f, EVEN = .5f, SPREAD = .3f;
    static const int PASSES = 40;
    struct Spot {  // the three grid points a place lies between, and its share in each
      int k[3];
      float w[3];
    };
    struct Cut {
      Spot at[3];  // the middle of the street, the back of either kerb
      int a, b;    // the places before and after
    };
    auto spot = [&](vec2 p) {
      const float u = clampf((p.x - X0) / STEP, 0, GX - 1.001f), v = clampf((p.y - Z0) / STEP, 0, GZ - 1.001f);
      const int i = (int)u, j = (int)v, o = j * GX + i;
      const float x = u - i, y = v - j;
      return Spot{{o, o + (x > y ? 1 : GX), o + GX + 1}, {1 - std::max(x, y), fabsf(x - y), std::min(x, y)}};
    };
    std::vector<Cut> cut;
    for (auto &q : street) {
      const float L = q.len(), w = q.hw + std::min(q.sw, 1.5f);
      const int m = std::max(1, (int)ceilf(L / 4));
      bool on = false;
      for (int k = 0; k <= m; k++) {
        vec2 d;
        const vec2 c = q.at(L * k / m, &d), n = vec2{-d.y, d.x} * w;
        auto land_ = [&](float t) { const vec2 m = q.at(t); return zone(m.x, m.y) == ROAD; };
        if (const float t = L * k / m; q.bridge && !land_(t) && (zone(c.x, c.y) >= 0 || (!land_(t - 9) && !land_(t + 9)))) {  // there it gets a deck
          on = false;
          continue;
        }
        if (on) cut.back().b = (int)cut.size();
        cut.push_back({{spot(c), spot(c + n), spot(c - n)}, on ? (int)cut.size() - 1 : -1, -1});
        on = true;
      }
    }
    // One wish at a time: a sum of heights that ought to be nothing. The points move by the least that brings it there, or part of the way.
    struct Row {
      int k[9], n = 0;
      float w[9];
      void add(const Spot &s, float f) {
        for (int i = 0; i < 3; i++) {
          int j = 0;
          while (j < n && k[j] != s.k[i]) j++;
          if (j == n) k[n] = s.k[i], w[n++] = 0;
          w[j] += s.w[i] * f;
        }
      }
      void settle(std::vector<float> &g, const std::vector<char> &still, float part, float floor_) const {
        float e = 0, q = floor_;
        for (int i = 0; i < n; i++) e += g[k[i]] * w[i], q += still[k[i]] ? 0 : w[i] * w[i];
        for (int i = 0; i < n; i++)
          if (!still[k[i]]) g[k[i]] -= part * e * w[i] / q;
      }
    };
    const std::vector<float> was = g;
    std::vector<float> d(g.size());  // what has been moved so far
    for (int pass = 0; pass < PASSES; pass++) {
      for (const Cut &q : cut) {
        for (int side : {1, 2}) {
          Row r;
          r.add(q.at[side], 1), r.add(q.at[0], -1);
          r.settle(g, still, LEVEL, .05f);
        }
        if (q.a < 0 || q.b < 0) continue;
        Row r;
        r.add(q.at[0], -2), r.add(cut[q.a].at[0], 1), r.add(cut[q.b].at[0], 1);
        r.settle(g, still, EVEN, .3f);
      }
      // the change spreads into the land beside, and slowly wears off: no spikes, and far from any street the ground stays as measured
      for (size_t i = 0; i < g.size(); i++) d[i] = g[i] - was[i];
      for (int j = 1; j < GZ - 1; j++)
        for (int i = 1; i < GX - 1; i++) {
          const size_t k = (size_t)j * GX + i;
          if (!still[k]) g[k] = was[k] + (d[k] * (1 - SPREAD) + (d[k - 1] + d[k + 1] + d[k - GX] + d[k + GX]) * (SPREAD * .25f)) * .998f;
        }
    }
    for (float &y : g) y = std::max(y, 4.2f);
    still.clear(), still.shrink_to_fit();
  }
  static float toLine(const std::vector<vec2> &p, vec2 v) {
    float d = 1e9f;
    for (size_t k = 1; k < p.size(); k++) {
      const vec2 a = p[k - 1], e = p[k] - a;
      d = std::min(d, len(v - (a + e * clampf(dot(v - a, e) / std::max(1e-6f, dot(e, e)), 0, 1))));
    }
    return d;
  }
  static float toEdge(const std::vector<vec2> &p, vec2 v) {
    float d = 1e9f;
    for (size_t k = 0; k < p.size(); k++) {
      const vec2 a = p[k], e = p[(k + 1) % p.size()] - a;
      d = std::min(d, len(v - (a + e * clampf(dot(v - a, e) / std::max(1e-6f, dot(e, e)), 0, 1))));
    }
    return d;
  }
  // The cemetery of Montmartre lies in an old quarry and a street leads over it on a bridge. The measured heights are too far apart to show that:
  // the ground under such a bridge goes down as far as it takes to walk there.
  void quarry() {
    for (const Street &q : street) {
      if (!q.bridge) continue;
      for (const Area &a : cover) {
        if (const vec2 m = q.at(q.len() * .5f); a.kind != GRAVES || !inside(a.p, m)) continue;
        float s0 = 1e9f, s1 = 0;
        for (float s = 0; s <= q.len(); s += 1)
          if (inside(a.p, q.at(s))) s0 = std::min(s0, s), s1 = std::max(s1, s);
        const vec2 u = q.at(s0), v = q.at(s1);
        const float yu = land(u.x, u.y), yv = land(v.x, v.y), floor_ = std::min(yu, yv) - 6.4f;  // before the ground there goes down
        for (int j = std::max(0, (int)((a.lo.y - Z0) / STEP)); j <= std::min(GZ - 1, (int)((a.hi.y - Z0) / STEP) + 1); j++)
          for (int i = std::max(0, (int)((a.lo.x - X0) / STEP)); i <= std::min(GX - 1, (int)((a.hi.x - X0) / STEP) + 1); i++) {
            const vec2 p{X0 + i * STEP, Z0 + j * STEP};
            float &y = g[(size_t)j * GX + i];
            if (!inside(a.p, p)) continue;
            float far = 1e9f, by = 0;
            for (float s = s0; s < s1; s += 2)
              if (const float d = len(q.at(s) - p); d < far) far = d, by = s;
            const float end = std::min(len(p - u), len(p - v));
            if (far < q.hw + q.sw + STEP) y = std::min(y, lerp(yu, yv, (by - s0) / (s1 - s0)) - .06f - smooth(7, 16, end));  // clear of the deck, but level with its ends
            if (y <= floor_) continue;
            y = lerp(y, floor_, smooth(1, 34, toEdge(a.p, p)) * (1 - smooth(25, 190, far)) * smooth(6, 24, end));  // the ends of the bridge rest on a bank
          }
        break;
      }
    }
  }
  void ponds() {  // water lies level: so does the ground round a pond, and runs back into the hill further out
    const float FLAT = STEP * 1.5f;
    std::map<size_t, std::array<float, 3>> at;  // grid point: the most any pond asks of it, the sum of the shares, and of the levels by share
    struct Bed {
      float y, rise, size;
      int with;
    };
    std::vector<Bed> bed;
    for (auto &a : lake) {
      float lo = 1e9f, hi = -1e9f, sum = 0, all = 0;
      for (size_t i = 0; i < a.p.size(); i++) {
        const vec2 p = a.p[i], q = a.p[(i + 1) % a.p.size()];
        const float y = land(p.x, p.y), L = len(q - p);
        lo = std::min(lo, y), hi = std::max(hi, y), sum += L * (y + land(q.x, q.y)) / 2, all += L;
      }
      bed.push_back({all > 0 ? lerp(lo, sum / all, .7f) : 0, hi - lo, fabsf(size(a.p)) + 1, (int)bed.size()});
    }
    for (size_t i = 0; i < bed.size(); i++)  // ponds side by side share one level
      for (size_t j = 0; j < i; j++) {
        const Area &a = lake[i], &b = lake[j];
        const vec2 d{std::max({a.lo.x - b.hi.x, b.lo.x - a.hi.x, 0.f}), std::max({a.lo.y - b.hi.y, b.lo.y - a.hi.y, 0.f})};
        if (len(d) < FLAT * 2 + 4 && fabsf(bed[i].y - bed[j].y) < 4)
          {
          const int from = bed[i].with, to = bed[j].with;
          for (auto &q : bed)
            if (q.with == from) q.with = to;
        }
      }
    for (size_t n = 0; n < bed.size(); n++) {
      const Area &a = lake[n];
      float y = 0, all = 0, rise = 0;
      for (auto &q : bed)
        if (q.with == bed[n].with) y += q.y * q.size, all += q.size, rise = std::max({rise, q.rise, fabsf(q.y - bed[n].y)});
      y /= all;
      const float far = FLAT + (rise < .12f ? 8 : clampf(rise * 7, 20, 60));
      for (int j = std::max(0, (int)((a.lo.y - far - Z0) / STEP)); j <= std::min(GZ - 1, (int)((a.hi.y + far - Z0) / STEP) + 1); j++)
        for (int i = std::max(0, (int)((a.lo.x - far - X0) / STEP)); i <= std::min(GX - 1, (int)((a.hi.x + far - X0) / STEP) + 1); i++) {
          const vec2 v{X0 + i * STEP, Z0 + j * STEP};
          float d = 1e9f;
          bool in = false;
          for (size_t k = 0; k < a.p.size(); k++) {
            const vec2 p = a.p[k], q = a.p[(k + 1) % a.p.size()], e = q - p;
            const float t = clampf(dot(v - p, e) / std::max(1e-6f, dot(e, e)), 0, 1);
            d = std::min(d, len(v - (p + e * t)));
            if ((p.y > v.y) != (q.y > v.y) && v.x < p.x + (v.y - p.y) / (q.y - p.y) * e.x) in = !in;
          }
          const float w = in ? 1 : 1 - smooth(FLAT, far, d);
          if (w <= 0) continue;
          auto &e = at[(size_t)j * GX + i];
          e[0] = std::max(e[0], w), e[1] += w * w, e[2] += w * w * y;
        }
    }
    still.assign(g.size(), 0);
    for (auto &e : at) g[e.first] = lerp(g[e.first], e.second[2] / e.second[1], e.second[0]), still[e.first] = e.second[0] > .995f;
  }
  void hash() {
    cell.assign((size_t)CX * CZ, {});
    std::vector<std::vector<int>> in((size_t)CX * CZ);
    auto add = [&](const std::vector<vec2> &p, int of, int body = -1) {
      for (size_t i = 0; i < p.size(); i++) {
        const vec2 a = p[i], b = p[(i + 1) % p.size()];
        const int k = (int)side.size();
        side.push_back({a, b, of});
        const int i0 = std::max(0, (int)floorf((std::min(a.x, b.x) - X0) / CELL)), i1 = std::min(CX - 1, (int)floorf((std::max(a.x, b.x) - X0) / CELL)),
                  j0 = std::max(0, (int)floorf((std::min(a.y, b.y) - Z0) / CELL)), j1 = std::min(CZ - 1, (int)floorf((std::max(a.y, b.y) - Z0) / CELL));
        const vec2 n{b.y - a.y, a.x - b.x};
        for (int j = j0; j <= j1; j++)
          for (int c = i0; c <= i1; c++) {
            const vec2 m{X0 + (c + .5f) * CELL, Z0 + (j + .5f) * CELL};
            if (fabsf(dot(m - a, n)) > (fabsf(n.x) + fabsf(n.y)) * CELL * .505f) continue;
            in[(size_t)j * CX + c].push_back(k);
            if (body >= 0) cell[(size_t)j * CX + c].body = (int8_t)body;
          }
      }
      // which corners of the cells lie inside: along each row, between the crossings
      float z0 = 1e9f, z1 = -1e9f;
      for (vec2 v : p) z0 = std::min(z0, v.y), z1 = std::max(z1, v.y);
      std::vector<float> cut;
      for (int j = std::max(0, (int)floorf((z0 - Z0) / CELL)); j <= std::min(CZ - 1, (int)ceilf((z1 - Z0) / CELL)); j++) {
        const float z = Z0 + j * CELL + .0017f;
        cut.clear();
        for (size_t i = 0, k = p.size() - 1; i < p.size(); k = i++)
          if ((p[i].y > z) != (p[k].y > z)) cut.push_back((p[k].x - p[i].x) * (z - p[i].y) / (p[k].y - p[i].y) + p[i].x);
        std::sort(cut.begin(), cut.end());
        for (size_t c = 0; c + 1 < cut.size(); c += 2)
          for (int i = std::max(0, (int)ceilf((cut[c] - .003f - X0) / CELL)); i < CX && X0 + i * CELL + .003f < cut[c + 1]; i++) {
            Cell &q = cell[(size_t)j * CX + i];
            if (of >= 0) q.pad = (int16_t)of; else q.wet ^= of == -1 ? 1 : 2;
            if (body >= 0) q.body = (int8_t)body;
          }
      }
    };
    for (size_t i = 0; i < pad.size(); i++) add(pad[i].p, (int)i);
    for (auto &t : trench) add(t.p, -1);
    for (auto &t : river) add(t.p, -2, t.kind ? -1 : (int)(&t - river.data()));
    for (int k = 0; k < 4; k++) {  // the banks know their water too
      std::vector<std::pair<size_t, int8_t>> grow;
      for (int j = 1; j + 1 < CZ; j++)
        for (int i = 1; i + 1 < CX; i++)
          if (const size_t c = (size_t)j * CX + i; cell[c].body < 0)
            for (size_t q : {c - 1, c + 1, c - CX, c + CX})
              if (cell[q].body >= 0) { grow.push_back({c, cell[q].body}); break; }
      for (auto &q : grow) cell[q.first].body = q.second;
    }
    for (size_t i = 0; i < in.size(); i++) {
      cell[i].first = (uint32_t)list.size(), cell[i].n = (uint8_t)std::min<size_t>(255, in[i].size());
      list.insert(list.end(), in[i].begin(), in[i].begin() + cell[i].n);
    }
  }
  static std::vector<vec2> half(const std::vector<vec2> &p, vec2 o, vec2 n) {  // the part of an outline on the side n points to
    std::vector<vec2> r;
    for (size_t i = 0; i < p.size(); i++) {
      const vec2 a = p[i], b = p[(i + 1) % p.size()];
      const float s = dot(a - o, n), t = dot(b - o, n);
      if (s >= 0) r.push_back(a);
      if ((s >= 0) != (t >= 0)) r.push_back(a + (b - a) * (s / (s - t)));
    }
    return r;
  }
  void locks() {
    auto find = [](const std::vector<Area> &v) {
      for (int i = 0; i < (int)v.size(); i++)
        if (const Area &a = v[i]; !a.kind && a.lo.x > 1800 && a.hi.x < 2400 && a.lo.y > -3100 && a.lo.y < -2950 && a.hi.y > -1900 && a.hi.y < -1750) return i;
      return -1;
    };
    int r = find(river);
    const int t = find(trench);
    if (r < 0 || t < 0) return;
    auto across = [](const std::vector<vec2> &p, vec2 o, vec2 u, std::vector<float> &at) {  // where the line through o along u meets the outline
      at.clear();
      const vec2 n{-u.y, u.x};
      for (size_t i = 0; i < p.size(); i++) {
        const vec2 a = p[i], b = p[(i + 1) % p.size()];
        const float s = dot(a - o, n), t = dot(b - o, n);
        if ((s >= 0) != (t >= 0)) at.push_back(dot(a + (b - a) * (s / (s - t)) - o, u));
      }
      std::sort(at.begin(), at.end());
      return at.size() == 2;
    };
    std::vector<float> at;
    auto middle = [&](float z) { return across(river[r].p, {0, z}, {1, 0}, at) ? vec2{(at[0] + at[1]) * .5f, z} : vec2{0, 0}; };
    auto bound = [](Area &a) {
      a.lo = {1e9f, 1e9f}, a.hi = {-1e9f, -1e9f};
      for (vec2 v : a.p) a.lo = {std::min(a.lo.x, v.x), std::min(a.lo.y, v.y)}, a.hi = {std::max(a.hi.x, v.x), std::max(a.hi.y, v.y)};
    };
    for (float z : {-2866.f, -2797.f, -2374.f, -2288.f, -1912.f, -1846.f}) {  // two gates each, with a chamber between them
      for (float off : {0.f, 5.f, -5.f, 10.f, -10.f, 15.f, -15.f, 20.f, -20.f}) {  // in a bend the line would cut the canal twice
        const vec2 c = middle(z + off), a = middle(z + off - 12), b = middle(z + off + 12);
        if (c.x == 0 || a.x == 0 || b.x == 0) continue;
        Lock l{c, norm(b - a), 4, (int)river.size(), r};
        const vec2 u{-l.d.y, l.d.x};
        if (!across(trench[t].p, c, u, at) || at[0] > 0 || at[1] < 0) continue;
        l.w = std::max(-at[0], at[1]);
        if (!across(river[r].p, c, u, at)) continue;
        for (auto *v : {&river, &trench}) {
          Area up = (*v)[v == &river ? r : t];
          up.p = half(up.p, c, l.d * -1.f);
          Area &low = (*v)[v == &river ? r : t];
          low.p = half(low.p, c, l.d);
          bound(low), bound(up);
          v->push_back(up);
        }
        if (!lock.empty()) lock.back().low = l.up;
        lock.push_back(l);
        break;
      }
    }
  }
  bool atLock(vec2 a, vec2 b) const {  // does this edge only close the water off at a lock?
    for (const Lock &l : lock)
      if (len(a - l.c) < l.w + 3 && len(b - l.c) < l.w + 3 && fabsf(dot(a - l.c, l.d)) < .05f && fabsf(dot(b - l.c, l.d)) < .05f) return true;
    return false;
  }
  void waters() {  // the canals lie a little below their banks, the harbour and the river at one level
    for (auto &r : river) {
      if (r.kind) continue;
      float lo = 1e9f;
      for (vec2 v : r.p) lo = std::min(lo, land(v.x, v.y));
      bool step = false;
      for (const Lock &l : lock) step |= &r == &river[l.up] || &r == &river[l.low];
      r.level = size(r.p) > 200000 || (lo < 7 && !step) ? RIVER : lo - 1.6f;
    }
    for (size_t i = 0; i + 1 < lock.size(); i += 2) {
      const float hi = river[lock[i].up].level;
      float &lo = river[lock[i + 1].low].level;
      lo = std::min(lo, hi - (i + 2 < lock.size() ? 2.f : 4.2f));
      river[lock[i].low].level = (hi + lo) * .5f;
    }
  }
  void ends(Span &b) const {  // the heights of a bridge where it leaves the land
    const Street &q = street[b.street];
    for (int e = 0; e < 2; e++) {
      vec2 d;
      const vec2 m = q.at(e ? b.s1 : b.s0, &d), n = vec2{-d.y, d.x} * q.hw;
      const float y[3] = {land(m.x - n.x, m.y - n.y), land(m.x, m.y), land(m.x + n.x, m.y + n.y)};
      (e ? b.y1 : b.y0) = (std::min({y[0], y[1], y[2]}) + std::max({y[0], y[1], y[2]})) * .5f;
      for (size_t k = 1; k + 1 < q.p.size(); k++) {
        const float s = e ? b.s1 - q.d[k] : q.d[k] - b.s0;
        if (s > 0 && s < std::min(20.f, (b.s1 - b.s0) * .2f) && dot(norm(q.p[k] - q.p[k - 1]), norm(q.p[k + 1] - q.p[k])) < .985f) (e ? b.d1 : b.d0) = std::max(e ? b.d1 : b.d0, s);
      }
    }
  }
  void bridges() {
    spanOf.assign(street.size(), -1);
    for (int i = 0; i < (int)street.size(); i++) {
      const Street &q = street[i];
      const float W = q.hw + .4f;  // by its roadway: at a slanting corner the footpath would begin the bridge in the middle of the junction
      Span b{i, 1e9f, -1, 0, 0, 0};
      int wet = 0, all = 0;
      float w0 = 1e9f, w1 = -1;
      for (float s = 0; s <= q.len(); s += .5f) {
        vec2 d;
        const vec2 m = q.at(s, &d), n = vec2{-d.y, d.x} * (q.hw - .2f);
        all++;
        wet += zone(m.x, m.y) < ROAD;
        if (zone(m.x, m.y) < ROAD || zone(m.x + n.x, m.y + n.y) < ROAD || zone(m.x - n.x, m.y - n.y) < ROAD) w0 = std::min(w0, s), w1 = s;
      }
      if (wet > all * .8f && q.len() > 400) {
        b.s0 = std::max(0.f, w0 - 1), b.s1 = std::min(q.len(), w1 + 1), b.low = true;
        const vec2 u = q.at(b.s0), v = q.at(b.s1);
        b.y0 = land(u.x, u.y), b.y1 = land(v.x, v.y);
        auto off = [&](float s) {  // is it wholly out over the quay there?
          vec2 d;
          const vec2 m = q.at(s, &d), n = vec2{-d.y, d.x} * (q.hw + .8f);
          return zone(m.x + n.x, m.y + n.y) < ROAD && zone(m.x - n.x, m.y - n.y) < ROAD;
        };
        while (b.d0 < 80 && !off(b.s0 + b.d0)) b.d0 += .5f;
        while (b.d1 < 80 && !off(b.s1 - b.d1)) b.d1 += .5f;
        spanOf[i] = (int)span.size();
        span.push_back(b);
        continue;
      }
      if (!q.bridge && wet > 3) {  // over a lock or a narrow arm, where the plan forgets to say that it is a bridge
        b.s0 = std::max(0.f, w0 - 3), b.s1 = std::min(q.len(), w1 + 3);
        ends(b), b.rise = std::min(2.2f, (b.s1 - b.s0) * .012f);
        spanOf[i] = (int)span.size();
        span.push_back(b);
        continue;
      }
      for (float s = 0; s <= q.len(); s += .5f) {
        vec2 d;
        const vec2 m = q.at(s, &d), n{-d.y, d.x};
        for (float w : {-W, -W * .5f, 0.f, W * .5f, W})
          if (const int k = zone(m.x + n.x * w, m.y + n.y * w); k == QUAYSIDE || k == WATER) {
            if (w == 0 || b.s1 >= 0 || q.bridge) b.s0 = std::min(b.s0, s), b.s1 = std::max(b.s1, s);
            break;
          }
      }
      if (q.bridge && b.s1 < 0) {  // no water: does it lead over open land, over a cemetery?
        for (float s = 0; s <= q.len(); s += .5f) {
          vec2 d;
          const vec2 m = q.at(s, &d), n = vec2{-d.y, d.x} * (q.hw - .3f);
          if (zone(m.x, m.y) >= 0 || zone(m.x + n.x, m.y + n.y) >= 0 || zone(m.x - n.x, m.y - n.y) >= 0) b.s0 = std::min(b.s0, s), b.s1 = std::max(b.s1, s);
        }
        if (b.s1 - b.s0 < 30) continue;
        b.s0 = std::max(0.f, b.s0 - 2), b.s1 = std::min(q.len(), b.s1 + 2), b.dry = true;
        ends(b), b.rise = 2.2f;
        spanOf[i] = (int)span.size();
        span.push_back(b);
        continue;
      }
      if (b.s1 - b.s0 < 6) continue;
      const vec2 m = q.at((b.s0 + b.s1) * .5f);
      if (const int k = zone(m.x, m.y); k >= 0 || (k == ROAD && !q.bridge)) continue;
      b.s0 = std::max(0.f, b.s0 - 2), b.s1 = std::min(q.len(), b.s1 + 2);
      ends(b), b.rise = std::min(2.2f, (b.s1 - b.s0) * .012f);
      spanOf[i] = (int)span.size();
      span.push_back(b);
    }
  }
  bool deck(vec2 p, float &y, const Span *but = nullptr, float more = .5f) const {  // is p on the roadway of a bridge? Its ends reach a little way over what the plan calls road
    for (const Span &b : span) {
      if (b.low || &b == but) continue;
      const Street &q = street[b.street];
      const float r = q.hw + more;
      for (size_t k = 1; k < q.p.size(); k++) {
        const vec2 a = q.p[k - 1], e = q.p[k] - a, w = p - a;
        if (p.x < std::min(a.x, q.p[k].x) - r || p.x > std::max(a.x, q.p[k].x) + r || p.y < std::min(a.y, q.p[k].y) - r || p.y > std::max(a.y, q.p[k].y) + r) continue;
        const float L = len(e);
        if (L < .01f) continue;
        const float s = dot(w, e) / L;
        if (s < 0 || s > L || fabsf(w.x * e.y - w.y * e.x) > r * L || q.d[k - 1] + s < b.s0 || q.d[k - 1] + s > b.s1) continue;
        y = b.y(q.d[k - 1] + s);
        return true;
      }
    }
    return false;
  }
  float roadY(int i, float s, vec2 p) const {  // the surface of street i at point p, s metres along it
    if (spanOf[i] >= 0)
      if (const Span &b = span[spanOf[i]]; s > b.s0 && s < b.s1) return b.y(s);
    return land(p.x, p.y);
  }
  // Where the roadway of each street is clear of all others that meet it: there its junction ends.
  void junctions() {
    auto far = [](const Street &q, vec2 p, float w, bool rear) {  // metres from p to the edge of street q, near one of its ends
      float best = 1e9f;
      const int n = (int)q.p.size();
      float run = 0;
      for (int k = 1; k < n && run < 90; k++) {
        const vec2 a = q.p[rear ? n - k : k - 1], b = q.p[rear ? n - 1 - k : k], e = b - a;
        const float t = sat(dot(p - a, e) / std::max(1e-6f, dot(e, e)));
        best = std::min(best, len(p - a - e * t));
        run += len(e);
      }
      return best - w;
    };
    for (auto &n : node)
      for (int a : n.arm) {
        Street &q = street[a >> 1];
        const bool rear = a & 1;
        const float L = q.len(), most = std::min(L * .42f, q.ring || q.link ? 20.f : 34.f);
        float s = 0;
        if (n.arm.size() < 2) s = 8;
        for (; s < most && n.arm.size() > 1; s += .5f) {
          vec2 d;
          const vec2 m = q.at(rear ? L - s : s, &d), w{-d.y * q.hw, d.x * q.hw};
          bool ok = true;
          for (int b : n.arm)
            if (b != a) {
              const Street &o = street[b >> 1];
              for (vec2 p : {m, m + w, m - w}) ok &= far(o, p, o.hw, b & 1) > .3f;
              if (!ok) break;
            }
          if (ok) break;
        }
        q.cut[rear] = std::min(s, most);
      }
  }
};
static const Paris &paris() {
  static const Paris p;
  return p;
}

// ---- the quarters: a name for every corner of the city, and what kind of place it is ----
struct Quarter {
  const char *name;
  vec2 p;
  int style;  // one of enum District: who lives and works there
  int floors[2];
};
static const std::vector<Quarter> &quarters() {
  static const std::vector<Quarter> q = [] {
    enum { RICH, SHOW, WORK, CALM, FINE, MIX, TRADE };  // offices and luxury, night life, working people, quiet homes, fine homes, a bit of everything, workshops and markets
    static const int st[] = {3, 1, 0, 5, 6, 4, 2};     // the districts of the old map whose crowd and traffic fit
    struct D {
      const char *n;
      double lat, lon;
      int k, lo, hi;
    };
    static const D t[] = {{"ILE DE LA CITE", 48.8553, 2.3465, FINE, 4, 6}, {"ILE SAINT-LOUIS", 48.8517, 2.3566, FINE, 4, 6}, {"LE MARAIS", 48.8590, 2.3605, MIX, 4, 6}, {"BEAUBOURG", 48.8612, 2.3535, TRADE, 5, 6}, {"LES HALLES", 48.8625, 2.3450, TRADE, 5, 6},
                          {"CHATELET", 48.8585, 2.3482, SHOW, 5, 7}, {"LOUVRE", 48.8615, 2.3365, RICH, 5, 6}, {"TUILERIES", 48.8637, 2.3270, RICH, 5, 6}, {"VENDOME", 48.8675, 2.3295, RICH, 5, 6}, {"OPERA", 48.8718, 2.3317, RICH, 6, 7}, {"BOURSE", 48.8690, 2.3410, RICH, 5, 7},
                          {"SENTIER", 48.8678, 2.3490, TRADE, 5, 6}, {"GRANDS BOULEVARDS", 48.8722, 2.3430, SHOW, 5, 7}, {"POISSONNIERE", 48.8765, 2.3490, MIX, 5, 7}, {"REPUBLIQUE", 48.8673, 2.3637, SHOW, 5, 7}, {"ARTS ET METIERS", 48.8655, 2.3560, TRADE, 5, 6},
                          {"BASTILLE", 48.8532, 2.3695, SHOW, 5, 7}, {"ARSENAL", 48.8500, 2.3630, MIX, 5, 7}, {"GARE DE LYON", 48.8447, 2.3745, MIX, 6, 8}, {"BERCY", 48.8370, 2.3840, CALM, 6, 9}, {"NATION", 48.8483, 2.3958, MIX, 5, 8}, {"FAUBOURG SAINT-ANTOINE", 48.8505, 2.3815, TRADE, 4, 6},
                          {"CHARONNE", 48.8560, 2.3890, WORK, 4, 7}, {"OBERKAMPF", 48.8645, 2.3745, SHOW, 5, 6}, {"PERE LACHAISE", 48.8610, 2.3935, CALM, 5, 7}, {"MENILMONTANT", 48.8672, 2.3890, WORK, 4, 7}, {"BELLEVILLE", 48.8720, 2.3810, WORK, 4, 8}, {"BUTTES-CHAUMONT", 48.8795, 2.3835, CALM, 4, 7},
                          {"CANAL SAINT-MARTIN", 48.8722, 2.3650, MIX, 5, 7}, {"GARE DE L'EST", 48.8765, 2.3585, MIX, 5, 7}, {"GARE DU NORD", 48.8810, 2.3550, WORK, 5, 7}, {"STALINGRAD", 48.8842, 2.3690, WORK, 5, 9}, {"GOUTTE D'OR", 48.8855, 2.3520, WORK, 4, 6}, {"MONTMARTRE", 48.8867, 2.3405, CALM, 3, 6},
                          {"ABBESSES", 48.8842, 2.3375, SHOW, 4, 6}, {"PIGALLE", 48.8820, 2.3365, SHOW, 5, 6}, {"SAINT-GEORGES", 48.8780, 2.3385, FINE, 5, 6}, {"PLACE DE CLICHY", 48.8838, 2.3270, SHOW, 5, 7}, {"BATIGNOLLES", 48.8860, 2.3180, MIX, 5, 7}, {"EUROPE", 48.8795, 2.3215, FINE, 6, 7},
                          {"SAINT-LAZARE", 48.8755, 2.3255, RICH, 6, 7}, {"MADELEINE", 48.8700, 2.3245, RICH, 6, 7}, {"CONCORDE", 48.8656, 2.3211, RICH, 5, 6}, {"CHAMPS-ELYSEES", 48.8702, 2.3075, RICH, 6, 7}, {"MONCEAU", 48.8795, 2.3090, FINE, 6, 7}, {"TERNES", 48.8795, 2.2945, FINE, 6, 7},
                          {"ETOILE", 48.8738, 2.2950, RICH, 6, 7}, {"PORTE MAILLOT", 48.8778, 2.2830, RICH, 6, 8}, {"VICTOR HUGO", 48.8700, 2.2850, FINE, 6, 7}, {"TROCADERO", 48.8630, 2.2875, FINE, 6, 7}, {"PASSY", 48.8575, 2.2800, FINE, 6, 7}, {"AUTEUIL", 48.8480, 2.2690, CALM, 6, 8},
                          {"JAVEL", 48.8430, 2.2790, CALM, 6, 10}, {"GRENELLE", 48.8490, 2.2905, CALM, 6, 9}, {"CHAMP DE MARS", 48.8558, 2.2980, FINE, 6, 7}, {"GROS-CAILLOU", 48.8590, 2.3045, FINE, 6, 7}, {"INVALIDES", 48.8565, 2.3125, FINE, 5, 6}, {"FAUBOURG SAINT-GERMAIN", 48.8565, 2.3220, FINE, 5, 6},
                          {"SAINT-GERMAIN-DES-PRES", 48.8540, 2.3335, RICH, 5, 6}, {"ODEON", 48.8515, 2.3390, SHOW, 5, 6}, {"LUXEMBOURG", 48.8465, 2.3365, FINE, 5, 7}, {"LATIN QUARTER", 48.8500, 2.3470, SHOW, 5, 6}, {"PANTHEON", 48.8455, 2.3455, MIX, 5, 6}, {"JARDIN DES PLANTES", 48.8435, 2.3600, CALM, 5, 7},
                          {"MOUFFETARD", 48.8410, 2.3495, MIX, 4, 6}, {"GOBELINS", 48.8360, 2.3525, MIX, 5, 8}, {"PLACE D'ITALIE", 48.8310, 2.3560, MIX, 6, 10}, {"BUTTE-AUX-CAILLES", 48.8272, 2.3510, CALM, 2, 5}, {"OLYMPIADES", 48.8240, 2.3650, WORK, 7, 12}, {"TOLBIAC", 48.8320, 2.3755, WORK, 6, 10},
                          {"AUSTERLITZ", 48.8405, 2.3665, MIX, 5, 8}, {"MONTPARNASSE", 48.8425, 2.3215, SHOW, 6, 8}, {"VAVIN", 48.8420, 2.3300, SHOW, 6, 7}, {"DENFERT-ROCHEREAU", 48.8338, 2.3325, MIX, 5, 7}, {"ALESIA", 48.8282, 2.3270, MIX, 5, 7}, {"PLAISANCE", 48.8320, 2.3150, WORK, 5, 8},
                          {"MONTSOURIS", 48.8225, 2.3390, CALM, 4, 7}, {"VAUGIRARD", 48.8400, 2.3010, CALM, 5, 8}, {"CONVENTION", 48.8365, 2.2950, CALM, 5, 8}, {"PORTE DE VERSAILLES", 48.8325, 2.2880, MIX, 6, 8}, {"NECKER", 48.8455, 2.3110, CALM, 5, 7}, {"ECOLE MILITAIRE", 48.8540, 2.3060, FINE, 6, 7},
                          {"REUILLY", 48.8420, 2.3925, CALM, 5, 8}, {"PICPUS", 48.8420, 2.4010, CALM, 5, 8}};
    std::vector<Quarter> o;
    for (auto &d : t) o.push_back({d.n, {(float)((d.lon - 2.3370) * 73388), (float)((48.8525 - d.lat) * 111207)}, st[d.k], {d.lo, d.hi}});
    return o;
  }();
  return q;
}
static int quarterAt(float x, float z) {
  const auto &q = quarters();
  int b = 0;
  float bd = 1e18f;
  for (int i = 0; i < (int)q.size(); i++)
    if (const vec2 d = q[i].p - vec2{x, z}; dot(d, d) < bd) bd = dot(d, d), b = i;
  return b;
}
