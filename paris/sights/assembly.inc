// The National Assembly in the Palais Bourbon. x = 0 is the axis of the Pont de la Concorde; Poyet's temple front of 1806 looks down it over the river to the Madeleine. The palace behind it is a century older and
// stands askew to it by 17.6 degrees. Part 0 is the front with the block behind it, 1 the palace with its court and the gate in the south, 2 the garden by the quay and the Hotel de Lassay.
static constexpr float AS_TURN = -.30788f, AS_X = .9f, AS_LOW = -2.2f;
static vec2 assembly_at(float u, float v) { return {AS_X + u * cosf(AS_TURN) - v * sinf(AS_TURN), u * sinf(AS_TURN) + v * cosf(AS_TURN)}; }  // from the frame of the palace, v towards the river, to that of the front
static Finish assembly_wall() { return stone(0xc6bca7, .55f, .017f); }
static Finish assembly_trim() { return carved(0xdad0bd, .021f); }

void assembly_solid(float u0, float v0, float u1, float v1, float y0, float y1) {  // in the frame of the palace
  const vec2 c = assembly_at((u0 + u1) * .5f, (v0 + v1) * .5f);
  solidTurned({c.x, 0, c.y}, (u1 - u0) * .5f, (v1 - v0) * .5f, AS_TURN, y0, y1);
}
static const louvre_Rows &assembly_rows(int k_) {
  static const louvre_Rows T[2] = {{{-.5f, 5.6f, 1.6f, .7f, 4.3f, LV_ROUND, LV_FRAME, 0, .55f}, {5.6f, 11.3f, 1.5f, 6.8f, 9.7f, LV_RECT, LV_HOOD, 0, .95f}}, {{-.5f, 5.2f, 1.5f, .8f, 4.0f, LV_RECT, LV_FRAME, 0, .5f}, {5.2f, 10.2f, 1.4f, 6.3f, 8.8f, LV_RECT, LV_FRAME, 0, .8f}}};
  return T[k_];
}
// A wing of the palace, in its frame: rows of windows on the sides asked for (1 -u, 2 +u, 16 -v, 32 +v), slates or a flat roof with a balustrade.
void assembly_wing(float u0, float v0, float u1, float v1, int kind, int sides, float rise, int id) {
  const louvre_Rows &R = assembly_rows(kind);
  const float H = R.back().y1;
  const vec2 a{u0, v1}, b{u1, v1}, c{u1, v0}, d{u0, v0};
  auto side = [&](vec2 p, vec2 q, int bit) {
    if (sides & bit) { louvre_face(p, q, R, 0, 4.0f, id + bit, -1, AS_LOW); return; }
    m.st = assembly_wall(), m.quad({p.x, AS_LOW, p.y}, {q.x, AS_LOW, q.y}, {q.x, H, q.y}, {p.x, H, p.y});
  };
  side(a, b, 32), side(b, c, 2), side(c, d, 16), side(d, a, 1);
  louvre_bands({a, b, c, d}, R, 0, .42f, true);
  if (rise > 0) m.st = slate(), hip(u0 - .3f, v0 - .3f, u1 + .3f, v1 + .3f, H, std::min(u1 - u0, v1 - v0) * .5f + .3f, rise, lead());
  else {
    m.st = lead(), m.quad({u0, H + .1f, v1}, {u1, H + .1f, v1}, {u1, H + .1f, v0}, {u0, H + .1f, v0});
    louvre_rail(a, b, H), louvre_rail(b, c, H), louvre_rail(c, d, H), louvre_rail(d, a, H);
  }
  assembly_solid(u0, v0, u1, v1, AS_LOW, H);
}
void assembly_tree(vec2 p, float h, int k_) {  // a chestnut behind a garden wall
  const float y = ground(p.x, p.y), a = k_ * 2.1f, w = h * .34f;
  static const unsigned C[4] = {0x9a7a2c, 0xa8842f, 0x86702e, 0xb0892e};
  const vec3 c = rgb(C[k_ % 4]);
  if (!nr) { m.crown({p.x, y + h * .64f, p.y}, {w, h * .36f, w}, c, a); return; }
  m.st = S(0x4f4238, M_WOOD, .9f), m.cyl({p.x, y - .2f, p.y}, {p.x + .2f * sinf(a), y + h * .6f, p.y + .2f * cosf(a)}, .24f, .13f, 6, false);
  auto tuft = [&](vec3 o, float e, vec3 col_, float turn) {  // three upright pictures of leaves crossing each other, shaded like a ball
    m.st = S(col_, M_LEAF, .9f, 0, .5f);
    for (int k = 0; k < 3; k++) {
      const float t = turn + k * PI / 3;
      const vec3 u = vec3{cosf(t), 0, sinf(t)} * (e * 1.2f);
      const uint32_t v = (uint32_t)m.out->v.size();
      for (int i = 0; i < 4; i++) { const float x = i == 1 || i == 2 ? 1.f : -1.f, q = i > 1 ? 1.f : -1.f; m.vert(o + u * x + vec3{0, e * 1.1f * q, 0}, u * (x / e) + vec3{0, q + .3f, 0}, {k + (x + 1) * .5f, (q + 1) * .5f}); }
      m.tri(v, v + 1, v + 2), m.tri(v, v + 2, v + 3);
    }
  };
  for (int i = 0; i < 9; i++) {
    const float b = a + i * 2.4f, up = i == 8 ? .92f : i < 5 ? .55f : .76f, out = i == 8 ? 0 : i < 5 ? .62f : .40f;
    tuft({p.x + w * out * sinf(b), y + h * up, p.y + w * out * cosf(b)}, w * (i < 5 ? .62f : .54f), c * (.80f + .06f * (i * 3 % 5)), b);
  }
  solidRound({p.x, 0, p.y}, .28f, y - .3f, y + 3);
}

// ---- part 0 ----
void assembly_statue(float x, float z, float turn, float y0, float h0, bool seated, int k_) {  // a great man of the state on his pedestal; h0: its height
  const float w = seated ? 1.0f : .8f, d = seated ? 1.35f : .8f;
  m.st = stone(0xc4baa6, .5f, .018f);
  box({x - w, y0 - 1, z - d}, {x + w, y0 + h0, z + d}, 4 | 8);
  m.st = assembly_trim();
  const auto o = Site::box(x - w, z - d, x + w, z + d);
  if (nr) mould(o, {{.22f, y0 - 1}, {.22f, y0 + .32f}, {.06f, y0 + .5f}, {0, y0 + .52f}}), mould(o, {{0, y0 + h0 - .42f}, {.06f, y0 + h0 - .38f}, {.24f, y0 + h0 - .16f}, {.24f, y0 + h0}, {-w, y0 + h0 + .01f}});
  else box({x - w - .2f, y0 + h0 - .35f, z - d - .2f}, {x + w + .2f, y0 + h0, z + d + .2f}, 4);
  solid({x - w - .1f, y0 - 1, z - d - .1f}, {x + w + .1f, y0 + h0 + 1.5f, z + d + .1f});
  m.st = carved(0xe0d8c8, .024f);
  if (!nr) {  // from afar only the mass of it
    m.cyl({x, y0 + h0, z - .2f}, {x, y0 + h0 + (seated ? 3.3f : 2.9f), z - .3f}, seated ? .75f : .5f, .25f, 5, false);
    if (seated) box({x - .7f, y0 + h0, z - 1.1f}, {x + .7f, y0 + h0 + 1.2f, z + .9f}, 4);
    return;
  }
  if (!seated) { figure({x, y0 + h0, z}, 3.0f, turn, k_ ? RAISE : STAND); return; }
  figure({x, y0 + h0 + .12f, z - .1f}, 3.7f, turn, SEATED);
  box({x - .82f, y0 + h0, z - 1.15f}, {x + .82f, y0 + h0 + .14f, z + 1.2f}, 4), box({x - .74f, y0 + h0 + .14f, z - 1.15f}, {x + .74f, y0 + h0 + 1.05f, z - .15f}, 4);  // the chair
  if (nr) box({x - .74f, y0 + h0 + 1.05f, z - 1.15f}, {x + .74f, y0 + h0 + 2.35f, z - .9f}, 4), m.quad({x - .62f, y0 + h0 + .14f, z + .98f}, {x + .62f, y0 + h0 + .14f, z + .98f}, {x + .56f, y0 + h0 + 1.25f, z + .72f}, {x - .56f, y0 + h0 + 1.25f, z + .72f});  // a cloak falls over his knees
}
void assembly_front() {
  const float F = 5.0f, ax = 16.2f, r = .62f, h = 12.4f, zc = 15.7f, YC = F + h, YE = YC + 2.9f, bx = ax + .55f, bz = zc + .55f;  // the floor, the columns, their beam
  const float WX = 29.5f, WZ = 14.2f, ZB = -13, zw = 11.2f, sw = 17.4f, zt = 17.5f, rise = 5.0f, fl = .021f;                       // the side walls, the back, the wall behind the columns, the stairs
  const Finish wall = assembly_wall(), trim = assembly_trim(), shaft = carved(0xd4cab6, fl * 1.1f), relief = carved(0xcdc3ae, fl * 1.15f), inner = stone(0x9f9580, .55f, .017f), shade = carved(0x8f8570, .014f), stair = stone(0xc0b6a3, 0, .015f), riser = stone(0x91887a, 0, .011f);

  // ---- thirty steps, the full width of the columns ----
  const float g0 = ground(0, zt + 9.8f) - .06f, z1 = zt + 9.8f;
  const int n = nr ? 30 : 4;
  for (int i = 0; i < n; i++) {
    const float a = lerp(z1, zt, (float)i / n), b = lerp(z1, zt, (i + 1.f) / n), h0 = i ? lerp(g0, F, (float)i / n) : g0 - .6f, h1 = lerp(g0, F, (i + 1.f) / n);
    m.st = nr ? riser : stair, m.quad({-sw, h0, a}, {sw, h0, a}, {sw, h1, a}, {-sw, h1, a});
    m.st = stair, m.quad({-sw, h1, a}, {sw, h1, a}, {sw, h1, b}, {-sw, h1, b});
  }
  steps(-sw, sw, zt, z1, g0, F, 0, stair, false);
  m.st = stair, m.quad({-sw - .2f, F, zt}, {sw + .2f, F, zt}, {sw + .2f, F, zw}, {-sw - .2f, F, zw});
  solid({-sw, AS_LOW, zw}, {sw, F, zt});
  for (float e : {-1.f, 1.f}) {  // the blocks beside them; Minerva and Themis stand on their ends
    const float x0 = e > 0 ? sw : -sw - 2.9f, x1 = e > 0 ? sw + 2.9f : -sw, z2 = z1 - 3.2f;
    m.st = wall, box({x0, AS_LOW, WZ - .2f}, {x1, F, z2}, 4 | 16), solid({x0, AS_LOW, WZ - .2f}, {x1, F, z2}), box({x0, AS_LOW, z2}, {x1, 2.4f, z1 + .3f}, 4 | 16), solid({x0, AS_LOW, z2}, {x1, 2.4f, z1 + .3f});
    m.st = trim;
    if (nr) mould(Site::box(x0, WZ - .2f, x1, z2), {{0, F - .5f}, {.08f, F - .42f}, {.26f, F - .22f}, {.26f, F + .02f}, {0, F + .03f}}), mould(Site::box(x0, z2, x1, z1 + .3f), {{0, 2.05f}, {.2f, 2.25f}, {.2f, 2.42f}, {0, 2.43f}});
    assembly_statue(e * (sw + 1.45f), z1 - 1.4f, e * -.1f, 3.3f, .9f, false, e > 0);
    m.st = trim, box({e * (sw + 1.45f) - 1.0f, 2.4f, z1 - 2.4f}, {e * (sw + 1.45f) + 1.0f, 3.3f, z1 - .4f}, 4);
  }

  // ---- the plain walls on either side, each with one great relief ----
  const std::vector<vec2> body{{-WX, ZB}, {WX, ZB}, {WX, WZ}, {bx, WZ}, {bx, bz}, {-bx, bz}, {-bx, WZ}, {-WX, WZ}};
  m.st = wall;
  for (float e : {-1.f, 1.f}) {
    const float a = e > 0 ? sw : -WX, b = e > 0 ? WX : -sw;
    m.st = wall, m.quad({a, AS_LOW, WZ}, {b, AS_LOW, WZ}, {b, YC, WZ}, {a, YC, WZ});
    if (e > 0) m.quad({sw, F, zw}, {sw, F, WZ}, {sw, YC, WZ}, {sw, YC, zw}); else m.quad({-sw, F, WZ}, {-sw, F, zw}, {-sw, YC, zw}, {-sw, YC, WZ});
    solid({a, AS_LOW, ZB}, {b, YE, WZ});
    m.st = trim;
    for (float x : {a + (e > 0 ? 3.4f : .75f), b - (e > 0 ? .75f : 3.4f)}) pilaster({x, F, WZ}, 1.3f, h, nr ? .22f : .3f);
    box({a, F - .45f, WZ}, {b, F, WZ + .28f}, 16);
    const float c = e * 24.6f, w = 3.1f, y0 = F + 3.0f, y1 = F + 7.6f;
    box({c - w - .4f, y0 - .5f, WZ}, {c + w + .4f, y0, WZ + .45f}, 16), box({c - w - .4f, y1, WZ}, {c + w + .4f, y1 + .45f, WZ + .5f}, 16), box({c - w - .3f, y0, WZ}, {c - w, y1, WZ + .3f}, 16 | 4 | 8), box({c + w, y0, WZ}, {c + w + .3f, y1, WZ + .3f}, 16 | 4 | 8);
    m.st = relief;
    if (nr) for (int i = 0; i < 5; i++) madeleine_man({c - 2.3f + i * 1.15f, y0, WZ + .12f}, i == 2 ? 4.1f : 3.4f + .25f * (i & 1), (2 - i) * .3f, i == 2 ? 1 : i == 0 || i == 4 ? 2 : 0);
    else m.st = shade, m.quad({c - w, y0, WZ + .15f}, {c + w, y0, WZ + .15f}, {c + w, y1, WZ + .15f}, {c - w, y1, WZ + .15f});
  }

  // ---- behind the columns: a bare wall, three doors, a band of reliefs ----
  m.st = inner, m.quad({-sw, F, zw}, {sw, F, zw}, {sw, YC + .5f, zw}, {-sw, YC + .5f, zw});
  solid({-sw, F, ZB}, {sw, YE, zw});
  for (int i = -1; i < 2; i++) {
    const float c = i * 8.85f, w = i ? 1.9f : 2.5f, H = i ? 4.6f : 5.8f;
    Turned t(*this, {0, 0, zw});
    m.st = trim;
    opening({c, F, 0}, w, H, false, S(0x3c3228, M_WOOD, .55f), .38f, nr ? .18f : .3f);
    if (!nr) continue;
    box({c - w * .5f - .75f, F + H + .38f, 0}, {c + w * .5f + .75f, F + H + .85f, .55f}, 16);
    m.st = S(0x5a4a38, M_WOOD, .5f);
    for (float e : {-1.f, 1.f}) for (int j = 0; j < 3; j++) box({c + e * w * .25f - w * .18f, F + .3f + j * H * .325f, .03f}, {c + e * w * .25f + w * .18f, F + .1f + (j + 1) * H * .325f, .09f}, 16);
  }
  if (nr) {
    m.st = trim;
    box({-sw, F + 8.0f, zw}, {sw, F + 8.3f, zw + .28f}, 16 | 1 | 2), box({-sw, F + 10.9f, zw}, {sw, F + 11.2f, zw + .28f}, 16 | 1 | 2), box({-sw, F, zw}, {-10.6f, F + .9f, zw + .25f}, 16), box({-7.0f, F, zw}, {-2.0f, F + .9f, zw + .25f}, 16), box({2.0f, F, zw}, {7.0f, F + .9f, zw + .25f}, 16), box({10.6f, F, zw}, {sw, F + .9f, zw + .25f}, 16);
    m.st = relief;
    Rng q(5);
    for (int i = 0; i < 11; i++) if (i % 2 == 0) for (int j = 0; j < 2; j++) madeleine_man({(i - 5) * 2.945f + (j ? .55f : -.55f), F + 8.3f, zw + .10f}, q.r(2.2f, 2.5f), j ? -.5f : .5f, q.i(3));
  }

  // ---- twelve columns, their beam, the ceiling ----
  m.st = shaft;
  for (int i = 0; i < 12; i++) {
    const float x = -ax + i * ax * 2 / 11;
    madeleine_column({x, F, zc}, r, h, 20), solidRound({x, 0, zc}, r * 1.25f, F - .5f, YC);
  }
  m.st = shade;
  m.quad({-bx, YC, zc - .55f}, {bx, YC, zc - .55f}, {bx, YC, bz}, {-bx, YC, bz}), m.quad({bx, YC, zc - .55f}, {-bx, YC, zc - .55f}, {-bx, YC + .5f, zc - .55f}, {bx, YC + .5f, zc - .55f});
  m.quad({-sw, YC + .5f, zw}, {sw, YC + .5f, zw}, {sw, YC + .5f, zc - .55f}, {-sw, YC + .5f, zc - .55f});
  if (nr) {
    m.st = inner;
    for (int i = 0; i < 12; i++) { const float x = -ax + i * ax * 2 / 11; box({x - .4f, YC + .02f, zw}, {x + .4f, YC + .5f, zc - .55f}, 8 | 16 | 32); }
  }
  m.st = trim;
  if (nr) {
    mould(body, {{0, YC}, {0, YC + .32f}, {.05f, YC + .33f}, {.05f, YC + .68f}, {.10f, YC + .69f}, {.10f, YC + 1.0f}, {.24f, YC + 1.1f}, {.24f, YC + 1.22f}, {.02f, YC + 1.24f}, {.02f, YC + 1.98f}, {.16f, YC + 2.04f}, {.20f, YC + 2.28f}, {.78f, YC + 2.30f}, {.80f, YC + 2.58f}, {.98f, YC + 2.82f}, {.98f, YE}, {-.4f, YE + .02f}});
    auto blocks = [&](float a, float b, float z) { const int M = (int)((b - a) / .92f); for (int i = 0; i <= M; i++) { const float x = lerp(a + .2f, b - .2f, (float)i / M); box({x - .15f, YC + 2.08f, z + .16f}, {x + .15f, YC + 2.29f, z + .70f}, 16 | 8); } };
    blocks(-bx, bx, bz), blocks(-WX, -bx - .9f, WZ), blocks(bx + .9f, WX, WZ);
  } else mould(body, {{0, YC}, {.1f, YC + 1.2f}, {.05f, YC + 2.0f}, {.8f, YC + 2.4f}, {.95f, YE}, {-.4f, YE + .02f}});

  // ---- the gable: France with the law, between Liberty and Public Order; behind it a low attic and the flag ----
  const float gw = bx + .98f, zf = bz + .98f;
  m.st = trim;
  madeleine_gable(gw, YE, rise, zf, WZ - 6, .78f, 1.15f, stone(0xc8bea9, 0, fl));
  m.st = wall;
  sheet({{gw, YE, WZ - 6}, {-gw, YE, WZ - 6}, {0, YE + rise + .5f, WZ - 6}});
  m.st = relief;
  {
    const float z = bz + .32f, y = YE + .02f;
    struct M_ { float x, h, turn; int kind; bool wings; };
    static const M_ T[] = {{0, 4.35f, 0, 1, false}, {-2.0f, 3.65f, .3f, 0, false}, {2.0f, 3.65f, -.3f, 1, false}, {-3.7f, 3.3f, .3f, 1, false}, {3.7f, 3.3f, -.4f, 0, false}, {-5.2f, 2.95f, .4f, 0, false}, {5.2f, 2.95f, -.2f, 1, false}, {-6.7f, 2.65f, .1f, 0, false}, {6.7f, 2.65f, .2f, 0, false},
                          {-8.2f, 3.0f, .6f, 2, false}, {8.2f, 3.0f, -.6f, 2, false}, {-9.8f, 2.6f, .6f, 2, false}, {9.8f, 2.6f, -.6f, 2, false}, {-12.0f, 2.0f, 0, 3, false}, {12.0f, 2.0f, PI, 3, false}};
    for (const M_ &q : T) madeleine_man({q.x, y, z}, q.h, q.turn, q.kind, q.wings);
    if (nr) box({-1.0f, y, z - .55f}, {1.0f, y + 1.7f, z - .1f}, 4 | 16), box({-1.3f, y, z - .6f}, {1.3f, y + .3f, z + .45f}, 4 | 16);
  }
  flag({0, YE + rise + .7f, zf - .8f}, 7.5f, .3f);
  // the block behind: attic, flat roof, side walls with windows
  for (float e : {-1.f, 1.f}) {
    const float a = e > 0 ? bx + 1.2f : -WX + .3f, b = e > 0 ? WX - .3f : -bx - 1.2f;
    m.st = wall, box({a, YE, WZ - .9f}, {b, YE + 1.35f, WZ - .3f}, 4);
    m.st = trim, box({a - .1f, YE + 1.35f, WZ - 1.0f}, {b + .1f, YE + 1.6f, WZ - .18f}, 4);
    const vec2 p = e > 0 ? vec2{WX, WZ} : vec2{-WX, ZB}, q = e > 0 ? vec2{WX, ZB} : vec2{-WX, WZ};
    static const louvre_Rows side{{0, 5.0f, 1.5f, 1.5f, 3.6f, LV_RECT, LV_FRAME, 0, .5f}, {5.0f, 11.6f, 1.7f, 6.4f, 10.0f, LV_RECT, LV_HOOD, 0, .4f}, {11.6f, 17.4f, 1.6f, 12.6f, 15.2f, LV_RECT, LV_FRAME, 0, 0}};
    louvre_face(p, q, side, 0, 4.5f, e > 0 ? 300 : 340, -1, AS_LOW);
    m.st = trim, mould({p, q}, {{0, F - .45f}, {.28f, F - .4f}, {.28f, F}, {0, F + .01f}}, false);
  }
  m.st = wall, m.quad({WX, AS_LOW, ZB}, {-WX, AS_LOW, ZB}, {-WX, YE, ZB}, {WX, YE, ZB});
  m.st = lead(), hip(-WX, ZB, WX, WZ - .9f, YE + .03f, 9, 2.2f, lead(0x868e92));
  {  // the hall of the deputies: half round, its roof with a skylight looks over the palace
    Turned t(*this, {AS_X, 0, 0}, AS_TURN);
    m.st = wall, lathe({0, 0, -24}, {{16.5f, 12}, {16.5f, 20.6f}}, nr ? 32 : 10);
    m.st = trim, lathe({0, 0, -24}, {{16.5f, 19.7f}, {17.1f, 20.3f}, {17.1f, 20.7f}, {16.3f, 20.75f}}, nr ? 32 : 10);
    m.st = lead(), lathe({0, 0, -24}, {{16.6f, 20.7f}, {8.0f, 23.4f}}, nr ? 32 : 10);
    m.st = garenord_glazing(), lathe({0, 0, -24}, {{8.0f, 23.4f}, {7.8f, 23.9f}, {.1f, 25.2f}}, nr ? 24 : 8);
  }

  // ---- before it: four chancellors and ministers of the kings, the railing with its gate ----
  const float zr = 29.2f;
  for (float x : {-20.6f, -7.6f, 7.6f, 20.6f}) assembly_statue(x, zr + 1.5f, 0, ground(x, zr + 1.5f), 2.7f, true, 0);
  for (float e : {-1.f, 1.f}) {
    const float x0 = 3.2f, x1 = WX;
    if (e > 0) invalides_wall({x0, zr}, {x1, zr}, .5f, true); else invalides_wall({-x1, zr}, {-x0, zr}, .5f, true);
    m.st = trim;
    const float gy = ground(e * x0, zr);
    box({e * x0 - .5f, gy - .6f, zr - .5f}, {e * x0 + .5f, gy + 3.1f, zr + .5f}, 4), solid({e * x0 - .5f, gy - .6f, zr - .5f}, {e * x0 + .5f, gy + 3.1f, zr + .5f});
    if (nr) box({e * x0 - .65f, gy + 3.1f, zr - .65f}, {e * x0 + .65f, gy + 3.35f, zr + .65f}), m.ball({e * x0, gy + 3.75f, zr}, {.36f, .42f, .36f}, 9, 6);
  }
  if (nr) lamp({-8.8f, F + 4.5f, 13.6f}, vec3{1, .76f, .46f} * 8, 24), lamp({8.8f, F + 4.5f, 13.6f}, vec3{1, .76f, .46f} * 8, 24), lamp({-24, 3.5f, 20}, vec3{1, .76f, .46f} * 7, 24), lamp({24, 3.5f, 20}, vec3{1, .76f, .46f} * 7, 24);
}

// ---- part 1 ----
void assembly_palace() {
  const float cu = 13, wu = 24, vs = -146, vn = -56;  // half the court, the outside of its wings; the street in the south, the building in the north of it
  const Finish wall = assembly_wall(), trim = assembly_trim();
  {
    Turned t(*this, {AS_X, 0, 0}, AS_TURN);
    assembly_wing(-27, vn, 27, -6, 0, 1 | 2 | 16, 0, 500);  // round the hall of the deputies
    assembly_wing(-wu, vs + 11, -cu, vn, 0, 1 | 2, 3.2f, 560), assembly_wing(cu, vs + 11, wu, vn, 0, 1, 3.2f, 620);
    assembly_wing(-wu - .6f, vs, -cu, vs + 11, 0, 1 | 2 | 16, 4.2f, 680), assembly_wing(cu, vs, wu + .6f, vs + 11, 0, 1 | 2 | 16, 4.2f, 720);
    m.st = S(0xa59b88, M_SIDEWALK, .9f), m.quad({-cu, -.40f, vn}, {cu, -.40f, vn}, {cu, -.40f, vs}, {-cu, -.40f, vs});
    {  // the way in at the end of the court: four columns and a gable; before it the sphere of black granite of 1989
      Turned p(*this, {0, 0, vn}, PI);
      m.st = trim;
      for (int i = 0; i < 4; i++) louvre_column({-4.8f + i * 3.2f, .4f, 2.4f}, .48f, 9.4f, true);
      box({-6, AS_LOW, 0}, {6, .4f, 3.3f}, 4 | 16);
      box({-5.6f, 9.8f, 0}, {5.6f, 11.3f, 3.0f}, 16);
      madeleine_gable(6.0f, 11.3f, 2.2f, 3.4f, -4, .45f, .5f, wall);
      m.st = stone(0xd8d4ca, .5f, .012f), box({-1.3f, AS_LOW, 38.7f}, {1.3f, 1.5f, 41.3f}, 4);
      m.st = S(0x1a1b1d, M_METAL, .12f, 0, .8f), m.ball({0, 2.75f, 40}, {1.3f, 1.3f, 1.3f}, nr ? 20 : 8, nr ? 12 : 5);
    }
    // ---- the gate on the Place du Palais Bourbon: a high arch between two screens of columns ----
    Turned p(*this, {0, 0, vs}, PI);
    const float a = 5.0f, w = 4.2f, sp = 5.9f, H = 12.6f, lo = -.45f, yc = 8.6f;
    m.st = wall;
    arcade(-a, a, AS_LOW, H, -6, 0, 1, w, AS_LOW, sp, true, wall);
    m.st = trim;
    cornice(Site::box(-a, -6, a, 0), H, .75f, 1.4f);
    louvre_ring({0, sp, 0}, w * .5f, .45f, nr ? .16f : .25f, nr ? 12 : 6);
    box({-3.4f, H, -5}, {3.4f, H + 1.9f, -.6f}, 4), box({-3.7f, H + 1.9f, -5.3f}, {3.7f, H + 2.3f, -.3f}, 4);
    m.st = lead(), m.quad({-a, H + .02f, 0}, {a, H + .02f, 0}, {a, H + .02f, -6}, {-a, H + .02f, -6});
    m.st = trim;
    if (nr) {
      for (float e : {-1.f, 1.f}) {
        for (float x : {2.95f, 4.2f}) louvre_column({e * x, lo + 1.3f, .55f}, .42f, yc - lo - 1.3f + 1.2f);
        box({e * 3.58f - 1.35f, AS_LOW, 0}, {e * 3.58f + 1.35f, lo + 1.3f, 1.15f}, 4 | 16), box({e * 3.58f - 1.35f, yc + 1.2f, 0}, {e * 3.58f + 1.35f, H - 1.4f, 1.1f}, 16);
        madeleine_man({e * 2.2f, H, -.2f}, 2.4f, e * -.5f, 3);
      }
      m.ball({0, H + 3.0f, -2}, {.9f, .7f, .7f}, 9, 6);
      m.st = S(0x20282a, M_FENCE, .5f, 0, 1);  // the gate in the arch stays shut
      m.quadUV({-w * .5f, lo, -3}, {w * .5f, lo, -3}, {w * .5f, 5.2f, -3}, {-w * .5f, 5.2f, -3}, {0, 0, 6, .9f}), m.quadUV({w * .5f, lo, -3.02f}, {-w * .5f, lo, -3.02f}, {-w * .5f, 5.2f, -3.02f}, {w * .5f, 5.2f, -3.02f}, {6, 0, 0, .9f});
    }
    for (float e : {-1.f, 1.f}) {
      const float x0 = e > 0 ? a : -cu, x1 = e > 0 ? cu : -a;
      m.st = wall, box({x0, AS_LOW, -5.2f}, {x1, lo + .9f, -.8f}, 4 | 1 | 2);
      m.st = trim;
      for (int row = 0; row < 2; row++)
        for (int i = 0; i < 4; i++) {
          const float x = lerp(x0, x1, (i + .5f) / 4), z = row ? -4.4f : -1.5f;
          if (nr) louvre_column({x, lo + .9f, z}, .42f, yc - lo - .9f, true); else if (!row) m.cyl({x, lo + .9f, z}, {x, yc, z}, .42f, .38f, 5, false);
        }
      box({x0, yc, -5.1f}, {x1, yc + 1.5f, -.85f}, 1 | 2), box({x0, yc + 1.5f, -5.6f}, {x1, yc + 1.9f, -.35f}, 1 | 2);
      louvre_rail({x0, -.75f}, {x1, -.75f}, yc + 1.9f, 1.1f);
      m.st = S(0x20282a, M_FENCE, .5f, 0, 1);
      if (nr) m.quadUV({x0, lo + .9f, -3}, {x1, lo + .9f, -3}, {x1, lo + 3.1f, -3}, {x0, lo + 3.1f, -3}, {0, 0, 9, .9f}), m.quadUV({x1, lo + .9f, -3.02f}, {x0, lo + .9f, -3.02f}, {x0, lo + 3.1f, -3.02f}, {x1, lo + 3.1f, -3.02f}, {9, 0, 0, .9f});
    }
  }
  assembly_solid(-cu, vs + .8f, cu, vs + 6, AS_LOW, 10.4f);  // shut
  // ---- the strip of garden along Rue Aristide Briand and round the corner to the front ----
  const vec2 W[] = {assembly_at(-wu - .4f, vs + 14), {-67.0f, -121}, {-65.6f, -104}, {-62.4f, -55}, {-61.4f, -38}, {-58.4f, -3}, {-57.0f, 12}, {-54.5f, 21}, {-47.5f, 28}, {-38, 29.6f}, {-29.5f, 29.2f}};
  for (int i = 0; i + 1 < (int)(sizeof W / sizeof *W); i++) invalides_wall(W[i], W[i + 1], 1.1f, true);
  invalides_wall(assembly_at(wu + .5f, vs + .6f), {-6, -152.4f}, 2.7f, false);  // from the gate to the next house
  const vec2 tree[] = {{-60.5f, -92}, {-58.5f, -76}, {-57.5f, -61}, {-56.2f, -46}, {-54, -31}, {-52.6f, -16}, {-51, -1}, {-49.5f, 12}, {-42.5f, 21}, {-38, 6}, {-40, -12}, {-36, 23}};
  for (int i = 0; i < 12; i++) assembly_tree(tree[i], 9.5f + (i * 7 % 5) * .7f, i);
  const Finish grass = S(0x5c6f35, M_GRASS, .95f);
  floor(-53, -14, -31, 18, grass, .07f, nr ? 6 : 32), floor(-59, -52, -46, -14, grass, .07f, nr ? 6 : 38);
}

// ---- part 2 ----
void assembly_garden() {
  const Finish wall = assembly_wall(), trim = assembly_trim();
  {
    Turned t(*this, {AS_X, 0, 0}, AS_TURN);
    assembly_wing(27, -47, 76, -36, 1, 32 | 16, 0, 800);  // the long gallery between the two houses
    // the Hotel de Lassay, home of the president of the house, its garden front with three great windows under a gable
    const float u0 = 76, u1 = 124, v0 = -48, v1 = -31, c = 100, H = 10.2f;
    assembly_wing(u0, v0, u1, v1, 1, 32 | 1 | 2 | 16, 0, 840);
    m.st = wall, box({c - 7, AS_LOW, v1}, {c + 7, H, v1 + 1.2f}, 4 | 16);
    {
      Turned p(*this, {c, 0, v1 + 1.2f});
      for (int i = -1; i < 2; i++) louvre_pane(i * 4.2f, .5f, 2.2f, 4.2f, nr ? .04f : .15f, true, 870 + i), louvre_pane(i * 4.2f, 6.2f, 1.6f, 2.7f, nr ? .04f : .15f, false, 880 + i);
      m.st = trim;
      for (int i = 0; i < 4; i++) pilaster({-6.3f + i * 4.2f, 0, 0}, .8f, H - .9f, .22f);
      box({-7.3f, H - .85f, -.5f}, {7.3f, H, .5f}, 16 | 4);
      madeleine_gable(7.2f, H, 2.3f, .55f, -6, .42f, .4f, wall);
      box({-5.5f, AS_LOW, 0}, {5.5f, .35f, 2.6f}, 4 | 16);
    }
    assembly_wing(38, -126, 70, -110, 1, 32 | 16, 3, 900), assembly_wing(28, -110, 43, -47, 1, 2, 3, 930), assembly_wing(63, -110, 78, -48, 1, 1 | 2, 3, 950);  // the yards behind them
  }
  // ---- the garden behind its high wall on the quay ----
  const vec2 W[] = {{29.5f, 29.2f}, {45, 30.4f}, {62, 31.6f}, {78, 34.0f}, {92, 32.0f}, {106, 26}, {130, 14.2f}, {129, -26}};
  const int N = sizeof W / sizeof *W;
  for (int i = 0; i + 1 < N; i++) {
    const vec2 a = W[i], b = W[i + 1];
    invalides_wall(a, b, 2.7f, false, .6f);
    if (i == N - 2) break;
    const int k_ = std::max(1, (int)roundf(len(b - a) / (nr ? 8 : 24)));
    for (int j = 0; j < k_; j++) {
      const vec2 p = a + (b - a) * ((float)j / k_), q = a + (b - a) * ((j + 1.f) / k_);
      louvre_rail(p, q, std::max(ground(p.x, p.y), ground(q.x, q.y)) + 2.84f, 1.05f);
    }
  }
  const Finish grass = S(0x5c6f35, M_GRASS, .95f), sand = S(0xb9ab8c, M_SIDEWALK, .95f, 0, 1);
  floor(32, -28, 126, 14, sand, .06f, nr ? 8 : 48), floor(40, -22, 68, 10, grass, nr ? .11f : .16f, nr ? 8 : 32), floor(78, -22, 120, 8, grass, nr ? .11f : .16f, nr ? 8 : 42);
  const vec2 tree[] = {{34, 24}, {43, 24.5f}, {52, 25}, {61, 26}, {70, 27.5f}, {79, 28}, {88, 27}, {97, 24}, {106, 20}, {115, 15.5f}, {123, 11}, {36, 12}, {37, -4}, {38, -18}, {124, -4}, {123, -18}, {72, 14}, {73, -8}};
  for (int i = 0; i < 18; i++) assembly_tree(tree[i], 10.5f + (i * 7 % 5) * .8f, i + 1);
}
void assembly() {
  if (part == 0) assembly_front();
  else if (part == 1) assembly_palace();
  else assembly_garden();
}
