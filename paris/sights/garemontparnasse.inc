// The Gare Montparnasse of 1969, with the glass front of 1990 on Place Raoul Dautry: a flat arch of glass, bent inwards, between two blocks of ribbed concrete; behind it the low hall over the
// heads of the tracks, and on either side a white slab of eighteen floors, two hundred metres long, with the Jardin Atlantique between them. Part 0: the front; part 1: the hall; part 2: the
// flats along Rue du Commandant Mouchotte, on the left; part 3: the offices towards Boulevard de Vaugirard, on the right.
static constexpr float GM_C = 8, GM_G = 33, GM_W = 58, GM_T = 33, GM_D = 17.5f, GM_B = -5;  // the middle of the front, half the glass, half of it all; its height; the roof of the hall; foot of the walls
static Finish garemontparnasse_concrete(unsigned c = 0xc2bdb1, float flood = .012f) { return stone(c, .95f, flood); }
static Finish garemontparnasse_steel() { return S(0xd4d6d4, M_METAL, .45f, 0, .35f); }
// Floors of windows from the house shader on a wall that runs from 0 to L in the present frame, its face at z.
void garemontparnasse_floors(float x0, float x1, float z, float y0, float y1, int floors, float bay, vec3 col, int style, int seed) {
  const Facade &f = Facade::of(style);
  const int n = std::max(1, (int)roundf((x1 - x0) / bay)), most = (int)(64 / f.bay);
  for (int i = 0, k_ = 0; i < n; i += most, k_++) {
    const int e = std::min(n, i + most);
    const float a = lerp(x0, x1, (float)i / n), b = lerp(x0, x1, (float)e / n), u = (float)((seed * 7 + 3 + k_ * 29) * 64);
    m.st = CityKit::front(col, style, nr ? 0 : CityKit::AFAR, 15, 0, 64);
    m.quadUV({a, y0, z}, {b, y0, z}, {b, y1, z}, {a, y1, z}, {u + .0001f, .0001f, u + (e - i) * f.bay - .0001f, floors * f.F - .0001f});
  }
}
// Upright ribs before such a wall, n + 1 of them, w wide, `out` deep.
void garemontparnasse_ribs(float x0, float x1, float z, float y0, float y1, int n, float w, float out) {
  for (int i = 0; i <= n; i++) { const float x = clampf(lerp(x0, x1, (float)i / n), x0 + w * .5f, x1 - w * .5f); box({x - w * .5f, y0, z}, {x + w * .5f, y1, z + out}, 16 | 4 | 8); }
}
static float garemontparnasse_arch(float x) { return sqrtf(std::max(0.f, 77.f * 77 - x * x)) - 51.0f; }  // the edge of the great arch over x from its middle: 26 m in the crown, 18.6 m at its ends
static float garemontparnasse_bow(float x) { return -4.0f - 3.6f * (1 - x * x / (GM_G * GM_G)); }           // how far back the glass stands
void garemontparnasse_front() {
  const float B = GM_B, C = GM_C, G = GM_G, W = GM_W, T = GM_T, Zs = 1.6f, K = -22;
  const Finish wall = garemontparnasse_concrete(), pale = garemontparnasse_concrete(0xd0ccc1, .016f), steel = garemontparnasse_steel(), dark_ = S(0x2c3032, M_METAL, .5f, 0, .5f);
  const vec3 col = rgb(0xc2bdb1);
  Turned t(*this, {C, 0, 0});
  // ---- the glass: flat panes on a curve, uprights before every joint
  const int n = nr ? 20 : 10;
  auto rail = [&](vec2 a, vec2 b, float y, float h, float out) {  // a level bar before one pane
    const vec2 u = norm(b - a), o = vec2{-u.y, u.x} * out;
    m.quad({a.x + o.x, y, a.y + o.y}, {b.x + o.x, y, b.y + o.y}, {b.x + o.x, y + h, b.y + o.y}, {a.x + o.x, y + h, a.y + o.y});
    if (nr) m.quad({a.x + o.x, y + h, a.y + o.y}, {b.x + o.x, y + h, b.y + o.y}, {b.x, y + h, b.y}, {a.x, y + h, a.y}), m.quad({a.x, y, a.y}, {b.x, y, b.y}, {b.x + o.x, y, b.y + o.y}, {a.x + o.x, y, a.y + o.y});
  };
  for (int i = 0; i < n; i++) {
    const float x0 = -G + 2 * G * i / n, x1 = -G + 2 * G * (i + 1) / n, z0 = garemontparnasse_bow(x0), z1 = garemontparnasse_bow(x1), h0 = garemontparnasse_arch(x0), h1 = garemontparnasse_arch(x1);
    garenord_pane({{x0, 5.2f, z0}, {x1, 5.2f, z1}, {x1, h1, z1}, {x0, h0, z0}}, 0, true);
    m.st = S(0x3b3f40, M_MONUMENT, .86f, .55f, 0), m.quad({x0, B, z0}, {x1, B, z1}, {x1, 5.2f, z1}, {x0, 5.2f, z0});  // the doors, light behind them
    if (nr) g.X = m.X, g.st = S(0xa8bac4, M_PANE, .08f, 0, .10f), g.quad({x0, B, z0 + .06f}, {x1, B, z1 + .06f}, {x1, 5.2f, z1 + .06f}, {x0, 5.2f, z0 + .06f});
    const vec2 a{x0, z0}, b{x1, z1};
    m.st = steel;
    if (nr) {
      for (float y = 7.8f; y < std::min(h0, h1) - .8f; y += 2.6f) rail(a, b, y, .10f, .12f);
      rail(a, b, 5.0f, .5f, .2f), rail(a, b, 2.6f, .08f, .1f);
      const vec2 q = (a + b) * .5f;
      box({q.x - .04f, B, q.y}, {q.x + .04f, (h0 + h1) * .5f, q.y + .10f}, 16 | 4 | 8);
    } else for (float y : {5.0f, 11.8f, 18.0f}) rail(a, b, y, .55f, .15f);
    if (i) box({x0 - (nr ? .11f : .25f), B, z0}, {x0 + (nr ? .11f : .25f), h0, z0 + (nr ? .45f : .3f)}, 16 | 4 | 8);
  }
  // ---- the arch: its under side, a white band along its edge, the wall over it with two floors of offices
  for (int i = 0; i < n; i++) {
    const float x0 = -G + 2 * G * i / n, x1 = -G + 2 * G * (i + 1) / n, h0 = garemontparnasse_arch(x0), h1 = garemontparnasse_arch(x1);
    m.st = pale, m.quad({x0, h0, garemontparnasse_bow(x0)}, {x1, h1, garemontparnasse_bow(x1)}, {x1, h1, .5f}, {x0, h0, .5f});
    m.quad({x0, h0, .5f}, {x1, h1, .5f}, {x1, h1 + .9f, .5f}, {x0, h0 + .9f, .5f}), m.quad({x0, h0 + .9f, .5f}, {x1, h1 + .9f, .5f}, {x1, h1 + .9f, 0}, {x0, h0 + .9f, 0});
    m.st = wall, m.quad({x0, h0, 0}, {x1, h1, 0}, {x1, 27.4f, 0}, {x0, 27.4f, 0});
  }
  garemontparnasse_floors(-G, G, 0, 27.4f, 32.0f, 2, 3.3f, col, HS_SLAB, 11);
  m.st = pale, garemontparnasse_ribs(-G, G, 0, 27.4f, 32.0f, nr ? 20 : 10, nr ? .3f : .5f, .4f);
  box({-G, 27.1f, 0}, {G, 27.5f, .55f}, 16), box({-G, 32.0f, K + .5f}, {G, T, .6f}, 16 | 8);
  // ---- the two blocks beside it
  for (float e : {-1.f, 1.f}) {
    const float x0 = e > 0 ? G : -W, x1 = e > 0 ? W : -G;
    m.st = wall, box({x0, B, K}, {x1, T, Zs}, 32 | 16 | 4 | 8);
    garemontparnasse_floors(x0, x1, Zs, 5.6f, 31.6f, 9, 3.125f, col, HS_SLAB, e > 0 ? 21 : 23);
    m.st = pale, garemontparnasse_ribs(x0, x1, Zs, 5.6f, 31.6f, 8, nr ? .55f : .7f, .75f);
    if (nr) for (int f = 1; f < 9; f++) box({x0, 5.6f + f * 26.f / 9 - .14f, Zs}, {x1, 5.6f + f * 26.f / 9 + .14f, Zs + .22f}, 16 | 1 | 2);
    box({x0, 31.6f, Zs - .5f}, {x1, T, Zs + .9f}, 16), box({x0, 5.0f, Zs - .5f}, {x1, 5.65f, Zs + .9f}, 16);
    m.st = S(0x3c3934, M_MONUMENT, .86f, .7f, 0), m.quad({x0, B, Zs - .4f}, {x1, B, Zs - .4f}, {x1, 5, Zs - .4f}, {x0, 5, Zs - .4f});  // shops
    if (nr) g.st = S(0x2a2c2c, M_PANE, .1f, 0, .1f), g.quad({x0, B, Zs - .3f}, {x1, B, Zs - .3f}, {x1, 5, Zs - .3f}, {x0, 5, Zs - .3f});
    m.st = wall, garemontparnasse_ribs(x0, x1, Zs - .4f, B, 5.0f, 4, .9f, 1.0f);
    if (nr) m.st = dark_, garemontparnasse_ribs(x0, x1, Zs - .4f, B, 5.0f, 16, .10f, .14f), box({x0, 3.5f, Zs - .4f}, {x1, 3.65f, Zs - .2f}, 16);
    // machines on the roof
    m.st = S(0xa9a69c, M_METAL, .6f, 0, .1f), box({(x0 + x1) * .5f - 6, T - 1, -15}, {(x0 + x1) * .5f + 6, T + 3.0f, -7}, 4);
  }
  m.st = S(0x8b8a84, M_ROOF, .95f), m.quad({-W, T - .4f, Zs}, {W, T - .4f, Zs}, {W, T - .4f, K}, {-W, T - .4f, K});
  {  // its back, over the roof of the hall
    Turned q(*this, {0, 0, 0}, PI);
    m.st = wall, m.quad({-W, 10, -K}, {W, 10, -K}, {W, 20.6f, -K}, {-W, 20.6f, -K}), garemontparnasse_floors(-W, W, -K, 20.6f, 32, 4, 3.125f, col, HS_SLAB, 31);
    m.st = pale, box({-W, 32, -K - .5f}, {W, T, -K + .3f}, 16);
  }
  // ---- the canopy over the doors
  m.st = steel, box({-G + 1, 4.55f, -4.2f}, {G - 1, 5.0f, 4.0f}, 16);
  if (nr) {
    for (int i = 0; i < 7; i++) {
      const float x = -G + 3 + i * (2 * G - 6) / 6, y = ground(C + x, 3) - .3f;
      m.st = steel, m.cyl({x, y, 3.0f}, {x, 4.6f, 3.0f}, .16f, .16f, 10, false);
      m.st = S(0xfff0d0, M_MONUMENT, .86f, .5f, 0), box({x + 1.5f, 4.51f, 1.0f}, {x + 3.5f, 4.55f, 1.5f}, 8 | 1 | 2 | 16 | 32);
      solidRound({C + x, 0, 3.0f}, .2f, y - 1, 4.6f, SF_METAL, true);
    }
  }
  solid({C - G + 1, 4.55f, -4}, {C + G - 1, 5.0f, 4.0f}, SF_METAL);
  solid({C - W, B, K}, {C - G, T, Zs + .6f}), solid({C + G, B, K}, {C + W, T, Zs + .6f}), solid({C - G, B, K}, {C + G, T, -7.4f});
  static const float X[7] = {0, 9, 15, 20, 25, 29, 33};
  for (int i = 0; i < 6; i++) for (float e : {-1.f, 1.f}) solid({C + (e > 0 ? X[i] : -X[i + 1]), B, -8}, {C + (e > 0 ? X[i + 1] : -X[i]), T, garemontparnasse_bow(X[i + 1]) + .45f});  // along the bent glass
  solid({C - G, 18, -8}, {C + G, T, 0});
  lamp({C, 4.2f, 1}, vec3{1, .84f, .60f} * 6, 26), lamp({C - 22, 4.2f, 1}, vec3{1, .84f, .60f} * 4, 18), lamp({C + 22, 4.2f, 1}, vec3{1, .84f, .60f} * 4, 18);
}
// The hall behind the front: three floors of concrete and glass round the heads of the tracks.
void garemontparnasse_hall() {
  const float B = GM_B, T = GM_D;
  const std::vector<vec2> p{{-50, -4}, {66, -4}, {82, -10}, {82, -104}, {-76, -104}, {-76, -25}};  // from left to right as seen from outside
  const Finish wall = garemontparnasse_concrete(0xbab5a9, .010f), pale = garemontparnasse_concrete(0xcbc7bc, .012f);
  const vec3 col = rgb(0xbab5a9);
  for (int i = 1; i < 6; i++) {
    const vec2 a = p[i], b = p[(i + 1) % 6], u = norm(b - a);
    const float L = len(b - a);
    Turned t(*this, {a.x, 0, a.y}, atan2f(u.y, u.x));
    m.st = wall, m.quad({0, B - 2, 0}, {L, B - 2, 0}, {L, 8.6f, 0}, {0, 8.6f, 0});
    garemontparnasse_floors(0, L, 0, 8.6f, 16.4f, 3, 3.1f, col, HS_SLAB, 40 + i);
    m.st = pale, box({0, 16.2f, -.4f}, {L, T, .5f}, 16), box({0, 8.0f, 0}, {L, 8.7f, .5f}, 16);
    if (nr) garemontparnasse_ribs(0, L, 0, 8.6f, 16.4f, std::max(1, (int)roundf(L / 6.2f)), .45f, .4f);
    // the lower part: dark glass between broad piers
    const int k_ = std::max(1, (int)roundf(L / (nr ? 7.8f : 15.6f)));
    for (int j = 0; j < k_; j++) {
      const float x0 = L * j / k_ + 1.0f, x1 = L * (j + 1) / k_ - 1.0f;
      m.st = S(0x2c3134, M_MONUMENT, .86f, j % 3 ? .35f : .02f, 0), m.quad({x0, B, .15f}, {x1, B, .15f}, {x1, 7.2f, .15f}, {x0, 7.2f, .15f});
      if (nr) { m.st = S(0x4a4e50, M_METAL, .5f, 0, .5f); for (float q : {.25f, .5f, .75f}) garenord_bar({lerp(x0, x1, q), B}, {lerp(x0, x1, q), 7.2f}, .10f, .15f, .25f); garenord_bar({x0, 5.6f}, {x1, 5.6f}, .12f, .15f, .27f); }
    }
  }
  m.st = S(0x8f8d86, M_ROOF, .95f);
  auto lay = [&](const std::vector<vec2> &q) { std::vector<vec3> t; for (vec2 v : q) t.push_back({v.x, T - .5f, v.y}); sheet(t); };
  lay({{-50, -10}, {82, -10}, {82, -104}, {-76, -104}, {-76, -25}}), lay({{-50, -4}, {-50, -10}, {-76, -25}}), lay({{66, -4}, {82, -10}, {66, -10}});  // it must not show through the glass, which stands back in the middle
  // skylights over the platforms, a few machines
  m.st = garenord_glazing();
  for (int i = 0; i < 5; i++) { const float x = -58 + i * 28.f; gable(x, -96, x + 16, -34, T - .5f, 2.6f, false, garemontparnasse_steel()); }
  if (nr) { m.st = garemontparnasse_steel(); for (int i = 0; i < 5; i++) for (int j = 0; j <= 10; j++) for (float e : {-1.f, 1.f}) { const float c = -50 + i * 28.f, z = -95.8f + j * 6.16f; m.cyl({c + e * 8, T - .45f, z}, {c, T + 2.15f, z}, .07f, .07f, 4, false); } }
  solidPrism({{-50, -8.5f}, {82, -10}, {82, -104}, {-76, -104}, {-76, -25}}, B - 2, T), solidPrism({{-76, -25}, {-50, -4}, {-50, -10}}, B - 2, T), solidPrism({{66, -4}, {82, -10}, {66, -10}}, B - 2, T);
}
// One of the two long slabs: x0 to x1, z0 to z1. flats: with its floors drawn as white lines and wide panes; else upright ribs from top to bottom.
void garemontparnasse_slab(float x0, float x1, float z0, float z1, bool flats) {
  const float B = GM_B, T = 54, Y = flats ? 9.0f : 8.0f, H = 52.4f;  // the ground rises by 4 m along it
  const int N = flats ? 16 : 14;
  const vec3 col = rgb(flats ? 0xdedbd2 : 0xd0cdc4);
  const Finish wall = garemontparnasse_concrete(0xd2cec4, .008f), white = garemontparnasse_concrete(0xe4e1d9, .008f), base_ = S(0x34383a, M_MONUMENT, .86f, .14f, 0);
  const float D = x1 - x0, L = z1 - z0;
  for (int f = 0; f < 4; f++) {  // its left and right, then the two ends
    const bool side = f < 2;
    Turned t(*this, f == 0 ? vec3{x0, 0, z0} : f == 1 ? vec3{x1, 0, z1} : f == 2 ? vec3{x0, 0, z1} : vec3{x1, 0, z0}, f == 0 ? PI / 2 : f == 1 ? -PI / 2 : f == 2 ? 0 : PI);
    const float l = side ? L : D;
    if (side) garemontparnasse_floors(0, l, 0, Y, H, N, flats ? 3.2f : 2.5f, col, flats ? HS_SLAB : HS_TOWER, 50 + f + (flats ? 0 : 10));
    else {  // bare ends with one upright strip of windows
      const float a = D * .5f - 1.6f, b = D * .5f + 1.6f;
      m.st = wall, m.quad({0, B, 0}, {a, B, 0}, {a, H, 0}, {0, H, 0}), m.quad({b, B, 0}, {D, B, 0}, {D, H, 0}, {b, H, 0}), m.quad({a, B, 0}, {b, B, 0}, {b, Y, 0}, {a, Y, 0});
      garemontparnasse_floors(a, b, 0, Y, H, N, 3.2f, col, HS_SLAB, 80 + f + (flats ? 0 : 10));
      if (nr) { m.st = white; for (float x : {a, b}) box({x - .2f, Y, 0}, {x + .2f, H, .3f}, 16 | 4 | 8); }
    }
    m.st = white;
    if (side) {
      if (flats) {
        if (nr) for (int i = 0; i <= N; i++) { const float y = Y + (H - Y) * i / N; box({0, y - .13f, 0}, {l, y + .13f, .45f}, 16); }
        else for (int i = 0; i <= N; i++) { const float y = Y + (H - Y) * i / N; box({0, y - .2f, 0}, {l, y + .2f, .4f}, 16 | 1 | 2); }
        garemontparnasse_ribs(0, l, 0, Y, H, nr ? 32 : 16, nr ? .28f : .5f, .5f);
      } else {
        garemontparnasse_ribs(0, l, 0, Y, H, nr ? 80 : 20, nr ? .32f : .5f, .55f);
        if (nr) for (int i = 0; i <= N; i += 7) { const float y = Y + (H - Y) * i / N; box({0, y - .2f, 0}, {l, y + .2f, .7f}, 16); }
      }
      // the ground floor stands back between pillars
      m.st = base_, m.quad({0, B, .02f}, {l, B, .02f}, {l, Y - .3f, .02f}, {0, Y - .3f, .02f});
      m.st = white, garemontparnasse_ribs(0, l, 0, B, Y, nr ? 32 : 16, .8f, .7f), box({0, Y - .6f, 0}, {l, Y + .1f, .8f}, 16);
      if (nr) { m.st = S(0x4a4e50, M_METAL, .5f, 0, .5f), garemontparnasse_ribs(0, l, .02f, B, Y - .6f, 96, .09f, .12f); }
    }
    m.st = white, box({-.3f, H, -.3f}, {l + .3f, T, .5f}, 16);
  }
  m.st = S(0x94928b, M_ROOF, .95f), m.quad({x0, T - .7f, z1}, {x1, T - .7f, z1}, {x1, T - .7f, z0}, {x0, T - .7f, z0});
  m.st = wall;
  for (int i = 0; i < 4; i++) { const float z = lerp(z0, z1, (i + .5f) / 4); box({x0 + 4.5f, T - 1, z - 5}, {x1 - 4.5f, T + 3.2f, z + 5}, 4); }  // lift houses
  solid({x0 - .6f, B, z0 - .3f}, {x1 + .6f, T, z1 + .3f});
}
// Lawns between low hedges along the foot of a slab, n of them from z0 to z1.
void garemontparnasse_beds(float x0, float x1, float z0, float z1, int n) {
  const Finish yew = S(0x3b5030, M_LEAF, .9f, 0, 1), grass = S(0x5c6f35, M_GRASS, .95f), kerb = S(0x9d998e, M_SIDEWALK, .9f);
  const float P = (z1 - z0) / n, W = .45f, H = .95f;
  auto up = [&](vec2 q, float y) { return vec3{q.x, ground(q.x, q.y) + y, q.y}; };
  for (int i = 0; i < n; i++) {
    const float a = z0 + P * i + 3.5f, b = z0 + P * (i + 1) - 3.5f;
    floor(x0, a, x1, b, grass, .07f, nr ? 6 : 15);
    if (!nr) continue;
    floor(x0 - .3f, a - .3f, x1 + .3f, a, kerb, .1f, 8), floor(x0 - .3f, b, x1 + .3f, b + .3f, kerb, .1f, 8);
    const vec2 c[4] = {{x0 + .8f, a + .8f}, {x0 + .8f, b - .8f}, {x1 - .8f, b - .8f}, {x1 - .8f, a + .8f}};
    for (int j = 0; j < 4; j += 2) {  // along the two long sides, open at the ends
      const vec2 p = c[j], q = c[j + 1], u = norm(q - p), k_{-u.y * W, u.x * W};
      const int m_ = 6;
      m.st = yew;
      for (int e = 0; e < m_; e++) {
        const vec2 s_ = p + (q - p) * ((float)e / m_), t = p + (q - p) * ((e + 1.f) / m_);
        m.quad(up(s_ + k_, -.3f), up(t + k_, -.3f), up(t + k_, H), up(s_ + k_, H)), m.quad(up(t - k_, -.3f), up(s_ - k_, -.3f), up(s_ - k_, H), up(t - k_, H)), m.quad(up(s_ + k_, H), up(t + k_, H), up(t - k_, H), up(s_ - k_, H));
        const vec2 h = (s_ + t) * .5f;
        const float g_ = ground(h.x, h.y);
        solidTurned({h.x, 0, h.y}, len(t - s_) * .5f, W, atan2f(u.y, u.x), g_ - 1, g_ + H, SF_CONCRETE, true);
      }
      m.quad(up(p - k_, -.3f), up(p + k_, -.3f), up(p + k_, H), up(p - k_, H)), m.quad(up(q + k_, -.3f), up(q - k_, -.3f), up(q - k_, H), up(q + k_, H));
    }
  }
}
// Place Raoul Dautry: darker bands in its paving, shrubs in round tubs, lamps.
void garemontparnasse_square() {
  if (!nr) return;
  const Finish band = S(0x6a665e, M_SIDEWALK, .9f);
  for (int i = 0; i < 3; i++) floor(-24.35f + i * 16.f, 6, -23.65f + i * 16, 74, band, .10f, 3);
  for (int i = 0; i < 5; i++) floor(-26, 8 + i * 12.f, 10, 8.7f + i * 12, band, .11f, 3);
  Rng r(5);
  for (vec2 q : {vec2{-24, 20}, vec2{-8, 20}, vec2{8, 20}, vec2{-24, 44}, vec2{-8, 44}, vec2{8, 44}}) {
    const float y = ground(q.x, q.y);
    m.st = stone(0xaaa498, 0, 0), lathe({q.x, y, q.y}, {{1.5f, -.6f}, {1.5f, .1f}, {1.9f, .55f}, {1.9f, .72f}, {1.7f, .73f}, {1.6f, .55f}}, 14);
    m.st = S(0x3c4c26, M_CLOTH, .95f), m.ball({q.x, y + .6f, q.y}, {1.6f, r.r(.7f, 1.0f), 1.6f}, 11, 6);
    solidRound({q.x, 0, q.y}, 1.85f, y - 1, y + .75f);
  }
  for (vec2 q : {vec2{-36, 14}, vec2{0, 32}, vec2{-36, 56}, vec2{44, 12}}) {
    const float y = ground(q.x, q.y);
    m.st = S(0x4a4e50, M_METAL, .5f, 0, .5f), m.cyl({q.x, y - .3f, q.y}, {q.x, y + 8.4f, q.y}, .13f, .08f, 8, false), box({q.x - 1.1f, y + 8.35f, q.y - .12f}, {q.x + 1.1f, y + 8.5f, q.y + .12f});
    m.st = S(0xffe8c4, M_GLOW, .4f, .25f);
    for (float e : {-1.f, 1.f}) m.ball({q.x + e * 1.0f, y + 8.25f, q.y}, {.34f, .16f, .34f}, 9, 5);
    solidRound({q.x, 0, q.y}, .2f, y - 1, y + 8, SF_METAL, true);
  }
  lamp({0, 6.5f, 32}, vec3{1, .82f, .56f} * 7, 26), lamp({-36, 7, 56}, vec3{1, .82f, .56f} * 6, 22), lamp({-36, 7.4f, 14}, vec3{1, .82f, .56f} * 5, 20);
}
void garemontparnasse() {
  if (part == 0) garemontparnasse_front(), garemontparnasse_square();
  if (part == 1) garemontparnasse_hall();
  if (part == 2) garemontparnasse_slab(-94, -76, -262, -62, true), garemontparnasse_beds(-117, -103, -258, -72, 5);
  if (part == 3) garemontparnasse_slab(82, 98, -258, -58, false), garemontparnasse_beds(106, 119, -250, -114, 4);
}
