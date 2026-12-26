// The Musee d'Orsay, the station that Victor Laloux built for the world's fair of 1900 with its hotel, a museum since 1986. x runs down the river to the west, z out to the quay in the north.
//   part 0 the river front with the eastern clock and four of its seven great windows; 1 the other three and the western clock; 2 the hotel with its dome, the glass awning and the square with the statues in the
//   west; 3 the back on Rue de Lille, the east end and the glass vault over the hall.
static constexpr float OR_F = 36.5f, OR_B = -37.5f, OR_X0 = -87.5f, OR_XE = -72.5f, OR_XW = 40.5f, OR_XH = 55.5f, OR_X1 = 87.5f, OR_Y = 20.5f, OR_P = (40.5f + 72.5f) / 7;  // front, back; east end, edges of the clock pavilions, hotel; the cornice; one great bay
static Finish orsay_wall() { return stone(0xcfc5b0, .55f, .019f); }
static Finish orsay_trim() { return carved(0xdcd4c3, .021f); }
static Finish orsay_shade() { return carved(0xb5ab96, .018f); }
static Finish orsay_slate() { return slate(0x5c646e); }
static Finish orsay_gold() { return S(0xb08a3c, M_METAL, .35f, .010f, .85f); }
static const louvre_Rows &orsay_rows(int kind) {
  static const louvre_Rows T[] = {
    // 0: the hotel, arches on the ground, three storeys behind one tall order
    {{0, 6.2f, 2.5f, .9f, 5.1f, LV_ARCADE, 0, LV_PILASTER, .8f}, {6.2f, 10.9f, 1.7f, 7.1f, 9.7f, LV_RECT, LV_HOOD, 0, 0}, {10.9f, 15.2f, 1.7f, 11.8f, 14.2f, LV_RECT, LV_FRAME, 0, 0}, {15.2f, 20.5f, 1.6f, 15.9f, 18.0f, LV_RECT, LV_FRAME, 0, 1.6f},
     {6.2f, 18.9f, 0, 0, 0, 0, 0, LV_PILASTER, 0}},
    // 1: the back on Rue de Lille
    {{0, 6.2f, 2.4f, .9f, 5.0f, LV_ARCADE, 0, 0, .8f}, {6.2f, 10.9f, 1.6f, 7.1f, 9.7f, LV_RECT, LV_HOOD, 0, 0}, {10.9f, 15.2f, 1.6f, 11.8f, 14.2f, LV_RECT, LV_FRAME, 0, 0}, {15.2f, 20.5f, 1.5f, 15.9f, 18.0f, LV_RECT, LV_FRAME, 0, 1.6f},
     {6.2f, 18.9f, 0, 0, 0, 0, 0, LV_PILASTER, 0}}};
  return T[kind];
}
// The glass of a great arched window of width w over c, its sill, spring and depth; iron bars in it.
void orsay_glass(float c, float w, float sill, float spring, float z, int posts) {
  garenord_pane(garenord_shape(c, w, sill, spring, z, nr ? 14 : 6), .5f, true);
  const float r = w * .5f, d = nr ? .22f : .1f;
  m.st = S(0x4c4a42, M_MONUMENT, .3f, .20f, 0), m.quad({c - r, sill, z + .04f}, {c + r, sill, z + .04f}, {c + r, sill + (spring - sill) * .42f, z + .04f}, {c - r, sill + (spring - sill) * .42f, z + .04f});  // the lit rooms behind its foot
  m.st = S(0x5a5f58, M_METAL, .5f, 0, .4f);
  garenord_bar({c - r, spring}, {c + r, spring}, nr ? .42f : .6f, z, z + d * 1.6f), garenord_bar({c - r, sill + (spring - sill) * .42f}, {c + r, sill + (spring - sill) * .42f}, nr ? .34f : .5f, z, z + d * 1.4f);
  const int n = nr ? posts : 2;
  for (int i = 1; i <= n; i++) {
    const float x = r * (2.f * i / (n + 1) - 1), h = sqrtf(r * r - x * x);
    garenord_bar({c + x, sill}, {c + x, spring + h - .05f}, nr ? (i % 2 ? .13f : .24f) : .4f, z, z + d);
  }
  if (!nr) return;
  for (int i = 1; i < 5; i++) if (i != 2) garenord_bar({c - r, sill + (spring - sill) * i * .21f}, {c + r, sill + (spring - sill) * i * .21f}, .08f, z, z + d * .7f);
  garenord_ring(c, spring, r * .55f, r * .55f + .16f, z, z + d, 14);
}
// A pier of cut stone: courses with deep joints from y0 to y1.
void orsay_pier(float x, float z, float w, float y0, float y1, float out) {
  if (!nr) { box({x - w * .5f, y0, z}, {x + w * .5f, y1, z + out}, 16 | 4 | 8); return; }
  const int n = std::max(1, (int)roundf((y1 - y0) / 1.15f));
  for (int i = 0; i < n; i++) { const float a = lerp(y0, y1, (float)i / n), b = lerp(y0, y1, (i + 1.f) / n); box({x - w * .5f, a + .06f, z}, {x + w * .5f, b - .06f, z + out}, 16); }
}
// A swag of leaves between two points on a wall.
void orsay_swag(vec2 a, vec2 b, float z, float drop, float r) {
  vec3 q{a.x, a.y, z};
  for (int i = 1; i <= 6; i++) { const float v = i / 6.f; const vec3 e{lerp(a.x, b.x, v), lerp(a.y, b.y, v) - 4 * drop * v * (1 - v), z}; m.cyl(q, e, r * (.55f + 1.6f * (v - .16f) * (1.16f - v)), r * (.55f + 1.6f * v * (1 - v)), 5, false), q = e; }
}
void orsay_clock(vec2 c, float z, float r, float time) {  // dark glass by day, bright at night; numerals on plates of enamel, rings, hands and a rose of gold
  std::vector<vec3> p;
  const int n = nr ? 36 : 14;
  for (int i = 0; i < n; i++) p.push_back({c.x + cosf(TAU * i / n) * r, c.y + sinf(TAU * i / n) * r, z});
  m.st = S(0x5e564a, M_MONUMENT, .5f, .85f, 0), sheet(p);
  m.st = orsay_gold();
  if (nr) garenord_ring(c.x, c.y, r * .94f, r * 1.03f, z, z + .16f, 36, 0, TAU, true), garenord_ring(c.x, c.y, r * .60f, r * .64f, z, z + .08f, 28, 0, TAU), garenord_ring(c.x, c.y, 0.01f, r * .16f, z, z + .14f, 12, 0, TAU);
  else garenord_ring(c.x, c.y, r * .92f, r * 1.03f, z, z + .12f, 14, 0, TAU);
  static const char *N[12] = {"XII", "I", "II", "III", "IIII", "V", "VI", "VII", "VIII", "IX", "X", "XI"};
  auto at_ = [&](float a, float out, float side) { return vec2{c.x + cosf(a) * out + sinf(a) * side, c.y + sinf(a) * out - cosf(a) * side}; };
  const float U = r * .058f, a0 = r * .69f, a1 = r * .88f, f = z + (nr ? .06f : .12f);
  for (int h = 0; h < 12; h++) {
    const float a = PI / 2 - h * TAU / 12;
    m.st = S(0xe9e3d2, M_MONUMENT, .6f, .10f, 0), garenord_bar(at_(a, r * .655f, 0), at_(a, r * .925f, 0), r * .33f, f, f);
    m.st = S(0x1a1c20, M_PLAIN, .7f);
    if (!nr) { garenord_bar(at_(a, a0, 0), at_(a, a1, 0), r * .13f, f + .1f, f + .1f); continue; }
    float wide = 0;
    for (const char *k_ = N[h]; *k_; k_++) wide += *k_ == 'I' ? U : U * 1.8f;
    float x = -wide * .5f;
    for (const char *k_ = N[h]; *k_; k_++) {
      const float w = *k_ == 'I' ? U : U * 1.8f, l = x + w * .14f, q = x + w * .86f, o = x + w * .5f;
      if (*k_ == 'I') garenord_bar(at_(a, a0, o), at_(a, a1, o), r * .038f, f + .03f, f + .03f);
      if (*k_ == 'V') garenord_bar(at_(a, a0, o), at_(a, a1, l), r * .038f, f + .03f, f + .03f), garenord_bar(at_(a, a0, o), at_(a, a1, q), r * .024f, f + .035f, f + .035f);
      if (*k_ == 'X') garenord_bar(at_(a, a0, q), at_(a, a1, l), r * .038f, f + .03f, f + .03f), garenord_bar(at_(a, a0, l), at_(a, a1, q), r * .024f, f + .035f, f + .035f);
      x += w;
    }
  }
  if (nr) {
    m.st = S(0x3a3a36, M_METAL, .5f, 0, .5f);
    for (int i = 0; i < 12; i++) { const float a = TAU * (i + .5f) / 12; garenord_bar(at_(a, r * .16f, 0), at_(a, r * .60f, 0), r * .018f, z, z + .05f); }  // the bars between the panes
  }
  const float big = PI / 2 - fmodf(time, 1) * TAU, small = PI / 2 - time * TAU / 12, d = nr ? .10f : .16f;
  m.st = orsay_gold();
  garenord_bar(at_(small, -r * .14f, 0), at_(small, r * .50f, 0), r * .075f, f + d, f + d), garenord_bar(at_(big, -r * .18f, 0), at_(big, r * .80f, 0), r * .05f, f + d * 2, f + d * 2);
}
// What runs along the whole river front: the entablature with its blocks, and the rail on it.
void orsay_edge(vec2 a, vec2 b, bool rail_) {
  m.st = orsay_trim();
  const float Y = OR_Y;
  if (nr) {
    mould({a, b}, {{0, Y - 1.9f}, {.16f, Y - 1.85f}, {.16f, Y - 1.5f}, {.05f, Y - 1.45f}, {.05f, Y - .75f}, {.35f, Y - .7f}, {.95f, Y - .42f}, {1.0f, Y - .05f}, {0, Y}}, false);
    const vec2 u = norm(b - a), o{-u.y, u.x};
    const float L = len(b - a);
    Turned t(*this, {a.x, 0, a.y}, atan2f(u.y, u.x));
    const int n = (int)(L / 1.15f);
    for (int i = 0; i < n; i++) { const float x = (i + .5f) * L / n; box({x - .2f, Y - .75f, 0}, {x + .2f, Y - .45f, .72f}, 16 | 8); }
  } else mould({a, b}, {{0, Y - 1.6f}, {.35f, Y - 1.4f}, {.95f, Y - .5f}, {.95f, Y - .05f}, {0, Y}}, false);
  if (rail_) { const vec2 u = norm(b - a), o{-u.y, u.x}; louvre_rail(a + o * .2f, b + o * .2f, Y, 1.35f); }
}
// One of the seven great bays; the middle of it at c. town: one of the three cities sits over it, else there is a round dormer in the slates.
void orsay_bay(float c, int town) {
  const float P = OR_P, F = OR_F, w = 11.4f, sill = 1.5f, sp = 9.6f, D = nr ? 1.4f : -.14f, Y = OR_Y;
  const Finish wall = orsay_wall(), trim = orsay_trim();
  m.st = wall;
  if (nr) garenord_wall(c - P * .5f, c + P * .5f, -3, [&](float) { return Y - 1.9f; }, F, c, w, sill, sp, D, 14);
  else m.quad({c - P * .5f, -3, F}, {c + P * .5f, -3, F}, {c + P * .5f, Y - 1.5f, F}, {c - P * .5f, Y - 1.5f, F});
  orsay_glass(c, w, sill, sp, F - D, 7);
  m.st = trim;
  garenord_ring(c, sp, w * .5f, w * .5f + (nr ? .55f : .9f), F, F + (nr ? .34f : .18f), nr ? 16 : 6);
  if (nr) {
    garenord_ring(c, sp, w * .5f + .75f, w * .5f + .95f, F, F + .16f, 16);
    for (float s_ : {-1.f, 1.f}) box({c + s_ * (w * .5f + .5f) - .5f, sp - .5f, F}, {c + s_ * (w * .5f + .5f) + .5f, sp, F + .42f}, 16);
    box({c - .75f, sp + w * .5f - .5f, F - .4f}, {c + .75f, Y - 1.75f, F + .72f}, 16), box({c - .95f, Y - 2.25f, F}, {c + .95f, Y - 1.8f, F + .9f}, 16);
    m.st = carved(0xe4dccc, .022f), m.ball({c, sp + w * .5f + 1.0f, F + .8f}, {.48f, .62f, .34f}, 9, 6), m.ball({c, sp + w * .5f + 1.45f, F + .72f}, {.66f, .4f, .34f}, 8, 5);  // a head on the keystone, leaves beside it
    for (float s_ : {-1.f, 1.f}) orsay_swag({c + s_ * .8f, Y - 2.5f}, {c + s_ * 4.4f, Y - 2.8f}, F + .10f, .32f, .24f);
    m.st = trim, box({c - w * .5f - .1f, sill - .3f, F}, {c + w * .5f + .1f, sill, F + .3f}, 16 | 4);
    m.st = stone(0xc3b9a4, .55f, .017f), box({c - w * .5f, -3, F}, {c + w * .5f, .55f, F + .22f}, 16 | 4);
  }
  // the roof over it: slate with a foot of zinc, a window in stone
  const float z0 = F - 1.0f, z1 = z0 - 2.1f, z2 = z0 - 5.2f, yt = 30.4f, l = c - P * .5f, r = c + P * .5f;
  m.st = zinc(0x9aa1a6), m.quad({l, Y + .02f, F}, {r, Y + .02f, F}, {r, Y + .02f, z0}, {l, Y + .02f, z0});
  m.st = orsay_slate(), m.quad({l, Y, z0}, {r, Y, z0}, {r, 26.0f, z1}, {l, 26.0f, z1}), m.quad({l, 26.0f, z1}, {r, 26.0f, z1}, {r, yt, z2}, {l, yt, z2});
  m.st = zinc(0x9aa1a6), m.quad({l, yt, z2}, {r, yt, z2}, {r, yt, 26.5f}, {l, yt, 26.5f}), box({l, yt - .25f, z2 - .15f}, {r, yt + .3f, z2 + .25f}, 1 | 2 | 16 | 4);
  m.st = orsay_slate(), m.quad({r, 21.0f, 21}, {l, 21.0f, 21}, {l, yt, 26.5f}, {r, yt, 26.5f});
  if (!town) {  // the bull's eye
    const float z = F - .75f;
    m.st = orsay_wall(), box({c - 2.2f, Y, z - 4}, {c + 2.2f, Y + 4.3f, z}, 16 | 4);
    m.st = dark(0x2a3138), m.cyl({c, Y + 2.9f, z - .1f}, {c, Y + 2.9f, z + (nr ? .04f : .16f)}, 1.05f, 1.05f, nr ? 16 : 8);
    m.st = trim;
    garenord_ring(c, Y + 2.9f, 1.0f, 1.45f, z, z + .3f, nr ? 16 : 8, 0, TAU, true);
    garenord_ring(c, Y + 3.0f, 2.05f, 2.75f, z, z + .6f, nr ? 12 : 4, PI * .12f, PI * .88f);
    if (nr) {
      for (int i = 0; i < 12; i++) { const float a = PI * (.12f + .76f * i / 12), b = PI * (.12f + .76f * (i + 1) / 12); auto q = [&](float t, float d) { return vec3{c + cosf(t) * 2.75f, Y + 3.0f + sinf(t) * 2.75f, z + d}; }; m.quad(q(a, .6f), q(a, -3), q(b, -3), q(b, .6f)); }
      for (float s_ : {-1.f, 1.f}) {
        box({c + s_ * 1.85f - .35f, Y, z}, {c + s_ * 1.85f + .35f, Y + 3.6f, z + .4f}, 16 | 4), box({c + s_ * 2.0f - .7f, Y + 3.6f, z - 1}, {c + s_ * 2.0f + .7f, Y + 4.0f, z + .7f}, 16);
        lathe({c + s_ * 2.35f, Y + 4.0f, z}, {{.34f, 0}, {.22f, .3f}, {.44f, .8f}, {.34f, 1.15f}, {.12f, 1.35f}, {0, 1.9f}}, 7);
        garenord_bar({c, Y + 1.9f}, {c, Y + 3.9f}, .09f, z, z + .12f);
      }
      garenord_bar({c - 1, Y + 2.9f}, {c + 1, Y + 2.9f}, .09f, z, z + .12f);
      m.ball({c, Y + 5.75f, z + .2f}, {.55f, .65f, .4f}, 8, 5);
    } else m.quad({c - 2.5f, Y + 4.3f, z}, {c + 2.5f, Y + 4.3f, z}, {c + 1.2f, Y + 5.6f, z}, {c - 1.2f, Y + 5.6f, z});
  } else {  // Bordeaux, Toulouse and Nantes
    const float z = F - .2f;
    m.st = orsay_wall(), box({c - 2.9f, Y, z - 4.5f}, {c + 2.9f, Y + 6.0f, z - 1.2f}, 16 | 4);
    m.st = trim, garenord_ring(c, Y + 6.0f, 0, 2.9f, z - 1.2f, z - 1.2f, nr ? 12 : 5), garenord_ring(c, Y + 6.0f, 2.5f, 3.1f, z - 1.2f, z - .7f, nr ? 12 : 5);
    for (int i = 0; i < (nr ? 12 : 5); i++) { const float k_ = nr ? 12 : 5, a = PI * i / k_, b = PI * (i + 1) / k_; auto q = [&](float t, float d) { return vec3{c + cosf(t) * 3.1f, Y + 6.0f + sinf(t) * 3.1f, d}; }; m.quad(q(a, z - .7f), q(a, z - 4.5f), q(b, z - 4.5f), q(b, z - .7f)); }
    box({c - 2.4f, Y, z - 1.2f}, {c + 2.4f, Y + 1.7f, z + .9f}, 16 | 4);
    m.st = carved(0xe4dccc, .024f);
    if (nr) {
      box({c - 1.0f, Y + 1.7f, z - 1.0f}, {c + 1.0f, Y + 3.0f, z}, 16 | 4), figure({c, Y + 1.7f, z - .2f}, 5.6f, 0, SEATED);
      for (float s_ : {-1.f, 1.f}) m.ball({c + s_ * 1.75f, Y + 2.2f, z}, {.55f, .75f, .5f}, 8, 5), m.cyl({c + s_ * 1.75f, Y + 2.6f, z}, {c + s_ * 1.9f, Y + 4.4f, z - .3f}, .16f, .10f, 5, false);
      for (int i = -1; i <= 1; i++) box({c + i * .42f - .16f, Y + 6.45f, z - .35f}, {c + i * .42f + .16f, Y + 7.15f + (i ? 0 : .3f), z + .05f}, 4);  // the crown of walls that a city wears
    } else box({c - 1.1f, Y + 1.7f, z - 1}, {c + 1.1f, Y + 4.2f, z + .8f}, 16 | 4), box({c - .6f, Y + 4.2f, z - .8f}, {c + .6f, Y + 7.0f, z + .1f}, 16 | 4);
  }
}
// A pavilion of the river front with one of the two giant clocks, its middle at c.
void orsay_pavilion(float c) {
  const float W = 7.5f, Z = OR_F + 1.2f, Y = OR_Y, D = 15.5f, w = 6.2f, sill = 1.5f, sp = 9.0f, dp = nr ? 1.3f : -.14f, cy = 26.4f, R = 3.35f;
  const Finish wall = orsay_wall(), trim = orsay_trim(), pale = carved(0xe4dccc, .023f);
  m.st = wall;
  if (nr) garenord_wall(c - W, c + W, -3, [&](float) { return Y - 1.9f; }, Z, c, w, sill, sp, dp, 12);
  else m.quad({c - W, -3, Z}, {c + W, -3, Z}, {c + W, Y - 1.5f, Z}, {c - W, Y - 1.5f, Z});
  m.quad({c + W, -3, Z}, {c + W, -3, Z - D}, {c + W, Y, Z - D}, {c + W, Y, Z}), m.quad({c - W, -3, Z - D}, {c - W, -3, Z}, {c - W, Y, Z}, {c - W, Y, Z - D});
  orsay_glass(c, w, sill, sp, Z - dp, 3);
  m.st = trim, garenord_ring(c, sp, w * .5f, w * .5f + .6f, Z, Z + (nr ? .34f : .18f), nr ? 12 : 5);
  m.st = wall;
  for (float s_ : {-1.f, 1.f}) orsay_pier(c + s_ * 6.35f, Z, 2.0f, -2.6f, Y - 1.9f, nr ? .30f : .4f);
  if (nr) {
    m.st = trim;
    for (float s_ : {-1.f, 1.f}) {  // columns beside the arch, each with a figure over it
      const float x = c + s_ * 4.35f;
      box({x - .75f, -2, Z}, {x + .75f, 2.0f, Z + 1.35f}, 16 | 4), column({x, 2.0f, Z + .66f}, .46f, 10.2f), box({x - .8f, 12.2f, Z}, {x + .8f, 13.0f, Z + 1.4f}, 16);
      m.st = pale, louvre_man({x, 13.3f, Z + .7f}, 3.4f, s_ * -.3f, s_ > 0 ? 2 : 5), m.st = trim;
    }
    box({c - .6f, sp + w * .5f - .4f, Z - .3f}, {c + .6f, sp + w * .5f + 1.4f, Z + .7f}, 16);
    m.st = pale;  // a shield between branches over the arch
    m.ball({c, 15.3f, Z + .15f}, {1.15f, 1.5f, .35f}, 12, 7), garenord_ring(c, 15.3f, 1.2f, 1.6f, Z, Z + .3f, 14, 0, TAU);
    for (float s_ : {-1.f, 1.f}) orsay_swag({c + s_ * 1.5f, 16.4f}, {c + s_ * 3.4f, 16.9f}, Z + .15f, .9f, .22f);
  }
  orsay_edge({c - W, Z}, {c + W, Z}, false), orsay_edge({c + W, Z}, {c + W, Z - 2.6f}, false), orsay_edge({c - W, Z - 2.6f}, {c - W, Z}, false);
  // the storey of the clock: a wall that ends in a round gable
  const int n = nr ? 14 : 6;
  const float A = 6.3f, r1 = 5.2f, y1 = 28.4f, a0 = asinf((y1 - cy) / r1), zc = Z - .5f, zb = Z - 4.5f;
  std::vector<vec3> f{{c - A, Y, zc}, {c + A, Y, zc}, {c + A, y1, zc}}, g_;
  for (int i = 0; i <= n; i++) { const float a = lerp(a0, PI - a0, (float)i / n); f.push_back({c + cosf(a) * r1, cy + sinf(a) * r1, zc}); }
  f.push_back({c - A, y1, zc});
  m.st = wall, sheet(f);
  for (auto it = f.rbegin(); it != f.rend(); ++it) g_.push_back({it->x, it->y, zb});
  sheet(g_);
  for (size_t i = 2; i < f.size(); i++) { const vec3 a = f[i - 1], b = f[(i) % f.size()]; if (len(b - a) > .05f) m.quad({a.x, a.y, zc}, {a.x, a.y, zb}, {b.x, b.y, zb}, {b.x, b.y, zc}); }
  m.quad({c - A, Y, zb}, {c - A, Y, zc}, {c - A, y1, zc}, {c - A, y1, zb});
  m.st = trim, garenord_ring(c, cy, r1 - .35f, r1 + .45f, zc, zc + (nr ? .95f : .8f), n, a0 - .06f, PI - a0 + .06f, true);
  for (float s_ : {-1.f, 1.f}) box({std::min(c + s_ * 4.55f, c + s_ * (A + .35f)), y1 - .15f, zb}, {std::max(c + s_ * 4.55f, c + s_ * (A + .35f)), y1 + .45f, zc + .95f}, 16);
  if (nr) for (int i = 0; i < n; i++) { const float a = lerp(a0 - .06f, PI - a0 + .06f, (float)i / n), b = lerp(a0 - .06f, PI - a0 + .06f, (i + 1.f) / n), q = r1 + .45f; m.quad({c + cosf(a) * q, cy + sinf(a) * q, zc + .95f}, {c + cosf(a) * q, cy + sinf(a) * q, zb}, {c + cosf(b) * q, cy + sinf(b) * q, zb}, {c + cosf(b) * q, cy + sinf(b) * q, zc + .95f}); }
  garenord_ring(c, cy, R + .05f, R + .75f, zc, zc + (nr ? .55f : .3f), nr ? 30 : 12, 0, TAU, true);
  orsay_clock({c, cy}, zc + (nr ? .12f : .2f), R, 10.15f);
  if (nr) {
    for (int i = 0; i < 24; i++) { const float a = TAU * i / 24; m.ball({c + cosf(a) * (R + .4f), cy + sinf(a) * (R + .4f), zc + .55f}, {.13f, .13f, .10f}, 5, 3); }
    for (float s_ : {-1.f, 1.f}) {
      m.st = wall, orsay_pier(c + s_ * 5.5f, zc, 1.3f, Y + 1.4f, y1 - .2f, .35f);
      m.st = trim, box({c + s_ * 6.9f - .75f, Y, Z - 2.0f}, {c + s_ * 6.9f + .75f, Y + 1.6f, Z + .15f}, 4);
      m.st = pale, figure({c + s_ * 6.85f, Y + 1.6f, Z - .9f}, 4.4f, s_ * .35f, s_ > 0 ? STAND : RAISE), m.st = trim;
      m.st = pale, orsay_swag({c + s_ * 1.0f, Y + 1.6f}, {c + s_ * 4.4f, Y + 2.2f}, zc + .25f, .7f, .24f);
    }
    box({c - A, Y, zc}, {c + A, Y + .9f, zc + .55f}, 16 | 4);
    m.st = pale, m.ball({c, cy + r1 + .7f, zc + .5f}, {1.0f, 1.0f, .5f}, 9, 6);
    for (float s_ : {-1.f, 1.f}) m.ball({c + s_ * 1.4f, cy + r1 + .25f, zc + .5f}, {1.0f, .45f, .35f}, 8, 5);
  } else {
    m.st = trim, box({c - A, Y, zc}, {c + A, Y + .9f, zc + .55f}, 16 | 4), box({c - .9f, cy + r1, zc - .2f}, {c + .9f, cy + r1 + 1.6f, zc + .7f}, 4);
    m.st = pale;
    for (float s_ : {-1.f, 1.f}) box({c + s_ * 6.85f - .55f, Y, Z - 1.4f}, {c + s_ * 6.85f + .55f, Y + 5.6f, Z - .3f}, 4);
  }
  // its roof: slate, bulging, cut off at the top
  const std::vector<vec2> ring{{c - W + .4f, Z - .8f}, {c + W - .4f, Z - .8f}, {c + W - .4f, Z - D}, {c - W + .4f, Z - D}};
  m.st = orsay_slate();
  mould(ring, nr ? std::vector<vec2>{{0, Y}, {-.35f, 25.5f}, {-1.1f, 29.8f}, {-2.4f, 33.4f}, {-3.9f, 35.6f}} : std::vector<vec2>{{0, Y}, {-.6f, 27.8f}, {-2.4f, 33.4f}, {-3.9f, 35.6f}}, true);
  m.st = zinc(0x9aa1a6);
  const float q = 3.9f, x0 = c - W + .4f + q, x1 = c + W - .4f - q, z0 = Z - D + q, z1 = Z - .8f - q;
  box({x0 - .4f, 35.4f, z0 - .4f}, {x1 + .4f, 36.1f, z1 + .4f}, 4);
  if (nr) {
    m.st = lattice(0x3a4046, .12f);
    const vec2 k_[4] = {{x0, z1}, {x1, z1}, {x1, z0}, {x0, z0}};
    for (int e = 0; e < 4; e++) { const vec2 a = k_[e], b = k_[(e + 1) % 4]; const float u = roundf(len(b - a) / 1.1f); panel({a.x, 36.1f, a.y}, {b.x, 36.1f, b.y}, {b.x, 37.2f, b.y}, {a.x, 37.2f, a.y}, 0, 0, u, 1), panel({b.x, 36.1f, b.y}, {a.x, 36.1f, a.y}, {a.x, 37.2f, a.y}, {b.x, 37.2f, b.y}, 0, 0, u, 1); }
    m.st = zinc(0x9aa1a6);
    for (vec2 v : k_) lathe({v.x, 36.1f, v.y}, {{.2f, 0}, {.15f, 1.0f}, {.34f, 1.3f}, {.10f, 1.8f}, {0, 3.4f}}, 6);
  } else m.st = zinc(0x6a7178), box({x0, 36.1f, z0}, {x1, 36.9f, z1}, 4);
}
void orsay_vault() {  // glass on iron over the hall, 40 m wide
  const float H = 21.5f, y0 = 20.5f, up = 13.2f, R = (H * H + up * up) / (2 * up), x0 = OR_X0 + 1, x1 = OR_XH;
  const int n = nr ? 12 : 8;
  auto P = [&](int i) { const float a = asinf(H / R) * (1 - 2.f * i / n); return vec2{sinf(a) * R, y0 + up - R + cosf(a) * R}; };
  for (int i = 0; i < n; i++) {
    const vec2 a = P(i), b = P(i + 1);
    m.st = i < n / 6 + 1 || i >= n - n / 6 - 1 ? zinc(0x8f979c) : garenord_glazing();
    m.quad({x0, a.y, a.x}, {x1, a.y, a.x}, {x1, b.y, b.x}, {x0, b.y, b.x});
    if (!nr) continue;
    m.st = S(0x7d868b, M_METAL, .55f, 0, .3f);
    const vec2 u = norm(vec2{b.y - a.y, -(b.x - a.x)}) * .16f;  // out of the curve
    for (int k_ = 0; k_ <= 18; k_++) { const float x = lerp(x0 + .3f, x1 - .3f, k_ / 18.f); m.quad({x - .2f, a.y + u.y, a.x + u.x}, {x + .2f, a.y + u.y, a.x + u.x}, {x + .2f, b.y + u.y, b.x + u.x}, {x - .2f, b.y + u.y, b.x + u.x}); }
  }
  m.st = zinc(0x9aa1a6), box({x0, y0 + up - .3f, -1.3f}, {x1, y0 + up + 1.0f, 1.3f}, 4);
  for (int e = 0; e < 2; e++) {  // its ends
    std::vector<vec3> f;
    for (int i = 0; i <= n; i++) f.push_back({e ? x1 : x0, P(e ? n - i : i).y, P(e ? n - i : i).x});
    if (dot(cross(f[1] - f[0], f[n] - f[0]), vec3{e ? 1.f : -1.f, 0, 0}) < 0) std::reverse(f.begin(), f.end());
    m.st = e ? zinc(0x8f979c) : orsay_wall(), sheet(f);
  }
}
void orsay_animal(vec3 p, float turn, int kind) {  // of cast iron, before the west front: 0 the rhinoceros, 1 the horse with the harrow, 2 the young elephant in the snare
  Turned t(*this, p, turn);
  m.st = orsay_trim(), box({-1.3f, -1, -2.4f}, {1.3f, 1.0f, 2.4f}, 4), box({-1.42f, .82f, -2.52f}, {1.42f, 1.0f, 2.52f});
  m.st = S(kind == 1 ? 0x6b6454 : 0x656a64, M_METAL, .6f, 0, .35f);
  if (!nr) {
    const float h = kind == 1 ? 2.3f : 2.2f;
    box({-.7f, 1.0f, -1.5f}, {.7f, 1 + h, 1.2f}, 4), box({-.35f, 1 + h * .55f, 1.2f}, {.35f, 1 + h * (kind ? 1.35f : .95f), 2.1f}, 4 | 16);
    return;
  }
  Turned u(*this, {0, 1.0f, 0});
  const int a = nr ? 10 : 5, b = nr ? 7 : 4;
  const float h = kind == 1 ? 1.75f : kind == 2 ? 1.65f : 1.35f;
  m.ball({0, h, -.2f}, {kind == 1 ? .55f : .78f, kind == 1 ? .58f : .80f, 1.45f}, a, b);
  if (kind != 1) m.ball({0, h + .05f, 1.0f}, {.62f, .66f, .7f}, a, b);
  if (kind == 0) m.ball({0, h - .15f, 1.75f}, {.36f, .40f, .62f}, a, b), m.cyl({0, h + .05f, 2.15f}, {0, h + .85f, 2.35f}, .15f, .02f, 6, false), m.cyl({0, h + .15f, 1.8f}, {0, h + .5f, 1.85f}, .11f, .02f, 5, false);
  if (kind == 1) m.cyl({0, h + .1f, .9f}, {0, h + 1.15f, 1.6f}, .42f, .24f, a, false), m.ball({0, h + 1.15f, 1.85f}, {.2f, .24f, .5f}, a, b), m.cyl({0, h + .1f, -1.5f}, {0, h - .9f, -1.85f}, .13f, .06f, 5, false);
  if (kind == 2) {
    m.ball({0, h + .55f, 1.55f}, {.5f, .58f, .55f}, a, b);
    m.cyl({0, h + .5f, 1.95f}, {0, h + 1.15f, 2.4f}, .22f, .15f, 7, false), m.cyl({0, h + 1.15f, 2.4f}, {0, h + 1.75f, 2.2f}, .15f, .08f, 7, false);
    for (float x : {-1.f, 1.f}) { const vec3 q0{x * .42f, h + .95f, 1.4f}, q1{x * 1.05f, h + 1.0f, 1.1f}, q2{x * 1.0f, h + .2f, 1.05f}, q3{x * .45f, h + .15f, 1.35f}; m.quad(q0, q1, q2, q3), m.quad(q3, q2, q1, q0); m.cyl({x * .2f, h + .3f, 1.95f}, {x * .3f, h + .25f, 2.5f}, .06f, .02f, 4, false); }
  }
  const float r = kind == 1 ? .13f : .24f;
  for (float x : {-1.f, 1.f}) for (float z : {-1.05f, .8f}) m.cyl({x * .42f, 0, z}, {x * .40f, h - .1f, z}, r, r * 1.35f, nr ? 7 : 4, false);
  if (!nr) return;
  m.cyl({0, h, -1.6f}, {0, h - .8f, -1.75f}, .06f, .05f, 4, false);
  if (kind == 1) box({-.7f, .02f, -2.2f}, {.7f, .2f, -1.6f});
}
void orsay_hotel() {
  const float F = OR_F, B = OR_B, X0 = OR_XH, X1 = OR_X1, Y = OR_Y, r = 7.0f;
  const louvre_Rows &R = orsay_rows(0);
  std::vector<vec2> p{{X0, F}, {X1, F}, {X1, B + r}};
  for (int i = 1; i < 4; i++) { const float a = PI / 2 * i / 4; p.push_back({X1 - r + cosf(a) * r, B + r - sinf(a) * r}); }
  p.push_back({X1 - r, B}), p.push_back({X0, B});
  // the fronts: to the quay, to the square, the round corner, Rue de Lille
  louvre_face(p[0], p[1], R, 0, 4.57f, 10);
  louvre_face(p[1], p[2], R, 0, 4.8f, 40);
  for (int i = 2; i < 6; i++) louvre_face(p[i], p[i + 1], R, 0, 3.0f, 80 + i * 3);
  louvre_face(p[6], p[7], R, 0, 5.0f, 100);
  louvre_bands(p, R, 0, .55f, false);
  if (nr) {  // balconies of iron along the first and the third floor
    for (float y : {6.25f, 15.2f}) {
      for (int e = 0; e < 3; e++) {
        const vec2 a = p[e == 2 ? 6 : e], b = p[e == 2 ? 7 : e + 1], u = norm(b - a), o = vec2{-u.y, u.x} * .85f;
        m.st = orsay_trim();
        if (y > 7) mould({a, b}, {{0, y - .3f}, {.85f, y - .12f}, {.88f, y + .06f}, {0, y + .07f}}, false);
        const vec2 A = a + o, C = b + o;
        const float k_ = roundf(len(b - a) / .62f);
        m.st = lattice(0x2a2f31, .055f);
        panel({A.x, y + .06f, A.y}, {C.x, y + .06f, C.y}, {C.x, y + .95f, C.y}, {A.x, y + .95f, A.y}, 0, 0, k_, 1);
        m.st = iron(), m.cyl({A.x, y + .97f, A.y}, {C.x, y + .97f, C.y}, .04f, .04f, 4, false);
      }
      m.st = orsay_trim(), mould(p, {{0, y - .3f}, {.85f, y - .12f}, {.88f, y + .06f}, {0, y + .07f}}, false);
    }
  }
  louvre_roof(p, false, Y, 4.4f, 8.4f);
  louvre_dormers(p[0], p[1], Y, 4.57f, 4.4f, 1, 130), louvre_dormers(p[1], p[2], Y, 4.8f, 4.4f, 1, 150), louvre_dormers(p[6], p[7], Y, 5.0f, 4.4f, 1, 170);
  for (int i = 0; i + 1 < (int)p.size(); i++) { const vec2 u = norm(p[i + 1] - p[i]), o{-u.y, u.x}; if (i < 2 || i > 5) louvre_rail(p[i] + o * .2f, p[i + 1] + o * .2f, Y, 1.1f); }
  for (float z : {-20.f, -4.f, 12.f}) louvre_stack(X1 - 6.4f, z, 26, 32.5f, .6f, 1.5f);
  for (float x : {62.f, 71.f}) louvre_stack(x, B + 6.4f, 26, 32.5f, 1.3f, .55f), louvre_stack(x, F - 6.4f, 26, 32.5f, 1.3f, .55f);
  {  // the middle of the front to the square: four tall columns over the awning, a gable of stone in the roof
    Turned t(*this, {X1, 0, -3.4f}, -PI / 2);
    m.st = orsay_trim();
    for (float x : {-7.2f, -2.4f, 2.4f, 7.2f}) nr ? column({x, 6.9f, .75f}, .46f, 11.9f) : box({x - .5f, 6.4f, 0}, {x + .5f, 18.8f, 1.1f}, 16 | 4 | 8);
    box({-8.2f, 18.8f, 0}, {8.2f, Y - .1f, 1.5f}, 16);
    if (nr) box({-8.4f, 6.25f, 0}, {8.4f, 6.9f, 1.5f}, 16), box({-8.5f, Y - .45f, 0}, {8.5f, Y + .02f, 1.9f}, 16);
    hoteldeville_dormer(0, Y, .7f, 7.4f, 9.4f, 190);
    if (nr) m.st = carved(0xe4dccc, .023f), figure({-6.2f, Y, .9f}, 3.6f, -.3f, STAND), figure({6.2f, Y, .9f}, 3.6f, .3f, RAISE);
  }
  // the dome over the round corner
  const vec3 D{X1 - r, Y, B + r};
  m.st = orsay_wall(), lathe(D, {{r + .1f, 0}, {r + .1f, 2.2f}}, nr ? 20 : 10);
  m.st = orsay_trim(), lathe(D, {{r + .1f, 1.9f}, {r + .6f, 2.2f}, {r + .6f, 2.6f}, {r - .3f, 2.7f}}, nr ? 20 : 10);
  const std::vector<vec2> dome = bowl(r - .3f, 9.0f, nr ? 8 : 4, 1.5f, .86f);
  m.st = orsay_slate(), lathe(D + vec3{0, 2.6f, 0}, dome, nr ? 24 : 12);
  m.st = zinc(0x9aa1a6);
  if (nr) ribs(D + vec3{0, 2.6f, 0}, dome, 12, .34f, .12f);
  lathe(D + vec3{0, 11.5f, 0}, {{1.8f, 0}, {1.8f, .4f}, {1.1f, .5f}, {1.0f, 2.4f}, {1.5f, 2.6f}, {1.2f, 3.4f}, {.4f, 4.4f}, {.12f, 5.0f}, {.05f, 7.0f}}, nr ? 12 : 6);
  if (nr)
    for (float a : {-.30f, .30f, .90f, 1.45f, 2.05f}) {  // round windows in it, to the street
      const float t = -a + .35f;
      Turned q(*this, {D.x, Y + 5.2f, D.z}, -PI / 2 - t);
      m.st = orsay_trim(), m.cyl({0, 0, r - 2.4f}, {0, 0, r - .25f}, .86f, .86f, 12, false), garenord_ring(0, 0, .56f, .98f, r - .25f, r - .12f, 12, 0, TAU);
      m.st = dark(), m.cyl({0, 0, r - .4f}, {0, 0, r - .23f}, .6f, .6f, 12);
    }
  // the awning of glass and iron over the entrance
  {
    const float z0 = -22, z1 = 16, x0 = X1, x1 = X1 + 5.8f, ya = 5.9f, yb = 5.2f;
    const Finish fe = S(0x3c4643, M_METAL, .5f, 0, .75f);
    m.st = garenord_glazing(), m.quad({x1, yb, z1}, {x1, yb, z0}, {x0, ya, z0}, {x0, ya, z1}), m.quad({x0, ya - .05f, z1}, {x0, ya - .05f, z0}, {x1, yb - .05f, z0}, {x1, yb - .05f, z1});
    m.st = fe, box({x1 - .1f, yb - .5f, z0}, {x1 + .1f, yb + .15f, z1});
    for (float z : {z0, z1}) box({x0, yb - .4f, z - .1f}, {x1, yb + .12f, z + .1f});
    if (nr) {
      const int n = 24;
      for (int i = 0; i <= n; i++) {
        const float z = lerp(z0, z1, (float)i / n);
        m.cyl({x0, ya + .05f, z}, {x1, yb + .05f, z}, .06f, .05f, 4, false);
        if (i % 4 == 0) m.cyl({x0 + .1f, 3.4f, z}, {x0 + 3.2f, yb + .2f, z}, .10f, .07f, 5, false), m.cyl({x0 + .1f, 8.4f, z}, {x1 - .4f, yb + .15f, z}, .04f, .04f, 4, false);
      }
      for (int i = 0; i < 48; i++) { const float z = lerp(z0, z1, (i + .5f) / 48); sheet({{x1 + .12f, yb - .48f, z + .36f}, {x1 + .12f, yb - .78f, z}, {x1 + .12f, yb - .48f, z - .36f}}), sheet({{x1 + .08f, yb - .48f, z - .36f}, {x1 + .08f, yb - .78f, z}, {x1 + .08f, yb - .48f, z + .36f}}); }
    }
    solid({x0, 4.2f, z0}, {x1, 5.8f, z1}, SF_METAL, true);
  }
  // the square before it: six women for the parts of the world on one side, the animals on the other
  if (nr) floor(X1 + .3f, -36, 111.5f, 34, S(0xb0aa9e, M_PAVER, .82f, 0, 1), .05f, 7);
  static const unsigned IRON[2] = {0x7a705a, 0x676b5c};
  for (int i = 0; i < 6; i++) {
    const float z = -22 + i * 6, x = 109, y = ground(x, z);
    m.st = orsay_trim(), box({x - .95f, y - 1, z - .95f}, {x + .95f, y + 1.5f, z + .95f}, 4), nr ? box({x - 1.08f, y + 1.28f, z - 1.08f}, {x + 1.08f, y + 1.5f, z + 1.08f}) : void();
    m.st = S(IRON[i & 1], M_METAL, .5f, 0, .6f);
    if (nr) figure({x, y + 1.5f, z}, 3.0f, -PI / 2, SEATED), m.cyl({x - .2f, y + 1.5f, z + (i & 1 ? .75f : -.75f)}, {x - .2f, y + 3.1f, z + (i & 1 ? .85f : -.85f)}, .16f, .08f, 6);
    else box({x - .5f, y + 1.5f, z - .5f}, {x + .5f, y + 3.7f, z + .5f}, 4);
    solid({x - 1.08f, y - 1, z - 1.08f}, {x + 1.08f, y + 3.6f, z + 1.08f});
  }
  for (int i = 0; i < 3; i++) {
    const vec3 q{i == 1 ? 105.f : 108.f, 0, 16.f + i * 7};
    const float y = ground(q.x, q.z);
    orsay_animal({q.x, y, q.z}, i == 1 ? -1.9f : -.9f, i);
    solidTurned(q, 1.42f, 2.52f, i == 1 ? -1.9f : -.9f, y - 1, y + 3.4f);
  }
  solidPrism({{X0, F}, {X1 + .2f, F}, {X1 + .2f, B + r}, {X1 - r, B}, {X0, B}}, -3, 29);
  lamp({X1 + 4, 4.4f, -3}, vec3{1, .80f, .52f} * 8, 24);
}
void orsay_back() {
  const float B = OR_B, X0 = OR_X0, X1 = OR_XH, Y = OR_Y, D = 15.5f;
  const louvre_Rows &R = orsay_rows(1);
  const std::vector<vec2> p{{X1, B}, {X0, B}, {X0, B + D}};
  louvre_face(p[0], p[1], R, 0, 5.5f, 300), louvre_face(p[1], p[2], R, 0, 5.1f, 350), louvre_bands(p, R, 0, .5f, false);
  louvre_roof({{X1, B}, {X0, B}}, false, Y, 4.4f, 8.0f);
  m.st = orsay_slate(), m.quad({X0, Y, B + D}, {X1, Y, B + D}, {X1, Y + 8.0f, B + 8.5f}, {X0, Y + 8.0f, B + 8.5f});
  m.st = zinc(0x9aa1a6), m.quad({X0, Y + 8.05f, B + 8.5f}, {X1, Y + 8.05f, B + 8.5f}, {X1, Y + 8.05f, B + 4.4f}, {X0, Y + 8.05f, B + 4.4f});
  m.st = orsay_wall(), sheet({{X0, Y, B}, {X0, Y, B + D}, {X0, Y + 8.0f, B + 8.5f}, {X0, Y + 8.0f, B + 4.4f}, {X0, Y + 4.4f, B + 1.85f}});
  louvre_dormers(p[0], p[1], Y, 5.5f, 4.4f, 1, 360), louvre_rail(p[0] - vec2{0, .2f}, p[1] - vec2{0, .2f}, Y, 1.1f);
  for (int i = 0; i < 7; i++) louvre_stack(-78.f + i * 20, B + 6.4f, 25.5f, 32, 1.4f, .6f);
  // the east end of the hall: three tall windows, a half round of glass in the gable
  const float z0 = B + D, z1 = 22;
  {
    Turned t(*this, {X0 + .8f, 0, 0}, PI / 2);  // x of this frame runs to +z, its front looks to the east
    m.st = orsay_wall();
    if (nr) pierced(z0, z1, -3, Y, 0, 3, 7.4f, 1.5f, 10.4f);
    else m.quad({z0, -3, 0}, {z1, -3, 0}, {z1, Y, 0}, {z0, Y, 0});
    for (int i = 0; i < 3; i++) {
      const float c = z0 + (z1 - z0) * (i + .5f) / 3;
      m.st = orsay_wall();
      if (nr) reveal(c, 7.4f, 1.5f, 10.4f, -1, 0, false, true, true);
      orsay_glass(c, 7.4f, 1.5f, 10.4f, nr ? -1.f : .14f, 5);
      m.st = orsay_trim(), garenord_ring(c, 10.4f, 3.7f, 4.3f, 0, .3f, nr ? 12 : 5);
    }
    m.st = orsay_trim(), cornice({{z0, 0}, {z1, 0}}, Y + .1f, .8f, 1.5f, false);
    const float gz = 0, H = 14.0f;
    std::vector<vec3> f{{gz - H, 22.0f, .3f}, {gz + H, 22.0f, .3f}};
    for (int i = 1; i < 10; i++) { const float a = PI * i / 10; f.push_back({gz + cosf(a) * H, 22.0f + sinf(a) * 8.6f, .3f}); }
    garenord_pane(f, .5f, true);
    m.st = S(0x5a5f58, M_METAL, .5f, 0, .4f);
    for (int i = -3; i <= 3; i++) garenord_bar({gz + i * 3.4f, 22.0f}, {gz + i * 3.4f, 22.0f + 8.6f * sqrtf(1 - orsay_sq(i * 3.4f / H))}, nr ? .25f : .5f, .3f, .5f);
  }
  orsay_vault();
  solid({X0, -3, B}, {X1, 28, B + D + .5f}), solid({X0 + .7f, -3, B + D}, {X1, 30, OR_F - 14});
  lamp({X0 + 60, 6, B - 6}, vec3{1, .76f, .46f} * 6, 24);
}
static float orsay_sq(float v) { return v * v; }
void orsay() {
  if (part < 2) {
    const int a = part ? 4 : 0, b = part ? 7 : 4;
    const float x0 = OR_XE + OR_P * a, x1 = OR_XE + OR_P * b;
    for (int i = a; i < b; i++) orsay_bay(OR_XE + OR_P * (i + .5f), i & 1);
    for (int i = part ? 5 : 1; i <= std::min(b, 6); i++) {  // the piers between the great windows, a table with a carved frame on each
      const float x = OR_XE + OR_P * i;
      m.st = orsay_wall(), orsay_pier(x, OR_F, 3.2f, .55f, 13.2f, nr ? .32f : .4f);
      m.st = orsay_trim();
      if (!nr) continue;
      box({x - 1.75f, 13.2f, OR_F}, {x + 1.75f, 13.65f, OR_F + .5f}, 16), box({x - 1.55f, 14.1f, OR_F}, {x + 1.55f, 17.9f, OR_F + .22f}, 16);
      m.st = orsay_shade(), box({x - 1.2f, 14.6f, OR_F + .22f}, {x + 1.2f, 16.2f, OR_F + .27f}, 16);
      m.st = carved(0xe4dccc, .022f), m.ball({x, 17.2f, OR_F + .3f}, {.55f, .5f, .25f}, 8, 5), orsay_swag({x - 1.3f, 17.4f}, {x + 1.3f, 17.4f}, OR_F + .32f, .6f, .13f);
      m.st = stone(0xc3b9a4, .55f, .017f), box({x - 1.8f, -3, OR_F}, {x + 1.8f, .55f, OR_F + .48f}, 16 | 4);
    }
    orsay_edge({x0, OR_F}, {x1, OR_F}, false);
    for (int i = a; i < b; i++) {  // the rail, broken by what stands over the windows
      const float c = OR_XE + OR_P * (i + .5f), q = i & 1 ? 2.5f : 2.7f;
      louvre_rail({c - OR_P * .5f, OR_F + .2f}, {c - q, OR_F + .2f}, OR_Y, 1.35f), louvre_rail({c + q, OR_F + .2f}, {c + OR_P * .5f, OR_F + .2f}, OR_Y, 1.35f);
    }
    orsay_pavilion(part ? (OR_XW + OR_XH) * .5f : (OR_X0 + OR_XE) * .5f);
    solid({x0, -3, OR_F - 15}, {x1, 30, OR_F + .3f});
    solid({part ? OR_XW : OR_X0, -3, OR_F - 14.5f}, {part ? OR_XH : OR_XE, 36, OR_F + 1.5f});
    if (nr) { const float c = part ? (OR_XW + OR_XH) * .5f : (OR_X0 + OR_XE) * .5f; for (float s_ : {-1.f, 1.f}) solid({c + s_ * 4.35f - .75f, -2, OR_F + 1.2f}, {c + s_ * 4.35f + .75f, 13, OR_F + 2.55f}); }
    lamp({part ? 12.f : -40.f, 6, OR_F + 4.5f}, vec3{1, .76f, .46f} * 8, 28), lamp({part ? 48.f : -80.f, 6, OR_F + 5}, vec3{1, .76f, .46f} * 7, 26);
  } else if (part == 2) orsay_hotel();
  else orsay_back();
}
