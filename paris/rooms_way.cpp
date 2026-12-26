// Finds ways through the ground for rooms.py, which builds and loads this as a library:
//   clang++ -std=c++17 -O2 -shared -fPIC paris/rooms_way.cpp -o OUT/way.so
// Everything that lies in the ground is a box, turned in plan, with a lower and an upper end and an owner. A passage is a tube round a line on its floor: `r` wide to
// either side, from .4 m below the floor to 3 m above it. Floors stand at whole tenths of a metre.
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fcntl.h>
#include <queue>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unordered_map>
#include <vector>
static const double FL = .4, HI = 3.0, COVER = 1.4, EPS = 1e-4;
static const double XE = 5080, ZE = 4376;  // as far as anybody can walk
struct Box {
  double x, z, c, s, hl, hw, bot, top;
  int own;
  bool dead;
};
static std::vector<Box> box;
static const double BK = 8;
static const int BX = 1330, BZ = 1150;
static std::vector<int> bucket[BX * BZ];
static const uint8_t *town = nullptr;
static const int16_t *level = nullptr;
static int bk(double v, double o) { return (int)floor((v - o) / BK); }
static const void *map(const char *f) {
  const int h = open(f, O_RDONLY);
  struct stat s;
  fstat(h, &s);
  return mmap(nullptr, s.st_size, PROT_READ, MAP_SHARED, h, 0);
}
extern "C" void w_open(const char *a, const char *b) { town = (const uint8_t *)map(a), level = (const int16_t *)map(b); }
extern "C" int w_town(double x, double z) {
  const int i = (int)floor(x + 5120), j = (int)floor(z + 4416);
  return i < 0 || j < 0 || i >= 10240 || j >= 8832 ? 7 : town[(size_t)j * 10240 + i];
}
extern "C" double w_land(double x, double z) {
  const double u = std::min(5118.99, std::max(0., (x + 5120) / 2 - .5)), v = std::min(4414.99, std::max(0., (z + 4416) / 2 - .5));
  const int i = (int)u, j = (int)v;
  const double a = u - i, b = v - j;
  const int16_t *p = level + (size_t)j * 5120 + i;
  return ((p[0] * (1 - a) + p[1] * a) * (1 - b) + (p[5120] * (1 - a) + p[5121] * a) * b) / 100;
}
extern "C" double w_firm(double x, double z) {  // from here down the ground is firm: below the quays, the beds of river and canals, the footings of landmarks
  if (fabs(x) > XE || fabs(z) > ZE) return -99;
  const double y = w_land(x, z);
  switch (w_town(x, z) & 7) {
    case 3: return y - 2.4;
    case 5: return std::min(y, 0.);
    case 6: return y < 13 && y > -5 && !(x > 2100 && z < -500) ? -9 : y - 5.2;
    case 7: return -99;
  }
  return y;
}
extern "C" double w_low(double x, double z, double r) {  // the lowest of it within r
  double y = w_firm(x, z);
  for (int k = 0; k < 16; k++) y = std::min(y, w_firm(x + r * cos(k * M_PI / 8), z + r * sin(k * M_PI / 8)));
  return y;
}
extern "C" int w_box(double x, double z, double a, double hl, double hw, double bot, double top, int own) {
  const int n = (int)box.size();
  box.push_back({x, z, cos(a), sin(a), hl, hw, bot, top, own, false});
  const Box &b = box.back();
  const double ex = fabs(b.c) * hl + fabs(b.s) * hw + 3.2, ez = fabs(b.s) * hl + fabs(b.c) * hw + 3.2;
  for (int j = std::max(0, bk(z - ez, -4600)); j <= std::min(BZ - 1, bk(z + ez, -4600)); j++)
    for (int i = std::max(0, bk(x - ex, -5320)); i <= std::min(BX - 1, bk(x + ex, -5320)); i++) bucket[j * BX + i].push_back(n);
  return n;
}
extern "C" void w_drop(int own) {
  for (auto &b : box)
    if (b.own == own) b.dead = true;
}
extern "C" void w_sweep() {
  for (auto &c : bucket) c.erase(std::remove_if(c.begin(), c.end(), [](int k) { return box[k].dead; }), c.end());
}
static bool out(int own, const int *ign, int n) {
  for (int i = 0; i < n; i++)
    if (ign[i] == own) return true;
  return false;
}
// Is a turned box clear of everything by `gap`, sideways or in height? Gives back the owner of the first thing in the way, else -1.
extern "C" int w_hit(double x, double z, double a, double hl, double hw, double bot, double top, double gap, const int *ign, int nign) {
  const double c = cos(a), s = sin(a), ex = fabs(c) * hl + fabs(s) * hw, ez = fabs(s) * hl + fabs(c) * hw;
  for (int j = std::max(0, bk(z - ez, -4600)); j <= std::min(BZ - 1, bk(z + ez, -4600)); j++)
    for (int i = std::max(0, bk(x - ex, -5320)); i <= std::min(BX - 1, bk(x + ex, -5320)); i++)
      for (int k : bucket[j * BX + i]) {
        const Box &b = box[k];
        if (b.dead || b.bot >= top + gap - EPS || b.top <= bot - gap + EPS || out(b.own, ign, nign)) continue;
        const double dx = b.x - x, dz = b.z - z, cc = fabs(c * b.c + s * b.s), ss = fabs(c * b.s - s * b.c);
        const double d = std::max({fabs(dx * c + dz * s) - hl - b.hl * cc - b.hw * ss, fabs(dz * c - dx * s) - hw - b.hl * ss - b.hw * cc, fabs(dx * b.c + dz * b.s) - b.hl - hl * cc - hw * ss,
                                   fabs(dz * b.c - dx * b.s) - b.hw - hl * ss - hw * cc});
        if (d < gap - EPS) return b.own;
      }
  return -1;
}

// ---- floors a passage may have at a place: a bit for every tenth of a metre ----
static const int NW = 6, NL = NW * 64;
struct Bits {
  uint64_t w[NW];
  bool operator[](int k) const { return k >= 0 && k < NL && (w[k >> 6] >> (k & 63) & 1); }
  void clear(int a, int b) {  // a .. b
    for (int k = std::max(0, a); k <= std::min(NL - 1, b);) {
      if (!(k & 63) && k + 63 <= b && k + 64 <= NL) w[k >> 6] = 0, k += 64;
      else w[k >> 6] &= ~(1ull << (k & 63)), k++;
    }
  }
  bool any() const {
    uint64_t o = 0;
    for (uint64_t v : w) o |= v;
    return o;
  }
};
static double R = 2, GAP = .3;
static int base = 0;  // the lowest floor, in tenths
static const int *ignore_ = nullptr;
static int nign_ = 0;
static Bits at(double x, double z, double r) {
  Bits b;
  memset(b.w, 255, sizeof b.w);
  const double y = w_low(x, z, r * 1.1) - COVER - HI;
  const int k1 = (int)floor(y * 10 + EPS * 10) - base;
  b.clear(std::max(0, k1 + 1), NL - 1);
  if (k1 < 0) return b;
  const int i = bk(x, -5320), j = bk(z, -4600);
  if (i < 0 || j < 0 || i >= BX || j >= BZ) return b;
  const double g = r + GAP + .045;
  for (int k : bucket[j * BX + i]) {
    const Box &q = box[k];
    if (q.dead) continue;
    const double dx = x - q.x, dz = z - q.z, u = fabs(dx * q.c + dz * q.s) - q.hl, v = fabs(dz * q.c - dx * q.s) - q.hw;
    if (u >= g || v >= g || (u > 0 && v > 0 && u * u + v * v >= g * g) || out(q.own, ignore_, nign_)) continue;
    if (u > g - EPS || v > g - EPS) continue;
    b.clear((int)ceil((q.bot - HI - GAP + EPS) * 10) - base, (int)floor((q.top + FL + GAP - EPS) * 10) - base);
  }
  return b;
}
static double price(double x, double z) {
  const int t = w_town(x, z);
  switch (t & 7) {
    case 1: case 2: return 1.7;  // under the streets rather than under houses
    case 3: return 1.7;
    case 5: case 6: return 1.5;
  }
  return 1;
}
struct Pt {
  double x, z;
};
// Can one go straight from a (floor ka) to b (floor kb), with steps of one in two at most?
static bool line(Pt a, Pt b, int ka, int kb, double r) {
  const double L = hypot(b.x - a.x, b.z - a.z);
  const int n = std::max(1, (int)ceil(L / .2));
  if (abs(ka - kb) > n) return false;
  Bits m;
  memset(m.w, 0, sizeof m.w);
  if (ka < 0 || ka >= NL || kb < 0 || kb >= NL) return false;
  m.w[ka >> 6] = 1ull << (ka & 63);
  for (int i = 0; i <= n; i++) {
    const double t = (double)i / n;
    const Bits f = at(a.x + (b.x - a.x) * t, a.z + (b.z - a.z) * t, r);
    if (i) {
      Bits q = m;
      for (int w = 0; w < NW; w++) q.w[w] |= m.w[w] << 1 | (w ? m.w[w - 1] >> 63 : 0) | m.w[w] >> 1 | (w + 1 < NW ? m.w[w + 1] << 63 : 0);
      m = q;
    }
    uint64_t any = 0;
    for (int w = 0; w < NW; w++) any |= m.w[w] &= f.w[w];
    if (!any) return false;
  }
  return m[kb];
}
struct Knot {  // one floor over one place: the best way there in each of eight directions, just after a turn or not
  float g[16];
  uint8_t from[16];  // of the step that led here: direction before * 8, + 4 when that was just after a turn, + 0 down, 1 level, 2 up; 255: a start
  uint8_t start;
};
struct Page {
  int knot[NL / 5 + 1];
  Bits free;
  int i, j;
  float price, h;
};
// starts and goals: x z floor(tenths) cost and the way one goes there (a unit vector). Gives back the number of corners (x z floor), or 0.
// A way turns by an eighth at a time and goes on for two metres before it turns again, so it cannot wind up on the spot; steps go straight.
extern "C" int w_route(double r, double gap, int base_, int ns, const double *st, int ng, const double *go, const int *ign, int nign, double climb, int most, double *pts, int maxp, int *which, double *cost) {
  R = r, GAP = gap, base = base_, ignore_ = ign, nign_ = nign;
  double bestc = 1e18;
  int bestn = 0;
  std::vector<int> par;
  int g0 = 1 << 30, g1 = -g0;  // floors of the goals
  for (int i = 0; i < ng; i++) g0 = std::min(g0, (int)go[i * 6 + 2] - base - 3), g1 = std::max(g1, (int)go[i * 6 + 2] - base + 3);
  for (int i = 0; i < ns; i++) par.push_back(((int)st[i * 6 + 2] - base) % 5);
  for (int i = 0; i < ng; i++) par.push_back(((int)go[i * 6 + 2] - base) % 5);
  std::sort(par.begin(), par.end()), par.erase(std::unique(par.begin(), par.end()), par.end());
  static const int DX[8] = {1, 1, 0, -1, -1, -1, 0, 1}, DZ[8] = {0, 1, 1, 1, 0, -1, -1, -1};
  auto turned = [&](int d, const double *w) { return (DX[d] * w[0] + DZ[d] * w[1]) / (d & 1 ? 1.4142 : 1); };
  for (int pr : par) {
    if (pr < 0) continue;
    std::vector<Page> page;
    std::vector<Knot> knot;
    std::unordered_map<int64_t, int> id;
    auto get = [&](int i, int j) {
      const int64_t key = (int64_t)i << 20 ^ (j & 0xFFFFF);
      auto it = id.find(key);
      if (it != id.end()) return it->second;
      page.emplace_back();
      Page &p = page.back();
      for (int &g : p.knot) g = -1;
      p.i = i, p.j = j, p.free = at(i, j, r), p.price = (float)price(i, j);
      double h = 1e9;
      for (int k = 0; k < ng; k++) h = std::min(h, hypot(go[k * 6] - i, go[k * 6 + 1] - j) + go[k * 6 + 3]);
      p.h = (float)h;
      return id[key] = (int)page.size() - 1;
    };
    struct Q {
      float f, g;
      int p;
      short k, d;
      bool operator<(const Q &o) const { return f > o.f; }
    };
    std::priority_queue<Q> q;
    auto push = [&](int p, int k, int d, float g, int from, int start) {
      int &w = page[p].knot[k];
      if (w < 0) {
        w = (int)knot.size(), knot.emplace_back();
        for (float &v : knot.back().g) v = 1e9f;
      }
      Knot &a = knot[w];
      if (g >= a.g[d] - 1e-4f) return;
      a.g[d] = g, a.from[d] = (uint8_t)from;
      if (from == 255) a.start = (uint8_t)start;
      const double rise = std::max(0, std::max(g0 - (k * 5 + pr), k * 5 + pr - g1)) * .1;  // still to climb, which also takes room
      q.push({g + 1.15f * (float)(std::max((double)page[p].h, rise * 2 - 1) + rise * climb), g, p, (short)k, (short)d});
    };
    for (int s = 0; s < ns; s++) {
      const double *o = st + s * 6;
      const int ks = (int)o[2] - base;
      for (int dj = 0; dj < 2; dj++)
        for (int di = 0; di < 2; di++) {
          const int i = (int)floor(o[0]) + di, j = (int)floor(o[1]) + dj, p = get(i, j);
          for (int k = (ks - pr + 500) / 5 - 100, n = 0; n < 2; n++, k++) {
            const int kk = k * 5 + pr;
            if (k < 0 || kk >= NL || abs(kk - ks) > 3 || !page[p].free[kk]) continue;
            for (int d = 0; d < 8; d++)
              if (const double c = turned(d, o + 4); c > -.1) push(p, k, d * 2, (float)(o[3] + hypot(i - o[0], j - o[1]) + .2 * abs(kk - ks) + (1 - c)), 255, s);
          }
        }
    }
    std::unordered_map<int64_t, std::vector<int>> goal;
    for (int k = 0; k < ng; k++)
      for (int dj = 0; dj < 2; dj++)
        for (int di = 0; di < 2; di++) goal[(int64_t)((int)floor(go[k * 6]) + di) << 20 ^ (((int)floor(go[k * 6 + 1]) + dj) & 0xFFFFF)].push_back(k);
    int done = 0, gp = -1, gk = 0, gd = 0, gg = -1;
    double gc = 1e18;
    while (!q.empty() && done < most) {
      const Q o = q.top();
      q.pop();
      if (o.f >= gc) break;
      if (o.g > knot[page[o.p].knot[o.k]].g[o.d] + 1e-3f) continue;
      done++;
      const int kk = o.k * 5 + pr, ai = page[o.p].i, aj = page[o.p].j, dir = o.d >> 1, fresh = o.d & 1;
      if (auto it = goal.find((int64_t)ai << 20 ^ (aj & 0xFFFFF)); it != goal.end())
        for (int k : it->second)
          if (const int d = abs(kk - ((int)go[k * 6 + 2] - base)); d <= 3)
            if (const double t = turned(dir, go + k * 6 + 4); t > -.1) {
              const double c = o.g + hypot(go[k * 6] - ai, go[k * 6 + 1] - aj) + go[k * 6 + 3] + .2 * d + (1 - t);
              if (c < gc) gc = c, gp = o.p, gk = o.k, gd = o.d, gg = k;
            }
      const float ap = page[o.p].price;
      const Bits af = page[o.p].free;
      for (int w = -1; w <= 1; w++) {
        if (w && fresh) continue;
        const int d = (dir + w + 8) & 7, p = get(ai + DX[d], aj + DZ[d]);
        const Bits &bf = page[p].free;
        const float L = (d & 1 ? 1.4142f : 1.f) * (ap + page[p].price) * .5f + (w ? .7f : 0);
        for (int e = -1; e <= 1; e++) {
          const int k = o.k + e;
          if (k < 0 || k * 5 + pr >= NL || !bf[k * 5 + pr] || (e && w)) continue;
          if (e && !(bf[k * 5 + pr - e] && bf[k * 5 + pr - e * 2] && af[kk + e] && af[kk + e * 2])) continue;
          push(p, k, d * 2 + (w ? 1 : 0), o.g + L + (e ? (float)climb * .5f : 0), dir * 8 + fresh * 4 + e + 1, 0);
        }
      }
    }
    if (getenv("WAYS")) fprintf(stderr, "way: done %d pages %d knots %d goal %d cost %.1f queue %d\n", done, (int)page.size(), (int)knot.size(), gg, gc, (int)q.size());
    if (gp >= 0 && gc < bestc) {  // back along it, then straight wherever that goes
      std::vector<Pt> v;
      std::vector<int> lv;
      v.push_back({go[gg * 6], go[gg * 6 + 1]}), lv.push_back((int)go[gg * 6 + 2] - base);
      int p = gp, k = gk, d = gd, s = 0;
      for (;;) {
        const Page &a = page[p];
        const Knot &w = knot[a.knot[k]];
        v.push_back({(double)a.i, (double)a.j}), lv.push_back(k * 5 + pr);
        const int f = w.from[d];
        if (f == 255) {
          s = w.start;
          break;
        }
        p = id[(int64_t)(a.i - DX[d >> 1]) << 20 ^ ((a.j - DZ[d >> 1]) & 0xFFFFF)], k -= f % 4 - 1, d = (f >> 3) * 2 + (f >> 2 & 1);
      }
      v.push_back({st[s * 6], st[s * 6 + 1]}), lv.push_back((int)st[s * 6 + 2] - base);
      std::reverse(v.begin(), v.end()), std::reverse(lv.begin(), lv.end());
      std::vector<int> keep{0};
      const int n = (int)v.size();
      auto sees = [&](int i, int j) {  // and without turning back
        double ax = st[s * 6 + 4], az = st[s * 6 + 5];
        if (keep.size() > 1 && keep.back() == i) ax = v[i].x - v[keep[keep.size() - 2]].x, az = v[i].z - v[keep[keep.size() - 2]].z;
        const double bx = v[j].x - v[i].x, bz = v[j].z - v[i].z, c = -.09 * hypot(bx, bz);
        if (keep.back() == i && ax * bx + az * bz < c * hypot(ax, az)) return false;
        if (j == n - 1 && go[gg * 6 + 4] * bx + go[gg * 6 + 5] * bz < c) return false;
        return line(v[i], v[j], lv[i], lv[j], r);
      };
      bool good = true;
      for (int i = 0; i + 1 < n && good;) {
        int j = n - 1;
        if (!sees(i, j)) {  // the farthest one in sight: leaps that grow, then shrink
          int lo = i, step = 1;
          for (int k = 1; k <= 12 && lo == i && i + k < n; k++)
            if (sees(i, i + k)) lo = i + k;
          if (lo > i) {
            while (lo + step < n && sees(i, lo + step)) lo += step, step *= 2;
            while (step > 1) {
              step /= 2;
              if (lo + step < n && sees(i, lo + step)) lo += step;
            }
          }
          j = lo;
        }
        if (j > i) {
          keep.push_back(j), i = j;
          continue;
        }
        good = false;  // the last floor may be a few tenths off: come to it from a little further back
        if (keep.size() > 1 && n - 1 - i <= 12)
          for (int from = keep[keep.size() - 2], c = i - 1; c > from && !good; c--)
            if (sees(from, c) && sees(c, n - 1)) keep.back() = c, keep.push_back(n - 1), good = true;
        break;
      }
      good = good && keep.back() == n - 1;
      if (getenv("WAYS")) fprintf(stderr, "  straight %d, %d of %d corners\n", good, (int)keep.size(), n);
      if (good && (int)keep.size() <= maxp) {
        bestc = gc, bestn = (int)keep.size();
        for (int i = 0; i < bestn; i++) pts[i * 3] = v[keep[i]].x, pts[i * 3 + 1] = v[keep[i]].z, pts[i * 3 + 2] = lv[keep[i]] + base;
        which[0] = s, which[1] = gg, *cost = gc;
      }
    }
  }
  return bestn;
}
extern "C" int w_line(double r, double gap, int base_, double ax, double az, double ka, double bx, double bz, double kb, const int *ign, int nign) {
  R = r, GAP = gap, base = base_, ignore_ = ign, nign_ = nign;
  return line({ax, az}, {bx, bz}, (int)ka - base, (int)kb - base, r);
}
extern "C" int w_floor(double r, double gap, int base_, double x, double z, double k, const int *ign, int nign) {  // may a passage have this floor here?
  R = r, GAP = gap, base = base_, ignore_ = ign, nign_ = nign;
  return at(x, z, r)[(int)k - base];
}
// The heights along a way: as few flights of steps as can be, none within `calm` of a bend. In: corners x z, floors at both ends, and what the way leads from and to with the length of the pieces that touch them. Out: distance and floor wherever a flight begins or ends.
extern "C" int w_steps(double r, double gap, int base_, int n, const double *p, double ka, double kb, double calm, const int *ign, int nign, int from_, double long0, int to_, double long1, double *o, int maxo) {
  R = r, GAP = gap, base = base_;
  double all = 0;
  for (int i = 1; i < n; i++) all += hypot(p[i * 2] - p[i * 2 - 2], p[i * 2 + 1] - p[i * 2 - 1]);
  std::vector<int> ig(ign, ign + nign);
  auto see = [&](double s) {  // what it leads from and to does not count near its ends
    ig.resize(nign);
    if (s < long0) ig.push_back(from_);
    if (s > all - long1) ig.push_back(to_);
    ignore_ = ig.data(), nign_ = (int)ig.size();
  };
  std::vector<Bits> f;
  std::vector<char> quiet;
  std::vector<double> at_;
  double S = 0;
  for (int i = 1; i < n; i++) {
    const double L = hypot(p[i * 2] - p[i * 2 - 2], p[i * 2 + 1] - p[i * 2 - 1]);
    const int m = std::max(1, (int)ceil(L / .2));
    for (int k = i > 1 ? 1 : 0; k <= m; k++) {
      const double t = (double)k / m;
      see(S + t * L);
      f.push_back(at(p[i * 2 - 2] + (p[i * 2] - p[i * 2 - 2]) * t, p[i * 2 - 1] + (p[i * 2 + 1] - p[i * 2 - 1]) * t, r));
      quiet.push_back(t * L < calm || (1 - t) * L < calm), at_.push_back(S + t * L);
    }
    S += L;
  }
  std::vector<char> hard(f.size(), 0);  // round a sharp bend the floor is level as far as the two arms overlap
  for (int i = 1, k = 0; i + 1 < n; i++) {
    const double ax = p[i * 2] - p[i * 2 - 2], az = p[i * 2 + 1] - p[i * 2 - 1], bx = p[i * 2 + 2] - p[i * 2], bz = p[i * 2 + 3] - p[i * 2 + 1], la = hypot(ax, az), lb = hypot(bx, bz);
    static double sum = 0;
    if (i == 1) sum = 0;
    sum += la;
    const double q = acos(std::max(-1., std::min(1., (ax * bx + az * bz) / std::max(1e-9, la * lb))));
    if (q < .5) continue;
    const double far = std::min(4.5, r * tan(std::min(q, 2.7) / 2));
    for (k = 0; k < (int)f.size(); k++)
      if (fabs(at_[k] - sum) < far - .05) hard[k] = 1;
  }
  const int m = (int)f.size(), a = (int)ka - base, b = (int)kb - base;
  if (a < 0 || b < 0 || a >= NL || b >= NL) return 0;
  std::vector<float> g(NL * 3, 1e9f), h;
  std::vector<int16_t> from((size_t)m * NL * 3, -1);
  g[a * 3] = 0;
  for (int i = 1; i < m; i++) {
    h.assign(NL * 3, 1e9f);
    for (int k = 0; k < NL; k++) {
      if (!f[i][k]) continue;
      for (int d = 0; d < 3; d++) {  // level, up, down
        const int e = d == 1 ? 1 : d == 2 ? -1 : 0, w = k - e;
        if (w < 0 || w >= NL || (d && hard[i])) continue;
        for (int c = 0; c < 3; c++) {
          if (d && c && c != d) continue;
          float v = g[w * 3 + c];
          if (v > 9e8f) continue;
          v += (d ? .1f + (quiet[i] ? 4.f : 0) : 0) + (c != d && d ? 3.f : 0) + (d ? 0 : .0001f * abs(k - (abs(k - a) < abs(k - b) ? a : b)));
          if (v < h[k * 3 + d]) h[k * 3 + d] = v, from[((size_t)i * NL + k) * 3 + d] = (int16_t)(w * 3 + c);
        }
      }
    }
    g.swap(h);
  }
  int s = -1;
  for (int c = 0; c < 3; c++)
    if (g[b * 3 + c] < 9e8f && (s < 0 || g[b * 3 + c] < g[s])) s = b * 3 + c;
  if (s < 0) return 0;
  std::vector<int> way(m);
  for (int i = m - 1; i >= 0; i--) {
    way[i] = s / 3;
    if (i) s = from[((size_t)i * NL + s / 3) * 3 + s % 3];
  }
  int k = 0;
  auto put = [&](int i) {
    if (k < maxo) o[k * 2] = at_[i], o[k * 2 + 1] = way[i] + base, k++;
  };
  put(0);
  for (int i = 1; i + 1 < m; i++)
    if (way[i] - way[i - 1] != way[i + 1] - way[i]) put(i);
  put(m - 1);
  return k;
}
