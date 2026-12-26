// The Place des Vosges, 1612: houses of brick and stone that are all alike, on an arcade one walks through, round a garden. z runs south, to the Rue de Birague.
// Part 0 is the garden, 1 the north side with the Queen's pavilion, 2 the south side with the King's, 3 the west side, 4 the east side. The streets come in at the two northern corners.
// Each side has a frame of its own: x to the right for somebody in the square who looks at it, z out of its front.
static constexpr float VG_FOOT = -1.8f, VG_S1 = 5.05f, VG_S2 = 9.15f, VG_C = 12.9f, VG_R = 8.0f;  // foot of the walls; top of the arcade, of the first floor, of the cornice; the roof on it
static constexpr float VG_D = 10.5f, VG_A = 4.1f, VG_T = .7f;                                       // how deep a house is; the arcade in front of its rooms; the wall of that
static constexpr float VG_H = 15.25f, VG_P = 8.7f, VG_X = 69.7f, VG_ZN = -69.2f, VG_ZS = 71.8f;       // a house of four bays; half a pavilion; where the fronts stand
static constexpr float VG_SPR = 2.75f, VG_W = 2.78f;                                                 // an arch of the arcade: its spring, its width
static Finish vosges_brick() { return stone(0xa3725f, .11f, .016f); }
static Finish vosges_stone() { return carved(0xd8ccb5, .020f); }
static Finish vosges_plaster() { return stone(0xc9bda5, 0, .012f); }
struct vosges_Side {
  vec2 o, u, v;  // in the frame of the square: a point of the front, the way to the right, the way out of it
  vec2 to(float x, float z) const { return o + u * x + v * z; }
};
void vosges_solid(const vosges_Side &f, vec3 lo, vec3 hi) {
  const vec2 a = f.to(lo.x, lo.z), b = f.to(hi.x, hi.z);
  solid({std::min(a.x, b.x), lo.y, std::min(a.y, b.y)}, {std::max(a.x, b.x), hi.y, std::max(a.y, b.y)}, SF_CONCRETE);
}
static vec2 vosges_curve(int i, int n) { return {-cosf(PI * i / n), sinf(PI * i / n)}; }  // half a circle, from left to right
static constexpr float VG_V = 2.95f, VG_VR = 1.65f;                                      // the vaults: where they spring, how high they rise

// ---- the arcade ----
void vosges_vault(float x0, float x1, float z0, float z1, float y, float rise) {  // two barrels that cross
  const int n = 6;
  auto p = [&](int i, int j) { const vec2 a = vosges_curve(i, n), b = vosges_curve(j, n); return vec3{lerp(x0, x1, a.x * .5f + .5f), y + rise * std::max(a.y, b.y), lerp(z0, z1, b.x * .5f + .5f)}; };
  for (int j = 0; j < n; j++)
    for (int i = 0; i < n; i++) {
      const vec3 a = p(i, j), b = p(i + 1, j), c = p(i + 1, j + 1), d = p(i, j + 1);
      if (i == j) sheet({a, b, c}), sheet({a, c, d});
      else if (i + j == n - 1) sheet({b, c, d}), sheet({b, d, a});
      else m.quad(a, b, c, d);
    }
}
void vosges_end(float x, float dir, float top, bool rooms) {  // the wall across the end of an arcade, open where one walks; dir: +1 it looks along +x. rooms: also what stands behind the arcade
  auto q = [&](float za, float zb, float ya0, float yb0, float y1) {  // za behind zb
    if (dir > 0) m.quad({x, yb0, zb}, {x, ya0, za}, {x, y1, za}, {x, y1, zb});
    else m.quad({x, ya0, za}, {x, yb0, zb}, {x, y1, zb}, {x, y1, za});
  };
  q(-VG_T, 0, VG_FOOT, VG_FOOT, top);
  const int n = nr ? 6 : 4;
  for (int i = 0; i < n; i++) { const vec2 a = vosges_curve(i, n), b = vosges_curve(i + 1, n); q(lerp(-VG_A, -VG_T, a.x * .5f + .5f), lerp(-VG_A, -VG_T, b.x * .5f + .5f), VG_V + VG_VR * a.y, VG_V + VG_VR * b.y, top); }
  if (rooms) q(-VG_D, -VG_A, VG_FOOT, VG_FOOT, top);
}
void vosges_shop(const vosges_Side &f, float c, int id) {  // what one passes under the arcade: a gallery, a cafe, a gate, a window with bars
  Rng r(id * 31 + 7);
  static const unsigned PAINT[6] = {0x23382c, 0x3b2418, 0x20262e, 0x5a1f1a, 0x6e5a3c, 0x2a2a28};
  const Finish wood_ = S(PAINT[r.i(6)], M_PLAIN, .5f);
  const vec2 w_ = f.to(c, -VG_A + .4f);
  const float g_ = ground(w_.x, w_.y);
  const int kind = r.i(5);
  Turned t(*this, {c, 0, -VG_A});
  m.st = vosges_stone();
  const float w = kind == 0 ? 1.55f : kind == 1 ? 1.2f : 2.1f, y0 = kind == 1 ? g_ + 1.0f : VG_FOOT, sp = 2.55f;
  louvre_ring({0, sp, 0}, w * .5f, .24f, .07f, 8);
  for (float e : {-1.f, 1.f}) box({e * (w * .5f + .12f) - .12f, y0, 0}, {e * (w * .5f + .12f) + .12f, sp, .07f}, 16 | 4 | 8);
  if (kind == 1) box({-.85f, y0 - .16f, 0}, {.85f, y0, .14f}, 16);
  const bool lit = kind > 1 || r.chance(.4f);
  archPane(0, w, y0, sp, .02f, kind == 0 ? wood_ : lit ? S(0x37322b, M_MONUMENT, .86f, .5f, 0) : dark(0x262b30));
  m.st = kind == 0 ? S(0x18140f, M_PLAIN, .6f) : wood_;
  if (kind == 0) {
    box({-.025f, y0, .02f}, {.025f, sp, .05f}, 16 | 4), m.st = wood_;
    for (float e : {-.38f, .38f}) box({e - .26f, g_ + .25f, .02f}, {e + .26f, g_ + 1.05f, .06f}, 16), box({e - .26f, g_ + 1.25f, .02f}, {e + .26f, 2.45f, .06f}, 16);
  } else if (kind == 1) for (float e : {-.4f, 0.f, .4f}) box({e - .02f, y0, .02f}, {e + .02f, sp + .35f, .07f}, 16 | 4 | 8);
  else {
    box({-w * .5f, VG_FOOT, .02f}, {w * .5f, g_ + .5f, .10f}, 16 | 4), box({-w * .5f, 2.45f, .02f}, {w * .5f, 2.62f, .10f}, 16);
    for (float e : {-.36f, .36f}) box({e - .03f, g_ + .5f, .02f}, {e + .03f, 2.45f, .07f}, 16 | 4 | 8);
  }
}
void vosges_arcade(const vosges_Side &f, float x0, int n, int id) {
  const float B = VG_H / 4, x1 = x0 + n * B, w = VG_W, sp = VG_SPR;
  const Finish trim = vosges_stone();
  if (!nr) {
    m.st = trim, m.quad({x0, VG_FOOT, 0}, {x1, VG_FOOT, 0}, {x1, sp + .3f, 0}, {x0, sp + .3f, 0}), m.st = vosges_brick(), m.quad({x0, sp + .3f, 0}, {x1, sp + .3f, 0}, {x1, VG_S1, 0}, {x0, VG_S1, 0});
    for (int i = 0; i < n; i++) archPane(x0 + (i + .5f) * B, w, VG_FOOT, sp, .15f, stone(0x524d45, 0, .014f));
    return;
  }
  m.st = vosges_brick(), pierced(x0, x1, VG_FOOT, VG_S1, 0, n, w, VG_FOOT, sp);
  m.st = vosges_plaster();
  {
    Turned t(*this, {0, 0, 0}, PI);
    pierced(-x1, -x0, VG_FOOT, VG_S1 - .2f, VG_T, n, w, VG_FOOT, sp);
  }
  m.quad({x0, VG_FOOT, -VG_A}, {x1, VG_FOOT, -VG_A}, {x1, VG_S1, -VG_A}, {x0, VG_S1, -VG_A});
  for (int i = 0; i < n; i++) {
    const float c = x0 + (i + .5f) * B;
    m.st = trim, reveal(c, w, VG_FOOT, sp, -VG_T, 0);
    louvre_ring({c, sp, 0}, w * .5f, .30f, .06f, 9);
    box({c - .19f, sp + w * .5f - .04f, 0}, {c + .19f, VG_S1 - .28f, .14f}, 16);
    m.st = vosges_plaster(), vosges_vault(c - B * .5f, c + B * .5f, -VG_A, -VG_T, VG_V, VG_VR);
    vosges_shop(f, c, id * 40 + i);
  }
  for (int i = 0; i <= n; i++) {  // the piers, of stone up to where the arches spring
    const float c = x0 + i * B, h = (B - w) * .5f, a = std::max(x0, c - h), b = std::min(x1, c + h);
    m.st = trim, box({a, VG_FOOT, 0}, {b, sp - .2f, .055f}, 16 | 4 | 8), box({a, sp - .2f, 0}, {b, sp, .13f}, 16), box({a, VG_FOOT, 0}, {b, .55f, .11f}, 16 | 4);
    for (float s_ : {-1.f, 1.f})  // blocks of stone run up from them into the brick
      for (int j = 0; j < 3; j++) { const float o = j & 1 ? .20f : .32f, y = sp + .62f + j * .5f; if (c + s_ * o >= x0 - .01f && c + s_ * o <= x1 + .01f) m.quad({s_ > 0 ? c : c - o, y, .035f}, {s_ > 0 ? c + o : c, y, .035f}, {s_ > 0 ? c + o : c, y + .5f, .035f}, {s_ > 0 ? c : c - o, y + .5f, .035f}); }
    vosges_solid(f, {a, VG_FOOT, -VG_T}, {b, VG_S1 - .3f, 0});
  }
}
// ---- the storeys over it ----
void vosges_window(float c, float y, float w, float h, int id, bool rail) {
  if (!nr) {
    m.st = vosges_stone(), m.quad({c - w * .5f - .34f, y - .3f, .15f}, {c + w * .5f + .34f, y - .3f, .15f}, {c + w * .5f + .34f, y + h + .35f, .15f}, {c - w * .5f - .34f, y + h + .35f, .15f});
    louvre_pane(c, y, w, h, .22f, false, id);
    return;
  }
  louvre_pane(c, y, w, h, .025f, false, id);
  m.st = vosges_stone();
  const int n = (int)roundf(h / .52f);
  for (float e : {-1.f, 1.f}) {
    const float x = c + e * (w * .5f + .13f);
    box({x - .13f, y, 0}, {x + .13f, y + h, .08f}, 16 | 4 | 8);
    for (int j = 0; j < n; j += 2) { const float a = x + e * .13f, b = a + e * .20f; m.quad({std::min(a, b), y + h * j / n, .035f}, {std::max(a, b), y + h * j / n, .035f}, {std::max(a, b), y + h * (j + 1) / n, .035f}, {std::min(a, b), y + h * (j + 1) / n, .035f}); }
  }
  box({c - w * .5f - .36f, y + h, 0}, {c + w * .5f + .36f, y + h + .34f, .09f}, 16), box({c - .16f, y + h - .06f, 0}, {c + .16f, y + h + .46f, .16f}, 16), box({c - w * .5f - .36f, y - .18f, 0}, {c + w * .5f + .36f, y, .17f}, 16);
  if (rail) m.st = S(0x1c2022, M_FENCE, .5f, 0, .8f), m.quadUV({c - w * .5f, y, .14f}, {c + w * .5f, y, .14f}, {c + w * .5f, y + .9f, .14f}, {c - w * .5f, y + .9f, .14f}, {0, 0, w, .84f});
}
void vosges_chain(float c, float w, float y0, float y1, bool left, bool right) {  // an upright strip of stone whose blocks grip into the brick
  m.st = vosges_stone();
  if (!nr) { const float l = c - (left ? w * .9f : 0), r = c + (right ? w * .9f : 0); m.quad({l, y0, .15f}, {r, y0, .15f}, {r, y1, .15f}, {l, y1, .15f}); return; }
  box({c - (left ? w * .7f : 0), y0, 0}, {c + (right ? w * .7f : 0), y1, .07f}, 16 | 4 | 8);
  const int n = (int)roundf((y1 - y0) / .5f);
  for (int j = 0; j < n; j += 2)
    for (int e = 0; e < 2; e++)
      if (e ? right : left) { const float a = e ? c + w * .7f : c - w * 1.25f, b = e ? c + w * 1.25f : c - w * .7f, u = y0 + (y1 - y0) * j / n, v = y0 + (y1 - y0) * (j + 1) / n; m.quad({a, u, .035f}, {b, u, .035f}, {b, v, .035f}, {a, v, .035f}); }
}
void vosges_dormer(float c, float y, float z, int kind, int id) {  // on a steep roof: 0 of stone with a gable, 1 of stone with a round head, 2 an eye of lead
  Turned t(*this, {c, y, z});
  if (kind < 2) {
    m.st = vosges_stone();
    if (!nr) {
      box({-.85f, 0, -1.9f}, {.85f, 2.4f, 0}, 4 | 16 | 8), louvre_pane(0, .3f, 1.05f, 1.9f, .15f, false, id);
      m.st = slate(0x5b636d), m.quad({-1.0f, 2.4f, .1f}, {0, 3.1f, .1f}, {0, 3.1f, -2.2f}, {-1.0f, 2.4f, -2.2f}), m.quad({0, 3.1f, .1f}, {1.0f, 2.4f, .1f}, {1.0f, 2.4f, -2.2f}, {0, 3.1f, -2.2f});
      m.st = vosges_stone(), sheet({{-1.0f, 2.4f, .1f}, {1.0f, 2.4f, .1f}, {0, 3.1f, .1f}});
      return;
    }
    box({-.80f, 0, -1.8f}, {.80f, 2.35f, 0}, 4 | 16 | 8), louvre_pane(0, .32f, 1.02f, 1.8f, .025f, kind == 1, id);
    for (float e : {-1.f, 1.f}) box({e * .67f - .14f, 0, 0}, {e * .67f + .14f, 2.2f, .09f}, 16 | 4), box({e * 1.0f - .22f, 0, -.10f}, {e * 1.0f + .22f, .55f, .02f}, 16 | 4);
    box({-.95f, 2.2f, 0}, {.95f, 2.4f, .20f}, 16), box({-.8f, .14f, 0}, {.8f, .32f, .16f}, 16);
    if (kind == 0) pediment(-.86f, .86f, 2.4f, .58f, -2.2f, .18f, .13f);
    else {
      const int n = 6;
      std::vector<vec3> face;
      auto p = [&](int i, float k_, float z_) { const float a = PI * i / n; return vec3{cosf(a) * .95f * k_, 2.4f + sinf(a) * .62f * k_, z_}; };
      for (int i = 0; i <= n; i++) face.push_back(p(i, .88f, .08f));
      sheet(face);
      for (int i = 0; i < n; i++) m.quad(p(i, .86f, .20f), p(i, 1, .20f), p(i + 1, 1, .20f), p(i + 1, .86f, .20f)), m.quad(p(i, 1, .20f), p(i, 1, -2.3f), p(i + 1, 1, -2.3f), p(i + 1, 1, .20f));
    }
    return;
  }
  m.st = S(0x707a82, M_METAL, .55f, 0, .2f);
  if (!nr) {
    box({-.62f, 0, -.9f}, {.62f, 1.25f, 0}, 4 | 16);
    m.st = dark(), m.quad({-.4f, .25f, .15f}, {.4f, .25f, .15f}, {.4f, 1.0f, .15f}, {-.4f, 1.0f, .15f});
    return;
  }
  const int n = 8;
  std::vector<vec3> eye;
  auto p = [&](float a, float r, float z_) { return vec3{cosf(a) * r, .78f + sinf(a) * r * 1.1f, z_}; };
  for (int i = 0; i < n; i++) {
    const float a = TAU * (i + .5f) / n, b = TAU * (i + 1.5f) / n;
    m.quad(p(a, .36f, .02f), p(a, .60f, .08f), p(b, .60f, .08f), p(b, .36f, .02f));
    if (sinf((a + b) * .5f) > -.5f) m.quad(p(a, .60f, .08f), p(a, .60f, -1.3f), p(b, .60f, -1.3f), p(b, .60f, .08f));
    eye.push_back(p(a, .38f, .03f));
  }
  box({-.62f, 0, -.6f}, {.62f, .3f, .06f}, 4 | 16);
  m.st = dark(), sheet(eye);
}
void vosges_roof(float x0, float x1, float z0, float z1, float y, float rise, float side) {  // a ridge along x; the ends slope back by `side`
  const vec3 a{x0, y, z1}, b{x1, y, z1}, c{x1, y, z0}, d{x0, y, z0}, A{x0 + side, y + rise, (z0 + z1) * .5f}, B{x1 - side, y + rise, (z0 + z1) * .5f};
  m.st = slate(0x5b636d);
  m.quad(a, b, B, A), m.quad(c, d, A, B), sheet({b, c, B}), sheet({d, a, A});
  m.st = lead(0x6d767e);
  if (!nr) return;
  box({A.x - .1f, A.y - .10f, A.z - .16f}, {B.x + .1f, B.y + .10f, B.z + .16f});
  for (const vec3 &p : {A, B}) m.cyl(p, p + vec3{0, .95f, 0}, .10f, .02f, 6, false), m.ball(p + vec3{0, .45f, 0}, {.15f, .15f, .15f}, 6, 4);
}
void vosges_stack(float x, float z, float y0, float y1, float w, float d, int pots) {
  m.st = vosges_brick(), box({x - w * .5f, y0, z - d * .5f}, {x + w * .5f, y1, z + d * .5f}, 4);
  if (!nr) return;
  m.st = vosges_stone(), box({x - w * .5f - .12f, y1 - .25f, z - d * .5f - .12f}, {x + w * .5f + .12f, y1 + .06f, z + d * .5f + .12f});
  box({x - w * .5f - .07f, y1 - 1.5f, z - d * .5f - .07f}, {x + w * .5f + .07f, y1 - 1.3f, z + d * .5f + .07f});
  m.st = S(0xa0583c, M_PLAIN, .9f);
  for (int i = 0; i < pots; i++) { const vec3 p{x, y1 + .06f, z + d * ((i + .5f) / pots - .5f)}; m.cyl(p, p + vec3{0, .55f, 0}, .14f, .11f, 6, false); }
}
// One house of four bays from x0 on. wide: how much further its roof and its walls go on to the left (less than 0) or right, round a corner of the square.
void vosges_house(const vosges_Side &f, float x0, int id, float wide = 0) {
  const float x1 = x0 + VG_H, B = VG_H / 4, a = x0 + std::min(0.f, wide), b = x1 + std::max(0.f, wide), y0 = VG_S1, y1 = VG_C;
  m.st = vosges_brick(), m.quad({x0, y0, 0}, {x1, y0, 0}, {x1, y1, 0}, {x0, y1, 0});
  for (int i = 0; i < 4; i++) {
    const float c = x0 + (i + .5f) * B;
    vosges_window(c, 5.62f, 1.42f, 3.0f, id * 11 + i, true), vosges_window(c, 9.85f, 1.38f, 2.15f, id * 11 + i + 71, false);
    if (i && nr) vosges_chain(x0 + i * B, .26f, y0, y1 - .5f, true, true);
  }
  vosges_chain(x0, .52f, y0, y1 - .5f, false, true), vosges_chain(x1, .52f, y0, y1 - .5f, true, false);
  m.st = vosges_stone();
  const float e = nr ? .16f : .25f;
  box({x0, y0 - .30f, 0}, {x1, y0, e + .03f}, 16 | 1 | 2);
  if (nr) box({x0, VG_S2 - .22f, 0}, {x1, VG_S2, e}, 16 | 1 | 2);
  cornice({{x0, 0}, {x1, 0}}, y1, .45f, .62f, false);
  vosges_roof(a, b, -VG_D - .2f, .35f, y1, VG_R, 2.5f);
  windows({b, 0, -VG_D}, {a, 0, -VG_D}, -.7f, y1, 3, 3.1f, rgb(0xc4b79f), id, HS_STONE);  // towards the yards
  // ---- the roof: two windows of stone between two eyes of lead, two more eyes higher up
  for (int i = 0; i < 4; i++) vosges_dormer(x0 + (i + .5f) * B, y1 + .05f, i == 1 || i == 2 ? -.15f : -.65f, i == 1 || i == 2 ? id & 1 : 2, id * 7 + i);
  if (nr) for (float e_ : {-1.f, 1.f}) vosges_dormer((x0 + x1) * .5f + e_ * 2.4f, y1 + 4.1f, -2.35f, 2, id);
  vosges_solid(f, {a, VG_S1 - .35f, -VG_D}, {b, y1 + 1, 0}), vosges_solid(f, {a, VG_FOOT, -VG_D}, {b, VG_S1, -VG_A});
}
void vosges_flank(float x, float dir) {  // the bare end of a row towards a street
  m.st = vosges_brick(), vosges_end(x, dir, VG_S1, true);
  auto q = [&](float za, float zb, float y0, float y1, float o) { const float X = x + dir * o; if (dir > 0) m.quad({X, y0, zb}, {X, y0, za}, {X, y1, za}, {X, y1, zb}); else m.quad({X, y0, za}, {X, y0, zb}, {X, y1, zb}, {X, y1, za}); };
  q(-VG_D, 0, VG_S1, VG_C, 0);
  m.st = vosges_stone();
  const float e = nr ? .06f : .15f;
  q(-VG_T, 0, VG_FOOT, VG_C, e), q(-VG_D, -VG_D + .7f, VG_FOOT, VG_C, e), q(-VG_D, 0, VG_S1 - .3f, VG_S1, e * 1.3f), q(-VG_D, 0, VG_S2 - .22f, VG_S2, e * 1.3f), q(-VG_D, 0, VG_C - .5f, VG_C, e * 1.3f);
  if (nr) m.quad({x + std::min(0.f, dir * .06f), VG_FOOT, 0}, {x + std::max(0.f, dir * .06f), VG_FOOT, 0}, {x + std::max(0.f, dir * .06f), VG_C, 0}, {x + std::min(0.f, dir * .06f), VG_C, 0});
  Turned t(*this, {x, 0, 0}, dir > 0 ? -PI / 2 : PI / 2);
  for (int i = 0; i < 2; i++) {
    const float c = dir * (3.3f + i * 4.1f);
    vosges_window(c, 5.62f, 1.3f, 3.0f, i + 301, false), vosges_window(c, 9.85f, 1.3f, 2.15f, i + 305, false);
  }
}
// ---- the two pavilions, taller than the houses: three wide arches through to the street behind ----
void vosges_royal(const vosges_Side &f, bool king) {
  const float P = VG_P, D = 7.4f, b = 5.4f, w = 3.7f, sp = 3.45f, S1 = 6.15f, S2 = 11.2f, C = 16.0f, T = .9f;
  const Finish brick = vosges_brick(), trim = vosges_stone(), plaster = vosges_plaster();
  for (int e = 0; e < 2; e++) {  // its two fronts, the one to the square and the one to the street
    Turned t(*this, {0, 0, e ? -D : 0}, e ? PI : 0);
    m.st = trim;
    if (nr) {
      pierced(-1.5f * b, 1.5f * b, VG_FOOT, S1, 0, 3, w, VG_FOOT, sp);
      for (float s_ : {-1.f, 1.f}) { const float a = s_ > 0 ? 1.5f * b : -P; m.quad({a, VG_FOOT, 0}, {a + P - 1.5f * b, VG_FOOT, 0}, {a + P - 1.5f * b, S1, 0}, {a, S1, 0}); }
      Turned in(*this, {0, 0, -T}, PI);
      m.st = plaster, pierced(-1.5f * b, 1.5f * b, VG_FOOT, S1 - .3f, 0, 3, w, VG_FOOT, sp);
    } else {
      m.quad({-P, VG_FOOT, 0}, {P, VG_FOOT, 0}, {P, S1, 0}, {-P, S1, 0});
      for (int i = -1; i <= 1; i++) archPane(i * b, w, VG_FOOT, sp, .15f, stone(0x524d45, 0, .014f));
    }
    if (nr)
      for (int i = -1; i <= 1; i++) {
        m.st = trim, reveal(i * b, w, VG_FOOT, sp, -T, 0), louvre_ring({i * b, sp, 0}, w * .5f, .36f, .08f, 10);
        box({i * b - .24f, sp + w * .5f - .06f, 0}, {i * b + .24f, S1 - .4f, .20f}, 16);
      }
    m.st = trim;
    if (nr || !e) for (float x : {-P + .42f, -b * .5f, b * .5f, P - .42f}) {  // flat pilasters with grooves
      if (!nr) { m.quad({x - .4f, VG_FOOT, .18f}, {x + .4f, VG_FOOT, .18f}, {x + .4f, S1 - .5f, .18f}, {x - .4f, S1 - .5f, .18f}); continue; }
      box({x - .5f, VG_FOOT, 0}, {x + .5f, .9f, .26f}, 16 | 4), box({x - .38f, .9f, 0}, {x + .38f, S1 - .85f, .16f}, 16 | 4 | 8), box({x - .5f, S1 - .85f, 0}, {x + .5f, S1 - .5f, .28f}, 16);
      m.st = carved(0xa89c86, .016f);
      for (float o : {-.22f, 0.f, .22f}) m.quad({x + o - .04f, 1.1f, .175f}, {x + o + .04f, 1.1f, .175f}, {x + o + .04f, S1 - 1.05f, .175f}, {x + o - .04f, S1 - 1.05f, .175f});
      m.st = trim;
    }
    box({-P, S1 - .5f, 0}, {P, S1, nr ? .32f : .4f}, nr ? 16 : 16 | 1 | 2);
    m.st = brick, m.quad({-P, S1, 0}, {P, S1, 0}, {P, C, 0}, {-P, C, 0});
    for (int i = -1; i <= 1; i++) vosges_window(i * b, 6.95f, 1.75f, 3.6f, 211 + i + e * 5, true), vosges_window(i * b, 11.95f, 1.6f, 2.7f, 221 + i + e * 5, false);
    vosges_chain(-P, .6f, S1, C - .6f, false, true), vosges_chain(P, .6f, S1, C - .6f, true, false), vosges_chain(-b * .5f, .42f, S1, C - .6f, true, true), vosges_chain(b * .5f, .42f, S1, C - .6f, true, true);
    m.st = trim;
    if (nr) box({-P, S2 - .24f, 0}, {P, S2, .17f}, 16);
    cornice({{-P, 0}, {P, 0}}, C, .55f, .8f, false);
    if (nr || !e) for (int i = -1; i <= 1; i++) vosges_dormer(i * b, C + .05f, -.15f, i ? 0 : 1, 231 + i + e * 4);
    if (nr && !e) {  // the head of the king who began it, or a bunch of stone flowers
      m.st = trim;
      m.cyl({0, 5.72f, 0}, {0, 5.72f, .36f}, .54f, .50f, 14), louvre_ring({0, 5.72f, .36f}, .38f, .12f, .10f, 12, 0, TAU);
      if (king) m.ball({0, 5.72f, .38f}, {.19f, .27f, .19f}, 9, 6), m.ball({0, 5.44f, .36f}, {.27f, .11f, .12f}, 8, 4);
      else for (int i = 0; i < 6; i++) m.ball({cosf(i * PI / 3) * .20f, 5.72f + sinf(i * PI / 3) * .20f, .38f}, {.11f, .11f, .10f}, 6, 4);
    }
  }
  // its two flanks above the neighbours, the roof with four great chimneys
  m.st = brick;
  for (float s_ : {-1.f, 1.f}) {
    const float x = s_ * P;
    if (s_ > 0) m.quad({x, VG_S1, 0}, {x, VG_S1, -D}, {x, C, -D}, {x, C, 0}); else m.quad({x, VG_S1, -D}, {x, VG_S1, 0}, {x, C, 0}, {x, C, -D});
  }
  m.st = trim;
  cornice({{P, 0}, {P, -D}}, C, .55f, .8f, false), cornice({{-P, -D}, {-P, 0}}, C, .55f, .8f, false);
  vosges_roof(-P - .35f, P + .35f, -D - .35f, .35f, C, 9.4f, 4.0f);
  for (float s_ : {-1.f, 1.f}) vosges_stack(s_ * (P - .9f), -D * .5f, C, C + 9.6f, 1.1f, 2.8f, 5);
  m.st = plaster;
  for (float s_ : {-1.f, 1.f}) {  // the walls of the neighbours beside the passage, and behind it, where they reach further back
    const float x = s_ * P;
    auto q = [&](float za, float zb, float y0, float y1) { if (s_ > 0) m.quad({x, y0, za}, {x, y0, zb}, {x, y1, zb}, {x, y1, za}); else m.quad({x, y0, zb}, {x, y0, za}, {x, y1, za}, {x, y1, zb}); };
    q(-VG_D, -VG_A, VG_FOOT, 5.7f), q(-VG_D, -D, 5.7f, VG_C);
  }
  if (!nr) return;
  for (int i = -1; i <= 1; i++) vosges_vault((i - .5f) * b, (i + .5f) * b, -D + T, -T, 3.7f, 2.0f);
  for (float s_ : {-1.f, 1.f}) {  // the narrow strips beside the vaults, the walls of the neighbours, the way on into their arcades
    const float x = s_ * P, a = s_ * 1.5f * b;
    m.quad({std::min(a, x), 3.7f, -D + T}, {std::max(a, x), 3.7f, -D + T}, {std::max(a, x), 3.7f, -T}, {std::min(a, x), 3.7f, -T});
    m.st = plaster;
    vosges_end(x, -s_, 3.72f, false);
  }
  for (float z : {-T, -D})
    for (int i = 0; i < 4; i++) {
      const float x0 = i ? (i - 2) * b + w * .5f : -P, x1 = i < 3 ? (i - 1) * b - w * .5f : P;
      vosges_solid(f, {x0, VG_FOOT, z}, {x1, S1 - .4f, z + T});
    }
  vosges_solid(f, {-P, S1 - .4f, -D}, {P, C + 3, 0});
  m.st = iron();
  for (float x : {-b * .5f, b * .5f}) vosges_lantern({x, 4.0f, -D * .5f}, 1.5f);
}
void vosges_lantern(vec3 p, float drop) {  // hangs from a vault: p its middle
  m.st = iron(), m.cyl(p + vec3{0, .3f, 0}, p + vec3{0, drop, 0}, .015f, .015f, 4, false);
  m.cyl(p + vec3{0, .24f, 0}, p + vec3{0, .40f, 0}, .20f, .03f, 6, false), m.cyl(p + vec3{0, -.30f, 0}, p + vec3{0, -.26f, 0}, .10f, .14f, 6);
  m.st = S(0x9a8c70, M_MONUMENT, .86f, .85f, 0), m.cyl(p + vec3{0, -.26f, 0}, p + vec3{0, .24f, 0}, .12f, .18f, 6, false);
}
// ---- one side of the square ----
void vosges_row(const vosges_Side &f, float x0, int houses, int id, float left, float right) {  // left, right: how far the houses at its ends reach round a corner, 0: a flank towards a street
  for (int i = 0; i < houses; i++) {
    const float x = x0 + i * VG_H, wide = i == 0 && left > 0 ? -left : i == houses - 1 && right > 0 ? right : 0;
    vosges_arcade(f, x, 4, id + i), vosges_house(f, x, id + i, wide);
    if (i) vosges_stack(x, -5.0f, VG_C - .2f, VG_C + VG_R + 1.5f, .95f, 2.7f, 4);
    if (nr && i % 2 == 0) vosges_lantern({x + VG_H * .625f, 3.35f, -2.4f}, 1.2f);
  }
}

// ---- the garden: its iron fence, four fountains, the king in marble under the chestnuts ----
void vosges_garden() {
  const std::vector<vec2> P{{-56.2f, -46.5f}, {-49.2f, -53.5f}, {49.6f, -53.5f}, {56.6f, -46.5f}, {56.6f, 52.8f}, {49.6f, 59.8f}, {-49.2f, 59.8f}, {-56.2f, 52.8f}};
  const Finish black = iron(0x20262a), bars = S(0x20262a, M_FENCE, .5f, 0, 1), curb = stone(0xb4a994, 0, 0);
  auto post = [&](vec2 q, float r, float h) {
    const float g_ = ground(q.x, q.y);
    m.st = black, box({q.x - r, g_ - .3f, q.y - r}, {q.x + r, g_ + h, q.y + r}, 4);
    m.cyl({q.x, g_ + h, q.y}, {q.x, g_ + h + .28f, q.y}, r * 1.3f, .01f, 4, false);
  };
  for (int e = 0; e < 8; e++) {
    const vec2 a = P[e], b = P[(e + 1) % 8], d = b - a, u = norm(d), o{-u.y, u.x};
    const float L = len(d);
    const bool gate = e % 2;  // the four long sides have an open gate in the middle
    std::vector<vec2> run{{0, L}};
    if (gate) run = {{0, L * .5f - 2.4f}, {L * .5f + 2.4f, L}};
    for (vec2 q : run) {
      const int n = std::max(1, (int)roundf((q.y - q.x) / (nr ? 4.f : 16.f)));
      for (int i = 0; i < n; i++) {
        const vec2 A = a + u * lerp(q.x, q.y, (float)i / n), B = a + u * lerp(q.x, q.y, (i + 1.f) / n);
        const float ga = ground(A.x, A.y), gb = ground(B.x, B.y), l = len(B - A);
        const float h0 = .32f, h1 = 2.35f;
        m.st = bars;
        m.quadUV({A.x, ga + h0, A.y}, {B.x, gb + h0, B.y}, {B.x, gb + h1, B.y}, {A.x, ga + h1, A.y}, {0, 0, l, .84f}), m.quadUV({B.x, gb + h0, B.y}, {A.x, ga + h0, A.y}, {A.x, ga + h1, A.y}, {B.x, gb + h1, B.y}, {l, 0, 0, .84f});
        m.st = curb;
        const vec2 w = o * .16f;
        auto v = [&](vec2 p, float y) { return vec3{p.x, y, p.y}; };
        m.quad(v(A + w, ga - .4f), v(B + w, gb - .4f), v(B + w, gb + h0), v(A + w, ga + h0)), m.quad(v(B - w, gb - .4f), v(A - w, ga - .4f), v(A - w, ga + h0), v(B - w, gb + h0)), m.quad(v(A + w, ga + h0), v(B + w, gb + h0), v(B - w, gb + h0), v(A - w, ga + h0));
        if (nr) post(A, .05f, 2.55f);
      }
      const vec2 A = a + u * q.x, B = a + u * q.y, c = (A + B) * .5f;
      solidTurned({c.x, 0, c.y}, len(B - A) * .5f, .12f, atan2f(u.y, u.x), std::min(ground(A.x, A.y), ground(B.x, B.y)) - 1, std::max(ground(A.x, A.y), ground(B.x, B.y)) + 2.4f, SF_METAL, true);
    }
    if (nr && gate)
      for (float s_ : {-1.f, 1.f}) {  // stone piers of the gate, its leaves folded back
        const vec2 q = a + u * (L * .5f + s_ * 2.4f);
        const float g_ = ground(q.x, q.y);
        m.st = vosges_stone(), box({q.x - .32f, g_ - .4f, q.y - .32f}, {q.x + .32f, g_ + 2.7f, q.y + .32f}, 4), box({q.x - .42f, g_ + 2.7f, q.y - .42f}, {q.x + .42f, g_ + 2.95f, q.y + .42f});
        m.ball({q.x, g_ + 3.2f, q.y}, {.27f, .27f, .27f}, 9, 6), solid({q.x - .32f, g_ - 1, q.y - .32f}, {q.x + .32f, g_ + 2.95f, q.y + .32f});
        const vec2 r = q - o * 2.2f;
        m.st = bars, m.quadUV({q.x, g_ + .08f, q.y}, {r.x, g_ + .08f, r.y}, {r.x, g_ + 2.35f, r.y}, {q.x, g_ + 2.35f, q.y}, {0, 0, 2.2f, .84f}), m.quadUV({r.x, g_ + .08f, r.y}, {q.x, g_ + .08f, q.y}, {q.x, g_ + 2.35f, q.y}, {r.x, g_ + 2.35f, r.y}, {2.2f, 0, 0, .84f});
      }
  }
  // the fountains: a round basin, two bowls of dark lava stone one over the other, lions that spit
  const Finish lava = carved(0x8d8a84, .018f), rim = carved(0xb9b2a4, .012f);
  for (vec2 q : {vec2{-26.7f, 29.6f}, vec2{26.8f, 29.6f}, vec2{-26.7f, -23.9f}, vec2{26.9f, -24.0f}}) {
    const float g_ = ground(q.x, q.y);
    const vec3 c{q.x, g_, q.y};
    const int n = nr ? 20 : 8;
    if (!nr) {
      m.st = rim, lathe(c, {{3.4f, -.3f}, {3.4f, .5f}, {2.9f, .5f}}, n);
      m.st = lava, lathe(c, {{.8f, 0}, {.5f, 1.6f}, {1.6f, 2.2f}, {.3f, 2.3f}, {.3f, 3.0f}, {.9f, 3.4f}, {0, 3.45f}}, 6);
      continue;
    }
    m.st = rim, lathe(c, {{3.55f, -.4f}, {3.55f, .10f}, {3.38f, .16f}, {3.34f, .40f}, {3.46f, .48f}, {3.46f, .58f}, {3.02f, .60f}, {3.02f, .10f}}, n);
    m.st = S(0x3c4a48, M_WATER, .06f, 0, .2f), lathe(c, {{3.05f, .42f}, {0, .43f}}, n);
    m.st = lava;
    lathe(c, {{.80f, .1f}, {.80f, .62f}, {.62f, .70f}, {.45f, .86f}, {.36f, 1.25f}, {.42f, 1.62f}, {.55f, 1.72f}, {1.25f, 1.92f}, {1.66f, 2.14f}, {1.74f, 2.24f}, {1.74f, 2.36f}, {1.60f, 2.38f}}, 16);
    lathe(c, {{.42f, 2.2f}, {.30f, 2.36f}, {.20f, 2.62f}, {.24f, 2.95f}, {.34f, 3.03f}, {.78f, 3.20f}, {.92f, 3.32f}, {.92f, 3.42f}, {.80f, 3.44f}}, 12);
    lathe(c, {{.16f, 3.3f}, {.10f, 3.55f}, {.17f, 3.68f}, {.12f, 3.82f}, {0, 3.86f}}, 8);
    m.st = S(0x3c4a48, M_WATER, .06f, 0, .2f), lathe(c, {{1.62f, 2.31f}, {.2f, 2.32f}}, 14), lathe(c, {{.82f, 3.38f}, {.1f, 3.39f}}, 10);
    for (int i = 0; i < 16; i++) {
      const float a = TAU * i / 16;
      const vec3 e{cosf(a), 0, sinf(a)};
      m.st = lava;
      if (i % 2 == 0) m.ball(c + e * 1.74f + vec3{0, 2.22f, 0}, {.12f, .14f, .12f}, 6, 4);
      m.st = trocadero_water();
      if (i % 2 == 0) { vec3 p = c + e * 1.84f + vec3{0, 2.2f, 0}; for (int j = 1; j <= 4; j++) { const float s_ = j / 4.f; const vec3 o = c + e * (1.84f + .55f * s_) + vec3{0, 2.2f - 1.76f * s_ * s_, 0}; m.cyl(p, o, .022f, .026f, 4, false), p = o; } }
      else if (i % 4 == 1) { vec3 p = c + e * .92f + vec3{0, 3.36f, 0}; for (int j = 1; j <= 3; j++) { const float s_ = j / 3.f; const vec3 o = c + e * (.92f + .3f * s_) + vec3{0, 3.36f - 1.04f * s_ * s_, 0}; m.cyl(p, o, .018f, .022f, 4, false), p = o; } }
    }
    solidRound(c, 3.46f, g_ - .5f, g_ + .58f), solidRound(c, .8f, g_, g_ + 3.8f);
  }
  {  // Louis XIII on his horse; a tree stump carries its belly, for marble is weak
    const float x = .2f, z = 3.2f, g_ = ground(x, z);
    const Finish marble = carved(0xe9e6de, .022f), base_ = carved(0xddd6c8, .020f);
    m.st = base_;
    if (nr) floor(x - 5.2f, z - 6.2f, x + 5.2f, z + 6.2f, S(0xcbbd9c, M_ROOF, .95f), .10f, 5.2f), m.st = base_;
    box({x - 1.9f, g_ - .4f, z - 2.9f}, {x + 1.9f, g_ + .35f, z + 2.9f}, 4), box({x - 1.6f, g_ + .35f, z - 2.6f}, {x + 1.6f, g_ + .65f, z + 2.6f}, 4);
    box({x - 1.12f, g_ + .65f, z - 2.1f}, {x + 1.12f, g_ + 3.0f, z + 2.1f}, 4 | 8);
    if (nr) mould(Site::box(x - 1.12f, z - 2.1f, x + 1.12f, z + 2.1f), {{.16f, g_ + .65f}, {.16f, g_ + .85f}, {0, g_ + 1.0f}}), cornice(Site::box(x - 1.12f, z - 2.1f, x + 1.12f, z + 2.1f), g_ + 3.12f, .22f, .34f);
    box({x - 1.12f, g_ + 3.0f, z - 2.1f}, {x + 1.12f, g_ + 3.12f, z + 2.1f}, 4);
    m.st = marble, box({x - .75f, g_ + 3.12f, z - 1.75f}, {x + .75f, g_ + 3.28f, z + 1.75f}, 4);
    figure({x, g_ + 3.28f, z}, 3.55f, PI, RIDER);
    if (nr) m.cyl({x, g_ + 3.28f, z}, {x, g_ + 4.75f, z + .05f}, .26f, .20f, 8, false);
    solid({x - 1.9f, g_ - 1, z - 2.9f}, {x + 1.9f, g_ + .35f, z + 2.9f}), solid({x - 1.12f, g_, z - 2.1f}, {x + 1.12f, g_ + 6.4f, z + 2.1f});
    lamp({x, g_ + 7.0f, z - 3.5f}, vec3{1, .80f, .52f} * 5, 16);
  }
}
void vosges() {
  if (part == 0) { vosges_garden(); return; }
  static const vosges_Side SIDE[4] = {{{0, VG_ZN}, {1, 0}, {0, 1}}, {{0, VG_ZS}, {-1, 0}, {0, -1}}, {{-VG_X, 0}, {0, -1}, {1, 0}}, {{VG_X, 0}, {0, 1}, {-1, 0}}};
  const vosges_Side &f = SIDE[part - 1];
  Turned t(*this, {f.o.x, 0, f.o.y}, atan2f(f.u.y, f.u.x));
  if (part < 3) {
    const float r = part == 2 ? VG_D : 0;
    vosges_row(f, -VG_X, 4, part * 10, r, 0), vosges_row(f, VG_P, 4, part * 10 + 5, 0, r);
    vosges_royal(f, part == 2);
    const vec2 l = f.to(0, -3.7f);
    lamp({l.x, 3.9f, l.y}, vec3{1, .72f, .40f} * 7, 15);
    if (part == 1) { vosges_flank(-VG_X, -1), vosges_flank(VG_X, 1); return; }
    // the two corners where the arcades meet: a square bay with a flat ceiling
    for (float s_ : {-1.f, 1.f}) {
      const float a = s_ * VG_X, b = s_ * (VG_X + VG_A), c = s_ * (VG_X + VG_D), x0 = std::min(a, b), x1 = std::max(a, b);
      m.st = vosges_plaster();
      if (nr) {
        m.quad({x0, 4.7f, -VG_A}, {x1, 4.7f, -VG_A}, {x1, 4.7f, 0}, {x0, 4.7f, 0}), m.quad({x0, VG_FOOT, -VG_A}, {x1, VG_FOOT, -VG_A}, {x1, 4.75f, -VG_A}, {x0, 4.75f, -VG_A});
        if (s_ < 0) m.quad({b, VG_FOOT, 0}, {b, VG_FOOT, -VG_A}, {b, 4.75f, -VG_A}, {b, 4.75f, 0}); else m.quad({b, VG_FOOT, -VG_A}, {b, VG_FOOT, 0}, {b, 4.75f, 0}, {b, 4.75f, -VG_A});
        vosges_end(a, s_, 4.75f, false);
        vosges_lantern({(a + b) * .5f, 3.4f, -VG_A * .5f}, 1.3f);
      }
      // the wall behind, round the corner of the block
      const vec3 p{c, 0, 0}, q{c, 0, -VG_D};
      if (s_ > 0) windows(p, q, -.7f, VG_C, 3, 3.1f, rgb(0xc4b79f), 71, HS_STONE); else windows(q, p, -.7f, VG_C, 3, 3.1f, rgb(0xc4b79f), 72, HS_STONE);
      vosges_solid(f, {std::min(b, c), VG_FOOT, -VG_D}, {std::max(b, c), VG_S1, 0});
    }
    return;
  }
  // west: from the southern corner (left) to the street in the north; east: the other way round
  const bool west = part == 3;
  const float a = west ? -VG_ZS : VG_ZS - 8 * VG_H;
  vosges_row(f, a, 8, part * 10, 0, 0);
  vosges_flank(west ? a + 8 * VG_H : a, west ? 1 : -1);
  m.st = vosges_plaster();
  if (nr) vosges_end(west ? a : a + 8 * VG_H, west ? -1 : 1, 4.75f, false);
  const vec2 l = f.to(a + VG_H * 4.125f, -2.4f);
  lamp({l.x, 3.2f, l.y}, vec3{1, .72f, .40f} * 6, 15);
}
