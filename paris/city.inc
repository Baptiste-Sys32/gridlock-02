// ============================================================================
//  PARIS: LAND AND HOUSES
//     What the plan leaves open, worked out once at the start and shared by all
//     that draw it or walk on it: the pavements and parks cut into triangles,
//     and every building line divided into houses. Still no geometry.
// ============================================================================
struct City {
  static constexpr float TILE = 128, DEEP = 13;  // DEEP: how far a house reaches back from the street
  static const int TX = 80, TZ = 69;
  static int tileOf(float x, float z) {
    const int i = (int)floorf((x - Paris::X0) / TILE), j = (int)floorf((z - Paris::Z0) / TILE);
    return i < 0 || j < 0 || i >= TX || j >= TZ ? -1 : j * TX + i;
  }
  struct Tri {
    vec2 a, b, c;
    int16_t kind;  // -1 pavement, else Paris::Cover, 10 lower quay, 11 pond, 12 the open land outside the last streets, 13 a park that is mostly grass
    int of;
  };
  struct Edge {  // of a pavement, the land on the left hand walking from a to b
    vec2 a, b;
    int pad;
  };
  struct Pt {  // one point of the front of a house, the point of its back that belongs to it, and the edge of the roof between them
    vec2 out, in, rim;
    float h, d;  // how much of the roof's height it has there; how deep the house is
  };
  struct House {
    int first, n;  // points in chain
    float y0, y1;  // lowest ground at its walls, height of the cornice
    int16_t floors, quarter;
    uint32_t seed;
    int next;  // the one that touches its end, or -1
    vec2 mid;
  };
  std::vector<std::vector<Tri>> tri;     // per tile, whole triangles that reach into it
  std::vector<std::vector<Edge>> kerb;   // per tile
  std::vector<std::vector<Edge>> wall;   // quay walls, the water on the left hand
  std::vector<std::vector<Edge>> shore;  // where the lower quay ends
  struct Flight {  // stairs from the street to the lower quay, along the river wall: a landing at a, then down along u, the water on the side of w
    vec2 a, u, w;
    float y1, y0, L;
    int n;
    static constexpr float LAND = 1.7f, WIDE = 1.9f, TREAD = .30f, RISE = .17f;
    vec2 at(float s, float v) const { return a + u * s + w * v; }  // s along the wall, v out from it
  };
  std::vector<Flight> flight;
  std::vector<float> lakeY;              // level of each pond
  std::vector<Pt> chain;
  std::vector<House> house;
  std::vector<std::vector<int>> own;     // houses per tile
  std::vector<std::vector<int>> way;     // streets per tile
  // What the ground is made of, every 2 m: 0 road, 1 pavement, 2 quay, 3 water, 4 and up Paris::Cover.
  static constexpr float SOIL = 2;
  static const int SX = 5120, SZ = 4416;
  enum { ROADWAY, PAVED, STRAND, WET, COVER };
  std::vector<uint8_t> soil;
  std::vector<char> lush;                // is this park (Paris::cover) mostly grass?
  std::vector<std::vector<Edge>> path;   // edges of the lawns in those, with a path on the outside, per tile
  std::vector<char> outer;  // is this pavement the land all round the town, up to the edge of the map?
  int soilAt(float x, float z) const {
    const int i = (int)floorf((x - Paris::X0) / SOIL), j = (int)floorf((z - Paris::Z0) / SOIL);
    return i < 0 || j < 0 || i >= SX || j >= SZ ? PAVED : soil[(size_t)j * SX + i];
  }
  int surface(float x, float z) const {  // as enum Surf has it: 0 asphalt, 1 concrete, 5 grass, 6 earth
    switch (soilAt(x, z)) {
      case ROADWAY: return 0;
      case COVER + Paris::LAWN: case COVER + Paris::WOOD: return 5;
      case COVER + Paris::PARK: case COVER + Paris::GRAVES: case COVER + Paris::TRACKS: return 6;
      default: return 1;
    }
  }
  bool lushAt(float x, float z) const {
    for (size_t i = 0; i < lush.size(); i++)
      if (const auto &a = paris().cover[i]; lush[i] && x > a.lo.x && x < a.hi.x && z > a.lo.y && z < a.hi.y && Paris::inside(a.p, {x, z})) return true;
    return false;
  }
  bool green(float x, float z) const {
    const int k = soilAt(x, z);
    return k >= COVER && k != COVER + Paris::SQUARE && k != COVER + Paris::TRACKS;
  }

  // ---- a polygon into triangles. Works on tenths of a metre, so that nothing is lost to rounding ----
  static void cut(const std::vector<vec2> &p, std::vector<std::array<int, 3>> &out) {
    const int n = (int)p.size();
    if (n < 3) return;
    std::vector<int64_t> X(n), Z(n);
    for (int i = 0; i < n; i++) X[i] = lrintf(p[i].x * 10), Z[i] = lrintf(p[i].y * 10);
    const float sg = Paris::size(p) > 0 ? 1.f : -1.f;
    auto turn = [&](int a, int b, int c) { return ((X[b] - X[a]) * (Z[c] - Z[a]) - (Z[b] - Z[a]) * (X[c] - X[a])) * (sg > 0 ? 1 : -1); };
    std::vector<int> nx(n), pv(n);
    for (int i = 0; i < n; i++) nx[i] = (i + 1) % n, pv[i] = (i + n - 1) % n;
    std::vector<uint8_t> dent(n);
    std::vector<int> dents;
    for (int i = 0; i < n; i++)
      if ((dent[i] = turn(pv[i], i, nx[i]) <= 0)) dents.push_back(i);
    int left = n, i = 0, idle = 0;
    bool any = false;
    while (left > 3) {
      const int a = pv[i], b = nx[i];
      bool ear = turn(a, i, b) > 0;
      if (ear && !any) {
        const int64_t x0 = std::min({X[a], X[i], X[b]}), x1 = std::max({X[a], X[i], X[b]}), z0 = std::min({Z[a], Z[i], Z[b]}), z1 = std::max({Z[a], Z[i], Z[b]});
        for (int k : dents) {
          if (!dent[k] || X[k] < x0 || X[k] > x1 || Z[k] < z0 || Z[k] > z1 || k == a || k == i || k == b) continue;
          if ((X[k] == X[a] && Z[k] == Z[a]) || (X[k] == X[b] && Z[k] == Z[b]) || (X[k] == X[i] && Z[k] == Z[i])) continue;
          if (turn(a, i, k) >= 0 && turn(i, b, k) >= 0 && turn(b, a, k) >= 0) { ear = false; break; }
        }
      }
      const bool flat_ = turn(a, i, b) == 0;
      if (ear || flat_) {
        if (!flat_) out.push_back({a, i, b});
        nx[a] = b, pv[b] = a, dent[i] = 0, left--;
        for (int k : {a, b}) {
          const bool was = dent[k];
          dent[k] = turn(pv[k], k, nx[k]) <= 0;
          if (dent[k] && !was) dents.push_back(k);
        }
        i = nx[b], idle = 0, any = false;
        continue;
      }
      i = b;
      if (++idle > left) {
        if (any) return;  // lines that cross: give up on what is left, a few square metres
        any = true, idle = 0;
      }
    }
    if (turn(pv[i], i, nx[i]) > 0) out.push_back({pv[i], i, nx[i]});
  }

  // ---- lots ----
  struct Hash {  // lines by where they pass, in cells of 16 m
    static constexpr float C = 16;
    static const int NX = 640, NZ = 552;
    struct L {
      vec2 a, b;
    };
    std::vector<L> line;
    std::vector<std::vector<int>> cell;
    void add(vec2 a, vec2 b) {
      if (cell.empty()) cell.resize((size_t)NX * NZ);
      const int k = (int)line.size();
      line.push_back({a, b});
      const float len_ = len(b - a);
      int last = -1;
      for (float s = 0;; s += 5) {
        const vec2 p = len_ > 0 ? a + (b - a) * std::min(1.f, s / len_) : a;
        const int c = std::max(0, std::min(NZ - 1, (int)((p.y - Paris::Z0) / C))) * NX + std::max(0, std::min(NX - 1, (int)((p.x - Paris::X0) / C)));
        if (c != last) cell[c].push_back(k);
        last = c;
        if (s >= len_) break;
      }
    }
    template <class F>
    void near(vec2 p, float r, F &&f) const {
      const int a0 = std::max(0, (int)((p.x - r - 3 - Paris::X0) / C)), a1 = std::min(NX - 1, (int)((p.x + r + 3 - Paris::X0) / C)), b0 = std::max(0, (int)((p.y - r - 3 - Paris::Z0) / C)),
                b1 = std::min(NZ - 1, (int)((p.y + r + 3 - Paris::Z0) / C));
      for (int b = b0; b <= b1; b++)
        for (int a = a0; a <= a1; a++)
          for (int k : cell[(size_t)b * NX + a]) f(line[k]);
    }
    // The largest circle that touches the line at v on the side of n and nothing else: half the room there is behind a wall.
    float room(vec2 v, vec2 n, float most) const {
      float r = most;
      near(v + n * most, most, [&](const L &l) {
        for (vec2 q : {l.a, l.b}) {
          const vec2 d = q - v;
          const float h = dot(n, d);
          if (h > .02f) r = std::min(r, dot(d, d) / (2 * h));
        }
        const vec2 e = l.b - l.a;
        const float L_ = len(e);
        if (L_ < .05f) return;
        const vec2 u = e * (1 / L_), m{-u.y, u.x};
        const float h = dot(m, v - l.a), k = 1 - dot(m, n);
        if (h < .02f || k < 1e-3f) return;
        const float q = h / k, s = dot(v + n * q - m * q - l.a, u);
        if (s >= 0 && s <= L_) r = std::min(r, q);
      });
      return r;
    }
  };
  Hash front, edge_;  // building lines, kerbs

  static uint32_t mix(float x, float z) { return ((uint32_t)(int)floorf(x * 4) * 73856093u) ^ ((uint32_t)(int)floorf(z * 4) * 19349663u); }
  void lots(const std::vector<vec2> &p) {
    const int n = (int)p.size();
    std::vector<vec2> d(n);  // heading of side i, from p[i] to the next
    std::vector<float> at(n + 1, 0);
    for (int i = 0; i < n; i++) {
      const vec2 e = p[(i + 1) % n] - p[i];
      const float L = std::max(1e-3f, len(e));
      d[i] = e * (1 / L), at[i + 1] = at[i] + L;
    }
    const float all = at[n];
    auto inw = [](vec2 u) { return vec2{-u.y, u.x}; };
    std::vector<float> turn(n);
    for (int i = 0; i < n; i++) {
      const vec2 a = d[(i + n - 1) % n], b = d[i];
      turn[i] = atan2f(a.x * b.y - a.y * b.x, dot(a, b));  // positive: the block has a corner there
    }
    std::vector<int> corner;
    for (int i = 0; i < n; i++)
      if (fabsf(turn[i]) > .5f) corner.push_back(i);
    if (corner.empty()) corner.push_back(0);
    const vec2 c0 = p[corner[0]];
    Rng r(mix(c0.x, c0.y) | 1);
    const int qr = quarterAt(c0.x, c0.y);
    const Quarter &q = quarters()[qr];
    std::vector<float> cuts;
    for (size_t k = 0; k < corner.size(); k++) {
      const int i = corner[k], j = corner[(k + 1) % corner.size()];
      const float s0 = at[i], s1 = j > i ? at[j] : at[j] + all, L = s1 - s0;
      auto arm = [&](float t) { return t > .5f ? clampf(DEEP * tanf(std::min(t, 2.6f) * .5f), 7, 19) : 0; };
      const float a = arm(turn[i]), b = arm(turn[j]);
      if (turn[i] <= .5f) cuts.push_back(s0);
      if (L < a + b + 8) {
        if (L > 13 && a > 0 && b > 0) cuts.push_back(s0 + L * a / (a + b));
        continue;
      }
      const float M = L - a - b, w = r.r(12.5f, 18);
      const int m = std::max(1, (int)(M / w + .5f));
      for (int e = 0; e <= m; e++)
        if ((e > 0 || a > 0) && (e < m || b > 0)) cuts.push_back(s0 + a + M * (e + (e > 0 && e < m ? r.r(-.16f, .16f) : 0)) / m);
    }
    for (float &c : cuts) c = fmodf(c, all);
    std::sort(cuts.begin(), cuts.end());
    cuts.erase(std::unique(cuts.begin(), cuts.end(), [](float a, float b) { return b - a < .5f; }), cuts.end());
    if (cuts.size() > 1 && cuts[0] + all - cuts.back() < .5f) cuts.pop_back();
    if (cuts.empty()) cuts.push_back(0);
    auto spot = [&](float s, int &side) {
      s = fmodf(s + all, all);
      side = (int)(std::upper_bound(at.begin(), at.end(), s) - at.begin()) - 1;
      side = std::max(0, std::min(n - 1, side));
      return p[side] + d[side] * (s - at[side]);
    };
    const int base = (int)house.size();
    for (size_t k = 0; k < cuts.size(); k++) {
      const float s0 = cuts[k], s1 = k + 1 < cuts.size() ? cuts[k + 1] : cuts[0] + all;
      House h{};
      h.first = (int)chain.size();
      auto put = [&](vec2 v, vec2 m, float most, float rim) {
        const float D = std::max(.05f, front.room(v, m, most));
        chain.push_back({v, v + m * D, v + m * std::min(rim, D), std::min(1.f, D / rim), D});
      };
      struct Bend {
        int g;
        vec2 m;
        float t;
      };
      std::vector<Bend> bend;  // the corners of this house
      auto plain = [&](float s, bool end) {
        int i;
        const vec2 v = spot(s, i);
        (void)end;
        put(v, inw(d[i]), DEEP, 1.3f);
      };
      auto vertex = [&](int i) {
        const vec2 a = d[(i + n - 1) % n], b = d[i], m = norm(inw(a) + inw(b));
        const float t = turn[i], c = std::max(.3f, cosf(t * .5f));
        if (t > .5f)
          bend.push_back({(int)chain.size(), m, t}), chain.push_back({p[i], p[i], p[i], 0, 0});  // its back is worked out below
        else if (t < -.5f) {
          put(p[i], inw(a), DEEP, 1.3f), put(p[i], m, DEEP / c, 1.3f / c), put(p[i], inw(b), DEEP, 1.3f);
        } else
          put(p[i], m, DEEP, 1.3f);
      };
      // between two corners that sit close together the depth changes from metre to metre
      int i0;
      spot(s0 + .01f, i0);
      const bool reflex = fabsf(s0 - at[i0]) < .02f && turn[i0] < -.5f;
      if (reflex) {
        const vec2 m = norm(inw(d[(i0 + n - 1) % n]) + inw(d[i0]));
        put(p[i0], m, DEEP / std::max(.3f, cosf(turn[i0] * .5f)), 1.3f), put(p[i0], inw(d[i0]), DEEP, 1.3f);
      } else
        plain(s0 + .005f, false);
      float s = s0, e = at[i0 + 1] + (at[i0 + 1] <= s0 + .02f ? all : 0);
      int i = i0;
      for (int guard = 0; guard < n + 2; guard++) {
        const float stop = std::min(e, s1);
        if (const float L = stop - s; L > 9) {  // in a long stretch, look at the depth in between
          const int m = (int)(L / 4);
          std::vector<float> D(m + 1);
          for (int g = 0; g <= m; g++) D[g] = front.room(spot(s + std::max(.05f, std::min(L - .05f, L * g / m)), i0), inw(d[i]), DEEP);
          for (int g = 1; g < m; g++)  // before and after every jump, so that no roof runs straight from shallow to deep across the street behind
            if (fabsf(D[g] - D[g - 1]) > 1.2f || fabsf(D[g] - D[g + 1]) > 1.2f || fabsf(D[g] - chain.back().d) > 1.2f) put(spot(s + L * g / m, i0), inw(d[i]), DEEP, 1.3f);
        }
        if (e >= s1 - .02f) break;
        s = e, i = (i + 1) % n, e += at[i + 1] - at[i];
        vertex(i);
      }
      {  // the end, seen from this side of it
        int j;
        const vec2 v = spot(s1 - .005f, j);
        const int nx = (j + 1) % n;
        if (len(p[nx] - v) < .03f && turn[nx] < -.5f) {
          const vec2 m = norm(inw(d[j]) + inw(d[nx]));
          put(p[nx], inw(d[j]), DEEP, 1.3f), put(p[nx], m, DEEP / std::max(.3f, cosf(turn[nx] * .5f)), 1.3f);
        } else
          put(v, inw(d[j]), DEEP, 1.3f);
      }
      h.n = (int)chain.size() - h.first;
      // The back of a corner lies on its diagonal, as deep as the house is beside it, and no deeper than where the diagonals of two corners meet.
      auto slope = [](float t) { return tanf(std::min(t, 3.05f) * .5f); };
      for (size_t b = 0; b < bend.size(); b++) {
        const Bend &q = bend[b];
        float D = DEEP;
        for (int e : {-1, 1}) {
          const int g = q.g + e;
          if (g < h.first || g >= h.first + h.n) continue;
          const float w = len(chain[g].out - chain[q.g].out);
          if (b + e < bend.size() && bend[b + e].g == g)
{
            const vec2 mid = (chain[g].out + chain[q.g].out) * .5f, u = (chain[q.g].out - chain[g].out) * ((float)e / std::max(.05f, w));
            D = std::min({D, w / (slope(q.t) + slope(bend[b + e].t)), front.room(mid, inw(u * -1.f), DEEP)});
          }
          else
            D = std::min({D, chain[g].d, w / slope(q.t)});
        }
        D = std::max(D, .05f);
        const float c = std::max(.05f, cosf(q.t * .5f)), e = std::min(1.3f, D);
        City::Pt &o = chain[q.g];
        o.in = o.out + q.m * (D / c), o.rim = o.out + q.m * (e / c), o.h = e / 1.3f, o.d = D;
      }
      float hi = -1e9f;
      h.y0 = 1e9f;
      for (int g = h.first; g < h.first + h.n; g++) {
        const float a = paris().land(chain[g].out.x, chain[g].out.y), b = paris().land(chain[g].in.x, chain[g].in.y);
        h.y0 = std::min({h.y0, a, b}), hi = std::max(hi, a), h.mid = h.mid + chain[g].out * (1.f / h.n);
      }
      h.seed = mix(h.mid.x, h.mid.y);
      Rng u(h.seed | 1);
      h.quarter = (int16_t)qr;
      float back = 0;
      for (int g = h.first; g < h.first + h.n; g++) back = std::max(back, chain[g].d);
      h.floors = (int16_t)(back < 3 ? 2 : u.chance(.07f) ? std::max(2, q.floors[0] - u.i(3)) : q.floors[0] + u.i(q.floors[1] - q.floors[0] + 1));
      h.y1 = hi + CURB + 4.1f + (h.floors - 1) * 3.2f;
      h.next = k + 1 < cuts.size() ? base + (int)k + 1 : base;
      house.push_back(h);
    }
  }

  void flights() {
    const Paris &P = paris();
    auto dry = [&](vec2 p, float far) {  // no bridge near
      for (auto &b : P.span) {
        const auto &q = P.street[b.street];
        if (len(q.at((b.s0 + b.s1) * .5f) - p) > (b.s1 - b.s0) + 40) continue;
        for (float s = b.s0; s <= b.s1; s += 2)
          if (len(q.at(s) - p) < q.hw + q.sw + far) return false;
      }
      return true;
    };
    for (auto &t : wall)
      for (auto &e : t) {
        const vec2 d = e.b - e.a;
        const float len_ = len(d);
        if (len_ < 5) continue;
        for (int turn = 0; turn < 2; turn++) {
          Flight f;
          const vec2 u = d * (1 / len_);
          f.w = {-u.y, u.x};
          f.u = turn ? u * -1.f : u;
          const vec2 from = turn ? e.b : e.a, m = (e.a + e.b) * .5f + f.w * 1.2f;
          if (P.zone(m.x, m.y) != Paris::QUAYSIDE) break;
          f.y0 = Paris::bank(P.level(m.x, m.y));
          auto lay = [&](float s) {
            f.a = from + f.u * s;
            const vec2 c = f.at(Flight::LAND * .5f, -.2f);
            f.y1 = P.land(c.x, c.y) + CURB;
            f.n = (int)ceilf((f.y1 - f.y0) / Flight::RISE);
            f.L = f.n * Flight::TREAD;
          };
          lay(.6f);
          const float room = len_ - 1.2f - f.L - Flight::LAND;
          if (f.y1 - f.y0 < .8f || room < 0) break;
          lay(.6f + room * .5f);
          bool ok = dry(f.a, 4) && dry(f.at(f.L * .5f, 0), 4) && dry(f.at(f.L + 2, 0), 4);
          for (auto &o : flight) ok = ok && !(len(o.a - f.a) < 190 && dot(o.w, f.w) > .2f);
          for (float s = 0; s < f.L + Flight::LAND + 2 && ok; s += 1)
            for (float v : {.3f, 1.2f, 2.6f}) {
              const vec2 q = f.at(s, v);
              ok = ok && P.zone(q.x, q.y) == Paris::QUAYSIDE;
            }
          for (float s : {.2f, .9f, 1.5f})
            for (float v : {-.6f, -1.6f}) {
              const vec2 q = f.at(s, v);
              ok = ok && P.zone(q.x, q.y) >= 0;
              for (auto &h : P.front)
                if (ok && q.x > h.lo.x && q.x < h.hi.x && q.y > h.lo.y && q.y < h.hi.y) ok = !Paris::inside(h.p, q);
            }
          if (!ok) continue;
          flight.push_back(f);
          break;
        }
      }
  }

  City() {
    const Paris &P = paris();
    for (auto &a : P.lake) {
      float y = -1e9f;
      for (vec2 v : a.p) y = std::max(y, P.land(v.x, v.y));
      lakeY.push_back(y + CURB + .08f);
    }
    const int n = TX * TZ;
    tri.resize(n), kerb.resize(n), wall.resize(n), shore.resize(n), own.resize(n), way.resize(n);
    auto spread = [&](const Tri &t) {
      const float x0 = std::min({t.a.x, t.b.x, t.c.x}), x1 = std::max({t.a.x, t.b.x, t.c.x}), z0 = std::min({t.a.y, t.b.y, t.c.y}), z1 = std::max({t.a.y, t.b.y, t.c.y});
      for (int j = std::max(0, (int)floorf((z0 - Paris::Z0) / TILE)); j <= std::min(TZ - 1, (int)floorf((z1 - Paris::Z0) / TILE)); j++)
        for (int i = std::max(0, (int)floorf((x0 - Paris::X0) / TILE)); i <= std::min(TX - 1, (int)floorf((x1 - Paris::X0) / TILE)); i++) {
          const vec2 c{Paris::X0 + (i + .5f) * TILE, Paris::Z0 + (j + .5f) * TILE};
          bool off = false;
          for (int k = 0; k < 3 && !off; k++) {
            const vec2 a = k == 0 ? t.a : k == 1 ? t.b : t.c, b = k == 0 ? t.b : k == 1 ? t.c : t.a, o = k == 0 ? t.c : k == 1 ? t.a : t.b, e{b.y - a.y, a.x - b.x};
            const float w = dot(o - a, e), v = dot(c - a, e), h = (fabsf(e.x) + fabsf(e.y)) * TILE * .5f;
            off = w > 0 ? v < -h : v > h;
          }
          if (!off) tri[j * TX + i].push_back(t);
        }
    };
    struct Job {
      const std::vector<vec2> *p;
      int kind, of;
      std::vector<std::array<int, 3>> t;
    };
    std::vector<Job> job;
    std::vector<int> hedged;  // lawns with a path round them
    for (auto &a : P.pad) outer.push_back(a.lo.x < Paris::X0 + 2 || a.hi.x > Paris::X1 - 2 || a.lo.y < Paris::Z0 + 2 || a.hi.y > Paris::Z1 - 2);
    for (size_t i = 0; i < P.pad.size(); i++) job.push_back({&P.pad[i].p, outer[i] ? 12 : -1, (int)i, {}});
    {  // The plan shows every lawn of some parks and hardly any of others. Where little is known the ground is grass; the old formal gardens are gravel.
      static const vec2 FORMAL[] = {{-757, -1242}, {-46, 643}, {60, -1390}, {1665, 940}};  // Tuileries, Luxembourg, Palais-Royal, Jardin des Plantes
      std::vector<int> park, in(P.cover.size(), -1);
      std::vector<float> green_(P.cover.size(), 0);
      for (int i = 0; i < (int)P.cover.size(); i++)
        if (P.cover[i].kind == Paris::PARK) park.push_back(i);
      for (int i = 0; i < (int)P.cover.size(); i++) {
        const auto &a = P.cover[i];
        if (a.kind != Paris::LAWN && a.kind != Paris::WOOD) continue;
        for (int k : park) {
          const auto &b = P.cover[k];
          if (a.lo.x > b.hi.x || a.hi.x < b.lo.x || a.lo.y > b.hi.y || a.hi.y < b.lo.y) continue;
          int n = 0;
          for (vec2 v : a.p) n += Paris::inside(b.p, v);
          if (n * 2 <= (int)a.p.size()) continue;
          green_[k] += fabsf(Paris::size(a.p));
          in[i] = k;
          break;
        }
      }
      lush.assign(P.cover.size(), 0);
      for (int k : park) {
        const auto &b = P.cover[k];
        bool f = green_[k] > .45f * fabsf(Paris::size(b.p));
        for (vec2 v : FORMAL) f |= v.x > b.lo.x && v.x < b.hi.x && v.y > b.lo.y && v.y < b.hi.y && Paris::inside(b.p, v);
        lush[k] = !f;
      }
      for (int i = 0; i < (int)P.cover.size(); i++) {
        if (in[i] >= 0 && lush[in[i]] && P.cover[i].kind == Paris::LAWN) hedged.push_back(i);
        job.push_back({&P.cover[i].p, lush[i] ? 13 : P.cover[i].kind, 0, {}});
      }
    }
    for (auto &c : P.quay) job.push_back({&c.p, 10, 0, {}});
    for (int k = 0; k < (int)P.lake.size(); k++) job.push_back({&P.lake[k].p, 11, k, {}});
    {
      std::atomic<int> next{0};
      std::vector<std::thread> v;
      for (int i = 0; i < (int)std::max(1u, std::thread::hardware_concurrency()); i++)
        v.emplace_back([&] {
          for (int j; (j = next++) < (int)job.size();) cut(*job[j].p, job[j].t);
        });
      for (auto &t : v) t.join();
    }
    for (auto &j : job)
      for (auto &t : j.t) spread({(*j.p)[t[0]], (*j.p)[t[1]], (*j.p)[t[2]], (int16_t)j.kind, j.of});
    soil.resize((size_t)SX * SZ);
    {
      std::atomic<int> next{0};
      std::vector<std::thread> v;
      for (int i = 0; i < (int)std::max(1u, std::thread::hardware_concurrency()); i++)
        v.emplace_back([&] {
          for (int j; (j = next++) < SZ;)
            for (int a = 0; a < SX; a++) {
              const int k = P.zone(Paris::X0 + (a + .5f) * SOIL, Paris::Z0 + (j + .5f) * SOIL);
              soil[(size_t)j * SX + a] = k >= 0 ? PAVED : k == Paris::ROAD ? ROADWAY : k == Paris::QUAYSIDE ? STRAND : WET;
            }
        });
      for (auto &t : v) t.join();
    }
    for (int pass = 0; pass < 2; pass++)  // first the parks, then what lies in them
      for (auto &j : job) {
        if (j.kind < 0 || (j.kind > 9 && j.kind < 12) || (j.kind == Paris::PARK || j.kind == Paris::GRAVES || j.kind >= 12) != !pass) continue;
        for (auto &t : j.t) {
          const vec2 a = (*j.p)[t[0]], b = (*j.p)[t[1]], c = (*j.p)[t[2]];
          for (int r = std::max(0, (int)ceilf((std::min({a.y, b.y, c.y}) - Paris::Z0) / SOIL - .5f)); r < SZ; r++) {
            const float z = Paris::Z0 + (r + .5f) * SOIL;
            if (z > std::max({a.y, b.y, c.y})) break;
            float x0 = 1e9f, x1 = -1e9f;
            for (int e = 0; e < 3; e++) {
              const vec2 u = e == 0 ? a : e == 1 ? b : c, w = e == 0 ? b : e == 1 ? c : a;
              if ((u.y > z) == (w.y > z)) continue;
              const float x = u.x + (w.x - u.x) * (z - u.y) / (w.y - u.y);
              x0 = std::min(x0, x), x1 = std::max(x1, x);
            }
            for (int q = std::max(0, (int)ceilf((x0 - Paris::X0) / SOIL - .5f)); q < SX && Paris::X0 + (q + .5f) * SOIL < x1; q++)
              if (uint8_t &g = soil[(size_t)r * SX + q]; g == PAVED || g >= COVER) g = (uint8_t)(COVER + (j.kind >= 12 ? (int)Paris::LAWN : j.kind));
          }
        }
      }
    auto lines = [&](const std::vector<vec2> &p, int of, std::vector<std::vector<Edge>> &to, bool slits) {  // cut into pieces that belong to one tile
      const int m = (int)p.size();
      std::vector<std::pair<std::array<int, 4>, int>> key;
      if (slits)
        for (int i = 0; i < m; i++) {
          const vec2 a = p[i], b = p[(i + 1) % m];
          key.push_back({{(int)lrintf(a.x * 10), (int)lrintf(a.y * 10), (int)lrintf(b.x * 10), (int)lrintf(b.y * 10)}, i});
        }
      std::sort(key.begin(), key.end());
      const bool ccw = Paris::size(p) > 0;
      for (int i = 0; i < m; i++) {
        vec2 a = p[i], b = p[(i + 1) % m];
        if (slits) {
          const std::array<int, 4> k{(int)lrintf(b.x * 10), (int)lrintf(b.y * 10), (int)lrintf(a.x * 10), (int)lrintf(a.y * 10)};
          const auto it = std::lower_bound(key.begin(), key.end(), std::make_pair(k, -1));
          if (it != key.end() && it->first == k) continue;  // the way to a hole and back
          if (!ccw) std::swap(a, b);
        }
        const float L = len(b - a);
        const int c = std::max(1, (int)ceilf(L / 24));
        for (int k = 0; k < c; k++) {
          const vec2 u = a + (b - a) * ((float)k / c), v = a + (b - a) * ((k + 1.f) / c), h = (u + v) * .5f;
          if (const int t = tileOf(h.x, h.y); t >= 0) to[t].push_back({u, v, of});
        }
      }
    };
    path.resize(n);
    for (int i : hedged) lines(P.cover[i].p, i, path, false);
    for (size_t i = 0; i < P.pad.size(); i++) lines(P.pad[i].p, (int)i, kerb, true);
    for (auto &a : P.trench) lines(a.p, 0, wall, false);
    for (auto &a : P.river) lines(a.p, 0, shore, false);
    for (auto &f : P.front)
      for (size_t i = 0; i < f.p.size(); i++) front.add(f.p[i], f.p[(i + 1) % f.p.size()]);
    for (auto &t : kerb)
      for (auto &e : t) edge_.add(e.a, e.b);
    flights();
    house.reserve(100000), chain.reserve(420000);
    for (auto &f : P.front) lots(f.p);
    for (int i = 0; i < (int)house.size(); i++)
      if (const int t = tileOf(house[i].mid.x, house[i].mid.y); t >= 0) own[t].push_back(i);
    for (int i = 0; i < (int)P.street.size(); i++) {
      int last = -1;
      for (float s = 0;; s += 20) {
        const vec2 q = P.street[i].at(s);
        if (const int t = tileOf(q.x, q.y); t >= 0 && t != last && std::find(way[t].begin(), way[t].end(), i) == way[t].end()) way[last = t].push_back(i);
        if (s > P.street[i].len()) break;
      }
    }
  }
};
static const City &city() {
  static const City c;
  return c;
}
