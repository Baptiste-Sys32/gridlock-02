// ============================================================================
//  PARIS: ITS TREES AND BENCHES
//     The city has surveyed where each of them stands (paris/things.inc). The streets of the game follow another map, so whatever would end
//     up on the road or in a house is put back on the pavement first, or left out.
// ============================================================================
#include "things.inc"
struct Plants {
  struct Tree {
    vec3 p;
    float wide, tall, turn;
    uint8_t kind;  // enum TreeKind
    bool pit;      // stands in a pavement
  };
  struct Item {
    int kind;
    vec3 p;
    float yaw;
  };
  std::vector<std::vector<Tree>> tree;  // per tile of City
  std::vector<std::vector<Item>> item;
  int lost = 0, moved = 0;

  // the nearest of many edges
  struct Grid {
    static constexpr float G = 16;
    static const int NX = 640, NZ = 552;
    struct E {
      vec2 a, b;
    };
    std::vector<std::vector<E>> cell{(size_t)NX * NZ};
    static int at(float x, float z) {
      const int i = (int)floorf((x - Paris::X0) / G), j = (int)floorf((z - Paris::Z0) / G);
      return i < 0 || j < 0 || i >= NX || j >= NZ ? -1 : j * NX + i;
    }
    void add(vec2 a, vec2 b) {
      const float L = len(b - a);
      int last = -1;
      for (float s = 0;; s += 6) {
        const vec2 q = a + (b - a) * (L > 0 ? std::min(1.f, s / L) : 0);
        if (const int c = at(q.x, q.y); c >= 0 && c != last) cell[last = c].push_back({a, b});
        if (s >= L) break;
      }
    }
    bool near(vec2 p, float r, vec2 &foot, vec2 *along = nullptr) const {
      float best = r * r;
      bool hit = false;
      for (int j = -1; j <= 1; j++)
        for (int i = -1; i <= 1; i++)
          if (const int c = at(p.x + i * G, p.y + j * G); c >= 0)
            for (const E &e : cell[c]) {
              const vec2 d = e.b - e.a;
              const float t = clampf(dot(p - e.a, d) / std::max(1e-6f, dot(d, d)), 0, 1);
              const vec2 q = e.a + d * t;
              if (const float k = dot(p - q, p - q); k < best) {
                best = k, foot = q, hit = true;
                if (along) *along = norm(d);
              }
            }
      return hit;
    }
  };
  Grid kerb, wall;
  std::vector<std::vector<int>> block;  // built blocks per tile, as Paris::front
  std::vector<vec2> low;                // the road down by the river

  static float wideOf(int kind) {  // radius of the crown for its height
    static const float W[TREE_KINDS] = {.36f, .34f, .30f, .34f, .33f, .36f, .11f, .24f};
    return W[kind];
  }
  bool built(vec2 p) const {
    const Paris &P = paris();
    const int t = City::tileOf(p.x, p.y);
    if (t < 0) return true;
    for (int k : block[t]) {
      const auto &f = P.front[k];
      if (p.x > f.lo.x && p.x < f.hi.x && p.y > f.lo.y && p.y < f.hi.y && Paris::inside(f.p, p)) return true;
    }
    return false;
  }
  // Finds a place on the pavement close to p, at least `back` metres behind the kerb and `room` in front of the houses. False: there is none.
  bool settle(vec2 &p, float back, float room, float &y, float *clear = nullptr) const {
    const Paris &P = paris();
    vec2 f{0, 0};
    bool hit = wall.near(p, 9, f);
    if (built(p)) {
      if (!hit) return false;
      const float d = len(f - p);
      if (d > 4) return false;
      const vec2 o = d > .01f ? (f - p) * (1 / d) : vec2{1, 0};
      p = f + o * room;
      if (built(p)) return false;
    } else if (hit)
      if (const float d = len(p - f); d < room && d > .01f) p = f + (p - f) * (room / d);
    int z = P.zone(p.x, p.y);
    if (z == Paris::WATER) return false;
    if (z == Paris::QUAYSIDE) {
      for (vec2 q : low)
        if (fabsf(q.x - p.x) < 9 && fabsf(q.y - p.y) < 9 && len(q - p) < 7.5f) return false;
      if (vec2 g; kerb.near(p, 1.2f, g)) return false;
      y = Paris::QUAY;
      if (clear) *clear = 9;
      return true;
    }
    if (vec2 g; kerb.near(p, z < 0 ? 5.f : back, g)) {
      const float d = len(g - p);
      const vec2 in = d > .01f ? (z < 0 ? g - p : p - g) * (1 / d) : vec2{1, 0};
      p = g + in * back;
      if (P.zone(p.x, p.y) < 0) return false;
      if (wall.near(p, room * .8f, f) || built(p)) return false;
    } else if (z < 0)
      return false;
    if (P.byMouth(p, 2.6f) || siteAt(p, true) >= 0) return false;
    y = P.land(p.x, p.y) + CURB;
    if (clear) *clear = wall.near(p, 9, f) ? len(f - p) : 9;
    return true;
  }
  Plants();
  bool treeBy(vec2 p, float r) const {
    const int t = City::tileOf(p.x, p.y);
    if (t < 0) return false;
    for (auto &q : tree[t])
      if (fabsf(q.p.x - p.x) < r && fabsf(q.p.z - p.y) < r) return true;
    return false;
  }
  bool cabinBy(vec2 p, float r) const {  // closer than r to the walls of something one can walk round
    const int t = City::tileOf(p.x, p.y);
    if (t < 0) return false;
    for (auto &q : item[t])
      if (const float w = q.kind == PR_KIOSK ? 1.6f : q.kind == PR_TOILET ? 1.25f : q.kind == PR_COLUMN ? .9f : 0; w > 0 && len(vec2{q.p.x, q.p.z} - p) < w + r) return true;
    return false;
  }
  bool itemBy(vec2 p, float r) const {
    const int t = City::tileOf(p.x, p.y);
    if (t < 0) return false;
    for (auto &q : item[t])
      if (fabsf(q.p.x - p.x) < r && fabsf(q.p.z - p.y) < r) return true;
    return false;
  }
};
Plants::Plants() {
  const Paris &P = paris();
  const City &C = city();
  const int n = City::TX * City::TZ;
  tree.resize(n), item.resize(n), block.resize(n);
  for (auto &t : C.kerb)
    for (auto &e : t) kerb.add(e.a, e.b);
  for (int k = 0; k < (int)P.front.size(); k++) {
    const auto &f = P.front[k];
    for (size_t i = 0; i < f.p.size(); i++) wall.add(f.p[i], f.p[(i + 1) % f.p.size()]);
    for (float z = f.lo.y; z < f.hi.y + City::TILE; z += City::TILE)
      for (float x = f.lo.x; x < f.hi.x + City::TILE; x += City::TILE)
        if (const int t = City::tileOf(std::min(x, f.hi.x), std::min(z, f.hi.y)); t >= 0 && (block[t].empty() || block[t].back() != k)) block[t].push_back(k);
  }
  for (auto &b : P.span)
    if (b.low)
      for (float s = b.s0; s < b.s1; s += 5) low.push_back(P.street[b.street].at(s));
  Paris::Reader r(PARIS_THINGS);
  struct Raw {
    vec2 p;
    int a, b;
  };
  auto read = [&](int ctx, std::vector<Raw> &v, const std::function<void(Raw &)> &more) {
    v.resize(r.num(0));
    int x = 0, z = 0, dx = 0, dz = 0;
    for (auto &q : v) {
      const int ex = dx + r.sig(ctx), ez = dz + r.sig(ctx + 1);
      const bool on = abs(ex) + abs(ez) <= 160;
      dx = on ? ex : 0, dz = on ? ez : 0, x += ex, z += ez;
      q.p = {x * .25f, z * .25f}, q.a = q.b = 0;
      more(q);
    }
  };
  std::vector<Raw> t, f[8];
  int kind = 0, high = 0;
  read(1, t, [&](Raw &q) { q.a = kind = r.num(10 + kind), q.b = high = r.num(20 + high); });
  for (int k = 0; k < 8; k++)
    read(30 + k * 2, f[k], [&](Raw &q) {
      if (k < 2) q.a = r.num(50);
    });
  auto each = [](size_t n, const std::function<void(size_t)> &fn) {
    std::atomic<size_t> next{0};
    std::vector<std::thread> v;
    for (int i = 0; i < (int)std::max(1u, std::thread::hardware_concurrency()); i++)
      v.emplace_back([&] {
        for (size_t j; (j = next++) * 256 < n;)
          for (size_t k = j * 256; k < std::min(n, j * 256 + 256); k++) fn(k);
      });
    for (auto &q : v) q.join();
  };
  // the big things first: the trees make room for them
  static const int KIND[8] = {PR_DBENCH, PR_BENCH, PR_BAGBIN, PR_COLUMN, PR_KIOSK, PR_TOILET, PR_WALLACE, -1};
  static const float BACK[8] = {.62f, .55f, .42f, 1.15f, 1.35f, 1.15f, .9f, 1}, ROOM[8] = {1.7f, .5f, .5f, 2.6f, 2.8f, 2.6f, 2.0f, 1};
  for (int k : {4, 3, 5, 6, 0, 1, 2}) {
    std::vector<Item> v(f[k].size());
    each(v.size(), [&](size_t i) {
      Item &q = v[i];
      q.kind = -1;
      vec2 p = f[k][i].p, g, u;
      float y;
      if (!settle(p, BACK[k], ROOM[k], y)) return;
      q.kind = KIND[k], q.p = {p.x, y, p.y};
      const bool by = kerb.near(p, 12, g, &u);
      q.yaw = by && len(g - p) > .02f ? atan2f(g.y - p.y, g.x - p.x) : (i * 37 % 100) * .0628f;
      if (k < 2) {  // the plan shows how they lie, but close to the kerb they go along with it
        const float a = by && len(g - p) < 3 ? atan2f(u.y, u.x) : f[k][i].a * PI / 32;
        q.yaw = k ? a : a - PI / 2;
        if (k) {
          vec2 w;
          const vec2 look{sinf(a), -cosf(a)};  // the way one looks who sits on it
          if (wall.near(p, 9, w) ? dot(w - p, look) > 0 : i & 1) q.yaw += PI;
        }
      }
    });
    for (auto &q : v) {
      if (q.kind < 0 || itemBy({q.p.x, q.p.z}, q.kind == PR_BAGBIN ? 1.6f : 2.2f)) {
        lost++;
        continue;
      }
      if (const int c = City::tileOf(q.p.x, q.p.z); c >= 0) item[c].push_back(q);
    }
  }
  std::vector<Tree> v(t.size());
  each(v.size(), [&](size_t i) {
    Tree &q = v[i];
    const Raw &w = t[i];
    const uint32_t h = (uint32_t)i * 2654435761u;
    q.kind = 255;
    vec2 p = w.p;
    float y, room = 9;
    const int k = std::min(w.a, TREE_KINDS - 1);
    if (!settle(p, .95f, 1.5f, y, &room)) return;
    // pruned back where a house stands close: narrower first, then lower
    const float full = (4 + w.b * 3) * (.92f + (h >> 8 & 255) / 255.f * .16f), ask = full * wideOf(k), wide = std::min(ask, std::max(room + .45f, ask * .5f)), hi = full * lerp(.72f, 1.f, wide / ask);
    q.p = {p.x, y, p.y}, q.tall = hi, q.wide = wide, q.turn = (h >> 16 & 255) * .02454f, q.kind = (uint8_t)k;
    const int g = C.soilAt(p.x, p.y);
    q.pit = g == City::PAVED || g == City::ROADWAY;
    if (g == City::COVER + Paris::GRAVES && hi < 5) q.kind = 255;
  });
  auto put = [&](const Tree &q) {
    const int c = City::tileOf(q.p.x, q.p.z);
    if (q.kind == 255 || c < 0 || treeBy({q.p.x, q.p.z}, 1.6f) || itemBy({q.p.x, q.p.z}, 1.3f)) return lost++, false;
    for (auto &o : item[c])
      if ((o.kind == PR_COLUMN || o.kind == PR_KIOSK || o.kind == PR_TOILET) && len(o.p - q.p) < 2.6f) return lost++, false;
    tree[c].push_back(q);
    return true;
  };
  for (auto &q : v) put(q);
  // Rows the survey does not know: from a to b in the frame of a landmark, how many, kind, height.
  struct Row {
    int site;
    vec2 a, b;
    int n, kind;
    float tall;
  };
  static const Row ROW[] = {
      {Site::LOUVRE, {-127, 206}, {-133, 354}, 17, 2, 9.5f}, {Site::LOUVRE, {-118, 210}, {-124, 358}, 17, 2, 9.5f},  // the Carrousel garden: limes along both wings
      {Site::LOUVRE, {102, 224}, {97, 366}, 16, 2, 9.5f},    {Site::LOUVRE, {93, 228}, {88, 362}, 15, 2, 9.5f},
      {Site::LOUVRE, {-108, 209}, {-30, 213}, 9, 2, 8.5f},   {Site::LOUVRE, {28, 214}, {92, 219}, 8, 2, 8.5f},  // and towards the road
      {Site::GARE_MONTPARNASSE, {-110, -78}, {-110, -255}, 19, 0, 10.5f}, {Site::GARE_MONTPARNASSE, {112, -118}, {112, -248}, 14, 0, 10.5f},
      {Site::AUSTERLITZ, {-86, -8}, {-86, -118}, 12, 0, 10}, {Site::AUSTERLITZ, {54, -14}, {54, -118}, 11, 0, 10},
      {-1, {-3097.2f, -860.9f}, {-3190.2f, -762.9f}, 17, 0, 11.5f}, {-1, {-3102.9f, -866.3f}, {-3195.9f, -768.3f}, 17, 0, 11.5f},  // -1: a place on the map. The promenade on the Quai Branly, on either side of the bridge
      {-1, {-3252.2f, -695.9f}, {-3324.2f, -621.9f}, 13, 0, 11.5f}, {-1, {-3257.9f, -701.3f}, {-3329.9f, -627.3f}, 13, 0, 11.5f},
  };
  for (auto &w : ROW)
    for (int i = 0; i < w.n; i++) {
      Rng z(w.n * 131 + i * 17 + (int)w.a.x);
      vec2 p = w.a + (w.b - w.a) * ((float)i / (w.n - 1));
      if (w.site >= 0) p = sites()[w.site].world(p);
      if (P.zone(p.x, p.y) < 0 || siteAt(p, true) >= 0) continue;  // not settle(): the plan has the whole palace with its courts down as one house
      const float y = P.land(p.x, p.y) + CURB;
      const float h = w.tall * z.r(.93f, 1.07f);
      const int g = C.soilAt(p.x, p.y);
      put({{p.x, y, p.y}, h * wideOf(w.kind), h, z.r(0, TAU), (uint8_t)w.kind, g == City::PAVED || g == City::ROADWAY});
    }
  // Broad streets beyond the city limits, of which the survey knows nothing.
  for (int i = 0; i < (int)P.street.size(); i++) {
    const auto &q = P.street[i];
    if (q.hw <= 5 || q.sw < 3.2f || q.cls > 6 || P.spanOf[i] >= 0) continue;
    const vec2 m = q.at(q.len() * .5f);
    if (treeBy(m, 120) || treeBy(m + vec2{90, 0}, 60) || treeBy(m - vec2{90, 0}, 60) || treeBy(m + vec2{0, 90}, 60) || treeBy(m - vec2{0, 90}, 60)) continue;
    Rng z(i * 31 + 7);
    const int k = z.i(5);
    for (float s = q.cut[0] + 8; s < q.len() - q.cut[1] - 8; s += 9)
      for (float g : {-1.f, 1.f}) {
        vec2 d, p = q.at(s, &d);
        p = p + vec2{-d.y, d.x} * (g * (q.hw + 1.1f));
        float y, room;
        if (!settle(p, .95f, 1.5f, y, &room)) continue;
        const float h = z.r(8, 12);
        put({{p.x, y, p.y}, std::min(h * wideOf(k), std::max(room + .45f, h * wideOf(k) * .5f)), h, z.r(0, 6), (uint8_t)k, true});
      }
  }
}
static const Plants &plants() {
  static const Plants p;
  return p;
}
