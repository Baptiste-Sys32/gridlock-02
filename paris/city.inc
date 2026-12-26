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
    int16_t floors, quarter;  // floors: without what lies under the roof
    uint32_t seed;
    int next, prev;  // the one that touches its end and the one that touches its start: with houses all round, itself
    vec2 mid;
    int row, street;    // neighbours put up together share a row; the street it stands on, or -1
    int16_t ward = -1;  // belongs to a hospital or police station, see wards()
    uint8_t style, bal, trade;  // enum HouseStyle; floors with a balcony all along, see house.glsl; of 255 stretches of its ground floor so many are shops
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
  std::vector<std::vector<int>> lane;    // streets for walkers and stairs per tile
  std::vector<std::vector<int>> stroll;  // paths in the parks per tile
  // What the ground is made of, every 2 m: 0 road, 1 pavement, 2 quay, 3 water, 4 and up Paris::Cover.
  static constexpr float SOIL = 2;
  static const int SX = 5120, SZ = 4416;
  enum { ROADWAY, PAVED, STRAND, WET, COVER };
  std::vector<uint8_t> soil;
  std::vector<char> lush;                // is this park (Paris::cover) mostly grass?
  std::vector<std::vector<Edge>> path;   // edges of the lawns in those, with a path on the outside, per tile
  std::vector<char> grove;               // a park with trees on its lawns: all but the old formal gardens
  std::vector<std::vector<Edge>> fence;  // railings round the parks, per tile; left out where a path goes in or out
  struct Tomb {
    vec2 p;
    float yaw, h;
    uint8_t kind, tone;  // kind: 0 slab, 1 slab with a headstone, 2 slab with a cross, 3 a chapel no larger than a sentry box, 4 a broken column
  };
  struct Aisle {
    vec2 a, b;
    float w;
  };
  std::vector<std::vector<Tomb>> tomb;    // cemeteries, per tile: graves, paved lanes, trees, the wall, the pillars of its gates
  std::vector<std::vector<Aisle>> aisle;
  std::vector<std::vector<vec2>> yew, pillar;
  std::vector<std::vector<Edge>> gwall;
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
  bool groveAt(float x, float z) const {
    for (size_t i = 0; i < grove.size(); i++)
      if (const auto &a = paris().cover[i]; grove[i] && x > a.lo.x && x < a.hi.x && z > a.lo.y && z < a.hi.y && Paris::inside(a.p, {x, z})) return true;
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
        if (const vec2 e = l.b - l.a; n.y * e.x - n.x * e.y > .877f * len(e)) return;  // it faces the same way: the front beyond a gentle bend, nothing that stands opposite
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
    if (cuts.empty()) {  // one house all round: it begins in the middle of its longest side, not at a corner
      int g = 0;
      for (int i = 1; i < n; i++)
        if (at[i + 1] - at[i] > at[g + 1] - at[g]) g = i;
      cuts.push_back((at[g] + at[g + 1]) * .5f);
    }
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
      h.quarter = (int16_t)qr;
      float back = 0;
      for (int g = h.first; g < h.first + h.n; g++) back = std::max(back, chain[g].d);
      h.floors = back < 3 ? 2 : 0;
      h.y1 = hi + CURB;
      h.next = k + 1 < cuts.size() ? base + (int)k + 1 : base, h.prev = base + (int)(k ? k : cuts.size()) - 1;
      h.row = base + (int)((k + (c0.x > 0)) / 2);
      house.push_back(h);
    }
  }

  struct Ward {  // a hospital or police station where one wakes up
    vec2 p;        // on the pavement outside
    float yaw;     // out to the street
    std::string name;
    bool law;
    int house = -1;  // the one with the entrance
    float base = -1e9f;
  };
  static const std::vector<Ward> &wards() {
    static const std::vector<Ward> all = [] {
      const Paris &P = paris();
      std::vector<Ward> o;
      for (int law = 0; law < 2; law++) {
        const size_t first = o.size();
        for (auto &q : law ? P.police : P.hospital) {
          std::string nm = P.name[q.name];
          const auto has = [&](const char *t) { return nm.find(t) != std::string::npos; };
          if (!law && ((nm.rfind("HOPITAL", 0) && nm.rfind("HOTEL-DIEU", 0)) || has("DE JOUR") || has("BLANCHE") || nm.size() > 30)) continue;
          bool close = false;
          for (size_t i = first; i < o.size(); i++) close |= len(o[i].p - q.p) < 600;
          if (close) continue;
          vec2 at = q.p;
          float bd = 1e9f, yaw = 0;
          for (auto &s : P.street)
            for (float d = 0; d < s.len(); d += 6) {
              vec2 u;
              const vec2 m = s.at(d, &u), e = q.p - m;
              if (s.sw < 1.5f || dot(e, e) > bd) continue;
              const float side = dot(e, vec2{-u.y, u.x}) > 0 ? 1.f : -1.f;
              const vec2 w = m + vec2{-u.y, u.x} * (side * (s.hw + s.sw * .5f));
              if (P.zone(w.x, w.y) < 0) continue;
              bd = dot(e, e), at = w, yaw = atan2f(m.y - w.y, m.x - w.x);
            }
          if (law) {
            const size_t a = nm.find("E ARRONDISSEMENT"), b = a == std::string::npos ? a : nm.rfind(' ', a);
            nm = b != std::string::npos ? "POLICE STATION " + nm.substr(b + 1, a - b) : has("CENTRE") && !has("SAINT") ? "POLICE STATION CENTRE" : has("PREFECTURE") ? nm : has("JUDICIAIRE") ? "CRIMINAL POLICE" : "POLICE STATION";
          }
          o.push_back({at, yaw, nm, (bool)law});
        }
      }
      return o;
    }();
    return all;
  }
  std::vector<Ward> ward;
  void wing() {  // which houses belong to each: a hospital takes the whole stretch of front, a police station one house
    ward = wards();
    for (int w = 0; w < (int)ward.size(); w++) {
      Ward &q = ward[w];
      const int ti = (int)floorf((q.p.x - Paris::X0) / TILE), tj = (int)floorf((q.p.y - Paris::Z0) / TILE);
      const vec2 f{cosf(q.yaw), sinf(q.yaw)};
      float bd = 9;
      for (int j = std::max(0, tj - 1); j <= std::min(TZ - 1, tj + 1); j++)
        for (int i = std::max(0, ti - 1); i <= std::min(TX - 1, ti + 1); i++)
          for (int h : own[j * TX + i])
            for (int k = house[h].first + 1; k < house[h].first + house[h].n; k++) {
              const vec2 a = chain[k - 1].out, d = chain[k].out - a;
              const float L = len(d);
              if (L < 2 || house[h].ward >= 0 || dot(vec2{d.y, -d.x} * (1 / L), f) < .6f) continue;
              if (const float e = len(a + d * clampf(dot(q.p - a, d) / (L * L), .3f, .7f) - q.p) - std::min(L, 12.f) * .3f; e < bd) bd = e, q.house = h;
            }
      if (q.house < 0) continue;
      auto front = [&](int h) {
        float L = 0;
        for (int k = house[h].first + 1; k < house[h].first + house[h].n; k++) L += len(chain[k].out - chain[k - 1].out);
        return L;
      };
      auto take = [&](int h) { house[h].ward = (int16_t)w, house[h].seed = house[q.house].seed, q.base = std::max(q.base, house[h].y1); };
      take(q.house);
      if (q.law) continue;
      float all = front(q.house);
      int e[2] = {q.house, q.house};
      for (int n = 0; n < 12 && all < 62; n++) {
        int &h = e[n & 1];
        const int to = h < 0 ? -1 : n & 1 ? house[h].prev : house[h].next;
        if (to < 0 || to >= (int)house.size() || house[to].ward >= 0 || fabsf(house[to].y1 - house[q.house].y1) > 1.1f) {
          h = -1;
          continue;
        }
        take(h = to), all += front(to);
      }
    }
  }
  int streetBy(vec2 p, float *off = nullptr) const {  // the nearest within 45 m, and how far its pavement is
    const Paris &P = paris();
    int best = -1;
    float bd = 45;
    const int i0 = (int)floorf((p.x - Paris::X0) / TILE), j0 = (int)floorf((p.y - Paris::Z0) / TILE);
    for (int j = std::max(0, j0 - 1); j <= std::min(TZ - 1, j0 + 1); j++)
      for (int i = std::max(0, i0 - 1); i <= std::min(TX - 1, i0 + 1); i++)
        for (int s : way[j * TX + i])
          if (const float d = Paris::toLine(P.street[s].p, p) - P.street[s].hw - P.street[s].sw; s != best && d < bd) bd = d, best = s;
    if (off) *off = bd;
    return best;
  }
  // What stands on each lot: the mix of its quarter, with the great houses on the great streets, and shops where people pass.
  void dress(House &h) const {
    const Paris &P = paris();
    Rng u(h.seed | 1), row((uint32_t)h.row * 2654435761u + 11);
    row.f(), row.f();
    float L = 0, off = 45;
    vec2 at = h.mid, d{};
    for (int i = h.first + 1; i < h.first + h.n; i++)
      if (const vec2 e = chain[i].out - chain[i - 1].out; len(e) > L) L = len(e), at = (chain[i].out + chain[i - 1].out) * .5f, d = e * (1 / L);
    h.street = streetBy(at + vec2{d.y, -d.x} * 1.5f, &off);
    if (off > 9) h.street = -1;  // a street for walkers, or a yard
    const Paris::Street *q = h.street >= 0 ? &P.street[h.street] : nullptr;
    const int cls = q ? q->cls : 7;
    const bool great = q && (cls <= 3 || q->hw > 6.5f), broad = great || (q && (cls == 4 || q->hw + q->sw > 7));
    static const float GREAT[HOUSE_STYLES] = {.10f, .8f, .4f, .8f, .08f, 3, 2, 1.2f, 1.2f, .7f, .6f, .9f}, BROAD[HOUSE_STYLES] = {.5f, 1, .8f, 1, .4f, 1.7f, 1.5f, 1, 1.1f, .8f, .8f, 1};
    const Facade::Mix &m = Facade::mix(h.quarter);
    float w[HOUSE_STYLES], all = 0;
    for (int i = 0; i < HOUSE_STYLES; i++) all += w[i] = m.share[i] * (great ? GREAT[i] : broad ? BROAD[i] : i == HS_FAUBOURG ? .7f : 1);
    float f = (u.chance(.55f) ? row.f() : u.f()) * all;
    int st = 0;
    while (st < HOUSE_STYLES - 1 && (f -= w[st]) > 0) st++;
    if (h.floors == 2 && st >= HS_SLAB) st = HS_FAUBOURG;  // no room for more behind it
    const Facade &a = Facade::of(st);
    h.style = (uint8_t)st;
    const bool attic = a.roof == Facade::MANSARD || a.roof == Facade::SETBACK;
    if (!h.floors) {
      const float k = u.f();
      int n = k < .1f ? m.floors[0] : k < .5f ? (int)roundf(lerp(m.floors[0] + .5f, m.floors[1], (k - .1f) / .4f)) : (int)roundf(lerp(m.floors[1], m.floors[2], (k - .5f) / .5f));
      if (great && st < HS_SLAB) n = std::max(n, (int)m.floors[1] + (int)u.chance(.5f));
      n = std::max(a.lo, std::min(a.hi, n));
      if (st == HS_TOWER) n = 12 + u.i(8);
      h.floors = (int16_t)std::max(2, n - (attic ? 1 : 0));
    }
    const int n = h.floors - 1;
    switch (st) {
      case HS_HAUSSMANN: h.bal = n >= 4 ? 3 : n >= 3 ? 1 : 0; break;
      case HS_BOWS: h.bal = n >= 4 ? 2 : 0; break;
      case HS_RENTAL: h.bal = u.chance(.35f) && n >= 4 ? 2 : u.chance(.3f) ? 4 : 0; break;
      case HS_PHILIPPE: h.bal = u.chance(.5f) && n >= 3 ? 1 : 0; break;
      case HS_STEPPED: h.bal = u.chance(.5f) ? 2 : 0; break;
      case HS_SLAB: h.bal = u.chance(.7f) ? 1 : 0; break;
      case HS_FRESH: h.bal = u.chance(.4f) ? 8 : u.chance(.6f) ? 1 : 0; break;
      default: h.bal = 0;
    }
    if (h.ward >= 0) {  // one building for all of its houses
      static const uint8_t LOOK[6] = {HS_BRICK, HS_STONE, HS_BRICK, HS_FRESH, HS_BRICK, HS_STONE};
      const Ward &q = ward[h.ward];
      if (!q.law) h.style = LOOK[h.ward % 6], h.floors = (int16_t)(5 + h.ward % 2);
      const Facade &g = Facade::of(h.style);
      h.y1 = (q.law ? h.y1 : q.base) + g.G + (h.floors - 1) * g.F, h.bal = 0, h.trade = 0;
      return;
    }
    h.y1 += a.G + n * a.F;
    // shops
    static const float BY[8] = {.9f, .9f, .9f, .85f, .72f, .45f, .30f, .62f}, WHO[7] = {.95f, 1.2f, 1.1f, 1.0f, .95f, .6f, .55f};  // per class of street; per kind of quarter, as `style` there counts them
    float s = BY[std::max(0, std::min(7, cls))] * WHO[quarters()[h.quarter].style % 7];
    if (q && q->sett) s += .2f;
    if (st >= HS_SLAB) s *= st == HS_FRESH ? .7f : .4f;
    if (h.floors <= 2 && st == HS_FAUBOURG) s *= .7f;
    h.trade = (uint8_t)(clampf(s, .03f, .96f) * 255);
  }

  // The gardens of Paris lie behind iron railings, shut at night. A gate stands wherever a path crosses the line; without one there is no railing.
  void fences() {
    const Paris &P = paris();
    fence.resize((size_t)TX * TZ), gwall.resize((size_t)TX * TZ), pillar.resize((size_t)TX * TZ);
    auto shut = [&](const Paris::Area &a) {
      static const char *const OPEN[] = {"CHAMP", "TROCADERO", "ESPLANADE", "AVENUE", "PROMENADE", "PELOUSE", "HALLES", "VILLETTE"};
      const float size = fabsf(Paris::size(a.p));
      if (size < 500) return false;
      const Paris::Place *best = nullptr;
      float bd = 1e9f;
      for (auto &q : P.park)
        if (q.p.x > a.lo.x - 5 && q.p.x < a.hi.x + 5 && q.p.y > a.lo.y - 5 && q.p.y < a.hi.y + 5)
          if (const float d = fabsf(logf(std::max(1.f, q.size) / size)); d < bd) bd = d, best = &q;
      if (!best || bd > .9f) return false;
      const std::string &n = P.name[best->name];
      for (const char *o : OPEN)
        if (n.find(o) != std::string::npos) return false;
      return !n.rfind("SQUARE", 0) || !n.rfind("JARDIN", 0) || !n.rfind("PARC", 0);
    };
    for (int c = 0; c < (int)P.cover.size(); c++) {
      const auto &a = P.cover[c];
      const bool graves = a.kind == Paris::GRAVES;
      if (!graves && (a.kind != Paris::PARK || !shut(a))) continue;
      const int m = (int)a.p.size();
      struct Gate {
        vec2 p;
        float r;
      };
      std::vector<Gate> gate;
      auto turn = [](vec2 p, vec2 q, vec2 r) { return (q.x - p.x) * (r.y - p.y) - (q.y - p.y) * (r.x - p.x); };
      for (auto &w : P.walk) {
        for (size_t k = 1; k < w.p.size(); k++) {
          const vec2 u = w.p[k - 1], v = w.p[k];
          if (std::max(u.x, v.x) < a.lo.x || std::min(u.x, v.x) > a.hi.x || std::max(u.y, v.y) < a.lo.y || std::min(u.y, v.y) > a.hi.y) continue;
          for (int i = 0; i < m; i++) {
            const vec2 p = a.p[i], q = a.p[(i + 1) % m];
            const float s = turn(u, v, p), t = turn(u, v, q);
            if ((s > 0) == (t > 0) || (turn(p, q, u) > 0) == (turn(p, q, v) > 0)) continue;
            gate.push_back({p + (q - p) * (s / (s - t)), w.half() + .8f});
          }
        }
        for (vec2 e : {w.p[0], w.p.back()}) {  // a path that ends just inside goes on to the street
          if (!Paris::inside(a.p, e)) continue;
          float bd = 9;
          vec2 at;
          for (int i = 0; i < m; i++) {
            const vec2 p = a.p[i], d = a.p[(i + 1) % m] - p, h = p + d * clampf(dot(e - p, d) / std::max(1e-4f, dot(d, d)), 0, 1);
            if (len(h - e) < bd) bd = len(h - e), at = h;
          }
          if (bd < 9) gate.push_back({at, 2.4f});
        }
      }
      if (graves) {  // the main gate: where a street ends at the wall, else in the middle of the longest side
        for (auto &q : P.street)
          for (int e = 0; e < 2; e++) {
            if (P.node[e ? q.b : q.a].arm.size() != 1) continue;
            const vec2 v = e ? q.p.back() : q.p[0], u = norm(e ? v - q.p[q.p.size() - 2] : v - q.p[1]);
            for (float s = 0; s < 32; s += .5f)
              if (Paris::inside(a.p, v + u * s)) {
                gate.push_back({v + u * s, 2.6f});
                break;
              }
          }
        if (gate.empty()) {
          float best = 0;
          vec2 at;
          for (int i = 0; i < m; i++) {
            const vec2 p = a.p[i], q = a.p[(i + 1) % m], h = (p + q) * .5f, n = norm(vec2{q.y - p.y, p.x - q.x}) * (Paris::size(a.p) > 0 ? 1.6f : -1.6f);
            if (const int k = P.zone(h.x + n.x, h.y + n.y); k < Paris::ROAD || (k >= 0 && soilAt(h.x + n.x * 1.5f, h.y + n.y * 1.5f) != PAVED)) continue;
            const vec2 o = norm(n);
            float s = 1;  // a street in front of it, and no houses between
            while (s < 26 && P.zone(h.x + o.x * s, h.y + o.y * s) != Paris::ROAD) s += 1;
            bool built = s >= 26;
            for (auto &f : P.front)
              if (!built && h.x > f.lo.x - 26 && h.x < f.hi.x + 26 && h.y > f.lo.y - 26 && h.y < f.hi.y + 26)
                for (float w = 1; w < s && !built; w += 1) built = Paris::inside(f.p, h + o * w);
            if (const float L = len(q - p) + (built ? 0 : 1000); L > best) best = L, at = h;
          }
          if (best > 6) gate.push_back({at, 2.6f});
        }
      }
      if (gate.empty() && !graves) continue;
      std::vector<vec2> ends;
      fenced++, gates += (int)gate.size();
      const bool ccw = Paris::size(a.p) > 0;
      std::vector<std::pair<std::array<int, 4>, int>> key;  // the slits that lead to the holes are not part of the edge
      auto tenth = [](vec2 u, vec2 v) { return std::array<int, 4>{(int)lrintf(u.x * 10), (int)lrintf(u.y * 10), (int)lrintf(v.x * 10), (int)lrintf(v.y * 10)}; };
      for (int i = 0; i < m; i++) key.push_back({tenth(a.p[i], a.p[(i + 1) % m]), i});
      std::sort(key.begin(), key.end());
      for (int i = 0; i < m; i++) {
        vec2 p = a.p[i], q = a.p[(i + 1) % m];
        const auto back = std::lower_bound(key.begin(), key.end(), std::make_pair(tenth(q, p), -1));
        if (back != key.end() && back->first == tenth(q, p)) continue;
        if (!ccw) std::swap(p, q);
        const float L = len(q - p);
        if (L < .4f) continue;
        const vec2 u = (q - p) * (1 / L), in{-u.y, u.x};
        const int k = std::max(1, (int)ceilf(L));
        auto shy = [&](float s) {  // how far a wall steps back there so that people get past between it and the kerb
          float most = 0;
          for (float e = std::max(0.f, s - 3); graves && e <= std::min(L, s + 3); e += 1) {
            float t = 0;
            const vec2 h = p + u * e - in * 1.6f;
            while (t < 2.1f && P.zone(h.x + in.x * t, h.y + in.y * t) == Paris::ROAD) t += .3f;
            most = std::max(most, t);
          }
          return most;
        };
        float from = -1;
        for (int j = 0; j <= k; j++) {
          bool ok = j < k;
          if (ok) {
            const vec2 h = p + u * (L * (j + .5f) / k), o = h - in * 1.2f, far = h - in * 2.4f;
            ok = graves ? P.zone(o.x, o.y) >= Paris::ROAD && P.zone(h.x + in.x, h.y + in.y) >= 0 && siteAt(h, false) < 0 : P.zone(o.x, o.y) >= 0 && P.zone(h.x + in.x, h.y + in.y) >= 0 && soilAt(far.x, far.y) < COVER;
            for (auto &g : gate) ok &= len(g.p - h) > g.r;
            if (graves && ok)
              for (auto &b : P.span)  // the footpaths of a bridge stay open too
                if (b.dry && Paris::toLine(P.street[b.street].p, h) < P.street[b.street].hw + P.street[b.street].sw + .3f) ok = false;
          }
          const float s = L * j / k;
          if (ok && from < 0) from = s;
          if ((!ok || s - from > 6) && from >= 0) {
            const vec2 e0 = p + u * from + in * (.2f + shy(from)), e1 = p + u * s + in * (.2f + shy(s)), mid = (e0 + e1) * .5f;
            if (const int t = tileOf(mid.x, mid.y); t >= 0 && s - from > .5f) (graves ? gwall : fence)[t].push_back({e0, e1, c}), fenceLen += s - from, ends.push_back(e0), ends.push_back(e1);
            from = ok ? s : -1;
          }
        }
      }
      if (graves) {  // round the corners, where one side has stepped back further than the other
        std::vector<Edge> all;
        for (auto &t : gwall)
          for (auto &e : t)
            if (e.pad == c) all.push_back(e);
        for (auto &e : all) {
          float best = 3.2f;
          vec2 at{};
          bool met = false;
          for (auto &o : all)
            if (const float w = len(o.a - e.b); &o != &e) {
              met |= w < .06f;
              if (w < best) best = w, at = o.a;
            }
          bool way = false;
          for (auto &g : gate) way |= len(g.p - (e.b + at) * .5f) < g.r;
          if (const int t = tileOf(at.x, at.y); !met && !way && best < 3.2f && t >= 0) gwall[t].push_back({e.b, at, c});
        }
      }
      if (graves)
        for (auto &b : P.span) {  // the wall goes up to the parapets of a bridge
          const auto &q = P.street[b.street];
          if (!b.dry || !Paris::inside(a.p, q.at((b.s0 + b.s1) * .5f))) continue;
          for (float s : {b.s0, b.s1})
            for (float g : {-1.f, 1.f}) {
              vec2 d, at{};
              const vec2 m = q.at(s, &d), h = m + vec2{-d.y, d.x} * (g * (q.hw + q.sw + .17f));
              float best = 6;
              for (vec2 e : ends)
                if (const float w = len(e - h); w < best && dot(e - h, h - m) > 0) best = w, at = e;
              if (const int t = tileOf(h.x, h.y); t >= 0 && best > .2f && best < 6) gwall[t].push_back({at, h, 0});
            }
        }
      if (graves)
        for (auto &g : gate) {  // a pillar on either side of the gate
          vec2 one{};
          for (int side = 0; side < 2; side++) {
            float best = g.r + 3;
            vec2 at{};
            for (vec2 e : ends)
              if (const float d = len(e - g.p); d < best && (!side || dot(e - g.p, one - g.p) < 0)) best = d, at = e;
            if (best >= g.r + 3) break;
            if (const int t = tileOf(at.x, at.y); t >= 0) pillar[t].push_back(at);
            one = at;
          }
        }
    }
  }
  // Rows of tombs between paved lanes, laid out along the long axis of each cemetery. No names: they are nobody's.
  void cemeteries() {
    const Paris &P = paris();
    const size_t n = (size_t)TX * TZ;
    tomb.resize(n), aisle.resize(n), yew.resize(n);
    static constexpr float AV = 46, LANE = 27, WA = 2.4f, WL = 1.45f, ROW = 3.6f, PITCH = 2.15f;  // avenues and lanes: how far apart, half widths; the rows
    for (auto &a : P.cover) {
      if (a.kind != Paris::GRAVES) continue;
      vec2 c{}, u{1, 0};
      float sxx = 0, sxy = 0, syy = 0, all = 0;
      const int m = (int)a.p.size();
      for (int i = 0; i < m; i++) all += len(a.p[(i + 1) % m] - a.p[i]), c = c + (a.p[i] + a.p[(i + 1) % m]) * (.5f * len(a.p[(i + 1) % m] - a.p[i]));
      c = c * (1 / std::max(1.f, all));
      for (int i = 0; i < m; i++) {
        const vec2 e = a.p[(i + 1) % m] - a.p[i], h = (a.p[i] + a.p[(i + 1) % m]) * .5f - c;
        const float w = len(e);
        sxx += w * h.x * h.x, sxy += w * h.x * h.y, syy += w * h.y * h.y;
      }
      const float ang = .5f * atan2f(2 * sxy, sxx - syy);
      u = {cosf(ang), sinf(ang)};
      const vec2 v{-u.y, u.x};
      float u0 = 1e9f, u1 = -1e9f, v0 = 1e9f, v1 = -1e9f;
      for (vec2 q : a.p) u0 = std::min(u0, dot(q - c, u)), u1 = std::max(u1, dot(q - c, u)), v0 = std::min(v0, dot(q - c, v)), v1 = std::max(v1, dot(q - c, v));
      Rng r(mix(a.lo.x, a.lo.y) | 1);
      std::vector<const Paris::Walk *> near;
      for (auto &w : P.walk)
        for (vec2 q : w.p)
          if (q.x > a.lo.x - 40 && q.x < a.hi.x + 40 && q.y > a.lo.y - 40 && q.y < a.hi.y + 40) {
            near.push_back(&w);
            break;
          }
      std::vector<const Paris::Span *> above;
      for (auto &b : P.span)
        if (const auto &q = P.street[b.street]; b.dry && Paris::inside(a.p, q.at((b.s0 + b.s1) * .5f))) above.push_back(&b);
      auto open = [&](vec2 p, float edge, float side) {  // inside by that much, away from other paths and from under the bridge
        if (p.x < a.lo.x || p.x > a.hi.x || p.y < a.lo.y || p.y > a.hi.y || !Paris::inside(a.p, p) || Paris::toEdge(a.p, p) < edge || P.zone(p.x, p.y) < 0) return false;
        if (siteAt(p, false) >= 0 || siteAt(p, true) >= 0) return false;  // a landmark stands there
        for (auto *b : above) {
          const auto &q = P.street[b->street];
          if (Paris::toLine(q.p, p) < q.hw + q.sw + side) return false;
        }
        for (auto *w : near)
          if (Paris::toLine(w->p, p) < w->half() + side) return false;
        return true;
      };
      auto at = [&](float s, float t) { return c + u * s + v * t; };
      auto pave = [&](vec2 p, vec2 q, float w) {  // the parts of a lane that lie inside
        const float L = len(q - p);
        const int k = std::max(1, (int)(L / 1.5f));
        int from = -1;
        for (int j = 0; j <= k; j++) {
          const vec2 h = p + (q - p) * ((j + .5f) / k);
          const bool ok = j < k && Paris::inside(a.p, h) && Paris::toEdge(a.p, h) > w + .5f && P.zone(h.x, h.y) >= 0;
          if (ok && from < 0) from = j;
          if ((!ok || j - from >= 16) && from >= 0) {
            const Aisle o{p + (q - p) * ((float)from / k), p + (q - p) * ((float)j / k), w};
            if (const int t = tileOf((o.a.x + o.b.x) * .5f, (o.a.y + o.b.y) * .5f); t >= 0 && j > from) aisle[t].push_back(o);
            from = ok ? j : -1;
          }
        }
      };
      const bool small = Paris::size(a.p) < 3000;
      const float av0 = u0 + fmodf(u1 - u0, AV) * .5f, la0 = v0 + fmodf(v1 - v0, LANE) * .5f;
      for (float s = av0 + (small ? AV * .5f : 0); s < u1; s += AV) {
        pave(at(s, v0), at(s, v1), WA);
        for (float t = v0 + 4; t < v1; t += 9.5f)
          for (float g : {-1.f, 1.f}) {
            const vec2 p = at(s + g * (WA + 1.1f), t + r.r(-.8f, .8f));
            const float q = t - la0 - LANE * floorf((t - la0) / LANE);
            if (std::min(q, LANE - q) < WL + 1.2f || !r.chance(.82f) || !open(p, 2.2f, 1.2f)) continue;
            if (const int k = tileOf(p.x, p.y); k >= 0) yew[k].push_back(p);
          }
      }
      for (float t = la0; t < v1; t += LANE) pave(at(u0, t), at(u1, t), WL);
      // the graves, feet towards the lane they are reached from
      for (float s = av0 - AV; s < u1; s += AV)
        for (float t = la0 - LANE; t < v1; t += LANE) {
          const float from = t + WL + .5f, to = t + LANE - WL - .5f;
          const int rows = (int)((to - from) / ROW);
          const float gap = (to - from - rows * ROW) / std::max(1, rows);
          for (int k = 0; k < rows; k++)
            for (float x = s + WA + 2.6f; x < s + AV - WA - 2.4f; x += PITCH) {
              if (r.chance(.13f)) continue;  // a gap, a bush that has gone
              const vec2 p = at(x + r.r(-.12f, .12f), from + (k + .5f) * (ROW + gap));
              if (!open(p, 3.6f, 1.6f)) continue;
              float sx, sz;
              P.tilt(p.x, p.y, &sx, &sz);
              if (sx * sx + sz * sz > .25f * .25f) continue;  // too steep: grass
              const float f = r.f();
              Tomb o{p, atan2f(v.y, v.x) + (k & 1 ? PI : 0) + r.r(-.02f, .02f), r.r(.8f, 1.2f), (uint8_t)(f < .30f ? 0 : f < .66f ? 1 : f < .84f ? 2 : f < .96f ? 3 : 4), (uint8_t)r.i(6)};
              if (const int g = tileOf(p.x, p.y); g >= 0) tomb[g].push_back(o), tombs++;
            }
        }
    }
  }
  int tombs = 0;
  int fenced = 0, gates = 0;
  float fenceLen = 0;

  void flights() {
    const Paris &P = paris();
    auto dry = [&](vec2 p, float far) {  // no bridge near
      for (auto &b : P.span) {
        const auto &q = P.street[b.street];
        if (b.low || len(q.at((b.s0 + b.s1) * .5f) - p) > (b.s1 - b.s0) + 40) continue;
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
          for (auto &b : P.span)  // clear of the riverside road, and none beside its ramps
            if (b.low && ok)
              for (float s : {0.f, f.L + Flight::LAND}) {
                const vec2 q = f.at(s, Flight::WIDE + .28f);
                ok = ok && Paris::toLine(P.street[b.street].p, q) > P.street[b.street].hw + .35f && len(q - P.street[b.street].at(b.s0)) > 130 && len(q - P.street[b.street].at(b.s1)) > 150;
              }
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
    tri.resize(n), kerb.resize(n), wall.resize(n), shore.resize(n), own.resize(n), way.resize(n), lane.resize(n), stroll.resize(n);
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
      lush.assign(P.cover.size(), 0), grove.assign(P.cover.size(), 0);
      for (int k : park) {
        const auto &b = P.cover[k];
        bool f = false;
        for (vec2 v : FORMAL) f |= v.x > b.lo.x && v.x < b.hi.x && v.y > b.lo.y && v.y < b.hi.y && Paris::inside(b.p, v);
        grove[k] = !f, lush[k] = !f && green_[k] < .45f * fabsf(Paris::size(b.p));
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
    for (int i = 0; i < (int)P.walk.size(); i++) {  // the paths of the parks: gravel through the grass
      const auto &w = P.walk[i];
      if (!w.park || w.steps) continue;
      for (size_t k = 1; k < w.p.size(); k++)
        for (float s = 0, L = len(w.p[k] - w.p[k - 1]);; s += 1) {
          const vec2 q = w.p[k - 1] + (w.p[k] - w.p[k - 1]) * (L > 0 ? std::min(s / L, 1.f) : 0);
          if (const int t = tileOf(q.x, q.y); t >= 0 && std::find(stroll[t].begin(), stroll[t].end(), i) == stroll[t].end()) stroll[t].push_back(i);
          for (int g = 0; g < 4; g++) {
            const int a = (int)floorf((q.x - Paris::X0) / SOIL + (g & 1) - .5f), b = (int)floorf((q.y - Paris::Z0) / SOIL + (g >> 1) - .5f);
            if (a < 0 || b < 0 || a >= SX || b >= SZ) continue;
            if (uint8_t &c = soil[(size_t)b * SX + a]; c == COVER + Paris::LAWN || c == COVER + Paris::WOOD) c = COVER + Paris::PARK;
          }
          if (s >= L) break;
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
        if (P.atLock(a, b)) continue;
        const float L = len(b - a);
        const int c = std::max(1, (int)ceilf(L / 24));
        for (int k = 0; k < c; k++) {
          const vec2 u = a + (b - a) * ((float)k / c), v = a + (b - a) * ((k + 1.f) / c), h = (u + v) * .5f;
          if (const int t = tileOf(h.x, h.y); t >= 0) to[t].push_back({u, v, of});
        }
      }
    };
    fences();
    cemeteries();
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
    std::vector<char> gone(house.size(), 0);
    for (size_t i = 0; i < house.size(); i++) {
      House &h = house[i];
      gone[i] = siteAt(h.mid, false) >= 0;
      for (int k = h.first; k < h.first + h.n && !gone[i]; k++) gone[i] = siteAt(chain[k].out, false) >= 0 || siteAt(chain[k].in, false) >= 0;
    }
    for (House &h : house) {
      if (h.next >= 0 && gone[h.next]) h.next = -1;
      if (h.prev >= 0 && gone[h.prev]) h.prev = -1;
    }
    for (int i = 0; i < (int)house.size(); i++)
      if (!gone[i])
      if (const int t = tileOf(house[i].mid.x, house[i].mid.y); t >= 0) own[t].push_back(i);
    for (int i = 0; i < (int)P.street.size(); i++) {
      int last = -1;
      for (float s = 0;; s += 20) {
        const vec2 q = P.street[i].at(s);
        if (const int t = tileOf(q.x, q.y); t >= 0 && t != last && std::find(way[t].begin(), way[t].end(), i) == way[t].end()) way[last = t].push_back(i);
        if (s > P.street[i].len()) break;
      }
    }
    wing();
    {
      std::atomic<int> next{0};
      std::vector<std::thread> v;
      for (int i = 0; i < (int)std::max(1u, std::thread::hardware_concurrency()); i++)
        v.emplace_back([&] {
          for (int j; (j = next++) * 256 < (int)house.size();)
            for (int k = j * 256; k < std::min((int)house.size(), j * 256 + 256); k++) dress(house[k]);
        });
      for (auto &t : v) t.join();
    }
    for (int i = 0; i < (int)P.walk.size(); i++) {
      const auto &w = P.walk[i];
      if (w.park && !w.steps) continue;
      for (size_t k = 1; k < w.p.size(); k++)
        for (float s = 0, L = len(w.p[k] - w.p[k - 1]);; s += 20) {
          const vec2 q = w.p[k - 1] + (w.p[k] - w.p[k - 1]) * (L > 0 ? std::min(s / L, 1.f) : 0);
          if (const int t = tileOf(q.x, q.y); t >= 0 && std::find(lane[t].begin(), lane[t].end(), i) == lane[t].end()) lane[t].push_back(i);
          if (s >= L) break;
        }
    }
  }
};
static const City &city() {
  static const City c;
  return c;
}
