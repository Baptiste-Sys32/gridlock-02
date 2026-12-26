// The Place de la Concorde: the obelisk of Luxor in the middle, the two fountains, and round the square the eight cities of France on their stone lodges, balustrades and the
// columns with ships' prows that carry the lamps. The roads run past on the left; everything here stands on the paved islands.
static Finish concorde_green() { return S(0x2f4c3e, M_METAL, .5f, .003f, .22f); }
static Finish concorde_gold(float flood = .012f) { return S(vec3{.93f, .70f, .27f}, M_METAL, .34f, flood, .62f); }
void concorde_obelisk() {
  const Finish granite = carved(0xc6aa9b, .042f), base_ = stone(0xb9aaa0, 0, .028f), step = stone(0xaaa298, .5f, .010f);
  // the pedestal: two steps, a plinth, the die with its gilded drawings, a cornice, and the block on which the shaft stands
  m.st = step;
  block({-4.0f, -1, -4.0f}, {4.0f, .32f, 4.0f}), block({-3.3f, .32f, -3.3f}, {3.3f, .66f, 3.3f});
  m.st = base_;
  block({-2.6f, .66f, -2.6f}, {2.6f, 1.9f, 2.6f}, 4 | 8);
  mould(Site::box(-2.6f, -2.6f, 2.6f, 2.6f), {{0, 1.9f}, {-.12f, 2.05f}, {-.5f, 2.3f}, {-.6f, 2.35f}});
  box({-2.0f, 2.3f, -2.0f}, {2.0f, 6.3f, 2.0f}, 4), solid({-2.1f, 1.9f, -2.1f}, {2.1f, 9.2f, 2.1f});
  cornice(Site::box(-2.0f, -2.0f, 2.0f, 2.0f), 7.0f, .55f, .9f);
  box({-2.0f, 6.3f, -2.0f}, {2.0f, 7.02f, 2.0f}, 4);
  box({-1.62f, 7.0f, -1.62f}, {1.62f, 9.2f, 1.62f}, 4);
  // the shaft
  const float y0 = 9.2f, y1 = 29.8f, y2 = 33.37f, a = 1.21f, b = .80f;
  m.st = granite;
  for (int q = 0; q < 4; q++) {
    Turned t(*this, {0, 0, 0}, q * PI / 2);
    m.st = granite;
    sheet({{-a, y0, a}, {a, y0, a}, {b, y1, b}, {-b, y1, b}});
    m.st = concorde_gold(.05f);
    sheet({{-b - .03f, y1, b + .03f}, {b + .03f, y1, b + .03f}, {0, y2, 0}});
    if (!nr) continue;
    m.st = concorde_gold(.05f);
    m.quad({-b - .03f, y1 - .12f, b + .03f}, {b + .03f, y1 - .12f, b + .03f}, {b + .03f, y1, b + .03f}, {-b - .03f, y1, b + .03f});
    auto on = [&](float u, float y) { const float w = lerp(a, b, (y - y0) / (y1 - y0)); return vec3{u * w, y, w + .025f}; };  // a place on the face, u from -1 to 1
    auto mark = [&](float u0, float v0, float u1, float v1) { m.quad(on(u0, v0), on(u1, v0), on(u1, v1), on(u0, v1)); };
    m.st = carved(0x957b6e, .018f);  // three columns of signs cut into each side
    for (float u : {-.32f, .32f, -.93f, .93f}) mark(u - .012f, y0 + .5f, u + .012f, y1 - 1.6f);
    Rng r(31 + q);
    for (int c = -1; c <= 1; c++)
      for (float y = y1 - 1.9f; y > y0 + .7f;) {
        const float u = c * .625f, h = r.r(.30f, .62f), w = .20f;
        switch (r.i(6)) {
          case 0: mark(u - w, y - h, u + w, y - h * .72f), mark(u - w * .4f, y - h * .7f, u + w * .2f, y); break;                                         // somebody seated
          case 1: mark(u - w, y - h, u - w * .5f, y), mark(u + w * .5f, y - h, u + w, y), mark(u - w * .25f, y - h, u + w * .25f, y - h * .4f); break;  // reeds
          case 2: for (int i = 0; i < 3; i++) mark(u - w, y - h * (.2f + i * .33f), u + w, y - h * (.05f + i * .33f)); break;                          // water
          case 3: mark(u - w, y - h * .6f, u + w * .5f, y - h * .2f), mark(u + w * .3f, y - h * .35f, u + w, y), mark(u - w * .1f, y - h, u + w * .1f, y - h * .6f); break;  // a bird
          case 4: mark(u - w * .8f, y - h, u + w * .8f, y - h * .8f), mark(u - w * .8f, y - h * .2f, u + w * .8f, y), mark(u - w * .8f, y - h * .8f, u - w * .5f, y - h * .2f), mark(u + w * .5f, y - h * .8f, u + w * .8f, y - h * .2f); break;  // the ring round a name
          default: mark(u - w * .5f, y - h * .55f, u + w * .5f, y), mark(u - w * .12f, y - h, u + w * .12f, y - h * .55f), mark(u - w * .9f, y - h, u + w * .9f, y - h * .85f); break;
        }
        y -= h + .16f;
      }
    // on two sides of the pedestal how it was taken down and put up here, on the others lines of writing
    m.st = concorde_gold();
    const float f = 2.035f;
    auto line = [&](float x0, float v0, float x1, float v1, float w) { const vec2 d = norm(vec2{x1 - x0, v1 - v0}), n{-d.y * w, d.x * w}; m.quad({x0 - n.x, v0 - n.y, f}, {x1 - n.x, v1 - n.y, f}, {x1 + n.x, v1 + n.y, f}, {x0 + n.x, v0 + n.y, f}); };
    for (float s_ : {-1.f, 1.f}) line(s_ * 1.8f, 2.6f, s_ * 1.8f, 6.0f, .02f);
    line(-1.8f, 2.6f, 1.8f, 2.6f, .02f), line(-1.8f, 6.0f, 1.8f, 6.0f, .02f);
    if (q & 1)
      for (int i = 0; i < 8; i++) {
        const float w = i == 7 ? .6f : 1.45f - (i % 3) * .14f;
        for (float x = -w; x < w - .05f;) { const float e = std::min(w, x + r.r(.16f, .42f)); line(x, 5.6f - i * .36f, e, 5.6f - i * .36f, .055f), x = e + .08f; }
      }
    else {
      line(-1.5f, 3.0f, 1.5f, 3.0f, .03f), line(-1.2f, 3.05f, .35f, 5.2f, .10f), line(.6f, 3.0f, .95f, 5.6f, .035f), line(.95f, 5.6f, 1.45f, 3.0f, .012f), line(.95f, 5.6f, .3f, 5.1f, .012f), line(.95f, 5.6f, -.4f, 4.2f, .012f);
      for (int i = 0; i < 6; i++) line(-1.4f + i * .52f, 3.0f, -1.2f + i * .52f, 3.35f, .02f);
    }
  }
  if (nr) {  // the railing round it, with gilded points
    const float R = 6.4f;
    for (int q = 0; q < 4; q++) {
      Turned t(*this, {0, 0, 0}, q * PI / 2);
      m.st = concorde_green();
      box({-R, .16f, R - .03f}, {R, .24f, R + .03f}), box({-R, 1.0f, R - .03f}, {R, 1.07f, R + .03f});
      for (int i = 0; i <= 32; i++) {
        const float x = -R + i * R / 16;
        if (i % 8 == 0) {
          m.st = concorde_green();
          box({x - .09f, -.4f, R - .09f}, {x + .09f, 1.3f, R + .09f}, 4), m.st = concorde_gold(), m.ball({x, 1.42f, R}, {.12f, .14f, .12f}, 7, 5);
          continue;
        }
        m.st = concorde_green(), m.cyl({x, .1f, R}, {x, 1.2f, R}, .022f, .022f, 4, false);
        m.st = concorde_gold(), m.cyl({x, 1.2f, R}, {x, 1.38f, R}, .045f, .005f, 4, false);
      }
    }
    for (float s_ : {-1.f, 1.f}) solid({-R - .06f, -.5f, s_ * R - .06f}, {R + .06f, 1.3f, s_ * R + .06f}, SF_METAL, true), solid({s_ * R - .06f, -.5f, -R}, {s_ * R + .06f, 1.3f, R}, SF_METAL, true);
  }
}
// One fountain, 9 m high: rivers or seas seated round its foot, a great bowl, children under a smaller one, and six sea people in the basin with fish that spout.
void concorde_fountain(float z, int kind) {
  const float y = ground(0, z);
  const vec3 c{0, y, z};
  const int seg = 36;
  if (!nr) {  // from afar: basin, foot, two bowls, dark figures, white water
    m.st = stone(0xcfc6b6, 0, .012f), lathe(c, {{8.5f, -.8f}, {8.4f, .92f}, {7.7f, .92f}, {7.6f, 0}}, 14);
    m.st = concorde_green();
    lathe(c, {{3.0f, -.3f}, {2.7f, 1.6f}, {2.2f, 2.9f}, {1.0f, 3.4f}, {1.2f, 4.0f}, {3.6f, 4.8f}}, 10), lathe(c, {{3.6f, 5.1f}, {.75f, 4.9f}, {.7f, 6.7f}, {1.8f, 7.1f}, {.5f, 8.0f}, {.45f, 8.6f}, {0, 9.0f}}, 8);
    for (int i = 0; i < 6; i++) { const float a = TAU * (i + .75f) / 6; m.cyl(c + vec3{cosf(a) * 5.5f, -.3f, sinf(a) * 5.5f}, c + vec3{cosf(a) * 5.5f, 2.0f, sinf(a) * 5.5f}, .5f, .2f, 4); }
    m.st = concorde_gold(.016f), lathe(c, {{3.6f, 4.75f}, {3.75f, 5.1f}, {3.3f, 5.12f}}, 10), lathe(c, {{1.8f, 6.95f}, {1.9f, 7.25f}}, 8);
    m.st = S(0xdfeaf0, M_PLAIN, .4f, .010f);
    for (int i = 0; i < 20; i++) { const float a = TAU * i / 20; m.cyl(c + vec3{cosf(a) * 4.45f, .1f, sinf(a) * 4.45f}, c + vec3{cosf(a) * 3.7f, 5.0f, sinf(a) * 3.7f}, .17f, .07f, 3, false); }
    for (int i = 0; i < 8; i++) { const float a = TAU * i / 8; m.cyl(c + vec3{cosf(a) * 2.4f, 4.95f, sinf(a) * 2.4f}, c + vec3{cosf(a) * 1.9f, 7.1f, sinf(a) * 1.9f}, .09f, .05f, 3, false); }
    return;
  }
  const Finish green = concorde_green(), dim = S(0x35523f, M_METAL, .55f, .004f, .15f), wet = S(0xdfeaf0, M_PLAIN, .30f, .010f), gilt = concorde_gold(.016f);
  m.st = stone(0xcfc6b6, 0, .012f);
  lathe(c, {{8.55f, -.8f}, {8.55f, .22f}, {8.35f, .30f}, {8.28f, .62f}, {8.5f, .72f}, {8.5f, .92f}, {7.75f, .92f}, {7.75f, .72f}, {7.62f, .6f}, {7.62f, 0}}, seg);
  if (nr)
    for (int i = 0; i < 18; i++) {
      const float a = TAU * (i + .5f) / 18;
      solidTurned({cosf(a) * 8.12f, 0, z + sinf(a) * 8.12f}, 1.46f, .40f, a + PI / 2, y - .8f, y + .92f);
    }
  solidRound(c, 3.0f, y - .5f, y + 5.2f, SF_METAL);
  auto L = [&](std::vector<vec2> p) { lathe(c, p, 24); };
  m.st = green;
  L({{3.0f, -.3f}, {3.0f, .55f}, {2.7f, .75f}, {2.6f, 1.25f}, {2.75f, 1.35f}, {2.75f, 1.6f}, {1.5f, 1.65f}});
  L({{1.0f, 1.6f}, {.92f, 3.6f}, {1.25f, 4.0f}, {2.2f, 4.25f}, {3.3f, 4.62f}, {3.62f, 4.85f}, {3.66f, 5.05f}, {3.4f, 5.08f}, {2.6f, 4.86f}, {.6f, 4.7f}});
  L({{.62f, 4.7f}, {.55f, 6.6f}, {.8f, 6.85f}, {1.75f, 7.0f}, {1.86f, 7.15f}, {1.7f, 7.4f}, {1.0f, 7.75f}, {.42f, 7.95f}, {.38f, 8.3f}, {.52f, 8.45f}, {.42f, 8.75f}, {0, 9.0f}});
  m.st = gilt;
  L({{3.68f, 4.83f}, {3.76f, 4.95f}, {3.68f, 5.09f}}), L({{1.86f, 7.0f}, {1.94f, 7.12f}, {1.84f, 7.24f}}), L({{2.77f, 1.34f}, {2.85f, 1.48f}, {2.77f, 1.62f}});
  if (nr) {
    L({{.98f, 3.45f}, {1.08f, 3.55f}, {.98f, 3.65f}}), L({{.44f, 8.25f}, {.6f, 8.42f}, {.46f, 8.6f}});
    for (int i = 0; i < 12; i++) {  // masks under the great bowl
      const float a = TAU * i / 12;
      m.ball(c + vec3{cosf(a) * 3.5f, 4.72f, sinf(a) * 3.5f}, {.17f, .2f, .17f}, 6, 4);
    }
  }
  for (int i = 0; i < 6; i++) {
    const float a = TAU * (i + .25f) / 6, turn = PI / 2 - a;  // looks outwards
    const vec3 o{cosf(a), 0, sinf(a)}, e{-o.z, 0, o.x};
    m.st = i % 2 == kind ? dim : green;
    figure(c + o * 2.05f + vec3{0, 1.6f, 0}, 2.9f, turn, SEATED);
    if (!nr) continue;
    m.st = gilt;
    const vec3 h = c + o * 1.98f + vec3{0, 1.6f + 2.9f * .79f, 0};
    m.cyl(h, h + vec3{0, .13f, 0}, .17f, .21f, 8, false);  // a crown
    m.cyl(c + o * 2.55f + e * .55f + vec3{0, 1.6f, 0}, c + o * 2.45f + e * .6f + vec3{0, 3.7f, 0}, .035f, .03f, 5), m.ball(c + o * 2.45f + e * .6f + vec3{0, 3.75f, 0}, {.1f, .16f, .1f}, 6, 4);  // an oar
    m.st = green;  // the prow of a ship between two of them
    const float b = a + PI / 6;
    const vec3 p{cosf(b), 0, sinf(b)}, q{-p.z, 0, p.x};
    const vec3 A = c + p * 2.5f + q * .42f + vec3{0, .5f, 0}, B = c + p * 2.5f - q * .42f + vec3{0, .5f, 0}, T = c + p * 3.7f + vec3{0, 1.5f, 0}, A1 = A + vec3{0, .8f, 0}, B1 = B + vec3{0, .8f, 0}, K = c + p * 3.1f + vec3{0, .2f, 0};
    for (int s_ = 0; s_ < 2; s_++) { const vec3 u = s_ ? A : B, u1 = s_ ? A1 : B1; if (s_) sheet({K, u, u1, T}); else sheet({u, K, T, u1}); }
    sheet({B1, T, A1}), sheet({A1, T, B1});
    m.st = gilt, m.cyl(T - vec3{0, .1f, 0}, T + vec3{0, .3f, 0} + p * .1f, .09f, .05f, 6);
  }
  if (nr)
    for (int i = 0; i < 3; i++) {
      const float a = TAU * i / 3;
      m.st = gilt, figure(c + vec3{cosf(a) * .85f, 4.72f, sinf(a) * .85f}, 1.95f, PI / 2 - a, RAISE);
    }
  // the sea people, each with a golden fish
  for (int i = 0; i < 6; i++) {
    const float a = TAU * (i + .75f) / 6;
    const vec3 o{cosf(a), 0, sinf(a)}, p = c + o * 5.5f + vec3{0, -.45f, 0};
    m.st = green;
    figure(p, 2.5f, PI / 2 - a + PI, i & 1 ? RAISE : STAND);
    if (nr) {
      m.cyl(p, p + vec3{0, .75f, 0}, .75f, .45f, 9);
      m.st = gilt;
      const vec3 f = p - o * .42f + vec3{0, 1.55f, 0};
      m.cyl(f - vec3{0, .45f, 0} + o * .1f, f + vec3{0, .1f, 0}, .06f, .17f, 7), m.cyl(f + vec3{0, .1f, 0}, f + vec3{0, .42f, 0} - o * .16f, .17f, .09f, 7);
    }
    m.st = wet;
    vec3 u = p - o * .6f + vec3{0, 2.0f, 0};
    const vec3 v0 = u, v1 = c + o * 3.1f + vec3{0, 5.0f, 0};
    const int n = 7;
    for (int j = 1; j <= n; j++) {
      const float t = (float)j / n;
      const vec3 w = lerp(v0, v1, t) + vec3{0, 4 * t * (1 - t) * .95f, 0};
      m.cyl(u, w, .035f + .015f * t, .038f + .015f * t, 4, false), u = w;
    }
  }
  // the falling water: a thin sheet from the small bowl, strands from the great one
  m.st = wet;
  for (int k_ = 0; k_ < 2; k_++) {  // the falling water, strand by strand: from the great bowl, and from the small one into it
    const int n = k_ ? 30 : 64;
    const float r0 = k_ ? 1.90f : 3.72f, h0 = k_ ? 7.12f : 5.0f, h1 = k_ ? 4.95f : .1f, far = k_ ? .55f : .85f;
    for (int i = 0; i < n; i++) {
      const float a = TAU * (i + .5f) / n, w0 = i % 3 ? .013f : .024f;
      vec3 u = c + vec3{cosf(a) * r0, h0, sinf(a) * r0};
      for (int j = 1; j <= 4; j++) {
        const float t = j / 4.f, r_ = r0 + far * t;
        const vec3 w = c + vec3{cosf(a) * r_, h0 + (h1 - h0) * t * t, sinf(a) * r_};
        m.cyl(u, w, w0 * (.5f + t), w0 * (.75f + t), 3, false), u = w;
      }
    }
  }
  m.st = S(0xe6eef2, M_PLAIN, .6f, .008f);  // where it lands
  for (int i = 0; i < 24; i++) {
    const float a = TAU * (i + .5f) / 24;
    m.ball(c + vec3{cosf(a) * 4.57f, .11f, sinf(a) * 4.57f}, {.27f, .06f, .27f}, 8, 3);
  }
}
// A column of iron with the prows of two ships on it and two lanterns. turn: the way they point.
void concorde_column(float x, float z, float turn) {
  const float y = ground(x, z);
  Turned t(*this, {x, y, z}, turn);
  m.st = stone(0xc9c0ae, .5f, .010f);
  box({-.72f, -1, -.72f}, {.72f, .35f, .72f}, 4), box({-.56f, .35f, -.56f}, {.56f, 1.55f, .56f}, 4), box({-.68f, 1.55f, -.68f}, {.68f, 1.75f, .68f}, nr ? 0 : 4);
  solidTurned({x, 0, z}, .72f, .72f, turn, y - 1, y + 1.75f), solidRound({x, 0, z}, .35f, y + 1.75f, y + 9.6f, SF_METAL);
  const Finish green = concorde_green();
  auto L = [&](std::vector<vec2> p) { lathe({0, 0, 0}, p, nr ? 10 : 5); };
  m.st = green;
  if (!nr) L({{.44f, 1.75f}, {.30f, 2.3f}, {.28f, 7.3f}, {.5f, 8.0f}, {.1f, 8.75f}});
  else L({{.46f, 1.75f}, {.46f, 1.95f}, {.36f, 2.1f}, {.30f, 2.3f}, {.27f, 7.3f}, {.34f, 7.45f}, {.44f, 7.9f}, {.5f, 8.0f}, {.5f, 8.15f}, {.24f, 8.2f}, {.2f, 8.6f}, {.1f, 8.75f}});
  m.st = concorde_gold();
  m.ball({0, 9.05f, 0}, {.30f, .32f, .30f}, nr ? 8 : 4, nr ? 6 : 3);
  if (nr) {
    m.cyl({0, 9.3f, 0}, {0, 9.7f, 0}, .06f, .01f, 6, false);
    for (float h : {2.35f, 3.3f, 6.2f, 7.2f}) L({{.29f, h}, {.37f, h + .08f}, {.29f, h + .16f}});
    L({{.38f, 7.5f}, {.52f, 7.82f}, {.46f, 7.95f}});
    for (int i = 0; i < 8; i++) { const float a = TAU * i / 8; m.cyl({cosf(a) * .29f, 3.5f, sinf(a) * .29f}, {cosf(a) * .275f, 4.1f, sinf(a) * .275f}, .025f, .025f, 4, false); }
  }
  for (float s_ : {-1.f, 1.f}) {
    m.st = green;
    const vec3 A{s_ * .2f, 4.5f, .24f}, B{s_ * .2f, 4.5f, -.24f}, A1{s_ * .2f, 5.15f, .30f}, B1{s_ * .2f, 5.15f, -.30f}, K{s_ * .75f, 4.45f, 0}, T{s_ * 1.25f, 5.35f, 0};
    if (s_ > 0) sheet({A, K, T, A1}), sheet({K, B, B1, T}), sheet({A1, T, B1}), sheet({B, K, A});
    else sheet({K, A, A1, T}), sheet({B, K, T, B1}), sheet({B1, T, A1}), sheet({A, K, B});
    m.cyl({s_ * .25f, 6.45f, 0}, {s_ * 1.05f, 6.6f, 0}, .05f, .04f, nr ? 6 : 4, false);
    if (nr) {
      m.cyl({s_ * .3f, 5.75f, 0}, {s_ * .95f, 6.5f, 0}, .03f, .03f, 5, false), m.cyl({s_ * 1.02f, 6.6f, 0}, {s_ * 1.02f, 6.42f, 0}, .03f, .03f, 5, false);
      m.st = concorde_gold(), m.cyl(T - vec3{s_ * .15f, .15f, 0}, T + vec3{0, .32f, 0}, .10f, .05f, 7), m.quad({s_ * .2f, 5.16f, .33f * s_}, {s_ * 1.2f, 5.38f, .02f * s_}, {s_ * 1.2f, 5.46f, .02f * s_}, {s_ * .2f, 5.24f, .33f * s_}), m.quad({s_ * 1.2f, 5.38f, -.02f * s_}, {s_ * .2f, 5.16f, -.33f * s_}, {s_ * .2f, 5.24f, -.33f * s_}, {s_ * 1.2f, 5.46f, -.02f * s_});
      m.st = green, lathe({s_ * 1.02f, 0, 0}, {{.05f, 5.62f}, {.14f, 5.68f}, {.15f, 5.72f}}, 6), lathe({s_ * 1.02f, 0, 0}, {{.25f, 6.2f}, {.27f, 6.24f}, {.12f, 6.42f}, {.02f, 6.45f}}, 6);
      m.st = S(0xffe2b0, M_GLOW, .4f, .03f), lathe({s_ * 1.02f, 0, 0}, {{.14f, 5.72f}, {.24f, 6.21f}}, 6);
    } else m.st = S(0xffe2b0, M_GLOW, .4f, .03f), m.cyl({s_ * 1.02f, 5.6f, 0}, {s_ * 1.02f, 6.4f, 0}, .2f, .27f, 4);
  }
}
// One of the eight cities: a stone lodge with a door and round windows, and a seated woman with a crown of towers on top. turn: from +z towards +x, the way she looks.
void concorde_city(float x, float z, float turn, int who) {
  const float y = ground(x, z);
  const Finish wall = stone(0xcfc5b1, .42f, .018f), trim = carved(0xd9d0bd, .020f);
  Turned t(*this, {x, y, z}, -turn);
  const float h = 2.7f;
  m.st = wall;
  box({-h, -1.5f, -h}, {h, 6.0f, h}, 4);
  solidTurned({x, 0, z}, h + .15f, h + .15f, -turn, y - 1.5f, y + 14, SF_CONCRETE);
  m.st = trim;
  const std::vector<vec2> ring = Site::box(-h, -h, h, h);
  if (nr) mould(ring, {{0, .0f}, {.16f, .0f}, {.16f, .75f}, {0, .85f}}), mould(ring, {{0, 4.55f}, {.1f, 4.6f}, {.1f, 4.8f}, {0, 4.85f}});
  cornice(ring, 6.35f, .45f, .8f);
  box({-2.1f, 6.3f, -2.1f}, {2.1f, 7.1f, 2.1f}, 4), box({-1.75f, 7.1f, -1.85f}, {1.75f, 8.2f, 1.85f}, 4), box({-1.95f, 8.2f, -2.05f}, {1.95f, 8.45f, 2.05f});
  for (int q = 0; q < 4; q++) {
    Turned u(*this, {0, 0, 0}, q * PI / 2);
    m.st = trim;
    if (nr) {
      for (float s_ : {-1.f, 1.f})  // the corners in rustic work
        for (int i = 0; i < 6; i++) box({s_ * 2.35f - (i & 1 ? .28f : .4f), .92f + i * .6f, h}, {s_ * 2.35f + .4f, 1.44f + i * .6f, h + .07f}, 16);
      box({-1.0f, 6.55f, 2.1f}, {1.0f, 6.95f, 2.16f}, 16);
    }
    if (q == 0) {
      if (nr) opening({0, 0, h}, 1.3f, 3.2f, true, wood(0x3c4a3c), .28f, .14f);
      else m.st = dark(), m.quad({-.7f, 0, h + .15f}, {.7f, 0, h + .15f}, {.7f, 3.1f, h + .15f}, {-.7f, 3.1f, h + .15f});
    } else if (nr) {  // a round window over a panel
      m.cyl({0, 3.4f, h}, {0, 3.4f, h + .14f}, .72f, .68f, 14), m.st = dark(0x47525e), m.cyl({0, 3.4f, h + .1f}, {0, 3.4f, h + .17f}, .5f, .5f, 14);
      m.st = trim, box({-1.1f, 1.1f, h}, {1.1f, 2.3f, h + .07f}, 16);
    }
  }
  m.st = carved(0xdcd4c3, .024f);
  if (!nr) {
    m.cyl({0, 8.45f, .3f}, {0, 11.4f, 0}, 1.25f, .55f, 6, false), m.ball({0, 12.0f, 0}, {.42f, .62f, .42f}, 5, 4);
    return;
  }
  figure({0, 8.45f, -.1f}, 5.4f, 0, SEATED);
  const float top = 8.45f + 5.4f * .775f;  // the crown of towers
  lathe({0, top, -.05f}, {{.30f, -.12f}, {.32f, .16f}, {.27f, .17f}, {.25f, .1f}}, 14);
  for (int i = 0; i < 6; i++) { const float a = TAU * i / 6; m.cyl({cosf(a) * .3f, top - .1f, -.05f + sinf(a) * .3f}, {cosf(a) * .3f, top + .3f, -.05f + sinf(a) * .3f}, .08f, .08f, 6); }
  for (int i = 0; i < 9; i++) { const float s_ = i - 4.f; m.cyl({s_ * .17f, 10.25f, 1.05f + .1f * cosf(s_)}, {s_ * .21f, 8.5f, 1.55f + .08f * cosf(s_ * 2)}, .09f, .13f, 5, false); }  // the folds of her dress
  m.cyl({-1.0f, 10.0f, .9f}, {-1.0f, 10.0f, -.9f}, .18f, .18f, 8), m.cyl({1.0f, 10.0f, .9f}, {1.0f, 10.0f, -.9f}, .18f, .18f, 8);  // the arms of her seat
  box({-.85f, 9.9f, -1.15f}, {.85f, 11.0f, -.92f}, 4), box({-1.2f, 8.45f, -1.2f}, {1.2f, 9.0f, 1.2f}, 4);
  if (who % 3 == 0) m.cyl({-1.05f, 8.45f, 1.35f}, {-.95f, 12.6f, .95f}, .06f, .05f, 6), m.cyl({-.95f, 12.5f, .95f}, {-.93f, 13.1f, .9f}, .13f, .01f, 6, false);  // a spear
  if (who % 3 == 1) m.cyl({1.25f, 8.75f, 1.2f}, {1.0f, 10.9f, .8f}, .07f, .07f, 6), m.cyl({1.25f, 9.0f, 1.0f}, {1.25f, 9.0f, 1.85f}, .08f, .08f, 6), m.cyl({1.25f, 8.8f, 1.25f}, {1.25f, 9.3f, .8f}, .06f, .02f, 6);  // an anchor
  if (who % 3 == 2) m.cyl({1.2f, 9.35f, 1.15f}, {1.2f, 9.35f, 1.4f}, .85f, .8f, 16), m.cyl({1.2f, 9.35f, 1.4f}, {1.2f, 9.35f, 1.5f}, .3f, .1f, 10);  // a shield
}
void concorde() {
  if (part == 0) {
    concorde_obelisk();
    for (float x : {-17.f, 17.f})
      for (float z : {-45.f, -23.f, 23.f, 45.f}) concorde_column(x, z, PI / 2);
    for (float x : {-17.f, 17.f}) lamp({x, ground(x, 23) + 6.4f, 23}, vec3{1, .72f, .40f} * 7, 22), lamp({x, ground(x, -23) + 6.4f, -23}, vec3{1, .72f, .40f} * 7, 22);
    return;
  }
  if (part < 3) {
    const float z = part == 1 ? -63.7f : 63.7f;
    concorde_fountain(z, part - 1), lamp({0, ground(0, z) + 3.6f, z + (z > 0 ? 5.f : -5.f)}, vec3{1, .82f, .55f} * 7, 14);
    return;
  }
  const float sx = part & 1 ? 1.f : -1.f, sz = part < 5 ? 1.f : -1.f;
  auto to = [&](float x, float z) { return atan2f(-x, -z); };  // they all look to the middle
  concorde_city(sx * 84, sz * 78, to(sx * 84, sz * 78 * .6f), part), concorde_city(sx * 40, sz * 118, to(sx * 40 * .6f, sz * 118), part + 1);
  concorde_column(sx * 62, sz * 98, sx * sz * -.74f), concorde_column(sx * 84, sz * 44, PI / 2);
  m.st = carved(0xcbc2b0, .008f);
  for (int i = 0; i < 2; i++) {  // the balustrade along the side of the square, with gaps to walk through
    const float a = i ? 20.f : 47.f, b = i ? 41.f : 71.f;
    const int n = 4;
    for (int j = 0; j < n; j++) {
      const float p = sz * lerp(a, b, (float)j / n), q = sz * lerp(a, b, (j + 1.f) / n), yp = ground(sx * 84, p), yq = ground(sx * 84, q);
      balustrade({sx * 84, std::min(yp, yq) - .05f, p}, {sx * 84, std::min(yp, yq) - .05f, q}, 1.05f, .5f);
    }
    solid({sx * 84 - .2f, ground(sx * 84, sz * a) - 1, sz * (sz > 0 ? a : b)}, {sx * 84 + .2f, ground(sx * 84, sz * (a + b) * .5f) + 1.05f, sz * (sz > 0 ? b : a)}, SF_CONCRETE, true);
  }
}
