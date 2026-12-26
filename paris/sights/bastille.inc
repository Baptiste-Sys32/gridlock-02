// The Place de la Bastille: the July column in the middle of it (part 0), and the opera house of 1989 on its south east side (part 1 the front, part 2 what lies behind).

// The winged youth on top, about 7 m from the ball under his foot to the flame of his torch. He looks along +z.
void bastille_genius(vec3 p, float turn, Finish gilt) {
  Turned t(*this, p, turn);
  m.st = gilt;
  const int s = nr ? 9 : 4;
  auto limb = [&](vec3 a, vec3 b, float r0, float r1) { m.cyl(a, b, r0, r1, s, !nr); if (nr) m.ball(b, {r1, r1, r1}, s, 5); };
  limb({.10f, 2.30f, 0}, {.06f, 1.20f, .16f}, .27f, .18f), limb({.06f, 1.20f, .16f}, {0, .10f, 0}, .18f, .10f);              // he stands on the tip of one foot
  limb({-.18f, 2.30f, 0}, {-.26f, 1.40f, .22f}, .27f, .18f), limb({-.26f, 1.40f, .22f}, {-.30f, 1.05f, -.85f}, .18f, .10f);  // the other leg is lifted behind
  if (nr) limb({-.30f, 1.05f, -.85f}, {-.30f, .78f, -1.02f}, .10f, .07f), limb({0, .10f, 0}, {.02f, .04f, .26f}, .10f, .07f);
  if (nr) {
    const Ring body[6] = {{{0, 2.10f, 0}, {.34f, 0, 0}, {0, 0, .26f}, gilt.col, M_METAL, gilt.rough}, {{0, 2.45f, .02f}, {.36f, 0, 0}, {0, 0, .27f}, gilt.col, M_METAL, gilt.rough}, {{0, 2.80f, .06f}, {.30f, 0, 0}, {0, 0, .23f}, gilt.col, M_METAL, gilt.rough},
                          {{0, 3.25f, .13f}, {.42f, 0, 0}, {0, 0, .28f}, gilt.col, M_METAL, gilt.rough}, {{0, 3.55f, .16f}, {.44f, 0, 0}, {0, 0, .24f}, gilt.col, M_METAL, gilt.rough}, {{0, 3.75f, .18f}, {.14f, 0, 0}, {0, 0, .13f}, gilt.col, M_METAL, gilt.rough}};
    m.loft(body, 6, 12);
    lathe({0, 2.05f, 0}, {{.30f, -.42f}, {.44f, -.30f}, {.40f, .10f}, {.36f, .30f}}, 10);  // a cloth round the hips
  } else m.cyl({0, 2.0f, 0}, {0, 3.75f, .16f}, .36f, .40f, 5);
  m.cyl({0, 3.70f, .18f}, {0, 3.95f, .22f}, .12f, .12f, s, false);
  m.ball({0, 4.15f, .26f}, {.23f, .28f, .26f}, nr ? 12 : 5, nr ? 9 : 4);
  if (nr) m.ball({0, 4.24f, .20f}, {.27f, .24f, .29f}, 10, 6), m.cyl({0, 4.42f, .22f}, {0, 4.80f, .22f}, .07f, .01f, 6);  // his hair, and the star over it
  limb({-.42f, 3.52f, .14f}, {-.80f, 4.20f, .30f}, .14f, .11f), limb({-.80f, 4.20f, .30f}, {-.72f, 5.05f, .42f}, .11f, .08f);
  m.cyl({-.72f, 4.80f, .42f}, {-.70f, 5.75f, .42f}, .07f, .15f, s);
  if (nr) m.cyl({-.70f, 5.75f, .42f}, {-.70f, 5.88f, .42f}, .24f, .24f, 9);
  m.ball({-.70f, 6.15f, .42f}, {.24f, .42f, .24f}, nr ? 9 : 4, nr ? 7 : 3), m.cyl({-.70f, 6.30f, .42f}, {-.60f, 6.98f, .38f}, .19f, .01f, nr ? 8 : 4, false);
  limb({.42f, 3.52f, .14f}, {.98f, 3.20f, .06f}, .14f, .11f), limb({.98f, 3.20f, .06f}, {1.55f, 3.45f, .36f}, .11f, .08f);
  if (nr) for (int i = 0; i < 7; i++) { const float a = i * .9f; m.ball({1.55f + .05f * sinf(a), 3.34f - i * .15f, .36f + .04f * cosf(a)}, {i & 1 ? .03f : .07f, .10f, i & 1 ? .07f : .03f}, 6, 4); }  // what is left of the chain
  for (float x : {-1.f, 1.f}) {
    const vec3 root{x * .16f, 3.35f, -.10f};
    const int n = nr ? 9 : 2;
    for (int i = 0; i < n; i++) {  // feathers, the longest at the top
      const float f = (i + .5f) / n, a = lerp(1.08f, -.72f, f), L = lerp(2.75f, 1.15f, f * f * .6f + f * .4f), w = nr ? .34f : .62f, back = lerp(.34f, .60f, f);
      const vec3 d{x * cosf(a), sinf(a), -back * .55f}, u{-x * sinf(a), cosf(a), 0}, b = root + vec3{x * .50f * f, .30f - .70f * f, -.10f - f * .04f}, e = b + d * L, lift{0, 0, -.03f * i};
      m.quad(b - u * (w * .7f) + lift, e - u * (w * .45f) + lift, e + u * (w * .30f) + lift, b + u * (w * .9f) + lift);
      if (nr) m.tri(m.vert(e - u * (w * .45f) + lift, {0, 0, 1}, {0, 0}), m.vert(e + d * .22f + lift, {0, 0, 1}, {0, 0}), m.vert(e + u * (w * .30f) + lift, {0, 0, 1}, {0, 0}));
    }
    if (nr) limb(root, root + vec3{x * .75f, .95f, -.30f}, .13f, .09f), limb(root + vec3{x * .75f, .95f, -.30f}, root + vec3{x * 1.25f, 2.1f, -.52f}, .09f, .04f);  // the strong upper edge
    if (nr)
      for (int i = 0; i < 5; i++) { const float f = i / 4.f, a = lerp(.95f, -.55f, f); const vec3 b = root + vec3{x * .46f * f, .26f - .62f * f, -.05f}, d{x * cosf(a), sinf(a), -.20f}, u{-x * sinf(a), cosf(a), 0}; m.quad(b - u * .24f, b + d * 1.15f - u * .20f, b + d * 1.15f + u * .20f, b + u * .24f); }  // short feathers over the roots of the long ones
  }
}
// A bronze lion seen from the side, in relief: it walks to the left on the face at z = 0
void bastille_lion(vec3 c, float k_) {
  auto P = [&](float x, float y, float z) { return c + vec3{x, y, z} * k_; };
  m.ball(P(.05f, .62f, .02f), vec3{.62f, .24f, .16f} * k_, 12, 7), m.ball(P(-.52f, .74f, .04f), vec3{.34f, .36f, .22f} * k_, 12, 8), m.ball(P(-.82f, .84f, .08f), vec3{.20f, .19f, .18f} * k_, 10, 7), m.ball(P(-1.0f, .78f, .10f), vec3{.12f, .10f, .12f} * k_, 8, 5);
  for (int i = 0; i < 4; i++) { const float x[4] = {-.62f, -.36f, .38f, .60f}, f[4] = {-.80f, -.30f, .26f, .72f}; m.cyl(P(x[i], .58f, .05f), P(f[i], .06f, .06f), .11f * k_, .07f * k_, 7), m.ball(P(f[i] - .05f, .05f, .08f), vec3{.12f, .06f, .09f} * k_, 7, 4); }
  m.cyl(P(.62f, .66f, .04f), P(.98f, .46f, .05f), .05f * k_, .04f * k_, 6), m.cyl(P(.98f, .46f, .05f), P(1.12f, .74f, .05f), .04f * k_, .04f * k_, 6), m.ball(P(1.12f, .78f, .05f), vec3{.07f, .10f, .07f} * k_, 7, 5);
}
void bastille_column() {
  const float fl = .022f;
  const Finish marble = stone(0xd6cfc0, .55f, fl), trim = carved(0xe0d9ca, fl), bronze_ = S(0x47544b, M_METAL, .52f, .046f, .30f), dark_ = S(0x364239, M_METAL, .5f, .046f, .35f), gilt = gold(.045f), iron_ = iron(0x1b2422);
  const int seg = nr ? 40 : 14;
  // ---- the round foot: once meant for a fountain in the shape of an elephant, hence the basin
  if (nr) {
    m.st = trim;
    lathe({0, 0, 0}, {{12.0f, -.8f}, {12.0f, .30f}, {11.9f, .38f}, {11.4f, .38f}, {11.35f, .30f}, {11.35f, -.1f}}, 48);
    m.st = stone(0xb79f90, .9f, .010f), lathe({0, 0, 0}, {{11.4f, .16f}, {8.4f, .20f}}, 48);
    m.st = iron_;
    const int n = 40;
    for (int i = 0; i < n; i++) {
      const float a = TAU * i / n, b = TAU * (i + 1) / n, R = 11.68f;
      const vec3 A{cosf(a) * R, 0, sinf(a) * R}, C{cosf(b) * R, 0, sinf(b) * R};
      auto up = [](vec3 v, float y) { v.y = y; return v; };
      m.cyl(up(A, .36f), up(A, 1.50f), .055f, .045f, 6), m.ball(up(A, 1.56f), {.08f, .10f, .08f}, 6, 5);
      for (float y : {.52f, 1.36f}) m.cyl(up(A, y), up(C, y), .028f, .028f, 4, false);
      for (int j = 1; j < 9; j++) m.cyl(up(lerp(A, C, j / 9.f), .52f), up(lerp(A, C, j / 9.f), 1.36f + (j & 1 ? .10f : 0)), .013f, .013f, 3, false);
      const vec3 q = (A + C) * .5f;
      solidTurned(q, len(C - A) * .5f + .05f, .22f, atan2f(C.z - A.z, C.x - A.x), -1, 1.5f, SF_METAL);
    }
  } else m.st = trim, lathe({0, 0, 0}, {{12.0f, -.8f}, {12.0f, .75f}, {11.4f, .75f}, {11.4f, .1f}, {8.4f, .15f}}, 14);
  m.st = marble;
  if (nr) {
    lathe({0, 0, 0}, {{8.35f, .7f}, {8.30f, 2.35f}}, seg);
    m.st = trim;
    lathe({0, 0, 0}, {{8.75f, -.8f}, {8.75f, .42f}, {8.62f, .52f}, {8.55f, .66f}, {8.35f, .72f}}, seg), lathe({0, 0, 0}, {{8.30f, 2.32f}, {8.42f, 2.40f}, {8.46f, 2.58f}, {8.80f, 2.74f}, {8.82f, 2.98f}, {8.70f, 3.04f}, {4.0f, 3.10f}}, seg);
  } else lathe({0, 0, 0}, {{8.7f, -.8f}, {8.7f, .5f}, {8.3f, .75f}, {8.3f, 2.4f}, {8.8f, 2.7f}, {8.8f, 3.04f}, {4.0f, 3.10f}}, seg);
  solidRound({0, 0, 0}, 8.7f, -1, 3.05f), solid({-3, 3, -3}, {3, 11, 3}), solidRound({0, 0, 0}, 1.9f, 11, 42, SF_METAL);

  Turned square(*this, {0, 0, 0}, 123 * PI / 180);  // its face with the lion looks west, down the Rue Saint-Antoine
  auto ring = [](float h) { return Site::box(-h, -h, h, h); };
  // ---- the marble plinth with its medallions, the bronze pedestal
  m.st = marble;
  box({-4.7f, 3.0f, -4.7f}, {4.7f, 3.42f, 4.7f}, 4), box({-4.3f, 3.42f, -4.3f}, {4.3f, 3.80f, 4.3f}, 4), box({-3.75f, 3.8f, -3.75f}, {3.75f, 5.55f, 3.75f}, 4);
  m.st = trim;
  mould(ring(3.75f), nr ? std::vector<vec2>{{.32f, 3.8f}, {.30f, 4.0f}, {.10f, 4.14f}, {0, 4.2f}} : std::vector<vec2>{{.3f, 3.8f}, {0, 4.2f}});
  cornice(ring(3.75f), 5.62f, .28f, .42f);
  m.quad({-3.8f, 5.62f, 3.8f}, {3.8f, 5.62f, 3.8f}, {3.8f, 5.62f, -3.8f}, {-3.8f, 5.62f, -3.8f});
  if (nr)
    for (int q = 0; q < 4; q++) {
      Turned t(*this, {0, 0, 0}, q * PI / 2);
      for (int i = 0; i < 6; i++) {
        const vec3 c{-2.9f + i * 1.16f, 4.70f, 3.75f};
        m.st = bronze_, m.cyl(c, c + vec3{0, 0, .09f}, .43f, .40f, 14), m.ball(c + vec3{0, 0, .08f}, {.24f, .28f, .08f}, 8, 5);
        m.st = trim, m.cyl(c, c + vec3{0, 0, .05f}, .52f, .50f, 14);
      }
    }
  m.st = bronze_;
  box({-2.72f, 5.6f, -2.72f}, {2.72f, 9.3f, 2.72f}, 4);
  mould(ring(2.72f), nr ? std::vector<vec2>{{.62f, 5.62f}, {.62f, 5.95f}, {.48f, 6.05f}, {.50f, 6.20f}, {.16f, 6.42f}, {0, 6.46f}} : std::vector<vec2>{{.6f, 5.62f}, {.6f, 6.0f}, {0, 6.4f}});
  cornice(ring(2.72f), 9.62f, .58f, .72f);
  m.quad({-3.2f, 9.62f, 3.2f}, {3.2f, 9.62f, 3.2f}, {3.2f, 9.62f, -3.2f}, {-3.2f, 9.62f, -3.2f});
  for (int q = 0; q < 4; q++) {
    Turned t(*this, {0, 0, 0}, q * PI / 2);
    // a cock on each corner
    m.st = dark_;
    const float s_ = 2.72f;
    if (nr) {
      Turned u(*this, {s_, 9.62f, s_}, -PI / 4);
      m.ball({0, .55f, 0}, {.26f, .36f, .42f}, 10, 7), m.cyl({0, .70f, .22f}, {0, 1.22f, .34f}, .19f, .10f, 8), m.ball({0, 1.28f, .38f}, {.12f, .14f, .16f}, 8, 6), m.cyl({0, 1.27f, .50f}, {0, 1.22f, .68f}, .05f, .01f, 5);
      for (int i = 0; i < 4; i++) m.ball({0, 1.42f + (i == 1 || i == 2 ? .04f : 0), .28f + i * .06f}, {.03f, .08f, .05f}, 5, 4);
      for (int i = 0; i < 5; i++) m.cyl({(i - 2) * .06f, .60f, -.28f}, {(i - 2) * .14f, 1.10f - fabsf(i - 2.f) * .10f, -.74f}, .08f, .03f, 5);
      for (float x : {-.12f, .12f}) m.cyl({x, 0, .04f}, {x, .30f, 0}, .05f, .07f, 5);
      for (float x : {-1.f, 1.f}) m.ball({x * .24f, .58f, -.06f}, {.07f, .24f, .36f}, 7, 5);
    } else box({s_ - .35f, 9.62f, s_ - .35f}, {s_ + .35f, 10.9f, s_ + .35f}, 4);
    if (!nr) {
      if (!q) m.st = dark_, box({-1.8f, 6.9f, 2.72f}, {1.8f, 8.5f, 2.9f}, 16);
      continue;
    }
    for (int i = 0; i < 12; i++) {  // a garland from cock to cock
      auto y = [](float x) { return 10.25f - .55f * (1 - powf(x / 2.3f, 2)); };
      const float a = -2.3f + i * 4.6f / 12, b = a + 4.6f / 12;
      m.cyl({a, y(a), 2.45f}, {b, y(b), 2.45f}, .13f + .03f * (i % 2), .13f + .03f * ((i + 1) % 2), 6, false);
    }
    box({-2.35f, 6.65f, 2.72f}, {2.35f, 6.72f, 2.80f}, 16), box({-2.35f, 8.72f, 2.72f}, {2.35f, 8.80f, 2.80f}, 16), box({-2.35f, 6.72f, 2.72f}, {-2.27f, 8.72f, 2.80f}, 16), box({2.27f, 6.72f, 2.72f}, {2.35f, 8.72f, 2.80f}, 16);
    if (q == 0) m.st = dark_, bastille_lion({0, 6.80f, 2.74f}, 1.75f);
    else if (q == 2) {  // the dedication: lines too small to read from below
      m.st = gilt;
      Rng r(5);
      for (int l = 0; l < 6; l++) { const float w = r.r(1.1f, 1.9f); for (float x = -w; x < w - .15f;) { const float e = std::min(w, x + r.r(.18f, .5f)); box({x, 8.40f - l * .27f, 2.72f}, {e, 8.52f - l * .27f, 2.75f}, 16 | 1 | 2); x = e + .08f; } }
    } else {
      m.st = dark_;  // a wreath
      for (int i = 0; i < 20; i++) { const float a = TAU * i / 20; m.ball({cosf(a) * .72f, 7.72f + sinf(a) * .72f, 2.78f}, {.15f, .15f, .09f}, 6, 4); }
      box({-.35f, 7.3f, 2.72f}, {.35f, 8.15f, 2.86f}, 16);
    }
  }
  // ---- the shaft: 21 drums in three fluted lengths with rings between them
  m.st = bronze_;
  if (nr) {
    lathe({0, 0, 0}, {{2.60f, 9.62f}, {2.60f, 9.95f}, {2.50f, 10.0f}, {2.62f, 10.16f}, {2.62f, 10.36f}, {2.48f, 10.52f}, {2.22f, 10.58f}, {2.18f, 10.74f}, {2.32f, 10.86f}, {2.30f, 11.0f}, {2.02f, 11.10f}}, 24);
    for (int i = 0; i < 24; i++) { const float a = TAU * i / 24; m.ball({cosf(a) * 2.60f, 10.27f, sinf(a) * 2.60f}, {.15f, .14f, .15f}, 5, 4); }  // oak leaves round the foot
  } else lathe({0, 0, 0}, {{2.6f, 9.62f}, {2.6f, 10.4f}, {2.0f, 11.1f}}, 10);
  auto rad = [](float y) { const float t = (y - 11.1f) / 22.5f; return 1.90f - .26f * t * t - .04f * t; };
  for (int q = 0; q < 3; q++) {
    const float a = 11.1f + q * 7.5f, b = a + 7.5f - (q < 2 ? .72f : 0);
    m.st = bronze_;
    if (!nr) { m.cyl({0, a, 0}, {0, a + 7.5f, 0}, rad(a), rad(a + 7.5f), 12, false); if (q < 2) m.st = S(0x5e5230, M_METAL, .5f, .040f, .35f), m.cyl({0, b, 0}, {0, b + .72f, 0}, rad(b) + .14f, rad(b) + .14f, 12); continue; }
    const int F = 24;
    for (int i = 0; i < F * 4; i++) {
      static const float deep[4] = {0, .045f, .13f, .045f};  // round grooves with narrow ribs between
      static const float at_[4] = {.12f, .30f, .56f, .82f};
      auto P = [&](int j, float y) { const float t = TAU * ((j / 4) + at_[j % 4]) / F, r = rad(y) + .03f - deep[j % 4]; return vec3{cosf(t) * r, y, sinf(t) * r}; };
      m.quad(P(i + 1, a), P(i, a), P(i, b), P(i + 1, b));
    }
    if (q == 2) break;
    m.st = dark_;
    lathe({0, b, 0}, {{rad(b), 0}, {rad(b) + .13f, .05f}, {rad(b) + .13f, .16f}, {rad(b) + .05f, .20f}, {rad(b) + .05f, .52f}, {rad(b) + .13f, .56f}, {rad(b) + .13f, .67f}, {rad(b), .72f}}, 28);
    m.st = gilt;
    for (int i = 0; i < 12; i++) { const float t = TAU * i / 12, r = rad(b) + .10f; m.ball({cosf(t) * r, b + .36f, sinf(t) * r}, {.15f, .17f, .15f}, 7, 5); }
    for (float y : {.10f, .61f}) m.cyl({0, b + y - .025f, 0}, {0, b + y + .025f, 0}, rad(b) + .145f, rad(b) + .145f, 28, false);
  }
  // ---- the capital, the gallery, the lantern
  m.st = bronze_;
  if (nr) {
    lathe({0, 33.6f, 0}, {{1.62f, 0}, {1.80f, .06f}, {1.80f, .20f}, {1.62f, .28f}, {1.66f, 1.2f}, {1.90f, 2.0f}, {2.35f, 2.75f}}, 24);
    for (int e = 0; e < 2; e++)
      for (int i = 0; i < 12; i++) {  // two rows of leaves that curl over
        const float t = TAU * (i + e * .5f) / 12, y0 = 33.9f + e * .75f, r0 = 1.70f + e * .10f, w = .36f;
        const vec3 d{cosf(t), 0, sinf(t)}, u{-d.z, 0, d.x};
        const vec3 a = d * r0 + vec3{0, y0, 0}, b = d * (r0 + .26f) + vec3{0, y0 + .85f, 0}, c = d * (r0 + .58f) + vec3{0, y0 + 1.02f, 0}, f = d * (r0 + .66f) + vec3{0, y0 + .82f, 0};
        m.quad(a - u * w, a + u * w, b + u * w, b - u * w), m.quad(b - u * w, b + u * w, c + u * (w * .7f), c - u * (w * .7f)), m.quad(c - u * (w * .7f), c + u * (w * .7f), f + u * (w * .2f), f - u * (w * .2f));
      }
    for (int i = 0; i < 4; i++) { const float t = PI / 4 + i * PI / 2; m.ball({cosf(t) * 2.75f, 36.15f, sinf(t) * 2.75f}, {.36f, .36f, .36f}, 9, 7); }
  } else lathe({0, 33.6f, 0}, {{1.62f, 0}, {1.7f, 1.2f}, {2.5f, 2.75f}}, 10);
  box({-2.45f, 36.35f, -2.45f}, {2.45f, 36.95f, 2.45f});
  for (int q = 0; q < 4; q++) {
    Turned t(*this, {0, 0, 0}, q * PI / 2);
    if (nr) {
      m.st = iron_;
      box({-2.42f, 38.0f, 2.34f}, {2.42f, 38.07f, 2.42f}), box({-2.42f, 37.02f, 2.36f}, {2.42f, 37.07f, 2.41f}), m.cyl({2.38f, 36.9f, 2.38f}, {2.38f, 38.2f, 2.38f}, .06f, .05f, 5);
      for (int i = 1; i < 14; i++) m.cyl({-2.38f + i * .34f, 37.0f, 2.38f}, {-2.38f + i * .34f, 38.0f, 2.38f}, .016f, .016f, 3, false);
    } else m.st = lattice(0x1b2422, .12f), panel({-2.4f, 36.95f, 2.4f}, {2.4f, 36.95f, 2.4f}, {2.4f, 38.1f, 2.4f}, {-2.4f, 38.1f, 2.4f}, 0, 0, 5, 1);
  }
  m.st = bronze_;
  if (nr) {
    lathe({0, 36.95f, 0}, {{1.36f, 0}, {1.36f, .3f}, {1.22f, .42f}, {1.20f, 3.2f}, {1.32f, 3.3f}, {1.50f, 3.55f}, {1.50f, 3.72f}, {1.22f, 3.8f}, {1.10f, 4.4f}, {.78f, 4.95f}, {.46f, 5.2f}, {.40f, 5.45f}, {.30f, 5.6f}}, 20);
    m.st = S(0x101614, M_METAL, .4f, 0, .3f), box({-.40f, 37.3f, 1.05f}, {.40f, 39.3f, 1.26f}, 16);
  } else lathe({0, 36.95f, 0}, {{1.3f, 0}, {1.3f, 3.5f}, {1.5f, 3.7f}, {.9f, 5.0f}, {.35f, 5.6f}}, 8);
  m.st = gilt;
  m.ball({0, 43.0f, 0}, {.62f, .62f, .62f}, nr ? 16 : 7, nr ? 10 : 5);
  bastille_genius({0, 43.55f, 0}, 0, gilt);
  lamp({7, 4.4f, 7}, vec3{1, .78f, .5f} * 6, 14), lamp({-7, 4.4f, -7}, vec3{1, .78f, .5f} * 6, 14);
}

// ---- the opera house: a bowed front of glass and pale granite in three steps, a dark gate as high as a house before it, the round hall and the stage tower over all ----
struct BastilleBow {  // the bow of the front, seen from above: its middle, and the directions of its two ends
  vec2 c{107.2f, 127.2f};
  float R = 97, a0 = atan2f(108 - 127.2f, 12.5f - 107.2f), a1 = atan2f(33.6f - 127.2f, 81 - 107.2f);
  vec2 at(float t, float r) const { const float a = a1 + (a0 - a1) * t; return c + vec2{cosf(a), sinf(a)} * r; }  // t: 0 at the Rue de Charenton, 1 at the Rue de Lyon: from left to right for somebody on the square
};
void bastille_opera() {
  const float fl = .014f;
  const BastilleBow w;
  const Finish granite = stone(0xb7b8b6, 1.05f, fl), pale = carved(0xc6c7c4, fl), dark_ = stone(0x3c3e41, 1.4f, .006f), roof = S(0x8f9290, M_PLAIN, .9f), steel = S(0xc2c6c8, M_METAL, .35f, 0, .6f);
  const Finish pane[3] = {S(0x2d3a42, M_METAL, .10f, .004f, .88f), S(0x36454c, M_METAL, .10f, .045f, .85f), S(0x283238, M_METAL, .12f, .020f, .85f)};
  auto v = [](vec2 p, float y) { return vec3{p.x, y, p.y}; };
  auto flat_ = [&](std::vector<vec2> p, float y) {
    if (Paris::size(p) > 0) std::reverse(p.begin(), p.end());
    std::vector<vec3> q;
    for (vec2 c : p) q.push_back(v(c, y));
    sheet(q);
  };
  // a wall with a grid of panes from a to b (left to right from outside), n across and k_ rows up
  auto grid = [&](vec2 a, vec2 b, float y0, float y1, int n, int k_, int seed) {
    const vec2 u = norm(b - a), o{-u.y, u.x};
    Rng r(seed * 7 + 1);
    if (!nr) { m.st = pane[2], m.quad(v(a, y0), v(b, y0), v(b, y1), v(a, y1)); return; }
    for (int j = 0; j < k_; j++)
      for (int i = 0; i < n; i++) {
        const vec2 p = a + (b - a) * ((float)i / n), q = a + (b - a) * ((i + 1.f) / n);
        const float l = lerp(y0, y1, (float)j / k_), h = lerp(y0, y1, (j + 1.f) / k_);
        m.st = pane[r.i(3)], m.quad(v(p, l), v(q, l), v(q, h), v(p, h));
      }
    m.st = steel;
    auto bar = [&](vec2 p, vec2 q, float l, float h, float out) { m.quad(v(p + o * out, l), v(q + o * out, l), v(q + o * out, h), v(p + o * out, h)), m.quad(v(p + o * out, h), v(q + o * out, h), v(q, h), v(p, h)), m.quad(v(p, l), v(q, l), v(q + o * out, l), v(p + o * out, l)); };
    for (int i = 0; i <= n; i++) {
      const vec2 p = a + (b - a) * ((float)i / n), e = u * .05f;
      m.quad(v(p - e + o * .12f, y0), v(p + e + o * .12f, y0), v(p + e + o * .12f, y1), v(p - e + o * .12f, y1)), m.quad(v(p - e, y0), v(p - e + o * .12f, y0), v(p - e + o * .12f, y1), v(p - e, y1)), m.quad(v(p + e + o * .12f, y0), v(p + e, y0), v(p + e, y1), v(p + e + o * .12f, y1));
    }
    for (int j = 0; j <= k_; j++) { const float y = lerp(y0, y1, (float)j / k_); bar(a, b, y - .05f, y + .05f, .10f); }
  };
  // one step of the front: a wall along the bow at radius r from y0 to y1, with its top
  auto step = [&](float t0, float t1, float r, float y0, float y1, float g0, float g1, int n, int rows, float inner) {
    const int cols = 4;
    for (int i = 0; i < n; i++) {
      const float a = lerp(t0, t1, (float)i / n), b = lerp(t0, t1, (i + 1.f) / n);
      const vec2 p = w.at(a, r), q = w.at(b, r), P = w.at(a, r - .35f), Q = w.at(b, r - .35f);
      m.st = granite;
      m.quad(v(p, y0), v(q, y0), v(q, g0), v(p, g0)), m.quad(v(p, g1), v(q, g1), v(q, y1), v(p, y1));
      m.st = pale, m.quad(v(p, g0), v(q, g0), v(Q, g0), v(P, g0)), m.quad(v(P, g1), v(Q, g1), v(q, g1), v(p, g1));
      const vec2 u = norm(q - p) * .45f;
      m.st = granite;  // a pier at either side
      m.quad(v(p, g0), v(p + u, g0), v(p + u, g1), v(p, g1)), m.quad(v(q - u, g0), v(q, g0), v(q, g1), v(q - u, g1));
      m.quad(v(p + u, g0), v(P + u, g0), v(P + u, g1), v(p + u, g1)), m.quad(v(Q - u, g0), v(q - u, g0), v(q - u, g1), v(Q - u, g1));
      grid(P + u, Q - u, g0, g1, cols, rows, i + (int)r);
      m.st = roof, m.quad(v(p, y1), v(q, y1), v(w.at(b, inner), y1), v(w.at(a, inner), y1));
      if (nr) { const vec2 o = norm(p - w.c) * .25f, e = norm(q - w.c) * .25f; m.st = pale; for (float y : {y1 - .55f, g0 - .5f}) m.quad(v(p + o, y), v(q + e, y), v(q + e, y + .5f), v(p + o, y + .5f)), m.quad(v(p + o, y + .5f), v(q + e, y + .5f), v(q, y + .5f), v(p, y + .5f)), m.quad(v(p, y), v(q, y), v(q + e, y), v(p + o, y)); }
    }
  };
  // a straight front with bands of windows
  auto side = [&](vec2 a, vec2 b, float y0, float y1, const std::vector<vec2> &bands, float bay, int seed) {
    const vec2 u = norm(b - a), o{-u.y, u.x};
    const float L = len(b - a);
    float y = y0;
    for (vec2 q : bands) {
      m.st = granite, m.quad(v(a, y), v(b, y), v(b, q.x), v(a, q.x));
      const int n = std::max(1, (int)roundf(L / bay));
      if (!nr) m.st = pane[2], m.quad(v(a, q.x), v(b, q.x), v(b, q.y), v(a, q.y));
      else
        for (int i = 0; i < n; i++) {
          const vec2 p = a + (b - a) * ((float)i / n), e = a + (b - a) * ((i + 1.f) / n), s_ = u * (bay * .12f);
          m.st = granite, m.quad(v(p, q.x), v(p + s_, q.x), v(p + s_, q.y), v(p, q.y)), m.quad(v(e - s_, q.x), v(e, q.x), v(e, q.y), v(e - s_, q.y));
          grid(p + s_ - o * .25f, e - s_ - o * .25f, q.x, q.y, 2, std::max(1, (int)roundf((q.y - q.x) / 1.7f)), seed + i);
          m.st = pale;
          m.quad(v(p + s_, q.x), v(p + s_ - o * .25f, q.x), v(p + s_ - o * .25f, q.y), v(p + s_, q.y)), m.quad(v(e - s_ - o * .25f, q.x), v(e - s_, q.x), v(e - s_, q.y), v(e - s_ - o * .25f, q.y)), m.quad(v(p + s_, q.x), v(e - s_, q.x), v(e - s_ - o * .25f, q.x), v(p + s_ - o * .25f, q.x));
        }
      y = q.y;
    }
    m.st = granite, m.quad(v(a, y), v(b, y), v(b, y1), v(a, y1));
  };
  const vec2 L0{12.5f, 108}, L1{12.5f, 178}, C0{81, 33.6f}, Cm{104.0f, 108}, C1{125, 178};  // corners: along the Rue de Lyon, along the Rue de Charenton
  if (part == 1) {
    const int n = nr ? 14 : 7;
    step(0, 1, w.R, -3, 20.5f, 4.6f, 17.6f, n, 6, w.R - 12);
    step(.03f, .96f, w.R - 9, 20.5f, 27.5f, 22.2f, 25.6f, n, 2, w.R - 24);
    step(.08f, .90f, w.R - 20, 27.5f, 34.0f, 29.4f, 32.2f, n, 1, w.R - 40);
    side(Cm, C0, -3, 20.5f, {{3.2f, 6.0f}, {8.6f, 11.4f}, {13.8f, 16.6f}}, 5.2f, 3);
    m.st = roof;  // the flat roofs behind the bow
    flat_({w.at(0, w.R - 12), C0, Cm}, 20.5f);
    m.st = granite;
    for (int e = 0; e < 2; e++) {  // the ends of the two upper steps
      auto cheek = [&](float t, float r, float deep, float y0, float y1) {
        const vec2 o = w.at(t, r), i = w.at(t, r - deep), a = e ? o : i, b = e ? i : o;
        m.quad(v(a, y0), v(b, y0), v(b, y1), v(a, y1));
      };
      m.st = granite, cheek(e ? .96f : .03f, w.R - 9, 25, 20.4f, 27.5f), cheek(e ? .90f : .08f, w.R - 20, 24, 20.4f, 34);
    }
    // the round hall
    m.st = granite, lathe({66, 0, 96}, {{25, 20.4f}, {25, 37.6f}}, nr ? 40 : 16);
    m.st = pale, lathe({66, 0, 96}, {{25, 37.4f}, {25.5f, 37.5f}, {25.5f, 38.6f}, {24.6f, 38.6f}}, nr ? 40 : 16);
    m.st = roof, m.cyl({66, 38.0f, 96}, {66, 38.4f, 96}, 24.7f, 24.7f, nr ? 40 : 16);
    // the gate on the square, and the broad stairs that go up through it
    const vec2 mid = w.at(.5f, w.R), out = norm(mid - w.c);
    const float turn = atan2f(out.y, out.x) - PI / 2;
    const vec2 q = mid + out * 9.5f;
    {
      Turned t(*this, {q.x, 0, q.y}, turn);
      m.st = dark_;
      box({-12, -1.5f, -1.6f}, {-8.6f, 22.5f, 1.6f}, 4), box({8.6f, -1.5f, -1.6f}, {12, 22.5f, 1.6f}, 4), box({-12, 22.5f, -1.6f}, {12, 26, 1.6f});
      if (nr) {
        m.st = stone(0x55585b, 0, .008f);
        for (float x : {-12.f, 12.f}) box({x - .08f, 0, -1.68f}, {x + .08f, 26.05f, 1.68f});
        m.st = pale;
        for (int i = 0; i < 12; i++) box({-8.5f, -.6f, -8.2f}, {8.5f, (i + 1) * .16f, .6f - i * .36f}, 4 | 16);
        box({-8.5f, -.6f, -9.4f}, {8.5f, 12 * .16f, -3.7f}, 4 | 16);
        m.st = steel;
        for (float x : {-8.4f, -2.8f, 2.8f, 8.4f}) m.cyl({x, .95f, .4f}, {x, 2.87f, -3.7f}, .035f, .035f, 5), m.cyl({x, 0, .4f}, {x, .95f, .4f}, .035f, .035f, 5), m.cyl({x, 1.9f, -3.7f}, {x, 2.87f, -3.7f}, .035f, .035f, 5);
        m.st = S(0x22282c, M_METAL, .3f, 0, .6f);  // the doors above
        box({-8, 1.92f, -9.5f}, {8, 5.0f, -9.2f}, 16);
        m.st = pane[1];
        for (int i = 0; i < 6; i++) box({-7.8f + i * 2.62f, 2.0f, -9.2f}, {-5.4f + i * 2.62f, 4.8f, -9.14f}, 16);
      } else m.st = pale, box({-8.5f, -1, -9}, {8.5f, 1.2f, -1.5f}, 4 | 16);
    }
    if (nr) {
      auto pt = [&](float x, float z) { const float c = cosf(turn), s_ = sinf(turn); return vec3{q.x + x * c - z * s_, 0, q.y + x * s_ + z * c}; };
      solidTurned(pt(-10.3f, 0), 1.7f, 1.6f, turn, -1, 26), solidTurned(pt(10.3f, 0), 1.7f, 1.6f, turn, -1, 26), solidTurned(pt(0, 0), 12, 1.6f, turn, 22.5f, 26);
      const vec3 c = at(pt(0, -1.55f));  // the stairs: from z .6 up to -3.7
      const int i = k.solid(SOL_STEPS, {c.x, 0, c.z}, {2.15f, 0, 8.5f}, yaw + turn - PI / 2, base - .5f, base, base + 12 * .16f, SF_CONCRETE);
      k.sol[i].R = 12;
      solidTurned(pt(0, -6.6f), 8.5f, 2.9f, turn, -1, 12 * .16f);
      const int N = 10;
      for (int j = 0; j < N; j++) { const vec2 a = w.at((float)j / N, w.R + .1f), b = w.at((j + 1.f) / N, w.R + .1f), c_ = w.at((j + 1.f) / N, w.R - 14), d = w.at((float)j / N, w.R - 14); solidPrism({a, b, c_, d}, -2, 30); }
      solidPrism({C0, Cm, {60, 108}, w.at(.1f, w.R - 6)}, -2, 21);
    }
    lamp({q.x + out.x * 3, 14, q.y + out.y * 3}, vec3{1, .88f, .7f} * 7, 28);
  } else {
    // ---- behind: the workshops along both streets, the stage tower
    side(L0, L1, -3, 24, {{3.4f, 7.0f}, {9.4f, 12.2f}, {14.2f, 17.0f}, {19.0f, 21.4f}}, 5.0f, 40);
    side(C1, Cm, -3, 24, {{3.2f, 6.0f}, {8.6f, 11.4f}, {13.8f, 16.6f}}, 5.2f, 70);
    side(L1, C1, -3, 24, {{8.6f, 11.4f}, {13.8f, 16.6f}}, 5.6f, 90);
    m.st = granite, m.quad(v(Cm, 20), v(L0, 20), v(L0, 24), v(Cm, 24));
    m.st = roof, flat_({L0, L1, C1, Cm}, 24);
    const float x0 = 38, x1 = 94, z0 = 114, z1 = 156, H = 46;
    m.st = granite, box({x0, 23.9f, z0}, {x1, H, z1}, 4 | 8);
    m.st = pale, mould(Site::box(x0, z0, x1, z1), {{0, H - 1.3f}, {.5f, H - 1.2f}, {.5f, H + .5f}, {-.5f, H + .5f}});
    m.st = roof, m.quad({x0, H, z1}, {x1, H, z1}, {x1, H, z0}, {x0, H, z0});
    m.st = S(0x7b8083, M_METAL, .5f, .003f, .3f);  // louvres high on the tower
    for (int q = 0; q < 2; q++) { const float x = q ? x1 : x0, d = q ? .2f : -.2f; box({std::min(x, x + d), 38, z0 + 5}, {std::max(x, x + d), 43, z1 - 5}, q ? 1 : 2); }
    box({x0 + 6, 38, z0 - .2f}, {x1 - 6, 43, z0}, 32);
    m.st = S(0xb0b3b3, M_PLAIN, .7f);
    box({20, 24, 160}, {58, 28.5f, 172}, 4), box({70, 24, 162}, {104, 27, 172}, 4), box({18, 24, 114}, {30, 28, 150}, 4);
    if (nr) {
      m.st = S(0x2c3236, M_PLAIN, .6f);  // gates for the lorries that bring the sets
      for (float z : {150.f, 160.f}) box({L1.x - .06f, 0, z}, {L1.x, 4.6f, z + 6}, 2);
      m.st = dark_;
      for (float z : {149.6f, 156.f, 159.6f, 166.f}) box({L1.x - .14f, 0, z}, {L1.x, 5.0f, z + .4f}, 2 | 4);
      const float x = L1.x;  // the box office: a canopy over glass doors
      m.st = pale, box({x - 3.2f, 3.05f, 114}, {x, 3.35f, 132}, 2);
      m.st = steel;
      for (int i = 0; i <= 8; i++) box({x - .16f, -.6f, 114.4f + i * 2.15f}, {x, 3.05f, 114.5f + i * 2.15f}, 2);
      m.st = pane[1], box({x - .08f, -.5f, 114.4f}, {x, 3.05f, 131.6f}, 2);
      solidPrism({L0, Cm, C1, L1}, -2, 46);
    }
  }
}
void bastille() {
  if (part) bastille_opera();
  else bastille_column();
}
