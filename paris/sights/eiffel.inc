// The Eiffel Tower, seen from below and from afar; there is no way up. The masses are iron girders with lattice faces between them (M_LATTICE). Its lights are our own.
void eiffel() {
  struct Lv { float h, out, in; };  // the four legs: distance of their outer and inner edge from the axis
  static const Lv T[] = {{0, 62.4f, 37.4f}, {14, 54.6f, 32.2f}, {28, 47.0f, 27.4f}, {42, 39.8f, 22.8f}, {57.6f, 32.8f, 18.4f}, {72, 28.6f, 15.6f}, {87, 24.8f, 13.0f}, {101, 21.6f, 10.8f}, {115.7f, 18.9f, 8.9f},
                         {129, 16.2f, 7.0f}, {143, 13.9f, 5.2f}, {158, 11.9f, 3.4f}, {174, 10.3f, 1.6f}, {188, 9.1f, 0}, {202, 8.1f, 0}, {216, 7.3f, 0}, {230, 6.6f, 0}, {244, 6.0f, 0}, {258, 5.4f, 0}, {272, 4.9f, 0}};
  const int N = sizeof T / sizeof *T;
  auto tone = [&](float h) { return CityKit::between(0x54402f, 0x8c7158, sat(h / 260)); };  // three browns, the darkest at the foot
  auto iron_ = [&](float h) { return S(tone(h), M_METAL, .62f, 0, .1f); };
  auto outAt = [&](float h) {
    int i = 0;
    while (i + 2 < N && T[i + 1].h < h) i++;
    return lerp(T[i].out, T[i + 1].out, (h - T[i].h) / (T[i + 1].h - T[i].h));
  };
  const float glow_ = .055f;
  // ---- the legs, and above 188 m the one shaft they become ----
  for (int i = 0; i + 1 < N; i++) {
    const Lv a = T[i], b = T[i + 1];
    const float h = (a.h + b.h) * .5f;
    const bool one = a.in <= 0;
    const int legs = one ? 1 : 4, cut = nr || i > 3 ? 1 : 1;
    for (int l = 0; l < legs; l++) {
      const float sx = l & 1 ? 1.f : -1.f, sz = l & 2 ? 1.f : -1.f;
      // corners of the leg at both heights, going round it with the outside on the right
      auto c = [&](const Lv &v, int q) {
        if (one) return vec3{q == 0 || q == 3 ? -v.out : v.out, v.h, q < 2 ? v.out : -v.out};
        const float x[2] = {v.in, v.out};
        const vec3 p[4] = {{sx * x[sx < 0], v.h, sz * x[sz > 0]}, {sx * x[sx > 0], v.h, sz * x[sz > 0]}, {sx * x[sx > 0], v.h, sz * x[sz < 0]}, {sx * x[sx < 0], v.h, sz * x[sz < 0]}};
        return p[q];
      };
      const float w = i < 4 ? 1.15f : i < 8 ? .85f : i < 13 ? .62f : .5f;
      for (int q = 0; q < 4; q++) {
        const vec3 A = c(a, q), B = c(a, (q + 1) % 4), C = c(b, (q + 1) % 4), D = c(b, q);
        m.st = lattice(0, i < 8 ? .036f : .045f, glow_), m.st.col = tone(h);
        for (int j = 0; j < cut; j++) panel(lerp(A, D, (float)j / cut), lerp(B, C, (float)j / cut), lerp(B, C, (j + 1.f) / cut), lerp(A, D, (j + 1.f) / cut), 0, i * 1.f, one ? 2 : 1, i + 1.f);
        m.st = iron_(h);
        m.cyl(A, D, w * .72f, w * .72f, 4, false);  // the girder at the corner
        if (nr && i < 3) m.cyl(lerp(A, D, .5f), lerp(B, C, .5f), .28f, .28f, 4, false);
        m.cyl(D, C, w * .42f, w * .42f, 4, false);
      }
      if (nr && !one && i == 0)  // two rails for the lift, and the stairs beside them
        for (float o : {.38f, .62f}) {
          m.st = iron_(20);
          const vec3 p = (c(a, 0) + c(a, 2)) * .5f, q = (c(T[4], 0) + c(T[4], 2)) * .5f, u = (c(a, 1) - c(a, 0)) * (o - .5f);
          m.cyl(p + u, q + u * .6f, .32f, .32f, 6, false);
        }
    }
  }
  // ---- what stands on the ground: a pier of masonry under each girder ----
  for (int l = 0; l < 4; l++) {
    const float sx = l & 1 ? 1.f : -1.f, sz = l & 2 ? 1.f : -1.f;
    const vec3 mid{sx * 49.9f, 0, sz * 49.9f};
    m.st = stone(0xb9ad98, .5f, .012f);
    block({mid.x - 13.6f, -2, mid.z - 13.6f}, {mid.x + 13.6f, .38f, mid.z + 13.6f});
    for (int q = 0; q < 4; q++) {
      const float x = mid.x + (q & 1 ? 9.4f : -9.4f), z = mid.z + (q & 2 ? 9.4f : -9.4f), lean = 1.4f;
      hip(x - 3.6f, z - 3.6f, x + 3.6f, z + 3.6f, .38f, 1.5f, 3.9f, stone(0xc8bda8, 0, .012f));
      solid({x - 3.2f, .38f, z - 3.2f}, {x + 3.2f, 4.2f, z + 3.2f});
      m.st = iron_(0);
      m.cyl({x + sx * lean * .2f, 3.2f, z + sz * lean * .2f}, {x - sx * lean, 7.4f, z - sz * lean}, 1.05f, .85f, 6, false);
      m.st = stone(0xb9ad98, .5f, .012f);
    }
    solid({mid.x - 9.2f, 4.2f, mid.z - 9.2f}, {mid.x + 9.2f, 26, mid.z + 9.2f}, SF_METAL);
    // the lift hall between the four piers, with its ticket windows
    m.st = S(tone(0), M_METAL, .5f, 0, .1f);
    block({mid.x - 5.4f, .38f, mid.z - 5.4f}, {mid.x + 5.4f, 4.4f, mid.z + 5.4f});
    m.st = S(0x3a4248, M_METAL, .15f, 0, .85f);
    for (int q = 0; q < 4; q++) {
      Turned t(*this, {mid.x, 0, mid.z}, q * PI / 2);
      box({-4.6f, 1.2f, 5.4f}, {4.6f, 3.4f, 5.46f}, 16);
      if (nr) for (int i = 0; i < 4; i++) m.st = S(tone(0), M_METAL, .5f, 0, .1f), box({-4.7f + i * 2.35f, 1.1f, 5.4f}, {-4.55f + i * 2.35f, 3.5f, 5.54f}, 16), m.st = S(0x3a4248, M_METAL, .15f, 0, .85f);
    }
  }
  // ---- the four great arches, and the girder over them ----
  for (int q = 0; q < 4; q++) {
    Turned t(*this, {0, 0, 0}, q * PI / 2);
    const int n = nr ? 28 : 18;
    auto rim = [&](float a, float r, float back) {
      const float x = cosf(a) * (35.0f + r), y = 12 + sinf(a) * (36.2f + r);
      return vec3{-x, y, outAt(y) - .9f - back};
    };
    for (int i = 0; i < n; i++) {
      const float a = PI * i / n, b = PI * (i + 1) / n;
      const float h = 12 + 36 * sinf((a + b) * .5f);
      m.st = lattice(0, .10f, glow_ * 1.2f), m.st.col = tone(h);
      for (float z : {0.f, 3.2f}) panel(rim(a, 0, z), rim(b, 0, z), rim(b, 3.6f, z), rim(a, 3.6f, z), i * 1.f, 0, i + 1.f, 1);
      m.st = iron_(h);
      m.quad(rim(a, 0, 3.6f), rim(b, 0, 3.6f), rim(b, 0, -.4f), rim(a, 0, -.4f));  // its lower edge
      m.quad(rim(a, 0, -.4f), rim(b, 0, -.4f), rim(b, .55f, -.4f), rim(a, .55f, -.4f)), m.quad(rim(a, 3.3f, -.3f), rim(b, 3.3f, -.3f), rim(b, 3.8f, -.3f), rim(a, 3.8f, -.3f));
    }
    m.st = lattice(0, .07f, glow_), m.st.col = tone(52);
    for (float z : {0.f, 5.f}) panel({-31.5f, 48.4f, outAt(48.4f) - z}, {31.5f, 48.4f, outAt(48.4f) - z}, {31.5f, 53.8f, outAt(53.8f) - z}, {-31.5f, 53.8f, outAt(53.8f) - z}, 0, 0, 11, 1);
  }
  // ---- the decks ----
  auto deck = [&](float y, float half, float hole, float face, float rise) {  // y: its floor; hole: half the opening in the middle; face: height of the band round it
    m.st = iron_(y);
    const float w = half - 1.6f;
    for (int q = 0; q < 4; q++) {
      Turned t(*this, {0, 0, 0}, q * PI / 2);
      box({-w, y - .7f, hole}, {q & 1 ? hole : w, y, w});
    }
    m.st = S(tone(y + 40), M_METAL, .6f, glow_ * .10f, .1f);
    mould({{-w, -w}, {w, -w}, {w, w}, {-w, w}}, {{-.6f, y - face}, {.3f, y - face * .82f}, {.5f, y - face * .3f}, {1.5f, y - .3f}, {1.6f, y + .1f}, {0, y + .12f}});
    for (int q = 0; q < 4; q++) {
      Turned t(*this, {0, 0, 0}, q * PI / 2);
      m.st = lattice(0, .16f, glow_ * .8f), m.st.col = tone(y);
      panel({-half, y, half - .1f}, {half, y, half - .1f}, {half, y + 1.25f, half - .1f}, {-half, y + 1.25f, half - .1f}, 0, 0, roundf(half * 2 / 1.25f), 1);
      if (rise <= 0) continue;
      m.st = iron_(y + 20);  // a gallery with a roof on slender posts
      box({-half + .3f, y + rise, half - 5}, {half - .3f, y + rise + .35f, half - .2f});
      const int n = (int)(half * 2 / (nr ? 3.4f : 7));
      for (int i = 0; i <= n; i++) { const float x = -half + .6f + (half * 2 - 1.2f) * i / n; box({x - .13f, y, half - .65f}, {x + .13f, y + rise, half - .39f}, 4 | 8); }
    }
  };
  deck(57.6f, 35.35f, 15, 3.9f, 4.4f);
  for (int q = 0; q < 4; q++) {  // pavilions on the first
    Turned t(*this, {0, 0, 0}, q * PI / 2);
    m.st = S(0x6b3a2a, M_METAL, .5f, 0, .1f);
    box({-13, 57.6f, 17.5f}, {13, 63.4f, 27}, 4);
    m.st = S(0x55636a, M_METAL, .12f, .0f, .9f);
    box({-12.4f, 58.4f, 17.3f}, {12.4f, 62.4f, 27.2f}, 4 | 8);
  }
  deck(115.7f, 20.5f, 4, 3.0f, 3.6f);
  m.st = iron_(120);
  box({-13.5f, 119.6f, -13.5f}, {13.5f, 120.4f, 13.5f});
  m.st = S(0x55636a, M_METAL, .12f, 0, .9f);
  box({-11, 115.7f, -11}, {11, 119.6f, 11}, 4 | 8);
  m.st = iron_(196);
  box({-10.4f, 195.6f, -10.4f}, {10.4f, 196.4f, 10.4f});
  // ---- the top: brackets, the closed gallery, the open one, the lantern and the aerials ----
  m.st = iron_(270);
  mould({{-4.9f, -4.9f}, {4.9f, -4.9f}, {4.9f, 4.9f}, {-4.9f, 4.9f}}, {{0, 268}, {.6f, 271}, {1.9f, 274}, {3.9f, 275.8f}, {3.9f, 276.4f}, {0, 276.4f}});
  m.st = S(0x5a676e, M_METAL, .12f, 0, .9f);
  box({-8.2f, 276.4f, -8.2f}, {8.2f, 279.2f, 8.2f}, 4);
  m.st = iron_(280);
  box({-8.7f, 279.2f, -8.7f}, {8.7f, 279.8f, 8.7f});
  if (nr) for (int i = 0; i < 4; i++) { Turned t(*this, {0, 0, 0}, i * PI / 2); for (int j = 0; j <= 6; j++) box({-8.2f + j * 2.73f - .1f, 276.4f, 8.2f}, {-8.2f + j * 2.73f + .1f, 279.2f, 8.35f}, 16); }
  m.st = lattice(0, .12f, glow_), m.st.col = tone(280);
  for (int q = 0; q < 4; q++) { Turned t(*this, {0, 0, 0}, q * PI / 2); panel({-7, 279.8f, 7}, {7, 279.8f, 7}, {7, 282.6f, 7}, {-7, 282.6f, 7}, 0, 0, 5, 1); }
  m.st = iron_(290);
  box({-3.4f, 279.8f, -3.4f}, {3.4f, 284.5f, 3.4f}, 4);
  for (int q = 0; q < 4; q++) {  // four bent girders carry the lantern
    const float x = q & 1 ? 1.f : -1.f, z = q & 2 ? 1.f : -1.f;
    vec3 last{x * 5.2f, 280, z * 5.2f};
    for (int i = 1; i <= 5; i++) { const float a = PI / 2 * i / 5; const vec3 p{x * 5.2f * cosf(a) + x * .9f, 280 + 12.5f * sinf(a), z * 5.2f * cosf(a) + z * .9f}; m.cyl(last, p, .30f, .30f, 5, false); last = p; }
  }
  lathe({0, 291.8f, 0}, {{2.3f, 0}, {2.5f, .6f}, {1.9f, .8f}, {1.9f, 3.4f}, {2.2f, 3.6f}, {1.7f, 5.2f}, {.8f, 6.4f}, {.7f, 8.2f}}, 10);
  m.st = S(0xffe8b8, M_GLOW, .4f, .10f);
  lathe({0, 292.8f, 0}, {{1.95f, 0}, {1.95f, 2.2f}}, 10);
  m.st = S(0x9aa0a4, M_METAL, .5f, 0, .2f);
  m.cyl({0, 300, 0}, {0, 311, 0}, .62f, .55f, 8, false), m.cyl({0, 311, 0}, {0, 319, 0}, .38f, .32f, 6), m.cyl({0, 319, 0}, {0, 324, 0}, .12f, .07f, 5);
  for (float y : {301.5f, 304.f, 306.5f, 309.f}) for (int q = 0; q < 4; q++) { Turned t(*this, {0, y, 0}, q * PI / 2); box({-.7f, 0, .75f}, {.7f, 1.9f, 1.0f}); }
  // ---- the square under it ----
  if (nr) {
    floor(-64, -64, 64, 64, S(0xb7aa92, M_SIDEWALK, .9f));
    for (int q = 0; q < 4; q++) { const float x = q & 1 ? 30.f : -30.f, z = q & 2 ? 30.f : -30.f; lamp({x, 9, z}, vec3{1, .62f, .28f} * 9, 48); }
  } else
    floor(-64, -64, 64, 64, S(0xb7aa92, M_SIDEWALK, .9f), .09f, 32);
}
