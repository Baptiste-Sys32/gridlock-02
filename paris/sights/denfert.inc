// Place Denfert-Rochereau: the Lion of Belfort in the middle, the two toll houses of the tax wall of 1787 beside the old avenue. The stairs in the eastern one lead down
// to the catacombs, those in the western one back up. The vaults lie fourteen metres below the street; their course is made up, what is in them follows the real ones.
static constexpr int VAULTS = 4;          // the two stairs, the quarry, the ossuary: each is loaded by itself
static constexpr float DEEP = -14, TOP = .35f, SHAFT = 1.85f;  // their floor; the floor of the toll houses; radius of the stairs
static vec2 stairs(int e) { return e ? vec2{-39, 53} : vec2{26, 53}; }
static void vault(int i, vec2 &lo, vec2 &hi) {  // the ground it takes in the world
  static const Site::Part P[VAULTS] = {{{22, 49}, {30, 57}}, {{-43, 49}, {-35, 57}}, {{-12, 52}, {60, 164}}, {{-54, 52}, {0, 146}}};
  lo = {1e9f, 1e9f}, hi = {-1e9f, -1e9f};
  for (vec2 q : Site::box(P[i].lo.x, P[i].lo.y, P[i].hi.x, P[i].hi.y)) {
    const vec2 w = sites()[Site::DENFERT].world(q);
    lo = {std::min(lo.x, w.x), std::min(lo.y, w.y)}, hi = {std::max(hi.x, w.x), std::max(hi.y, w.y)};
  }
}
static void dig() {  // tells the ground where it is hollow, and where it is open
  const Site &s = sites()[Site::DENFERT];
  auto stamp = [&](float x0, float x1, float z0, float z1, int bit) {
    for (float z = z0; z <= z1; z += 3)
      for (float x = x0; x <= x1; x += 3) {
        const vec2 w = s.world({x, z});
        if (const int c = MetroMap::cell(w.x, w.y); c >= 0) gMetro.mask[c] |= bit;
      }
  };
  stamp(-56, 62, 48, 166, 4);
  for (int e = 0; e < 2; e++) {
    const vec2 c = stairs(e), w = s.world(c);
    const float h = SHAFT + .05f;
    gMetro.mouth.push_back({w.x - h, w.x + h, w.y - h, w.y + h, s.r.x, s.r.y});
    stamp(c.x - 3, c.x + 3, c.y - 3, c.y + 3, 2 | 4);
  }
  gMetro.sortMouths();
  // Where the galleries and rooms are, for whoever has to know them from the metro: the way through, the blind gallery, and what is wider.
  const float base = paris().land(s.at.x, s.at.y) + CURB;
  auto piece = [&](vec2 a, vec2 b, float r, float y1) { gMetro.vault.push_back({s.world(a), s.world(b), r, base + DEEP - 1.5f, base + y1}); };
  static const vec2 way[] = {{26, 53}, {26, 74}, {40, 86}, {40, 120}, {30, 130}, {30, 143}, {14, 143}, {9, 150}, {9, 158}, {-6, 158}, {-6, 128}, {-20, 120}, {-37, 120}, {-37, 106}, {-46, 98}, {-46, 78}, {-39, 72}, {-39, 53}};
  for (int i = 0; i + 1 < (int)(sizeof way / sizeof *way); i++) piece(way[i], way[i + 1], 2.5f, DEEP + 4);
  piece({40, 105}, {56, 105}, 2.5f, DEEP + 4), piece({56, 105}, {56, 118}, 2.5f, DEEP + 4);
  for (vec3 q : {vec3{30, 142.3f, 6.5f}, vec3{9, 158, 5}, vec3{-6, 145, 6}, vec3{-37, 120, 8}, vec3{-46, 89, 5.7f}, vec3{-39, 65, 5.7f}}) piece({q.x, q.y}, {q.x, q.y}, q.z, DEEP + 4.5f);
  for (int e = 0; e < 2; e++) piece(stairs(e), stairs(e), 4.2f, DEEP + 4), piece(stairs(e), stairs(e), SHAFT + 1, TOP + 1);
}
// A flat ring at height y between a circle of radius r (twelve corners) and the outline out(angle), seen from above or from below.
template <class F> void ringTo(vec2 c, float r, float y, bool up, F &&out) {
  for (int i = 0; i < 24; i++) {
    const float a = TAU * i / 24, b = TAU * (i + 1) / 24, ra = i & 1 ? r : r * cosf(PI / 12), rb = i & 1 ? r * cosf(PI / 12) : r, oa = out(a), ob = out(b);
    const vec3 p{c.x + cosf(a) * ra, y, c.y + sinf(a) * ra}, q{c.x + cosf(b) * rb, y, c.y + sinf(b) * rb}, u{c.x + cosf(b) * ob, y, c.y + sinf(b) * ob}, v{c.x + cosf(a) * oa, y, c.y + sinf(a) * oa};
    up ? sheet({p, q, u, v}) : sheet({v, u, q, p});
  }
}
void tollHouse(int e) {
  const float s_ = e ? 1.f : -1.f, X = e ? -37.5f : 24.5f, Z = 53, HX = 12, HZ = 6.5f, H = 9.2f;  // it looks at the avenue: e 0 to the west, 1 to the east
  const Finish wall = stone(0xcfc5b0, .55f, .02f), rough_ = stone(0xc2b7a0, .55f, .02f), trim = carved(0xd8cfbc, .02f), door = wood(0x2c4a3a);
  Turned t(*this, {X, 0, Z}, e ? -PI / 2 : PI / 2);  // from here on z comes out of the front, x runs along it
  const float D = -3.2f;
  m.st = rough_;
  box({-HX - .15f, -1.2f, -HZ - .15f}, {-1.6f, TOP, HZ + .15f}, 4), box({1.6f, -1.2f, -HZ - .15f}, {HX + .15f, TOP, HZ + .15f}, 4);  // the plinth, open before the door
  m.st = wall;
  const int n = 5;
  const float P = 2 * HX / n, w = 2.5f, spring = 2.9f;
  pierced(-HX, HX, TOP, 5.4f, HZ, n, w, TOP, TOP + spring);
  for (int i = 0; i < n; i++) {
    const float c = -HX + P * (i + .5f);
    m.st = wall;
    if (i == 2) reveal(c, w, TOP, TOP + spring, HZ - 1, HZ);
    else reveal(c, w, TOP, TOP + spring, HZ - .7f, HZ), archPane(c, w, TOP, TOP + spring, HZ - .7f, nr ? door : dark(0x26302a));
  }
  if (nr) {  // heavy blocks on the piers, one row out and one row in
    m.st = rough_;
    for (int i = 0; i <= n; i++)
      for (int j = 0; j < 5; j++) {
        const float c = -HX + P * i, h = i == 0 || i == n ? (P - w) * .5f : (P - w), a = i == 0 ? c : c - h * .5f, y = TOP + j * .62f;
        box({a + .03f, y + .03f, HZ}, {a + h - .03f, y + .56f, HZ + .16f}, 16);
      }
  }
  m.st = wall;
  for (int f = 1; f < 4; f++) {  // the other three sides
    Turned u(*this, {0, 0, 0}, f == 2 ? PI : f == 1 ? -PI / 2 : PI / 2);
    const float a = f == 2 ? HX : HZ, d = f == 2 ? HZ : HX;
    m.quad({-a, TOP, d}, {a, TOP, d}, {a, H, d}, {-a, H, d});
    for (int i = 0, q = f == 2 ? 5 : 3; i < q; i++) opening({lerp(-a, a, (i + .5f) / q), 1.4f, d}, 1.15f, 2.5f, true, dark(), .22f, .09f);
  }
  m.quad({-HX, 5.4f, HZ}, {HX, 5.4f, HZ}, {HX, H, HZ}, {-HX, H, HZ});
  for (int i = 0; i < n; i++) opening({-HX + P * (i + .5f), 6.0f, HZ}, 1.2f, 1.1f, false, dark(), .18f, .08f);
  const std::vector<vec2> ring{{-HX, -HZ}, {HX, -HZ}, {HX, HZ}, {-HX, HZ}};
  m.st = trim;
  cornice(ring, 5.75f, .22f, .35f), cornice(ring, H + .5f, .75f, .85f);
  if (nr) {  // the frieze: girls who dance hand in hand
    for (int i = 0; i < 22; i++) figure({lerp(-HX + .8f, HX - .8f, i / 21.f), 7.62f, HZ + .06f}, 1.05f, i & 1 ? .3f : -.3f, i % 3 ? STAND : RAISE);
    box({-HX, 7.45f, HZ}, {HX, 7.62f, HZ + .22f}, 16);
  }
  m.st = tiles(0x8a5a44);
  hip(-HX - .7f, -HZ - .7f, HX + .7f, HZ + .7f, H + .5f, HZ + .7f, 2.7f, tiles(0x8a5a44));
  m.st = stone(0xb8ad98, .4f, 0);
  for (float x : {-6.f, 6.f}) box({x - .5f, H + 1, -1.2f}, {x + .5f, H + 4.2f, .2f}, 4);
  if (!nr) {
    m.st = dark(0x16181a);
    m.quad({-w * .5f, TOP, HZ - .7f}, {w * .5f, TOP, HZ - .7f}, {w * .5f, TOP + spring, HZ - .7f}, {-w * .5f, TOP + spring, HZ - .7f});
    return;
  }
  // the room behind the middle arch: x from -4 to 4, z from -5.4 to 5.5, the stairs in the floor of its back
  const float RX = 4, R0 = -5.4f, R1 = HZ - 1, RH = 4.6f, cz = -1.5f;
  m.st = stone(0xd6cebc, .5f, 0);
  m.quad({-RX, TOP, R0}, {RX, TOP, R0}, {RX, RH, R0}, {-RX, RH, R0}), m.quad({-RX, TOP, R1}, {-RX, TOP, R0}, {-RX, RH, R0}, {-RX, RH, R1}), m.quad({RX, TOP, R0}, {RX, TOP, R1}, {RX, RH, R1}, {RX, RH, R0});
  {
    Turned u(*this, {0, 0, 0}, PI);
    pierced(-RX, RX, TOP, RH, -R1, 1, w, TOP, TOP + spring);
  }
  m.st = S(0xc8c2b4, M_PLAIN, .9f);
  m.quad({-RX, RH, R0}, {RX, RH, R0}, {RX, RH, R1}, {-RX, RH, R1});
  m.st = stone(0xa8a090, .8f, 0);
  const float q = 2.4f;
  auto tile = [&](float x0, float x1, float z0, float z1) { m.quad({x0, TOP, z1}, {x1, TOP, z1}, {x1, TOP, z0}, {x0, TOP, z0}); };
  tile(-RX, -q, R0, R1), tile(q, RX, R0, R1), tile(-q, q, R0, cz - q), tile(-q, q, cz + q, R1), tile(-w * .5f, w * .5f, R1, HZ + .16f);
  ringTo({0, cz}, SHAFT, TOP, true, [&](float a) { return q / std::max(fabsf(cosf(a)), fabsf(sinf(a))); });
  m.st = iron();
  auto post = [&](float a) { return vec3{cosf(a) * (SHAFT + .06f), TOP, cz + sinf(a) * (SHAFT + .06f)}; };
  for (int i = 0; i < 24; i++) {  // a railing round the hole, open towards the door
    const float a = PI / 2 + TAU * (i + .5f) / 24, b = a + TAU / 24;
    if (i < 1 || i > 21) continue;
    const vec3 p = post(a), r = post(b);
    m.cyl(p, p + vec3{0, 1, 0}, .02f, .02f, 5, false);
    for (float y : {.5f, 1.f}) m.cyl(p + vec3{0, y, 0}, r + vec3{0, y, 0}, .022f, .022f, 5, false);
  }
  m.cyl(post(PI / 2 + TAU * 22.5f / 24), post(PI / 2 + TAU * 22.5f / 24) + vec3{0, 1, 0}, .02f, .02f, 5, false);
  m.st = wood();  // the ticket desk, long closed for today
  box({-3.6f, TOP, 2.2f}, {-2.7f, TOP + 1.05f, 4.8f}, 4);
  m.st = S(0xffffff, M_SIGN, .5f, .1f, 1);
  m.quadUV({-1.1f, 4.35f, HZ + .05f}, {1.1f, 4.35f, HZ + .05f}, {1.1f, 4.79f, HZ + .05f}, {-1.1f, 4.79f, HZ + .05f}, ParisSigns::cellar);
  m.st = S(0xffe8c0, M_GLOW, .5f, .4f);
  m.ball({0, RH - .5f, 2.5f}, {.16f, .16f, .16f}, 10, 6);
  m.st = iron();
  m.cyl({0, RH - .36f, 2.5f}, {0, RH, 2.5f}, .015f, .015f, 5, false);
  // Solids, in the frame of the square: x' = X - s_ * z, z' = Z + ... of this one
  auto sol = [&](float x0, float x1, float z0, float z1, float y0, float y1, bool thin = false) {
    const float a = X + s_ * z0, b = X + s_ * z1;
    solid({std::min(a, b), y0, Z - (s_ > 0 ? x1 : -x0)}, {std::max(a, b), y1, Z - (s_ > 0 ? x0 : -x1)}, SF_CONCRETE, thin);
  };
  sol(-HX, -RX, -HZ, HZ, -2, H), sol(RX, HX, -HZ, HZ, -2, H), sol(-RX, RX, -HZ, R0, -2, H), sol(-RX, -w * .5f, R1, HZ, -2, H), sol(w * .5f, RX, R1, HZ, -2, H), sol(-w * .5f, w * .5f, R1, HZ, TOP + spring + w * .3f, H);
  sol(-RX, RX, R0, HZ, RH, H);
  sol(-RX, -q, R0, R1, -.6f, TOP), sol(q, RX, R0, R1, -.6f, TOP), sol(-q, q, R0, cz - q, -.6f, TOP), sol(-q, q, cz + q, HZ + .15f, -.6f, TOP), sol(-3.6f, -2.7f, 2.2f, 4.8f, TOP, TOP + 1.05f);
  const vec2 c = stairs(e);
  for (int i = 0; i < 12; i++) {
    const float a = TAU * (i - .5f) / 12, b = TAU * (i + .5f) / 12, R = SHAFT * 1.52f;
    solidPrism({c + vec2{cosf(a), sinf(a)} * SHAFT, c + vec2{cosf(b), sinf(b)} * SHAFT, c + vec2{cosf(b), sinf(b)} * R, c + vec2{cosf(a), sinf(a)} * R}, -.6f, TOP);
    const float mid = (a + b) * .5f, away = fabsf(wrapPi(mid - (e ? 0 : PI)));  // the railing
    if (away > .5f) solidTurned({c.x + cosf(mid) * (SHAFT + .06f), 0, c.y + sinf(mid) * (SHAFT + .06f)}, .05f, .5f, mid, TOP, TOP + 1.05f, SF_METAL, true);
  }
  lamp({X + s_ * 2.5f, RH - .6f, Z}, vec3{1.f, .82f, .55f} * 4.f, 9);
}
void lion() {  // Bartholdi's: of beaten copper, lying up on its forelegs
  m.st = stone(0xb9ad98, .6f, .02f);
  const std::vector<vec2> a{{-2.6f, -4.6f}, {2.6f, -4.6f}, {2.6f, 4.6f}, {-2.6f, 4.6f}}, b{{-2.1f, -4.1f}, {2.1f, -4.1f}, {2.1f, 4.1f}, {-2.1f, 4.1f}};
  prism(a, -.8f, .5f), prism(b, .5f, 3.2f);
  cornice(b, 3.45f, .28f, .4f);
  solid({-2.6f, -1, -4.6f}, {2.6f, .5f, 4.6f}), solid({-2.1f, .5f, -4.1f}, {2.1f, 3.4f, 4.1f});
  m.st = copper(0x4a6a58);
  const mat4 keep = m.X;
  m.X = m.X * mAt({0, 3.4f, 0}, 0);
  const int n = nr ? 14 : 7, h = nr ? 9 : 5;
  auto ball = [&](vec3 c, vec3 r) { m.ball(c, r, n, h); };
  auto limb = [&](vec3 p, vec3 q, float r0, float r1) { m.cyl(p, q, r0, r1, nr ? 10 : 6, false); };
  ball({0, 1.0f, -1.6f}, {1.05f, 1.05f, 1.9f}), ball({0, 1.75f, .5f}, {.95f, 1.2f, 1.5f}), limb({0, 1.0f, -2.2f}, {0, 1.9f, .9f}, 1.0f, .95f);  // the body rises to the shoulders
  for (float x : {-1.f, 1.f}) {
    ball({x * .95f, .85f, -2.3f}, {.55f, .85f, 1.0f}), limb({x * 1.15f, .28f, -2.6f}, {x * 1.15f, .24f, -1.0f}, .30f, .24f), ball({x * 1.15f, .22f, -.9f}, {.30f, .22f, .42f});
    limb({x * .72f, 1.9f, 1.3f}, {x * .78f, .45f, 1.75f}, .42f, .30f), limb({x * .78f, .34f, 1.7f}, {x * .78f, .28f, 2.9f}, .30f, .24f), ball({x * .78f, .24f, 3.0f}, {.33f, .24f, .45f});
  }
  ball({0, 2.75f, 1.05f}, {1.0f, 1.25f, 1.0f}), ball({0, 2.2f, 1.45f}, {.85f, 1.05f, .75f});  // neck and chest, under the mane
  ball({0, 3.22f, 1.95f}, {.60f, .66f, .75f}), ball({0, 3.02f, 2.62f}, {.34f, .27f, .44f}), ball({0, 2.76f, 2.50f}, {.27f, .15f, .34f}), ball({0, 3.42f, 2.42f}, {.40f, .18f, .30f});
  for (int j = 0; j < (nr ? 5 : 2); j++)  // tufts of hair, from round the face backwards and down over the shoulders
    for (int i = 0, k_ = nr ? 15 : 8; i < k_; i++) {
      const float t = TAU * (i + .5f * (j & 1)) / k_, r0 = .50f + .10f * j, z = 2.05f - .34f * j, down = .30f * (1 - sinf(t)), w = nr ? .20f : .34f;
      const vec3 p{cosf(t) * r0, 3.18f - .10f * j + sinf(t) * r0, z}, q{cosf(t) * (r0 + .52f), p.y + sinf(t) * .50f - down, z - .34f};
      limb(p, q, w, .05f);
    }
  if (nr) {
    for (float x : {-1.f, 1.f}) ball({x * .46f, 3.82f, 1.80f}, {.16f, .19f, .10f});
    m.st = copper(0x22302a);
    for (float x : {-1.f, 1.f}) ball({x * .25f, 3.30f, 2.62f}, {.075f, .045f, .06f});
    ball({0, 3.10f, 3.03f}, {.14f, .09f, .07f}), box({-.22f, 2.86f, 2.72f}, {.22f, 2.885f, 2.94f});
    m.st = copper(0x4a6a58);
  }
  limb({0, .7f, -3.3f}, {.9f, .25f, -3.6f}, .15f, .12f), limb({.9f, .25f, -3.6f}, {1.7f, .22f, -2.6f}, .12f, .10f), ball({1.75f, .24f, -2.4f}, {.18f, .18f, .32f});
  m.X = keep;
}
void denfert() {
  lion();
  for (int e = 0; e < 2; e++) tollHouse(e);
  lamp({0, 7, 7}, vec3{1.f, .85f, .62f} * 7.f, 16);
}

// ---- below ----
void catacombs() {
  enum { STONE, BONES, OPEN, FINE };
  struct Edge { vec2 p; int kind; };
  const Finish rock = stone(0xa2937a, .26f, 0), ashlar = stone(0xb0a48c, .5f, 0), gravel = S(0x8d8169, M_SIDEWALK, .95f, 0, 1), roof = stone(0x8c8068, 0, 0), bones = S(0xc6b798, M_BONES, .8f);
  auto Y = [&](float h) { return DEEP + h; };
  auto facing = [&](vec3 a, vec3 b, vec3 c, vec3 d, vec3 to) { dot(cross(b - a, c - a), to) > 0 ? m.quadUV(a, b, c, d, {0, 0, len(b - a), len(d - a)}) : m.quadUV(b, a, d, c, {0, 0, len(b - a), len(d - a)}); };
  auto flat_ = [&](const std::vector<vec2> &p, float y, bool up, Finish f) {
    m.st = f;
    std::vector<std::array<int, 3>> t;
    City::cut(p, t);
    for (auto &c : t) {
      vec3 A{p[c[0]].x, y, p[c[0]].y}, B{p[c[1]].x, y, p[c[1]].y}, C{p[c[2]].x, y, p[c[2]].y};
      if ((cross(B - A, C - A).y > 0) != up) std::swap(B, C);
      sheet({A, B, C});
    }
  };
  // One wall from a to b with the room on the side of `in`, h high. Bones are stacked to the height of a man; behind and above them one sees the rock.
  auto wall = [&](vec2 a, vec2 b, vec2 in, int kind, float h) {
    const float L = len(b - a);
    if (L < .02f) return;
    const vec2 u = (b - a) * (1 / L);
    vec2 n{-u.y, u.x};
    if (dot(in - a, n) < 0) n = n * -1.f;
    const vec3 N{n.x, 0, n.y};
    auto P = [&](vec2 p, float y) { return vec3{p.x, Y(y), p.y}; };
    if (kind == BONES) {
      const float T = 1.62f, back = .5f;
      const vec2 a_ = a - n * back, b_ = b - n * back;
      m.st = bones, facing(P(a, 0), P(b, 0), P(b, T), P(a, T), N), facing(P(a, T), P(b, T), P(b_, T + .08f), P(a_, T + .08f), {0, 1, 0});
      m.st = rock, facing(P(a_, T), P(b_, T), P(b_, h), P(a_, h), N), facing(P(a, T), P(a_, T), P(a_, h), P(a, h), {u.x, 0, u.y}), facing(P(b, T), P(b_, T), P(b_, h), P(b, h), {-u.x, 0, -u.y});
      m.st = roof, facing(P(a, h), P(b, h), P(b_, h), P(a_, h), {0, -1, 0});
    } else {
      m.st = kind == FINE ? ashlar : rock;
      facing(P(a, 0), P(b, 0), P(b, h), P(a, h), N);
    }
    const vec2 c = (a + b) * .5f - n * .25f;
    solidTurned({c.x, 0, c.y}, L * .5f + .05f, .25f, atan2f(u.y, u.x), Y(-.5f), Y(h + .3f));
  };
  auto slab = [&](vec2 a, vec2 b, float w, float h) {  // floor and ceiling to stand on and to bump into, along a line
    const vec2 c = (a + b) * .5f, d = b - a;
    const float L = len(d), t = atan2f(d.y, d.x);
    solidTurned({c.x, 0, c.y}, L * .5f + .6f, w * .5f + .6f, t, Y(-1), Y(0)), solidTurned({c.x, 0, c.y}, L * .5f + .6f, w * .5f + .6f, t, Y(h), Y(h + .6f));
  };
  auto bulb = [&](vec3 p, float bright = 1, float reach = 8.5f) {  // a lamp behind wire
    m.st = S(0xffd9a0, M_GLOW, .5f, .30f), m.ball({p.x, Y(p.y), p.z}, {.07f, .09f, .07f}, 8, 5);
    m.st = iron(0x1a1a18), m.cyl({p.x, Y(p.y) + .08f, p.z}, {p.x, Y(p.y) + .20f, p.z}, .06f, .05f, 8);
    lamp({p.x, Y(p.y) - .15f, p.z}, vec3{1.f, .76f, .50f} * (1.9f * bright), reach);
  };
  auto way = [&](std::vector<vec2> p, float w, int kind, float h = 2.3f, float every = 9) {  // a gallery along a line
    const int n = (int)p.size();
    std::vector<vec2> l(n), r(n);
    for (int i = 0; i < n; i++) {
      const vec2 a = i ? norm(p[i] - p[i - 1]) : norm(p[1] - p[0]), b = i + 1 < n ? norm(p[i + 1] - p[i]) : a, na{-a.y, a.x}, nb{-b.y, b.x}, q = na + nb;
      const vec2 o = q * (w * .5f / dot(q, na));
      l[i] = p[i] + o, r[i] = p[i] - o;
    }
    float run = every * .5f;
    for (int i = 0; i + 1 < n; i++) {
      const float L = len(p[i + 1] - p[i]);
      flat_({l[i], l[i + 1], r[i + 1], r[i]}, Y(0), true, gravel), flat_({l[i], l[i + 1], r[i + 1], r[i]}, Y(h), false, roof);
      wall(l[i], l[i + 1], p[i], kind, h), wall(r[i], r[i + 1], p[i], kind, h);
      slab(p[i], p[i + 1], w, h);
      for (; run < L; run += every) { const vec2 q = p[i] + (p[i + 1] - p[i]) * (run / L); bulb({q.x, h - .22f, q.y}); }
      run -= L;
    }
  };
  // A room with straight sides: kind[i] is the side from corner i to the next. Its openings are as high as the galleries, `low`.
  auto room = [&](const std::vector<Edge> &e, float h, float low = 2.3f) {
    std::vector<vec2> p;
    vec2 c{0, 0};
    for (auto &q : e) p.push_back(q.p), c = c + q.p * (1.f / e.size());
    flat_(p, Y(0), true, gravel), flat_(p, Y(h), false, roof);
    for (size_t i = 0; i < e.size(); i++) {
      const vec2 a = p[i], b = p[(i + 1) % p.size()];
      if (e[i].kind != OPEN) wall(a, b, c, e[i].kind, h);
      else if (h > low) {
        const vec2 u = norm(b - a);
        vec2 n{-u.y, u.x};
        if (dot(c - a, n) < 0) n = n * -1.f;
        m.st = ashlar, facing({a.x, Y(low), a.y}, {b.x, Y(low), b.y}, {b.x, Y(h), b.y}, {a.x, Y(h), a.y}, {n.x, 0, n.y});
      }
    }
    float R = 0;
    for (vec2 q : p) R = std::max(R, len(q - c));
    solid({c.x - R, Y(-1), c.y - R}, {c.x + R, Y(0), c.y + R}), solid({c.x - R, Y(h), c.y - R}, {c.x + R, Y(h + .6f), c.y + R});
  };
  auto round_ = [&](vec2 c, int n, float R, int kind, std::initializer_list<int> open) {  // side i looks towards i * TAU / n
    std::vector<Edge> e;
    for (int i = 0; i < n; i++) {
      const float a = TAU * (i - .5f) / n;
      int k = kind;
      for (int o : open) if (o == i) k = OPEN;
      e.push_back({c + vec2{cosf(a), sinf(a)} * R, k});
    }
    return e;
  };
  auto text = [&](vec3 c, float w, float h, vec2 to, vec4 uv) {  // a slab with words on it, c its middle, looking `to`
    const vec3 r{to.y, 0, -to.x}, p = vec3{c.x, Y(c.y), c.z}, o{to.x, 0, to.y};
    m.st = S(0x8c8270, M_MONUMENT, .8f, 0, 0);
    const mat4 keep = m.X;
    m.X = m.X * mAt(p, atan2f(r.z, r.x));
    box({-w * .5f - .05f, -h * .5f - .05f, -.12f}, {w * .5f + .05f, h * .5f + .05f, 0});
    m.X = keep;
    m.st = S(0xffffff, M_SIGN, .8f, 0, 0);
    const vec3 a = p - r * (w * .5f) - vec3{0, h * .5f, 0} + o * .012f;
    m.quadUV(a, a + r * w, a + r * w + vec3{0, h, 0}, a + vec3{0, h, 0}, uv);
  };
  const float A8 = 2.613f, B8 = 3.136f;
  if (part < 2) {  // ---- the stairs ----
    const vec2 c = stairs(part);
    const int N = part ? 84 : 76;
    const float a0 = part ? 0 : PI, da = TAU / 16, rise = (TOP - DEEP) / N, R = part ? B8 : A8, ap = R * cosf(PI / 8), H = 2.6f;
    auto pt = [&](float a, float r) { return c + vec2{cosf(a), sinf(a)} * r; };
    const Finish step = stone(0xb4a992, 0, 0);
    for (int i = 0; i < N; i++) {
      const float a = a0 + da * i, b = a + da, y1 = TOP - rise * (i + 1), y0 = std::max(DEEP - .1f, y1 - .32f);
      const std::vector<vec2> q{pt(a, .16f), pt(b, .16f), pt(b, SHAFT - .02f), pt(a, SHAFT - .02f)};
      m.st = step;
      prism(q, y0, y1);
      sheet({{q[0].x, y0, q[0].y}, {q[1].x, y0, q[1].y}, {q[2].x, y0, q[2].y}, {q[3].x, y0, q[3].y}});
      solidPrism(q, y0, y1);
      if (i % 11 == 6) bulb({pt(b, SHAFT - .12f).x, y1 + 2.1f - DEEP, pt(b, SHAFT - .12f).y}, .8f, 6);
    }
    m.st = step, m.cyl({c.x, DEEP, c.y}, {c.x, TOP, c.y}, .18f, .18f, 10);
    solidRound({c.x, 0, c.y}, .18f, DEEP, TOP + .02f);
    m.st = iron(), m.cyl({c.x, TOP, c.y}, {c.x, TOP + 1, c.y}, .03f, .03f, 6), m.st = rock;
    for (int i = 0; i < 12; i++) {
      const vec2 p = pt(TAU * (i - .5f) / 12, SHAFT), q = pt(TAU * (i + .5f) / 12, SHAFT);
      const float mid = TAU * i / 12;
      m.st = rock, facing({p.x, Y(H), p.y}, {q.x, Y(H), q.y}, {q.x, TOP, q.y}, {p.x, TOP, p.y}, {-cosf(mid), 0, -sinf(mid)});
      solidTurned({pt(mid, SHAFT + .13f).x, 0, pt(mid, SHAFT + .13f).y}, .15f, .52f, mid, Y(H), TOP - .7f);
    }
    // the room at its foot, eight sides, one of them the way on
    auto e = round_(c, 8, R, FINE, {2});
    std::vector<vec2> p;
    for (size_t i = 0; i < e.size(); i++) {
      p.push_back(e[i].p);
      if (e[i].kind != OPEN) wall(e[i].p, e[(i + 1) % e.size()].p, c, FINE, H);
    }
    flat_(p, Y(0), true, gravel);
    solid({c.x - R, Y(-1), c.y - R}, {c.x + R, Y(0), c.y + R});
    m.st = roof;
    ringTo(c, SHAFT, Y(H), false, [&](float a) { const float t = fmodf(a + PI / 8 + TAU, TAU / 8) - PI / 8; return ap / cosf(t); });
    m.st = ashlar;
    const float w = part ? 1.2f : 1.f, z = c.y + ap;
    facing({c.x - w, Y(2.3f), z}, {c.x + w, Y(2.3f), z}, {c.x + w, Y(H), z}, {c.x - w, Y(H), z}, {0, 0, -1});
    return;
  }
  if (part == 2) {  // ---- the old quarry ----
    way({{26, 53 + A8 * cosf(PI / 8)}, {26, 74}, {40, 86}, {40, 104}}, 2, STONE);
    room({{{39, 104}, OPEN}, {{41, 104}, OPEN}, {{41, 106}, OPEN}, {{39, 106}, FINE}}, 2.3f);
    way({{41, 105}, {56, 105}, {56, 118}}, 2, STONE, 2.1f, 14);  // leads nowhere
    wall({55, 118}, {57, 118}, {56, 110}, STONE, 2.1f);
    way({{40, 106}, {40, 120}, {30, 130}, {30, 138.5f}}, 2, STONE);
    // a quarryman who had been a prisoner in a fortress carved it here from memory
    room({{{25.5f, 138.5f}, FINE}, {{29, 138.5f}, OPEN}, {{31, 138.5f}, FINE}, {{34.5f, 138.5f}, STONE}, {{34.5f, 146}, STONE}, {{25.5f, 146}, STONE}, {{25.5f, 144}, OPEN}, {{25.5f, 142}, STONE}}, 3.0f);
    m.st = stone(0xc4b698, .12f, 0);
    auto keepTower = [&](float x, float z, float w, float y0, float h) { box({x - w, Y(y0), z - w}, {x + w, Y(y0 + h), z + w}, 4); for (float a : {-1.f, 1.f}) for (float b : {-1.f, 1.f}) box({x + a * w * .7f - w * .25f, Y(y0 + h), z + b * w * .7f - w * .25f}, {x + a * w * .7f + w * .25f, Y(y0 + h + .07f), z + b * w * .7f + w * .25f}, 4); };
    box({26.6f, Y(0), 144.9f}, {33.4f, Y(.75f), 146}, 4 | 32), box({27, Y(.75f), 145.2f}, {33, Y(.95f), 146}, 4 | 32);
    for (int i = 0; i < 6; i++) keepTower(27.3f + i * 1.08f, 145.6f, .17f + .05f * (i % 2), .95f, .5f + .22f * (i % 3));
    for (int i = 0; i < 5; i++) box({27.4f + i * 1.08f, Y(.95f), 145.55f}, {28.3f + i * 1.08f, Y(1.22f), 145.75f}, 4);
    solid({26.6f, Y(0), 144.9f}, {33.4f, Y(1.6f), 146});
    bulb({30, 2.6f, 143.6f}, 1.5f, 9);
    way({{25.5f, 143}, {14, 143}, {9, 150}, {9, 157.93f - 3.732f}}, 2, STONE);
    {  // the quarrymen's footbath: ground water, so clear that one steps into it before one sees it
      const vec2 c{9, 157.93f};
      room(round_(c, 12, 3.864f, FINE, {9, 6}), 3.2f);
      m.st = ashlar;
      lathe({c.x, Y(0), c.y}, {{1.75f, 0}, {1.75f, .42f}, {1.45f, .42f}, {1.45f, .05f}}, 20);
      m.st = S(0x2a4a44, M_METAL, .05f, 0, .35f);
      std::vector<vec3> q;
      for (int i = 19; i >= 0; i--) q.push_back({c.x + cosf(TAU * i / 20) * 1.46f, Y(.28f), c.y + sinf(TAU * i / 20) * 1.46f});
      sheet(q);
      solidRound({c.x, 0, c.y}, 1.75f, Y(0), Y(.42f));
      bulb({c.x + 2.6f, 2.5f, c.y + 1.5f}, 1.2f, 9);
    }
    way({{9 - 3.732f, 157.93f}, {-6, 157.93f}, {-6, 148.5f}}, 2, STONE);
    // the hall before the ossuary
    room({{{-10, 141.5f}, FINE}, {{-7.2f, 141.5f}, OPEN}, {{-4.8f, 141.5f}, FINE}, {{-2, 141.5f}, FINE}, {{-2, 148.5f}, FINE}, {{-5, 148.5f}, OPEN}, {{-7, 148.5f}, FINE}, {{-10, 148.5f}, FINE}}, 3.0f);
    for (float x : {-7.75f, -4.25f}) {  // two black pillars with white lozenges
      m.st = S(0x18181a, M_PLAIN, .7f), box({x - .32f, Y(0), 141.5f}, {x + .32f, Y(2.42f), 141.86f}, 4 | 16);
      m.st = S(0xd8d2c2, M_PLAIN, .8f);
      for (int i = 0; i < 2; i++) sheet({{x, Y(.35f + i * 1.05f), 141.875f}, {x + .22f, Y(.85f + i * 1.05f), 141.875f}, {x, Y(1.35f + i * 1.05f), 141.875f}, {x - .22f, Y(.85f + i * 1.05f), 141.875f}});
      solid({x - .32f, Y(0), 141.5f}, {x + .32f, Y(2.42f), 141.86f});
    }
    text({-6, 2.66f, 141.64f}, 3.3f, .54f, {0, 1}, ParisSigns::halt);
    m.st = wood(0x5a4430);
    for (float x : {-9.6f, -2.4f}) box({x - .2f, Y(.38f), 143.4f}, {x + .2f, Y(.45f), 146.6f}), box({x - .16f, Y(0), 143.7f}, {x + .16f, Y(.38f), 143.8f}, 4), box({x - .16f, Y(0), 146.2f}, {x + .16f, Y(.38f), 146.3f}, 4), solid({x - .2f, Y(0), 143.4f}, {x + .2f, Y(.45f), 146.6f}, SF_WOOD);
    bulb({-6, 2.75f, 145.4f}, 1.6f, 9);
    // in the blind gallery: what the last quarryman left
    m.st = wood(0x4a3828), box({56.3f, Y(0), 116.2f}, {56.9f, Y(.42f), 117.2f}, 4), m.cyl({55.2f, Y(.03f), 116.4f}, {55.7f, Y(.05f), 117.3f}, .02f, .02f, 6);
    m.st = iron(0x3a3632), m.cyl({55.14f, Y(.03f), 116.6f}, {55.42f, Y(.03f), 116.3f}, .03f, .012f, 6), m.cyl({56.6f, Y(.42f), 116.7f}, {56.6f, Y(.66f), 116.7f}, .08f, .06f, 8);
    solid({56.3f, Y(0), 116.2f}, {56.9f, Y(.42f), 117.2f}, SF_WOOD);
    text({56, 1.35f, 117.98f}, 1.5f, .65f, {0, -1}, ParisSigns::tomb[2]);
    return;
  }
  // ---- the ossuary: six million Parisians, moved here from the churchyards between 1786 and 1860 ----
  const float H = 2.4f;
  way({{-6, 141.5f}, {-6, 128}, {-20, 120}, {-32, 120}}, 2.4f, BONES, H, 8);
  text({-4.78f, 1.0f, 134}, 1.05f, .46f, {-1, 0}, ParisSigns::tomb[0]), text({-26, 1.0f, 118.78f}, 1.05f, .46f, {0, 1}, ParisSigns::tomb[1]);
  room({{{-42, 114.5f}, BONES}, {{-38.2f, 114.5f}, OPEN}, {{-35.8f, 114.5f}, BONES}, {{-32, 114.5f}, BONES}, {{-32, 118.8f}, OPEN}, {{-32, 121.2f}, BONES}, {{-32, 125.5f}, BONES}, {{-42, 125.5f}, FINE}}, 3.1f, H);
  m.st = ashlar;  // an altar after an antique tomb, and two pillars that hold the roof
  for (vec2 q : {vec2{-38.6f, 118.6f}, vec2{-38.6f, 122.6f}}) box({q.x - .45f, Y(0), q.y - .45f}, {q.x + .45f, Y(3.1f), q.y + .45f}, 4 | 8), box({q.x - .58f, Y(2.8f), q.y - .58f}, {q.x + .58f, Y(3.1f), q.y + .58f}, 8), solid({q.x - .45f, Y(0), q.y - .45f}, {q.x + .45f, Y(3.1f), q.y + .45f});
  box({-41.8f, Y(0), 118.7f}, {-40.6f, Y(1.0f), 121.9f}, 4), box({-41.9f, Y(1.0f), 118.5f}, {-40.5f, Y(1.15f), 122.1f}), solid({-41.9f, Y(0), 118.5f}, {-40.5f, Y(1.15f), 122.1f});
  m.st = S(0xd8d0bc, M_PLAIN, .8f), box({-41.75f, Y(1.15f), 120.22f}, {-41.6f, Y(2.3f), 120.38f}), box({-41.75f, Y(1.8f), 119.9f}, {-41.6f, Y(1.96f), 120.7f});
  bulb({-36.2f, 2.8f, 120}, 1.5f, 9);
  way({{-37, 114.5f}, {-37, 106}, {-46, 98}, {-46, 89.16f + 4.478f}}, 2.4f, BONES, H, 8);
  text({-35.78f, 1.0f, 110}, 1.05f, .46f, {-1, 0}, ParisSigns::tomb[2]);
  {  // the lamp that used to burn here day and night, so that the air would move
    const vec2 c{-46, 89.16f};
    room(round_(c, 12, 4.636f, BONES, {3, 9}), 3.4f, H);
    m.st = ashlar;
    lathe({c.x, Y(0), c.y}, {{.75f, 0}, {.75f, .18f}, {.42f, .30f}, {.32f, .8f}, {.36f, 1.05f}, {.62f, 1.25f}, {.66f, 1.4f}, {.50f, 1.4f}, {.12f, 1.3f}, {0, 1.3f}}, 16);
    m.st = S(0xffb050, M_GLOW, .5f, .5f), m.ball({c.x, Y(1.46f), c.y}, {.10f, .18f, .10f}, 8, 6);
    lamp({c.x, Y(1.75f), c.y}, vec3{1.f, .58f, .22f} * 5.f, 11);
    solidRound({c.x, 0, c.y}, .7f, Y(0), Y(1.4f));
  }
  way({{-46, 89.16f - 4.478f}, {-46, 78}, {-39, 72}, {-39, 69.5f}}, 2.4f, BONES, H, 8);
  {  // the barrel: shin bones and skulls round the pillar that carries the vault
    const vec2 c{-39, 69.5f - 4.478f};
    room(round_(c, 12, 4.636f, BONES, {3, 9}), 2.9f, H);
    m.st = bones;
    lathe({c.x, Y(0), c.y}, {{.95f, 0}, {1.18f, .6f}, {1.25f, 1.25f}, {1.18f, 1.9f}, {.95f, 2.5f}}, 20);
    m.st = ashlar, lathe({c.x, Y(2.5f), c.y}, {{1.0f, 0}, {1.0f, .4f}}, 16);
    solidRound({c.x, 0, c.y}, 1.22f, Y(0), Y(2.9f));
    bulb({c.x + 2.8f, 2.5f, c.y + 1.2f}, 1.2f, 9), bulb({c.x - 2.8f, 2.5f, c.y - 1.2f}, 1.2f, 9);
  }
  way({{-39, 69.5f - 2 * 4.478f}, {-39, 53 + B8 * cosf(PI / 8)}}, 2.4f, FINE, 2.3f, 6);
}
