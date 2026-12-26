// What rooms.py has to know about the town, read from the game's own plan. A step by itself: it changes only when the plan of the town does. From the game's folder:
//   sed -n '/^static const float PI = /,/^static inline float damp/p' gridlock.cpp > OUT/mathcut.inc
//   clang++ -std=c++17 -O2 -w -I. -IOUT paris/rooms_ground.cpp -o OUT/town -lpthread && (cd OUT && ./town WANT)
// WANT: lines "x z", places where a way down from the street is wanted. Writes
//   town.bin   what lies there, every metre: 0 pavement, 1 house, 2 inside a block, 3 foot of a landmark, 4 road, 5 quay, 6 water; + 8 ground of a landmark; + 16 * kind of park (enum Cover + 1)
//   level.bin  height of the street every 2 m, in centimetres
//   free.bin   one bit every half metre: pavement or square where nothing stands
//   thing.csv  trees, benches, kiosks and the like
// With a second argument only wider.csv, which is spot.csv for a town whose pavements are so many metres wider.
//   spot.csv   for each place wanted, where an opening of 5.8 by 2.2 m fits: number x z yaw ways side far trees small big soft y0 y1 kerb
#include <algorithm>
#include <array>
#include <atomic>
#include <cfloat>
#include <climits>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <functional>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>
#include "mathcut.inc"
static constexpr float CURB = .14f;
static inline vec3 rgb(unsigned h) { return {((h >> 16) & 255) / 255.f, ((h >> 8) & 255) / 255.f, (h & 255) / 255.f}; }
struct Rng {
  uint32_t s;
  explicit Rng(uint32_t seed = 1) : s(seed * 2654435761u + 0x9E3779B9u) {
    if (!s) s = 1;
    next(), next();
  }
  uint32_t next() { return s ^= s << 13, s ^= s >> 17, s ^= s << 5, s; }
  float f() { return (next() & 0xFFFFFF) / 16777216.f; }
  float r(float a, float b) { return a + (b - a) * f(); }
  int i(int n) { return (int)(next() % (uint32_t)n); }
  bool chance(float p) { return f() < p; }
};
enum { PR_BENCH, PR_DBENCH, PR_BAGBIN, PR_KIOSK, PR_COLUMN, PR_WALLACE, PR_TOILET, PR_TREES };  // as in the game
static const int TREE_KINDS = 8;
#include "paris/sites.inc"
#include "paris/map.inc"
#include "paris/house.inc"
#include "paris/city.inc"
#include "paris/plant.inc"

struct Built {  // where houses really stand, every half metre
  static constexpr float Q = .5f;
  static const int W = 20480, H = 17664;
  std::vector<uint8_t> b;
  Built() : b((size_t)W * H / 8 + 1, 0) {
    const City &C = city();
    for (auto &t : C.own)
      for (int i : t) {
        const auto &h = C.house[i];
        std::vector<vec2> o;
        for (int c = h.first; c < h.first + h.n; c++) o.push_back(C.chain[c].out);
        for (int c = h.first + h.n - 1; c >= h.first; c--) o.push_back(C.chain[c].in);
        float z0 = 1e9f, z1 = -1e9f;
        for (vec2 v : o) z0 = std::min(z0, v.y), z1 = std::max(z1, v.y);
        std::vector<float> cut;
        for (int j = std::max(0, (int)ceilf((z0 - Paris::Z0) / Q)); j < H && Paris::Z0 + j * Q <= z1; j++) {
          const float z = Paris::Z0 + j * Q;
          cut.clear();
          for (size_t k = 0, l = o.size() - 1; k < o.size(); l = k++)
            if ((o[k].y > z) != (o[l].y > z)) cut.push_back((o[l].x - o[k].x) * (z - o[k].y) / (o[l].y - o[k].y) + o[k].x);
          std::sort(cut.begin(), cut.end());
          for (size_t c = 0; c + 1 < cut.size(); c += 2)
            for (int x = std::max(0, (int)ceilf((cut[c] - Paris::X0) / Q)); x < W && Paris::X0 + x * Q <= cut[c + 1]; x++) b[((size_t)j * W + x) >> 3] |= 1 << (((size_t)j * W + x) & 7);
        }
      }
  }
  bool at(vec2 p) const {
    const int i = (int)roundf((p.x - Paris::X0) / Q), j = (int)roundf((p.y - Paris::Z0) / Q);
    if (i < 0 || j < 0 || i >= W || j >= H) return false;
    const size_t k = (size_t)j * W + i;
    return b[k >> 3] >> (k & 7) & 1;
  }
};
static const Built &houses() {
  static const Built b;
  return b;
}
static int what(vec2 p) {
  const int z = paris().zone(p.x, p.y);
  if (z == Paris::WATER) return 6;
  if (z == Paris::QUAYSIDE) return 5;
  if (siteAt(p, true) >= 0) return 3;
  if (z == Paris::ROAD) return 4;
  if (houses().at(p)) return 1;
  if (plants().built(p) && siteAt(p, false) < 0) return 2;
  return 0;
}
template <class F> static void rows(int n, F &&f) {  // two hands are enough: somebody may be playing
  std::atomic<int> next{0};
  auto go = [&] {
    for (int j; (j = next++) < n;) f(j);
  };
  std::thread t(go);
  go(), t.join();
}
int main(int argc, char **arg) {
  const Paris &P = paris();
  const City &C = city();
  const Plants &T = plants();
  houses(), siteAt({0, 0}, true);
  FILE *f;
  const float wider = argc > 2 ? (float)atof(arg[2]) : 0;
  if (!wider) {
    const int W = 10240, H = 8832;
    std::vector<uint8_t> k((size_t)W * H);
    rows(H, [&](int j) {
      for (int i = 0; i < W; i++) {
        const vec2 p{Paris::X0 + i + .5f, Paris::Z0 + j + .5f};
        const int soil = C.soilAt(p.x, p.y);
        k[(size_t)j * W + i] = (uint8_t)(what(p) | (siteAt(p, false) >= 0 ? 8 : 0) | (soil >= City::COVER ? soil - City::COVER + 1 : 0) << 4);
      }
    });
    f = fopen("town.bin", "wb"), fwrite(k.data(), 1, k.size(), f), fclose(f);
  }
  if (!wider) {
    const int W = 5120, H = 4416;
    std::vector<int16_t> k((size_t)W * H);
    rows(H, [&](int j) {
      for (int i = 0; i < W; i++) k[(size_t)j * W + i] = (int16_t)lrintf(P.land(Paris::X0 + i * 2 + 1, Paris::Z0 + j * 2 + 1) * 100);
    });
    f = fopen("level.bin", "wb"), fwrite(k.data(), 2, k.size(), f), fclose(f);
  }
  if (!wider) {
    const int W = Built::W, H = Built::H;
    std::vector<uint8_t> k((size_t)W * H / 8, 0);
    rows(H, [&](int j) {
      for (int i = 0; i < W; i++)
        if (!what({Paris::X0 + i * .5f + .25f, Paris::Z0 + j * .5f + .25f})) k[((size_t)j * W + i) >> 3] |= 1 << (i & 7);
    });
    f = fopen("free.bin", "wb"), fwrite(k.data(), 1, k.size(), f), fclose(f);
  }
  f = fopen("thing.csv", "w");
  for (auto &t : T.tree)
    for (auto &q : t) fprintf(f, "tree,%.2f,%.2f\n", q.p.x, q.p.z);
  static const char *const NAME[] = {"bench", "bench", "bin", "kiosk", "column", "fountain", "toilet", "-"};
  for (auto &t : T.item)
    for (auto &q : t) fprintf(f, "%s,%.2f,%.2f\n", NAME[std::min(q.kind, 7)], q.p.x, q.p.z);
  fclose(f);

  std::vector<vec2> want;
  f = fopen(arg[1], "r");
  for (float x, z; f && fscanf(f, "%f %f", &x, &z) == 2;) want.push_back({x, z});
  if (f) fclose(f);
  std::vector<std::string> out(want.size());
  rows((int)want.size(), [&](int n) {
    const vec2 p = want[n];
    const float R = 52, Q = .25f;
    const int N = (int)(2 * R / Q) + 1;
    std::vector<uint8_t> fr(N * N);
    for (int j = 0; j < N; j++)
      for (int i = 0; i < N; i++) {
        const vec2 q{p.x - R + i * Q, p.y - R + j * Q};
        int k = fabsf(q.x) < 5090 && fabsf(q.y) < 4386 ? what(q) : 7;
        if (vec2 g; k == 4 && wider > 0 && T.kerb.near(q, wider, g)) k = 0;  // the pavement could be made wider there
        fr[j * N + i] = !k;
      }
    auto fits = [&](vec2 c, vec2 u, float u0, float u1, float v0, float v1) {
      const vec2 w{-u.y, u.x};
      const int nu = (int)ceilf((u1 - u0) / .3f), nv = (int)ceilf((v1 - v0) / .3f);
      for (int i = 0; i <= nu; i++)
        for (int j = 0; j <= nv; j++) {
          const vec2 q = c + u * (u0 + (u1 - u0) * i / nu) + w * (v0 + (v1 - v0) * j / nv);
          const int a = (int)roundf((q.x - p.x + R) / Q), b = (int)roundf((q.y - p.y + R) / Q);
          if (a < 0 || b < 0 || a >= N || b >= N || !fr[b * N + a]) return false;
        }
      return true;
    };
    struct Spot {
      vec2 c;
      float g, cost, far, y0, y1, kerb;
      int ways, side, tree, small, big, soft;
    };
    std::map<int, Spot> best;  // the best one in every square of 1.5 m, for each of six directions
    for (float r = 0; r < 42; r += .5f) {
      if (r > 14 && (int)(r * 2) % 2) continue;
      const int m = r ? std::max(8, (int)(TAU * r / (r > 14 ? 1.4f : .8f))) : 1;
      for (int k = 0; k < m; k++) {
        const vec2 q = p + vec2{cosf(TAU * k / m), sinf(TAU * k / m)} * r;
        if (const int a = (int)roundf((q.x - p.x + R) / Q), b = (int)roundf((q.y - p.y + R) / Q); !fr[b * N + a]) continue;
        vec2 foot, al{1, 0};
        const bool has = T.kerb.near(q, 14, foot, &al) || T.wall.near(q, 14, foot, &al);
        const float g0 = atan2f(al.y, al.x);
        for (int a = 0; a < 12; a++) {
          const float off = std::min(a, 12 - a) * 15.f, g = g0 + a * PI / 12;
          const vec2 u{cosf(g), sinf(g)};
          for (float s : {0.f, 1.5f, -1.5f, 2.9f, -2.9f}) {  // where along the opening the place wanted lies nearest
            const vec2 c = q + u * s;
            int ways = 0, side = 0;
            for (int w : {1, -1}) {  // the free side
              const float v0 = w > 0 ? -1.6f : -2.5f, v1 = w > 0 ? 2.5f : 1.6f;
              const int e = (fits(c, u, -3.4f, 4.5f, v0, v1) ? 1 : 0) | (fits(c, u, -4.5f, 3.4f, v0, v1) ? 2 : 0);  // up towards u, or the other way
              if (e & ~ways) side = w, ways |= e;
              if (ways == 3) break;
            }
            if (!ways) continue;
            Spot o{c, g, 0, std::max(0.f, r), 0, 0, 0, ways, side, 0, 0, 0, 0};
            auto over = [&](vec3 w, float m) {
              const vec2 d = vec2{w.x, w.z} - c;
              return fabsf(dot(d, u)) < 3.1f + m && fabsf(dot(d, vec2{-u.y, u.x})) < 1.3f + m;
            };
            for (int dj = -1; dj <= 1; dj++)
              for (int di = -1; di <= 1; di++)
                if (const int t = City::tileOf(c.x + di * 9, c.y + dj * 9); t >= 0 && (!di || City::tileOf(c.x, c.y + dj * 9) != t) && (!dj || City::tileOf(c.x + di * 9, c.y) != t) && !(di && dj)) {
                  for (auto &q : T.tree[t]) o.tree += over(q.p, .5f);
                  for (auto &q : T.item[t]) {
                    const bool big = q.kind == PR_KIOSK || q.kind == PR_COLUMN || q.kind == PR_TOILET;
                    (big ? o.big : o.small) += over(q.p, big ? 1.4f : .5f);
                  }
                }
            const int soil = C.soilAt(c.x, c.y);
            o.soft = soil >= City::COVER && soil != City::COVER + Paris::SQUARE;
            o.cost = r + (has ? off / 90 * 4 : 0) + o.tree * 1.5f + o.small * .4f + o.big * 4 + o.soft * 5;
            const int key = ((int)floorf((c.x - p.x + 64) / 1.5f) * 128 + (int)floorf((c.y - p.y + 64) / 1.5f)) * 6 + ((int)lroundf(g / (PI / 6)) % 6 + 6) % 6;
            auto it = best.find(key);
            if (it == best.end() || o.cost < it->second.cost) best[key] = o;
          }
        }
      }
    }
    std::vector<Spot> v;
    for (auto &q : best) v.push_back(q.second);
    std::sort(v.begin(), v.end(), [](const Spot &a, const Spot &b) { return a.cost < b.cost; });
    // the nearest ones, and further off ever fewer
    std::vector<Spot> keep;
    for (auto &q : v) {
      if (keep.size() >= 160) break;
      const float d = std::min(6.f, .5f + q.cost * .18f);
      bool near = false;
      for (auto &o : keep) near |= len(o.c - q.c) < d && fabsf(remainderf(o.g - q.g, PI)) < .6f;
      if (!near) keep.push_back(q);
    }
    char b[200];
    for (auto &q : keep) {
      const vec2 u{cosf(q.g), sinf(q.g)};
      vec2 foot;
      const float kerb = T.kerb.near(q.c, 14, foot) ? len(foot - q.c) : 99;
      snprintf(b, 200, "%d,%.2f,%.2f,%.4f,%d,%d,%.1f,%d,%d,%d,%d,%.2f,%.2f,%.1f\n", n, q.c.x, q.c.y, q.g, q.ways, q.side, q.far, q.tree, q.small, q.big, q.soft, P.land(q.c.x - u.x * 2.9f, q.c.y - u.y * 2.9f), P.land(q.c.x + u.x * 2.9f, q.c.y + u.y * 2.9f), kerb);
      out[n] += b;
    }
  });
  f = fopen(wider > 0 ? "wider.csv" : "spot.csv", "w");
  for (auto &s : out) fputs(s.c_str(), f);
  fclose(f);
}
