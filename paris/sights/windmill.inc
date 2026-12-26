// A cabaret under a red windmill on the Boulevard de Clichy, close to the Place Blanche: a low wide front between tall houses, on its roof a round wooden tower with four sails that stand still.
// The long panel over its canopy: see windmill_sign.
static constexpr float MW_W = 12.93f, MW_CAN = 4.35f, MW_TOP = 8.3f;  // half its width, up to the neighbours; the underside of the canopy; the eaves of the front
static vec4 windmill_sign() { return {-7.2f, 5.55f, 7.2f, 7.35f}; }  // x0 y0 x1 y1 of the sign's field, at z = .47, facing the boulevard
void windmill_bulbs(vec3 a, vec3 b, float every, float r = .055f, unsigned c = 0xffd08a) {
  if (!nr) return;
  const int n = std::max(1, (int)roundf(len(b - a) / every));
  m.st = S(c, M_GLOW, .4f, .10f);
  for (int i = 0; i <= n; i++) m.ball(lerp(a, b, (float)i / n), {r, r, r}, 5, 3);
}
void windmill_poster(float x, float y, float w, float h, int kind) {  // in a lit frame; dancers, a top hat, a fan of feathers: shapes only
  static const unsigned BACK[4] = {0xe8c45a, 0x1f3f63, 0x2f7a6c, 0x7a1a3a}, FORE[4] = {0xb0202a, 0xf2c84a, 0x1c1c22, 0xf4d6b0}, SKIN = 0xf0cda8;
  auto flat4 = [&](vec2 a, vec2 b, vec2 c, vec2 d, float z) { m.quad({x + a.x * w, y + a.y * h, z}, {x + b.x * w, y + b.y * h, z}, {x + c.x * w, y + c.y * h, z}, {x + d.x * w, y + d.y * h, z}); };
  auto disc = [&](vec2 c, float r, float a0, float a1, float z) {
    std::vector<vec3> p;
    if (a1 - a0 < TAU - .01f) p.push_back({x + c.x * w, y + c.y * h, z});
    for (int i = 0; i <= 10; i++) { const float a = a0 + (a1 - a0) * i / 10; p.push_back({x + c.x * w + cosf(a) * r * w, y + c.y * h + sinf(a) * r * w, z}); }
    sheet(p);
  };
  m.st = S(0xb8903c, M_METAL, .35f, 0, .8f);
  box({x - w * .5f - .09f, y - .09f, 0}, {x + w * .5f + .09f, y + h + .09f, .10f}, 16);
  auto ink = [&](unsigned c) { m.st = S(c, M_MONUMENT, .8f, .07f, 0); };
  ink(BACK[kind]), flat4({-.5f, 0}, {.5f, 0}, {.5f, 1}, {-.5f, 1}, .13f);
  if (!nr) return;
  const unsigned f = FORE[kind];
  if (kind == 0 || kind == 3) {  // she kicks a leg out of a wide skirt
    ink(f), disc({.0f, .42f}, .44f, PI * 1.02f, PI * 1.98f, .15f), flat4({-.10f, .42f}, {.10f, .42f}, {.13f, .68f}, {-.13f, .68f}, .15f);
    ink(SKIN), disc({.02f, .77f}, .10f, 0, TAU, .17f), flat4({.10f, .30f}, {.17f, .25f}, {.44f, .60f}, {.40f, .64f}, .17f), flat4({-.12f, .06f}, {-.04f, .06f}, {-.02f, .22f}, {-.10f, .22f}, .15f);
    ink(kind ? 0x2a1a1a : 0x3a1c12), disc({.02f, .80f}, .11f, 0, PI, .18f);
  } else if (kind == 1) {  // a fan of feathers
    for (int i = 0; i < 7; i++) { ink(i & 1 ? f : 0xd8482a); const float a = PI * (i + .5f) / 7; disc({cosf(a) * .20f, .40f + sinf(a) * .14f}, .24f, a - .30f, a + .30f, .15f + (i & 1) * .015f); }
    ink(SKIN), disc({0, .50f}, .09f, 0, TAU, .19f), flat4({-.06f, .10f}, {.06f, .10f}, {.09f, .42f}, {-.09f, .42f}, .18f);
  } else {  // a gentleman in a tall hat
    ink(f), flat4({-.28f, .0f}, {.28f, .0f}, {.20f, .40f}, {-.20f, .40f}, .15f), flat4({-.24f, .64f}, {.24f, .64f}, {.24f, .67f}, {-.24f, .67f}, .18f), flat4({-.15f, .67f}, {.15f, .67f}, {.17f, .88f}, {-.17f, .88f}, .18f);
    ink(0xf0e8d8), flat4({-.09f, .02f}, {.09f, .02f}, {.10f, .40f}, {-.10f, .40f}, .162f);
    ink(SKIN), disc({0, .55f}, .15f, 0, TAU, .165f);
    ink(0xb0202a), flat4({-.12f, .36f}, {.12f, .30f}, {.12f, .40f}, {-.12f, .36f}, .175f);
  }
  m.st = S(0xb8903c, M_METAL, .35f, 0, .8f);
}
void windmill_tower(vec3 c) {  // c: the middle of its foot on the roof
  const Finish red = S(0x96191b, M_MONUMENT, .8f, .050f, 0), dark_ = S(0x661114, M_MONUMENT, .8f, .045f, 0), white = S(0xe9dcc4, M_MONUMENT, .8f, .040f, 0);
  const int n = 12;
  const float H = 7.2f, R0 = 2.75f, R1 = 1.95f, BY = 3.0f;  // up to the cap; its radius below and above; the balcony
  auto rad = [&](float y) { return lerp(R0, R1, y / H); };
  Turned t(*this, c, 0);
  auto side = [&](int i, float y, float out) { const float a = TAU * (i + .5f) / n, r = (rad(y) + out) / cosf(PI / n); return vec3{cosf(a) * r, y, sinf(a) * r}; };
  const int bands = nr ? 9 : 3;
  for (int i = 0; i < n; i++)  // twelve flat sides, clad with boards
    for (int j = 0; j < bands; j++) {
      const float y0 = H * j / bands, y1 = H * (j + 1) / bands;
      m.st = nr && j % 3 == 2 ? dark_ : red;
      m.quad(side(i + 1, y0, nr ? .05f : 0), side(i, y0, nr ? .05f : 0), side(i, y1, 0), side(i + 1, y1, 0));
    }
  m.st = white;
  if (nr) for (int i = 0; i < n; i++) m.cyl(side(i, 0, .04f), side(i, H, .04f), .055f, .05f, 5, false);
  for (int k = 0; k < 4; k++) {  // windows, two rows, with white frames
    const float a = PI / 2 + (k - 1.5f) * TAU / n * 2 + TAU / n;
    for (float y : {.75f, 4.35f}) {
      if (y > 2 && k == 1) continue;  // behind the hub
      const float r = rad(y + .6f) + .02f;
      Turned u(*this, {cosf(a) * r, y, sinf(a) * r}, a - PI / 2);
      m.st = white, opening({0, 0, .06f}, .72f, 1.15f, y < 2, S(0x40281a, M_MONUMENT, .3f, .30f, 0), .13f, nr ? .10f : .16f);
      if (nr) m.st = white, box({-.025f, 0, .09f}, {.025f, 1.0f, .13f}, 16), box({-.36f, .55f, .09f}, {.36f, .60f, .13f}, 16);
    }
  }
  // the balcony all the way round, on struts
  const float rb = rad(BY) + 1.15f;
  m.st = white;
  lathe({0, 0, 0}, {{rad(BY) - .1f, BY - .16f}, {rb, BY - .16f}, {rb, BY + .04f}, {rad(BY) - .1f, BY + .04f}}, nr ? 24 : 12);
  if (nr) {
    for (int i = 0; i < n; i++) {
      const float a = TAU * i / n;
      const vec3 e{cosf(a), 0, sinf(a)};
      m.st = dark_, m.cyl(e * (rad(BY - 1.2f) + .02f) + vec3{0, BY - 1.2f, 0}, e * (rb - .15f) + vec3{0, BY - .16f, 0}, .05f, .05f, 5, false);
    }
    const int q = 24;
    m.st = white;
    for (int i = 0; i < q; i++) {
      const float a = TAU * i / q, b = TAU * (i + 1) / q, r = rb - .08f;
      const vec3 p{cosf(a) * r, BY, sinf(a) * r}, s_{cosf(b) * r, BY, sinf(b) * r};
      m.cyl(p, p + vec3{0, 1, 0}, .035f, .035f, 5, false), m.cyl(p + vec3{0, 1, 0}, s_ + vec3{0, 1, 0}, .045f, .045f, 5, false), m.cyl(p + vec3{0, .12f, 0}, s_ + vec3{0, .95f, 0}, .022f, .022f, 4, false), m.cyl(p + vec3{0, .95f, 0}, s_ + vec3{0, .12f, 0}, .022f, .022f, 4, false);
    }
    for (int i = 0; i < 30; i++) { const float a = TAU * i / 30; m.st = S(0xffd08a, M_GLOW, .4f, .10f); m.ball({cosf(a) * (rb + .04f), BY - .06f, sinf(a) * (rb + .04f)}, {.055f, .055f, .055f}, 5, 3); }
  } else
    for (int f = 0; f < 2; f++) m.st = lattice(0xe9dcc4, .09f, .02f), windmill_ring(rb - .08f, BY, BY + 1, 12, f);
  // the cap, like an upturned boat, and its finial
  m.st = white, lathe({0, 0, 0}, {{R1 + .02f, H - .12f}, {R1 + .38f, H}, {R1 + .38f, H + .14f}, {R1, H + .16f}}, nr ? 24 : 12);
  m.st = dark_, lathe({0, H + .14f, 0}, {{R1 + .30f, 0}, {R1 + .10f, .5f}, {R1 - .30f, 1.15f}, {R1 - .95f, 1.8f}, {.35f, 2.35f}, {.12f, 2.6f}}, nr ? 24 : 12);
  m.st = S(0xb8903c, M_METAL, .35f, 0, .8f), m.cyl({0, H + 2.7f, 0}, {0, H + 3.7f, 0}, .07f, .02f, 6), m.ball({0, H + 2.85f, 0}, {.17f, .17f, .17f}, 8, 6);
  if (nr) for (int i = 0; i < 24; i++) { const float a = TAU * i / 24; m.st = S(0xffd08a, M_GLOW, .4f, .10f); m.ball({cosf(a) * (R1 + .42f), H + .07f, sinf(a) * (R1 + .42f)}, {.055f, .055f, .055f}, 5, 3); }
  // the hub and the four sails before it
  const vec3 hub{0, H - .55f, R1 + 1.25f};
  m.st = dark_;
  box({-.42f, H - .95f, R1 - .5f}, {.42f, H - .15f, R1 + .62f});
  m.st = S(0x3a2a20, M_WOOD, .6f), m.cyl({0, hub.y, R1 + .5f}, hub + vec3{0, 0, .10f}, .20f, .20f, 10);
  m.st = S(0xb8903c, M_METAL, .35f, 0, .8f), m.ball(hub + vec3{0, 0, .28f}, {.36f, .36f, .22f}, 12, 7);
  const float L = 6.3f, A0 = 1.25f, WB = 1.35f, WS = .38f;  // how long; where the lattice starts; its width on the two sides of the spar
  for (int i = 0; i < 4; i++) {
    const mat4 keep = m.X;
    m.X = m.X * mTrans(hub) * mQuat(qaxis({0, 0, 1}, PI / 4 + .17f + i * PI / 2));  // x runs out along the spar
    m.st = red;
    box({.1f, -.10f, -.09f}, {L, .10f, .09f});
    if (nr) {
      m.st = red;
      for (float y : {-WS, .48f, .92f, WB}) box({A0, y - .035f, .02f}, {L - .05f, y + .035f, .09f});
      for (int j = 0; j <= 11; j++) { const float x = lerp(A0, L - .1f, j / 11.f); box({x - .035f, -WS, .05f}, {x + .035f, WB, .115f}); }
      windmill_bulbs({A0, -WS, .16f}, {L - .05f, -WS, .16f}, .46f), windmill_bulbs({A0, WB, .16f}, {L - .05f, WB, .16f}, .46f), windmill_bulbs({L - .05f, -WS + .4f, .16f}, {L - .05f, WB - .4f, .16f}, .46f), windmill_bulbs({.5f, 0, .16f}, {L - .4f, 0, .16f}, .55f, .055f, 0xff5a3a);
    } else {
      m.st = lattice(0x8c1a1c, .075f, 0);
      panel({A0, -WS, .1f}, {L, -WS, .1f}, {L, WB, .1f}, {A0, WB, .1f}, 0, 0, 11, 3), panel({L, -WS, .1f}, {A0, -WS, .1f}, {A0, WB, .1f}, {L, WB, .1f}, 0, 0, 11, 3);
      m.st = S(0xa8322a, M_MONUMENT, .8f, .30f, 0);  // the bulbs, seen from afar as two lines of light
      box({A0, WB - .07f, .02f}, {L, WB + .07f, .16f}), box({A0, -WS - .07f, .02f}, {L, -WS + .07f, .16f});
    }
    m.X = keep;
  }
}
void windmill_ring(float r, float y0, float y1, int n, bool in) {
  for (int i = 0; i < n; i++) {
    const float a = TAU * i / n, b = TAU * (i + 1) / n;
    const vec3 p{cosf(a) * r, y0, sinf(a) * r}, q{cosf(b) * r, y0, sinf(b) * r}, u{0, y1 - y0, 0};
    in ? panel(p, q, q + u, p + u, 0, 0, 2, 1) : panel(q, p, p + u, q + u, 0, 0, 2, 1);
  }
}
void windmill() {
  const float W = MW_W, CAN = MW_CAN, TOP = MW_TOP, E = 4.7f, IN = 1.7f, BACK = -22.5f, FD = -8.5f;  // half the entrance; how deep it lies; the back of the hall; the back of the low front
  const Finish wall = S(0x741a1c, M_MONUMENT, .85f, .030f, 0), deep = S(0x4f1016, M_MONUMENT, .85f, .026f, 0), white = S(0xe6d8bf, M_MONUMENT, .8f, .030f, 0), brass = S(0xb8903c, M_METAL, .35f, 0, .8f), plain = stone(0xbdb09a, 0, .003f), roof = zinc(0x8b9297);
  const float P = nr ? .08f : .16f;
  // the front: a ground floor with an open porch in the middle, a storey over it
  m.st = deep;
  for (float s_ : {-1.f, 1.f}) { const float a = s_ > 0 ? E : -W, b = s_ > 0 ? W : -E; m.quad({a, -1, 0}, {b, -1, 0}, {b, CAN, 0}, {a, CAN, 0}); }
  m.st = wall, m.quad({-W, CAN, 0}, {W, CAN, 0}, {W, TOP, 0}, {-W, TOP, 0});
  m.st = deep;  // the porch
  m.quad({-E, -1, 0}, {-E, -1, -IN}, {-E, CAN, -IN}, {-E, CAN, 0}), m.quad({E, -1, -IN}, {E, -1, 0}, {E, CAN, 0}, {E, CAN, -IN}), m.quad({-E, -1, -IN}, {E, -1, -IN}, {E, CAN, -IN}, {-E, CAN, -IN});
  m.st = S(0xf0c890, M_MONUMENT, .8f, .16f, 0), m.quad({-E, CAN - .01f, -IN}, {E, CAN - .01f, -IN}, {E, CAN - .01f, 0}, {-E, CAN - .01f, 0});
  if (nr) {
    m.st = S(0x7a1a1e, M_CLOTH, .95f);  // a red carpet
    m.quad({-E + .3f, ground(0, .9f) + .10f, .9f}, {E - .3f, ground(0, .9f) + .10f, .9f}, {E - .3f, ground(0, -IN) + .10f, -IN}, {-E + .3f, ground(0, -IN) + .10f, -IN});
  }
  const Finish lit = S(0x5c4226, M_MONUMENT, .3f, .60f, 0);  // glass: brown by day, a warm light behind it at night
  for (int i = 0; i < 4; i++) {  // glass doors in brass frames, two leaves each
    const float c = -E + 2 * E * (i + .5f) / 4;
    m.st = nr ? brass : dark(0x2a2018);
    box({c - .98f, -.4f, -IN}, {c + .98f, 3.0f, -IN + .10f}, 16);
    m.st = lit;
    if (nr) for (float x : {-.47f, .47f}) for (int j = 0; j < 2; j++) m.st = j ? lit : S(0x30201a, M_MONUMENT, .3f, .10f, 0), box({c + x - .36f, j ? 1.15f : .28f, -IN + .10f}, {c + x + .36f, j ? 2.6f : 1.0f, -IN + .12f}, 16);
    m.st = lit, box({c - .9f, 3.12f, -IN}, {c + .9f, 3.95f, -IN + P}, 16);
    if (nr) { m.st = brass; for (float x : {-.10f, .10f}) m.cyl({c + x, .85f, -IN + .2f}, {c + x, 1.55f, -IN + .2f}, .025f, .025f, 6); }
  }
  // show windows with posters
  static const int KIND[6] = {0, 1, 2, 2, 3, 0};
  for (int i = 0; i < 6; i++) {
    const float s_ = i < 3 ? -1.f : 1.f, x = s_ * (6.05f + (i % 3) * 2.62f);
    m.st = brass, windmill_poster(x, .85f, 1.75f, 2.65f, KIND[i]);
    if (nr) for (float e : {-1.f, 1.f}) windmill_bulbs({x + e * 1.08f, .8f, .08f}, {x + e * 1.08f, 3.55f, .08f}, .39f, .045f);
  }
  m.st = white;
  box({-W, 3.85f, 0}, {-E, 4.15f, P + .06f}, 16), box({E, 3.85f, 0}, {W, 4.15f, P + .06f}, 16);
  m.st = S(0x2a1a1a, M_STONE, .5f, 0, .6f);
  box({-W, -1, 0}, {-E, .55f, P + .04f}, 16 | 4), box({E, -1, 0}, {W, .55f, P + .04f}, 16 | 4);
  // the canopy over the pavement: bulbs along its edge and under it
  const float CX = 5.6f, CZ = 2.3f;
  m.st = wall, box({-CX, CAN, 0}, {CX, CAN + .75f, CZ}, 16 | 4);
  m.st = S(0xf0c890, M_MONUMENT, .8f, .16f, 0), m.quad({-CX, CAN, 0}, {CX, CAN, 0}, {CX, CAN, CZ}, {-CX, CAN, CZ});
  m.st = brass;
  if (nr) {
    for (float y : {CAN, CAN + .67f}) box({-CX - .05f, y, CZ}, {CX + .05f, y + .08f, CZ + .06f}, 16), box({-CX - .05f, y, 0}, {-CX, y + .08f, CZ + .06f}), box({CX, y, 0}, {CX + .05f, y + .08f, CZ + .06f});
    for (float y : {CAN + .20f, CAN + .50f}) windmill_bulbs({-CX + .1f, y, CZ + .04f}, {CX - .1f, y, CZ + .04f}, .36f), windmill_bulbs({-CX - .03f, y, .2f}, {-CX - .03f, y, CZ - .1f}, .36f), windmill_bulbs({CX + .03f, y, .2f}, {CX + .03f, y, CZ - .1f}, .36f);
    for (int j = 0; j < 3; j++) windmill_bulbs({-CX + .5f, CAN - .03f, .45f + j * .7f}, {CX - .5f, CAN - .03f, .45f + j * .7f}, .72f, .07f);
  } else m.st = S(0xb87850, M_MONUMENT, .8f, .20f, 0), box({-CX, CAN + .15f, CZ}, {CX, CAN + .6f, CZ + .16f}, 16);
  // the sign: letters of light in a frame of bulbs
  const vec4 q = windmill_sign();
  m.st = brass, box({q.x - .28f, q.y - .28f, 0}, {q.z + .28f, q.w + .28f, .40f}, 16);
  m.st = S(0x5a0c10, M_MONUMENT, .7f, .10f, 0), box({q.x, q.y, .38f}, {q.z, q.w, .47f}, 16);
  if (nr) m.st = S(0xf6deb0, M_MONUMENT, .5f, .75f, 0), pantheon_words("RED WINDMILL", 0, q.y + .34f, .49f, 1.12f, 1.14f, 1.9f);
  for (float y : {q.y - .14f, q.w + .14f}) windmill_bulbs({q.x - .14f, y, .44f}, {q.z + .14f, y, .44f}, .34f);
  for (float x : {q.x - .14f, q.z + .14f}) windmill_bulbs({x, q.y + .2f, .44f}, {x, q.w - .2f, .44f}, .34f);
  for (float s_ : {-1.f, 1.f})
    for (int i = 0; i < 2; i++) {  // windows beside it, with shutters
      const float x = s_ * (8.75f + i * 2.55f);
      m.st = white, opening({x, 5.35f, 0}, 1.05f, 2.15f, true, S(0x3a2616, M_MONUMENT, .3f, .30f, 0), .16f, P);
      if (!nr) continue;
      m.st = white, box({x - .03f, 5.35f, .03f}, {x + .03f, 7.4f, .07f}, 16), box({x - .52f, 6.4f, .03f}, {x + .52f, 6.46f, .07f}, 16), box({x - .8f, 5.18f, 0}, {x + .8f, 5.35f, .2f}, 16);
      m.st = S(0x2f5a45, M_WOOD, .7f), box({x - 1.12f, 5.4f, 0}, {x - .72f, 6.95f, .06f}, 16), box({x + .72f, 5.4f, 0}, {x + 1.12f, 6.95f, .06f}, 16);
    }
  m.st = white;
  cornice({{-W, 0}, {W, 0}}, TOP + .1f, .45f, .6f, false);
  m.st = wall, box({-W, TOP + .1f, -.3f}, {W, TOP + .85f, .02f}, 4), m.st = white, box({-W, TOP + .85f, -.38f}, {W, TOP + 1.0f, .12f});
  windmill_bulbs({-W + .2f, TOP + .55f, .06f}, {W - .2f, TOP + .55f, .06f}, .52f);
  if (nr) for (int i = 0; i < 6; i++) { const float x = lerp(-W + .4f, W - .4f, i / 5.f); m.st = white, box({x - .3f, TOP + .1f, -.4f}, {x + .3f, TOP + 1.15f, .14f}, 4), m.ball({x, TOP + 1.38f, -.13f}, {.24f, .26f, .24f}, 8, 6); }
  m.st = roof, m.quad({-W, TOP + .12f, -.3f}, {W, TOP + .12f, -.3f}, {W, TOP + .12f, FD}, {-W, TOP + .12f, FD});
  // the hall behind it
  const float HH = 10.2f;
  m.st = plain;
  box({-W, -1, BACK}, {W, HH, FD}, 4 | 8);
  m.quad({-W, -1, FD}, {-W, -1, 0}, {-W, TOP + .1f, 0}, {-W, TOP + .1f, FD}), m.quad({W, -1, 0}, {W, -1, FD}, {W, TOP + .1f, FD}, {W, TOP + .1f, 0});
  m.st = roof, gable(-W, BACK - .3f, W, FD + .3f, HH, 2.6f, true, plain);
  {
    Turned b(*this, {0, 0, BACK}, PI);
    for (int i = 0; i < 5; i++) m.st = plain, opening({-9.6f + i * 4.8f, 4.6f, 0}, 1.3f, 2.3f, false, S(0x3a2616, M_MONUMENT, .3f, .22f, 0), .14f, P);
    m.st = nr ? wood(0x4a2020) : dark(0x2a1c1c), box({-1.4f, .4f, 0}, {1.4f, 4.0f, P}, 16);
  }
  if (nr) { m.st = zinc(0x9aa1a6); for (float x : {-9.5f, 9.8f}) box({x - .7f, TOP + .1f, -6.4f}, {x + .7f, TOP + 1.5f, -4.8f}, 4), m.cyl({x, TOP + 1.5f, -5.6f}, {x, TOP + 2.3f, -5.6f}, .28f, .28f, 9); }
  windmill_tower({0, TOP + .12f, -4.1f});
  solid({-W, -1, BACK}, {-E, TOP + 1.2f, 0}), solid({E, -1, BACK}, {W, TOP + 1.2f, 0}), solid({-E, -1, BACK}, {E, TOP + 1.2f, -IN}), solid({-E, CAN, -IN}, {E, TOP + 1.2f, 0}), solid({-CX, CAN, 0}, {CX, CAN + .75f, CZ});
  lamp({0, CAN - .5f, .9f}, vec3{1, .72f, .40f} * 6, 11);
  lamp({-9.0f, 3.9f, 1.9f}, vec3{1, .55f, .32f} * 3, 9), lamp({9.0f, 3.9f, 1.9f}, vec3{1, .55f, .32f} * 3, 9);
  lamp({-6.0f, 10.4f, 2.6f}, vec3{1, .16f, .08f} * 9, 17), lamp({6.0f, 10.4f, 2.6f}, vec3{1, .16f, .08f} * 9, 17);
}
