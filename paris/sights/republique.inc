// The monument on the Place de la Republique, 1883: the Republic in bronze with an olive branch, on a drum of stone with three seated figures; below them twelve bronze reliefs,
// and at the front a lion with the urn of the vote. The ring of flower beds with its railing is that of 2002.

// The Republic, 8.4 m to the top of her cap, the branch a metre higher; she looks along +z
void republique_marianne(vec3 p, Finish b) {
  Turned t(*this, p, 0);
  const int s = nr ? 10 : 5;
  auto limb = [&](vec3 a, vec3 c, float r0, float r1) { m.cyl(a, c, r0, r1, s, false); if (nr) m.ball(c, {r1, r1, r1}, s, 6); };
  auto R = [&](float y, float z, float rx, float rz) { return Ring{{0, y, z}, {rx, 0, 0}, {0, 0, rz}, b.col, M_METAL, b.rough}; };
  m.st = b;
  const Ring robe[9] = {R(0, 0, 1.45f, 1.20f), R(.8f, 0, 1.30f, 1.10f), R(2.4f, .02f, 1.12f, .95f), R(4.0f, .04f, .98f, .80f), R(4.75f, .03f, .72f, .60f), R(5.5f, .10f, .80f, .68f), R(6.05f, .06f, .92f, .60f), R(6.45f, 0, .78f, .44f), R(6.70f, 0, .28f, .26f)};
  if (nr) m.loft(robe, 9, 20);
  else { const Ring few[5] = {robe[0], robe[2], robe[4], robe[6], robe[8]}; m.loft(few, 5, 8, false); }
  if (nr) {
    for (int i = 0; i < 22; i++) {  // folds of the robe, falling from the belt
      const float a = TAU * i / 22 + .1f * (i % 3), r0 = .93f + .04f * (i % 2);
      m.cyl({cosf(a) * .72f, 4.75f, sinf(a) * .60f + .03f}, {cosf(a) * 1.12f * r0, 2.4f, sinf(a) * .95f * r0 + .02f}, .05f, .10f, 5, false), m.cyl({cosf(a) * 1.12f * r0, 2.4f, sinf(a) * .95f * r0 + .02f}, {cosf(a) * 1.46f * r0, 0, sinf(a) * 1.22f * r0}, .10f, .15f, 5, false);
    }
    lathe({0, 4.62f, .03f}, {{.80f, 0}, {.84f, .08f}, {.80f, .20f}}, 14);
    m.cyl({-.62f, 6.20f, .42f}, {.66f, 4.85f, .58f}, .09f, .09f, 6);  // the strap of her sword
    m.cyl({.98f, 4.55f, .15f}, {1.32f, 1.7f, -.45f}, .10f, .06f, 7);
    for (float x : {-.34f, .34f}) m.ball({x, 5.72f, .56f}, {.28f, .27f, .22f}, 9, 6);
    // a cloak from the left shoulder, down her back
    const vec3 c[5] = {{.70f, 6.35f, -.10f}, {.95f, 5.0f, -.55f}, {1.15f, 3.2f, -.95f}, {1.25f, 1.5f, -1.15f}, {1.30f, .2f, -1.30f}};
    for (int i = 0; i < 4; i++) for (int j = 0; j < 6; j++) {
      auto q = [&](int k_, int l) { const float f = l / 6.f; return vec3{lerp(c[k_].x, -c[k_].x * .75f, f), c[k_].y, c[k_].z - .30f * sinf(PI * f) + (l & 1 ? .09f : 0)}; };
      m.quad(q(i, j), q(i, j + 1), q(i + 1, j + 1), q(i + 1, j));
    }
  }
  m.cyl({0, 6.55f, 0}, {0, 7.0f, .04f}, .24f, .22f, s, false);
  m.ball({0, 7.32f, .08f}, nr ? vec3{.36f, .46f, .42f} : vec3{.46f, .54f, .50f}, nr ? 14 : 6, nr ? 10 : 4);
  m.ball({0, 7.72f, -.02f}, {.42f, .42f, .46f}, nr ? 12 : 5, nr ? 8 : 4), m.ball({0, 8.06f, .22f}, {.22f, .26f, .26f}, nr ? 10 : 4, nr ? 7 : 3);  // the cap, its tip falling forward
  if (nr) {
    m.cyl({0, 7.30f, .48f}, {0, 7.18f, .55f}, .05f, .07f, 5);
    for (int i = 0; i < 16; i++) { const float a = PI * (i / 15.f) ; m.ball({cosf(a) * .43f, 7.60f, .06f + sinf(a) * .42f}, {.09f, .12f, .09f}, 5, 4); }  // a wreath over her brow
    for (float x : {-.32f, .32f}) m.ball({x, 7.05f, -.16f}, {.15f, .36f, .20f}, 7, 5);
  }
  // the right arm holds up the olive branch
  limb({-.80f, 6.25f, 0}, {-1.42f, 6.75f, .35f}, .27f, .20f), limb({-1.42f, 6.75f, .35f}, {-1.50f, 7.85f, .55f}, .20f, .14f);
  if (nr) {
    m.cyl({-1.52f, 7.6f, .55f}, {-1.40f, 9.35f, .62f}, .05f, .03f, 5);
    for (int i = 0; i < 18; i++) {
      const float y = 7.95f + i * .08f, a = i * 2.4f;
      const vec3 c{-1.49f + (y - 7.95f) * .06f, y, .58f}, d{cosf(a) * .42f, .24f, sinf(a) * .42f}, u{-sinf(a) * .09f, .02f, cosf(a) * .09f};
      m.quad(c, c + d * .55f - u, c + d, c + d * .55f + u);
    }
  } else m.cyl({-1.50f, 7.8f, .55f}, {-1.40f, 9.35f, .62f}, .16f, .30f, 4);
  // the left hand lies on the tables of the law
  limb({.80f, 6.25f, 0}, {1.35f, 5.25f, .10f}, .27f, .20f), limb({1.35f, 5.25f, .10f}, {1.62f, 4.55f, .62f}, .20f, .14f);
  box({1.15f, 0, .05f}, {2.15f, 2.3f, .95f}, 4);
  { Turned q(*this, {1.65f, 2.3f, .50f}, .12f); box({-.52f, 0, -.12f}, {.52f, 1.95f, .12f}, 4); if (nr) { m.cyl({0, 1.95f, -.12f}, {0, 1.95f, .12f}, .52f, .52f, 14); for (int i = 0; i < 6; i++) box({-.36f, .35f + i * .25f, .12f}, {.36f, .43f + i * .25f, .15f}, 16); } }
}
// A woman of stone on a seat, 4.6 m high: Liberty with a torch (0), Equality with the flag (1), Fraternity with a sheaf and two children (2)
void republique_seated(vec3 p, int who, Finish c) {
  Turned t(*this, p, 0);
  auto R = [&](float y, float z, float rx, vec3 b) { return Ring{{0, y, z}, {rx, 0, 0}, b, c.col, c.mat, c.rough}; };
  m.st = c;
  const Ring lap[7] = {R(1.55f, -.45f, .70f, {0, .42f, 0}), R(1.62f, .25f, .86f, {0, .50f, .05f}), R(1.66f, .95f, .84f, {0, .42f, .18f}), R(1.45f, 1.38f, .82f, {0, .26f, .34f}), R(.95f, 1.52f, .80f, {0, .04f, .40f}), R(.45f, 1.58f, .86f, {0, 0, .42f}), R(-.02f, 1.68f, 1.0f, {0, 0, .52f})};
  const Ring bust[6] = {R(1.45f, -.22f, .66f, {0, 0, .46f}), R(2.15f, -.18f, .52f, {0, 0, .38f}), R(2.80f, -.08f, .68f, {0, 0, .48f}), R(3.25f, -.10f, .72f, {0, 0, .36f}), R(3.45f, -.10f, .42f, {0, 0, .26f}), R(3.62f, -.08f, .19f, {0, 0, .19f})};
  m.loft(lap, 7, nr ? 16 : 6), m.loft(bust, 6, nr ? 14 : 6, false);
  const int s = nr ? 8 : 4;
  auto limb = [&](vec3 a, vec3 b, vec3 e, float r) { m.cyl(a, b, r, r * .82f, s, false), m.cyl(b, e, r * .82f, r * .60f, s, false); if (nr) m.ball(b, vec3{1, 1, 1} * (r * .84f), s, 5), m.ball(e, vec3{1, 1, 1} * (r * .72f), s, 5); };
  m.cyl({0, 3.5f, -.08f}, {0, 3.85f, -.04f}, .17f, .15f, s, false), m.ball({0, 4.10f, .02f}, {.29f, .37f, .34f}, nr ? 12 : 5, nr ? 9 : 4);
  if (nr) {
    m.ball({0, 4.22f, -.10f}, {.33f, .32f, .33f}, 10, 7), m.ball({0, 4.05f, -.42f}, {.17f, .17f, .17f}, 7, 5), m.cyl({0, 4.08f, .34f}, {0, 3.99f, .39f}, .035f, .05f, 5);
    for (float x : {-1.f, 1.f}) {
      m.ball({x * .27f, 2.78f, .32f}, {.23f, .22f, .18f}, 8, 6), m.ball({x * .42f, 1.72f, 1.28f}, {.36f, .34f, .36f}, 10, 7);
      m.cyl({x * .42f, 1.72f, 1.32f}, {x * .46f, .12f, 1.78f}, .33f, .24f, 9, false), m.ball({x * .46f, .08f, 2.12f}, {.17f, .11f, .30f}, 8, 5);
    }
    for (int i = 0; i < 9; i++) { const float x = (i - 4) * .19f; m.cyl({x, 1.80f + .05f * (i & 1), 1.42f}, {x * 1.25f, .02f, 1.98f - .05f * (i & 1)}, .05f, .11f, 5, false), m.cyl({x * .9f, 2.0f, .40f}, {x, 1.86f, 1.35f}, .06f, .07f, 5, false); }
    lathe({0, 2.10f, -.18f}, {{.52f, -.06f}, {.58f, 0}, {.52f, .10f}}, 12);
  }
  if (who == 0) {
    limb({.70f, 3.18f, -.10f}, {1.12f, 3.75f, .15f}, {1.02f, 4.60f, .30f}, .21f), limb({-.70f, 3.18f, -.10f}, {-1.02f, 2.45f, .15f}, {-.55f, 2.12f, .85f}, .21f);
    m.cyl({1.02f, 4.35f, .30f}, {1.02f, 5.25f, .30f}, .08f, .19f, s), m.ball({1.02f, 5.55f, .30f}, {.20f, .38f, .20f}, s, nr ? 6 : 3);
  } else if (who == 1) {
    limb({.70f, 3.18f, -.10f}, {1.10f, 2.55f, .20f}, {1.12f, 3.05f, .85f}, .21f), limb({-.70f, 3.18f, -.10f}, {-1.02f, 2.45f, .15f}, {-.50f, 2.15f, .90f}, .21f);
    m.cyl({1.18f, 0, 1.0f}, {1.12f, 5.6f, .70f}, nr ? .07f : .22f, nr ? .05f : .20f, s);
    if (nr) {
      m.ball({1.12f, 5.7f, .70f}, {.10f, .20f, .10f}, 7, 5);
      for (int i = 0; i < 7; i++) {  // the flag hangs down along its staff in folds
        const float a = i / 7.f, b = (i + 1) / 7.f;
        auto q = [](float f, float y) { return vec3{1.14f + .62f * f * (1 - y * .45f), 5.35f - y * 3.1f - f * .9f, .72f + .30f * y + .13f * sinf(f * 13)}; };
        for (int j = 0; j < 4; j++) m.quad(q(a, (j + 1) / 4.f), q(b, (j + 1) / 4.f), q(b, j / 4.f), q(a, j / 4.f));
      }
      m.cyl({-.50f, 2.3f, .95f}, {-.95f, 1.75f, 1.35f}, .05f, .05f, 5), m.cyl({-.50f, 2.3f, .95f}, {-.05f, 1.95f, 1.45f}, .05f, .05f, 5), m.cyl({-.95f, 1.75f, 1.35f}, {-.05f, 1.95f, 1.45f}, .05f, .05f, 5);  // the level of the mason
    }
  } else {
    limb({.70f, 3.18f, -.10f}, {1.10f, 2.40f, .20f}, {1.05f, 1.95f, .95f}, .21f), limb({-.70f, 3.18f, -.10f}, {-1.10f, 2.45f, .25f}, {-1.05f, 2.05f, 1.0f}, .21f);
    if (nr) {
      figure({-1.25f, 0, 1.55f}, 2.3f, .5f), figure({1.30f, 0, 1.60f}, 2.0f, -.6f);
      for (int i = 0; i < 9; i++) { const float a = i * .7f; m.cyl({1.45f, .02f, .2f}, {1.45f + .36f * cosf(a), 2.3f, .2f + .36f * sinf(a)}, .08f, .12f, 5); }
    } else m.cyl({-1.25f, 0, 1.55f}, {-1.25f, 2.2f, 1.55f}, .40f, .28f, 4), m.cyl({1.30f, 0, 1.6f}, {1.30f, 2.0f, 1.6f}, .40f, .28f, 4);
  }
}
// The lion before her, 3 m high, walking out of the front
void republique_lion(vec3 p, float turn, Finish b) {
  Turned t(*this, p, turn);
  m.st = b;
  if (!nr) {
    m.cyl({0, 1.5f, -1.7f}, {0, 1.6f, .6f}, .50f, .60f, 6), m.ball({0, 2.2f, 1.1f}, {.80f, .85f, .60f}, 7, 5), m.ball({0, 2.2f, 1.65f}, {.36f, .36f, .40f}, 5, 4);
    for (float x : {-.4f, .4f}) m.cyl({x, 0, 1.0f}, {x, 1.6f, .7f}, .24f, .30f, 4, false), m.cyl({x, 0, -1.3f}, {x, 1.5f, -1.2f}, .24f, .34f, 4, false);
    return;
  }
  const Ring body[7] = {{{0, 1.50f, -1.75f}, {.22f, 0, 0}, {0, .30f, 0}, b.col, M_METAL, b.rough}, {{0, 1.52f, -1.45f}, {.50f, 0, 0}, {0, .52f, 0}, b.col, M_METAL, b.rough}, {{0, 1.50f, -.85f}, {.48f, 0, 0}, {0, .48f, 0}, b.col, M_METAL, b.rough}, {{0, 1.52f, -.15f}, {.50f, 0, 0}, {0, .52f, 0}, b.col, M_METAL, b.rough},
                        {{0, 1.72f, .45f}, {.62f, 0, 0}, {0, .70f, 0}, b.col, M_METAL, b.rough}, {{0, 1.95f, .90f}, {.55f, 0, 0}, {0, .72f, 0}, b.col, M_METAL, b.rough}, {{0, 2.15f, 1.15f}, {.30f, 0, 0}, {0, .40f, 0}, b.col, M_METAL, b.rough}};
  m.loft(body, 7, 14);
  m.ball({0, 2.22f, 1.05f}, {.66f, .74f, .52f}, 12, 8);
  for (int e = 0; e < 3; e++)  // the mane falls in locks
    for (int i = 0; i < 13; i++) {
      const float a = TAU * (i + e * .5f) / 13, r = .40f + e * .11f, q = r + .10f;
      const vec3 root{cosf(a) * r, 2.34f + sinf(a) * r, 1.55f - e * .28f}, tip{cosf(a) * q, 2.10f + sinf(a) * q * .95f - .12f, 1.12f - e * .34f};
      m.cyl(root, tip, .21f, .08f, 6, false), m.ball(root, {.21f, .21f, .16f}, 5, 3);
    }
  for (int i = 0; i < 7; i++) m.cyl({(i - 3) * .13f, 1.95f, 1.42f - fabsf(i - 3.f) * .06f}, {(i - 3) * .11f, 1.25f + .06f * (i & 1), 1.22f}, .16f, .04f, 6, false);
  m.ball({0, 2.32f, 1.42f}, {.42f, .46f, .42f}, 12, 8), m.ball({0, 2.16f, 1.82f}, {.24f, .21f, .26f}, 10, 7), m.ball({0, 2.26f, 2.04f}, {.09f, .07f, .06f}, 6, 4), m.ball({0, 1.98f, 1.76f}, {.17f, .10f, .20f}, 8, 5);
  for (float x : {-1.f, 1.f}) m.ball({x * .20f, 2.48f, 1.76f}, {.07f, .06f, .06f}, 6, 4), m.ball({x * .36f, 2.76f, 1.30f}, {.11f, .13f, .08f}, 6, 4);
  auto leg = [&](float x, float z0, float y0, vec3 knee, vec3 foot, float r) { m.cyl({x, y0, z0}, knee, r, r * .68f, 9), m.ball(knee, {r * .70f, r * .70f, r * .70f}, 8, 5), m.cyl(knee, foot, r * .66f, r * .55f, 8), m.ball(foot + vec3{0, -.02f, .10f}, {r * .75f, .15f, r * 1.0f}, 8, 5); };
  leg(-.38f, .60f, 1.55f, {-.40f, .85f, .85f}, {-.40f, .16f, .78f}, .30f), leg(.38f, .60f, 1.55f, {.40f, .95f, 1.10f}, {.42f, .16f, 1.35f}, .30f);
  leg(-.36f, -1.25f, 1.45f, {-.40f, .80f, -1.05f}, {-.40f, .16f, -1.45f}, .34f), leg(.36f, -1.25f, 1.45f, {.40f, .78f, -.85f}, {.42f, .16f, -.95f}, .34f);
  const vec3 tail[5] = {{0, 1.6f, -1.85f}, {.10f, 1.1f, -2.15f}, {.35f, .65f, -2.15f}, {.62f, .55f, -1.95f}, {.72f, .85f, -1.75f}};
  for (int i = 0; i < 4; i++) m.cyl(tail[i], tail[i + 1], .09f, .08f, 6);
  m.ball(tail[4], {.13f, .20f, .13f}, 7, 5);
}
// One of the two groups of lamps with dolphins on the square
void republique_dolphins(vec3 p) {
  Turned t(*this, {p.x, ground(p.x, p.z), p.z}, 0);
  const Finish b = S(0x31453c, M_METAL, .5f, 0, .3f);
  m.st = stone(0xc9c2b2, .4f, .012f);
  lathe({0, 0, 0}, {{1.25f, -.6f}, {1.25f, .30f}, {1.0f, .38f}, {.95f, 1.0f}, {1.1f, 1.1f}, {1.1f, 1.25f}, {.3f, 1.28f}}, nr ? 20 : 7);
  solidRound(p, 1.25f, -1, 7);
  m.st = b;
  m.cyl({0, 1.2f, 0}, {0, 6.0f, 0}, nr ? .16f : .28f, nr ? .08f : .20f, nr ? 10 : 4, false);
  const int s = nr ? 8 : 3;
  if (nr) {
    for (int i = 0; i < 3; i++) {
      const float a = TAU * i / 3;
      vec3 q[7];
      for (int j = 0; j < 7; j++) { const float f = j / 6.f, b_ = a + f * 1.5f, r = lerp(.72f, .20f, powf(f, .7f)); q[j] = {cosf(b_) * r, 1.62f + f * 1.9f - (j == 0 ? .12f : 0), sinf(b_) * r}; }
      for (int j = 0; j < 6; j++) m.cyl(q[j], q[j + 1], lerp(.22f, .07f, j / 6.f), lerp(.22f, .07f, (j + 1) / 6.f), 8, false), m.ball(q[j], vec3{1, 1, 1} * lerp(.22f, .07f, j / 6.f), 7, 4);
      m.ball(q[0] + vec3{cosf(a) * .16f, -.14f, sinf(a) * .16f}, {.13f, .10f, .13f}, 7, 5);
      const vec3 e = q[6], u{-sinf(a + 1.5f), 0, cosf(a + 1.5f)};
      m.quad(e - u * .05f, e + u * .05f, e + u * .34f + vec3{0, .30f, 0}, e - u * .10f + vec3{0, .10f, 0}), m.quad(e - u * .05f, e + u * .05f, e + u * .10f + vec3{0, .10f, 0}, e - u * .34f + vec3{0, .30f, 0});
    }
    lathe({0, 3.6f, 0}, {{.16f, 0}, {.30f, .10f}, {.30f, .20f}, {.13f, .32f}}, 10);
  }
  for (int i = 0; i < 5; i++) {
    const float a = TAU * i / 4;
    const vec3 top = i < 4 ? vec3{cosf(a) * .85f, 5.15f, sinf(a) * .85f} : vec3{0, 6.05f, 0};
    m.st = b;
    if (i < 4 && nr) m.cyl({0, 4.7f, 0}, {cosf(a) * .55f, 4.62f, sinf(a) * .55f}, .05f, .04f, 5, false), m.cyl({cosf(a) * .55f, 4.62f, sinf(a) * .55f}, top, .04f, .04f, 5, false);
    if (nr) m.cyl(top, top + vec3{0, .08f, 0}, .12f, .16f, 8);
    m.st = S(0xfff0d0, M_GLOW, .4f, .03f), m.ball(top + vec3{0, .30f, 0}, {.24f, .26f, .24f}, s + 2, nr ? 7 : 3);
  }
}
void republique() {
  const float fl = .020f;
  const Finish wall = stone(0xb7afa0, .60f, fl), trim = carved(0xc2baaa, fl), figure_ = carved(0xbfb8a9, fl * 1.1f), bronze_ = S(0x40463b, M_METAL, .5f, .060f, .30f), relief = S(0x4a4c3c, M_METAL, .48f, .040f, .38f);
  const int seg = nr ? 48 : 16;
  auto turn_ = [&](std::vector<vec2> p, int s = 0) { lathe({0, 0, 0}, p, s ? s : seg); };
  // ---- the ring of beds; it lies over the basin that the map has here, which is of 2013
  if (nr) {
    m.st = trim;
    turn_({{13.0f, -.8f}, {13.0f, .34f}, {12.9f, .42f}, {12.5f, .42f}, {12.45f, .1f}}), turn_({{9.9f, .1f}, {9.9f, .42f}, {9.5f, .42f}, {9.5f, .1f}});
    m.st = S(0x506c30, M_GRASS, .95f), turn_({{12.5f, .30f}, {11.7f, .42f}, {10.7f, .42f}, {9.8f, .30f}});
    m.st = stone(0xaaa294, .8f, .006f), turn_({{9.6f, .26f}, {5, .27f}});
    static const unsigned bloom[4] = {0xb03034, 0xe0b428, 0xdcd8cc, 0x9a3c70};
    Rng r(11);
    for (int e = 0; e < 3; e++)
      for (int i = 0; i < 44; i++) {  // flowers in beds of one colour each, green between them
        const float a = TAU * (i + e * .4f + r.r(-.2f, .2f)) / 44, R = 10.25f + e * .85f, h = r.r(.20f, .32f);
        m.crown({cosf(a) * R, .40f + h * .8f, sinf(a) * R}, {.46f, h, .46f}, rgb(i % 11 > 8 ? 0x4c6a2c : bloom[(i / 11 + e) % 4]), r.r(0, 3));
      }
    m.st = S(0x1f3329, M_METAL, .5f, 0, .2f);
    const int n = 44;
    for (int i = 0; i < n; i++) {
      const float a = TAU * i / n, b = TAU * (i + 1) / n, R = 12.72f;
      const vec3 A{cosf(a) * R, 0, sinf(a) * R}, C{cosf(b) * R, 0, sinf(b) * R};
      auto up = [](vec3 v, float y) { v.y = y; return v; };
      m.cyl(up(A, .4f), up(A, 1.42f), .045f, .04f, 5), m.ball(up(A, 1.47f), {.07f, .09f, .07f}, 5, 3);
      for (float y : {.54f, 1.28f}) m.cyl(up(A, y), up(C, y), .025f, .025f, 4, false);
      for (int j = 1; j < 6; j++) m.cyl(up(lerp(A, C, j / 6.f), .54f), up(lerp(A, C, j / 6.f), 1.28f), .013f, .013f, 3, false);
      const vec3 q = (A + C) * .5f;
      solidTurned(q, len(C - A) * .5f + .05f, .24f, atan2f(C.z - A.z, C.x - A.x), -1, 1.4f, SF_METAL);
    }
  } else {
    m.st = trim, turn_({{13.0f, -.8f}, {13.0f, .42f}, {12.4f, .42f}});
    m.st = S(0x8a5a40, M_CLOTH, .95f), turn_({{12.4f, .3f}, {12.0f, .85f}, {10.0f, .85f}, {9.7f, .3f}});
    m.st = stone(0xaaa294, .8f, 0), turn_({{9.9f, .42f}, {5, .43f}});
  }
  // ---- the foot: three steps, the lower drum with its reliefs, the ledge on which the figures sit
  m.st = trim;
  for (int i = 0; i < 3; i++) turn_({{8.6f - i * .45f, i ? .2f + i * .2f : -.5f}, {8.6f - i * .45f, .4f + i * .2f}, {6.5f, .41f + i * .2f}});
  m.st = wall;
  turn_({{6.45f, .75f}, {6.45f, 4.5f}});
  m.st = trim;
  turn_(nr ? std::vector<vec2>{{6.95f, .75f}, {6.95f, 1.15f}, {6.80f, 1.25f}, {6.76f, 1.42f}, {6.45f, 1.55f}} : std::vector<vec2>{{6.95f, .75f}, {6.95f, 1.2f}, {6.45f, 1.55f}});
  turn_(nr ? std::vector<vec2>{{6.45f, 3.85f}, {6.58f, 3.92f}, {6.60f, 4.10f}, {6.98f, 4.30f}, {7.02f, 4.62f}, {6.9f, 4.70f}, {4.0f, 4.78f}} : std::vector<vec2>{{6.45f, 3.85f}, {7.0f, 4.25f}, {7.0f, 4.70f}, {4.0f, 4.78f}});
  for (int i = 0; i < 12; i++) {  // twelve days in the life of the Republic
    const float a = TAU * (i + .5f) / 12;
    Turned t(*this, {0, 0, 0}, a);
    m.st = relief;
    if (!nr) { box({-1.35f, 1.75f, 6.2f}, {1.35f, 3.65f, 6.62f}, 16 | 4); continue; }
    for (int j = 0; j < 3; j++) { const float u = -1.38f + j * .92f, v_ = u + .92f, z0 = sqrtf(6.50f * 6.50f - u * u), z1 = sqrtf(6.50f * 6.50f - v_ * v_); m.quad({u, 1.75f, z0}, {v_, 1.75f, z1}, {v_, 3.62f, z1}, {u, 3.62f, z0}); }
    box({-1.45f, 1.66f, 6.25f}, {1.45f, 1.78f, 6.62f}, 16), box({-1.45f, 3.60f, 6.25f}, {1.45f, 3.72f, 6.62f}, 16), box({-1.47f, 1.66f, 6.25f}, {-1.36f, 3.72f, 6.58f}, 16), box({1.36f, 1.66f, 6.25f}, {1.47f, 3.72f, 6.58f}, 16);
    Rng r(40 + i);
    for (int j = 0; j < 6; j++) {  // a crowd, some with an arm in the air
      const float x = -1.10f + j * .44f, h = r.r(1.05f, 1.45f), z = sqrtf(6.5f * 6.5f - x * x) + .06f + (j & 1) * .07f, l = r.r(-.10f, .10f);
      m.cyl({x, 1.78f, z}, {x + l, 1.78f + h * .82f, z + .03f}, .17f, .12f, 5, false), m.ball({x + l, 1.78f + h * .93f, z + .06f}, {.09f, .10f, .09f}, 5, 4);
      const float e = r.chance(.45f) ? .32f : -.22f, w = r.chance(.5f) ? 1.f : -1.f;
      m.cyl({x + l, 1.78f + h * .72f, z + .06f}, {x + l + w * .22f, 1.78f + h * .72f + e, z + .10f}, .045f, .03f, 5, false);
    }
    m.cyl({-1.0f + (i * 5 % 7) * .3f, 2.2f, 6.55f}, {-.7f + (i * 5 % 7) * .3f, 3.52f, 6.56f}, .02f, .02f, 4), m.quad({-.70f + (i * 5 % 7) * .3f, 3.1f, 6.56f}, {-.25f + (i * 5 % 7) * .3f, 3.05f, 6.57f}, {-.22f + (i * 5 % 7) * .3f, 3.4f, 6.57f}, {-.66f + (i * 5 % 7) * .3f, 3.5f, 6.56f});
  }
  // ---- the block at the front, with the lion and the urn
  m.st = wall;
  box({-2.1f, .2f, 5.4f}, {2.1f, 2.4f, 9.3f}, 4 | 16);
  m.st = trim;
  mould({{-2.1f, 5.6f}, {-2.1f, 9.3f}, {2.1f, 9.3f}, {2.1f, 5.6f}}, {{.28f, .2f}, {.28f, .62f}, {.12f, .8f}, {0, .84f}}, false), cornice({{-2.1f, 5.6f}, {-2.1f, 9.3f}, {2.1f, 9.3f}, {2.1f, 5.6f}}, 2.62f, .26f, .42f, false);
  m.quad({-2.15f, 2.62f, 9.35f}, {2.15f, 2.62f, 9.35f}, {2.15f, 2.62f, 5.6f}, {-2.15f, 2.62f, 5.6f});
  republique_lion({.15f, 2.62f, 7.1f}, 0, bronze_);
  m.st = bronze_;
  if (nr) {
    lathe({-1.15f, 2.62f, 8.35f}, {{.42f, 0}, {.42f, .10f}, {.24f, .18f}, {.22f, .32f}, {.44f, .62f}, {.48f, .95f}, {.40f, 1.12f}, {.46f, 1.18f}, {.46f, 1.26f}, {.20f, 1.40f}, {0, 1.44f}}, 14);
    for (int i = 0; i < 9; i++) box({-1.4f + i * .3f, 1.52f, 9.3f}, {-1.2f + i * .3f, 1.72f, 9.36f}, 16);
  } else m.cyl({-1.15f, 2.62f, 8.35f}, {-1.15f, 3.95f, 8.35f}, .42f, .42f, 5);
  // ---- the shaft that carries her, with three piers against it
  m.st = wall;
  turn_({{5.0f, 4.75f}, {5.0f, 5.6f}}), turn_({{2.75f, 5.6f}, {2.65f, 12.6f}});
  m.st = trim;
  turn_({{5.0f, 5.5f}, {5.15f, 5.6f}, {5.15f, 5.86f}, {2.7f, 5.95f}}), turn_({{3.15f, 5.9f}, {3.15f, 6.25f}, {2.95f, 6.45f}, {2.72f, 6.55f}});
  if (nr) turn_({{2.66f, 11.4f}, {2.78f, 11.5f}, {2.78f, 11.75f}, {2.68f, 11.85f}}), turn_({{2.66f, 12.5f}, {2.80f, 12.6f}, {2.84f, 12.85f}, {3.25f, 13.05f}, {3.40f, 13.2f}, {3.40f, 13.55f}, {3.30f, 13.62f}, {2.4f, 13.7f}});
  else turn_({{2.66f, 12.5f}, {3.4f, 13.1f}, {3.4f, 13.6f}, {2.4f, 13.7f}});
  m.st = wall, turn_({{2.42f, 13.65f}, {2.30f, 15.0f}});
  m.st = trim, turn_({{2.62f, 13.68f}, {2.62f, 13.9f}, {2.42f, 14.02f}}), turn_({{2.30f, 14.9f}, {2.55f, 15.1f}, {2.55f, 15.45f}, {1.0f, 15.5f}});
  if (nr) {
    for (int i = 0; i < 6; i++) {  // garlands under the cornice
      Turned t(*this, {0, 0, 0}, TAU * (i + .5f) / 6);
      for (int j = 0; j < 8; j++) { const float a = (j - 4) * .131f, b = a + .131f; auto q = [](float a) { return vec3{sinf(a) * 2.74f, 12.30f - .62f * cosf(a * 3), cosf(a) * 2.74f}; }; m.cyl(q(a), q(b), .10f + .05f * cosf(a * 3), .10f + .05f * cosf(b * 3), 6, false); }
      m.ball({sinf(.524f) * 2.74f, 12.32f, cosf(.524f) * 2.74f}, {.17f, .2f, .17f}, 6, 5);
    }
    for (int i = 0; i < 3; i++) {  // tables between the figures
      Turned t(*this, {0, 0, 0}, TAU * i / 3);
      box({-.75f, 7.2f, 2.5f}, {.75f, 10.4f, 2.95f}, 16), m.cyl({0, 10.4f, 2.5f}, {0, 10.4f, 2.95f}, .75f, .75f, 14);
      for (int j = 0; j < 7; j++) box({-.52f, 7.6f + j * .4f, 2.95f}, {.52f, 7.74f + j * .4f, 3.0f}, 16);
    }
    for (int i = 0; i < 24; i++) { const float a = TAU * i / 24; m.ball({cosf(a) * 2.45f, 14.5f, sinf(a) * 2.45f}, {.16f, .2f, .16f}, 6, 4); }
  }
  for (int i = 0; i < 3; i++) {
    Turned t(*this, {0, 0, 0}, i == 0 ? PI / 3 : i == 1 ? -PI / 3 : PI);
    m.st = wall;
    box({-1.15f, 5.8f, 2.2f}, {1.15f, 7.05f, 3.65f}, 4 | 16);
    if (nr) box({-1.25f, 6.85f, 2.2f}, {1.25f, 7.08f, 3.75f}, 16);
    republique_seated({0, 5.88f, 3.15f}, i, figure_);
  }
  republique_marianne({0, 15.5f, 0}, bronze_);
  solidRound({0, 0, 0}, 8.6f, -1, 4.7f), solidRound({0, 0, 0}, 4.4f, 4.7f, 24), solid({-2.3f, -1, 6}, {2.3f, 2.6f, 9.5f});
  republique_dolphins({-19.5f, 0, 1}), republique_dolphins({19.5f, 0, 1});
  for (float x : {-19.5f, 19.5f}) lamp({x, 5.8f, 1}, vec3{1, .84f, .58f} * 8, 20);
  lamp({0, 1.6f, 11.5f}, vec3{1, .80f, .52f} * 6, 13), lamp({-8, 1.6f, -8}, vec3{1, .80f, .52f} * 5, 12), lamp({8, 1.6f, -8}, vec3{1, .80f, .52f} * 5, 12);
}
