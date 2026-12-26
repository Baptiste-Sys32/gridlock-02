// The national library of 1996: four towers of glass like open books on a deck of wood, stairs on all its sides, and in the middle a garden of pines that nobody may enter.
// z runs north east, to the Seine. Four parts, one for each tower: 0 (-x, -z) on the avenue, 1 (+x, -z), 2 (-x, +z) by the river, 3 (+x, +z). What is made here is made for the quarter
// (+x, +z) and mirrored, all through a few helpers that keep the walls the right way round.
static constexpr float LB_Y = 4.6f, LB_X = 171, LB_Z = 80, LB_LOW = -5.3f;        // the deck: its height, half its length and width; the foot of the lowest step
static constexpr int LB_N = 62;                                                  // steps
static constexpr float LB_R = (LB_Y - LB_LOW) / LB_N, LB_T = .26f;               // one step: up, back
static constexpr float LB_GX = 93, LB_GZ = 26, LB_WX = 98, LB_VX = 124, LB_VZ = 8;  // half the garden; the way down to the doors at its end: from, to, half its width
static constexpr float LB_TX = 156, LB_TZ = 70, LB_L = 56, LB_W = 16, LB_H = 79;    // a tower: its outer corner, how long, how deep its two wings are, its height
static Finish library_deck() { return S(0x7b7063, M_WOOD, .75f); }
static Finish library_steel() { return S(0x9aa2a6, M_METAL, .35f, 0, .88f); }
static Finish library_glass() { return S(0x46535a, M_METAL, .12f, 0, .8f); }
struct library_Quarter {
  float sx, sz;
};
void library_wx(const library_Quarter &q, float x, float z0, float z1, float y0, float y1, float d) {  // an upright face across x that looks along x (d 1) or against it (d -1), before mirroring
  const float X = x * q.sx, a = std::min(z0 * q.sz, z1 * q.sz), b = std::max(z0 * q.sz, z1 * q.sz);
  if (d * q.sx > 0) m.quad({X, y0, b}, {X, y0, a}, {X, y1, a}, {X, y1, b}); else m.quad({X, y0, a}, {X, y0, b}, {X, y1, b}, {X, y1, a});
}
void library_wz(const library_Quarter &q, float z, float x0, float x1, float y0, float y1, float d) {
  const float Z = z * q.sz, a = std::min(x0 * q.sx, x1 * q.sx), b = std::max(x0 * q.sx, x1 * q.sx);
  if (d * q.sz > 0) m.quad({a, y0, Z}, {b, y0, Z}, {b, y1, Z}, {a, y1, Z}); else m.quad({b, y0, Z}, {a, y0, Z}, {a, y1, Z}, {b, y1, Z});
}
void library_flat(const library_Quarter &q, float x0, float x1, float z0, float z1, float y, bool along_z = false) {  // boards run along x, or along z
  const float a = std::min(x0 * q.sx, x1 * q.sx), b = std::max(x0 * q.sx, x1 * q.sx), c = std::min(z0 * q.sz, z1 * q.sz), d = std::max(z0 * q.sz, z1 * q.sz);
  if (!along_z) { m.quad({a, y, d}, {b, y, d}, {b, y, c}, {a, y, c}); return; }
  const uint32_t i = m.vert({a, y, d}, {0, 1, 0}, {d, a});
  m.vert({b, y, d}, {0, 1, 0}, {d, b}), m.vert({b, y, c}, {0, 1, 0}, {c, b}), m.vert({a, y, c}, {0, 1, 0}, {c, a}), m.tri(i, i + 1, i + 2), m.tri(i, i + 2, i + 3);
}
void library_box(const library_Quarter &q, vec3 lo, vec3 hi, int skip = 4) {
  const vec3 a{std::min(lo.x * q.sx, hi.x * q.sx), lo.y, std::min(lo.z * q.sz, hi.z * q.sz)}, b{std::max(lo.x * q.sx, hi.x * q.sx), hi.y, std::max(lo.z * q.sz, hi.z * q.sz)};
  box(a, b, skip);
}
void library_solid(const library_Quarter &q, vec3 lo, vec3 hi, int surf = SF_WOOD, bool thin = false) {
  solid({std::min(lo.x * q.sx, hi.x * q.sx), lo.y, std::min(lo.z * q.sz, hi.z * q.sz)}, {std::max(lo.x * q.sx, hi.x * q.sx), hi.y, std::max(lo.z * q.sz, hi.z * q.sz)}, surf, thin);
}
void library_rail(vec2 a, vec2 b, float y, float high) {  // a railing of steel along the edge of the deck; high: how far up it stops somebody
  const vec2 d = b - a, u = norm(d);
  const float L = len(d), h = 1.2f;
  m.st = S(0x7d868a, M_FENCE, .5f, 0, 1);
  m.quadUV({a.x, y, a.y}, {b.x, y, b.y}, {b.x, y + h, b.y}, {a.x, y + h, a.y}, {0, 0, L, .84f}), m.quadUV({b.x, y, b.y}, {a.x, y, a.y}, {a.x, y + h, a.y}, {b.x, y + h, b.y}, {L, 0, 0, .84f});
  if (!nr) return;
  m.st = library_steel(), m.cyl({a.x, y + h, a.y}, {b.x, y + h, b.y}, .04f, .04f, 6, false);
  const int n = std::max(1, (int)(L / 3));
  for (int i = 0; i <= n; i++) { const vec2 p = a + d * ((float)i / n); box({p.x - .03f, y, p.y - .03f}, {p.x + .03f, y + h, p.y + .03f}, 4 | 8); }
  const vec2 c = (a + b) * .5f;
  solidTurned({c.x, 0, c.y}, L * .5f, .08f, atan2f(u.y, u.x), y - .3f, y + high, SF_METAL, true);
}
// One face of a tower from a to b, left to right as seen from outside. Behind the glass stand shutters of wood as high as a floor, open here and shut there; the lower floors are offices.
void library_face(vec2 a, vec2 b, int id) {
  const vec2 d = b - a, u = norm(d), o{-u.y, u.x};
  const float L = len(d), Y0 = LB_Y + 4.4f, F = 3.32f, Y1 = Y0 + 21 * F, top = LB_Y + LB_H;
  auto v = [&](float s_, float y, float out) { const vec2 p = a + u * s_ + o * out; return vec3{p.x, y, p.y}; };
  auto face = [&](float s0, float s1, float y0, float y1, float out) { m.quad(v(s0, y0, out), v(s1, y0, out), v(s1, y1, out), v(s0, y1, out)); };
  const Finish pane = nr ? library_glass() : S(0x59636a, M_METAL, .16f, 0, .7f), wood_[4] = {S(0x8d7a62, M_METAL, .22f, 0, .25f), S(0x84725b, M_METAL, .22f, 0, .25f), S(0x958269, M_METAL, .22f, 0, .25f), S(0x7c6b56, M_METAL, .22f, 0, .25f)};
  Rng r(id * 37 + 5);
  const int per = nr ? 1 : 2, rows = (21 + per - 1) / per, n = std::max(2, (int)roundf(L / (nr ? 1.8f : 5.4f)));
  m.st = pane, face(0, L, LB_Y - .2f, Y0, 0), face(0, L, Y1, top - 1.2f, 0);
  for (int f = 0; f < rows; f++) {
    const float y0 = Y0 + f * per * F, y1 = std::min(Y1, y0 + per * F);
    const bool office = f * per < 7;
    for (int i = 0; i < n;) {  // runs of the same kind
      const bool shut = r.chance(office ? .32f : .80f);
      const int k_ = std::min(n - i, 1 + r.i(nr ? (shut && !office ? 7 : 4) : 2));
      const bool lit = !shut && r.chance(office ? .30f : .10f);
      m.st = shut ? wood_[r.i(4)] : lit ? S(0x4a5254, M_MONUMENT, .86f, r.r(.3f, .6f), 0) : pane;
      face(L * i / n, L * (i + k_) / n, y0, y1, 0), i += k_;
    }
  }
  // ---- the frame of steel over it
  m.st = S(0x8b9598, M_METAL, .35f, 0, .88f);
  auto band = [&](float y0, float y1, float out) { face(0, L, y0, y1, out), m.quad(v(0, y1, out), v(L, y1, out), v(L, y1, 0), v(0, y1, 0)), m.quad(v(0, y0, 0), v(L, y0, 0), v(L, y0, out), v(0, y0, out)); };
  if (nr) {
    for (int f = 0; f <= 21; f++) band(Y0 + f * F - .16f, Y0 + f * F + .16f, .14f);
    const int k_ = std::max(1, (int)roundf(L / 1.8f));
    for (int i = 0; i <= k_; i++) {
      const float s0 = clampf(L * i / k_ - .05f, 0, L - .1f), s1 = s0 + .1f, out = i % 4 ? .10f : .26f;
      face(s0, s1, LB_Y, top, out), m.quad(v(s0, LB_Y, 0), v(s0, LB_Y, out), v(s0, top, out), v(s0, top, 0)), m.quad(v(s1, LB_Y, out), v(s1, LB_Y, 0), v(s1, top, 0), v(s1, top, out));
    }
    g.st = S(0x7c8c90, M_PANE, .08f, 0, .10f), g.quad(v(0, Y0, .09f), v(L, Y0, .09f), v(L, top - .4f, .09f), v(0, top - .4f, .09f));
  } else for (int f = 0; f <= 21; f += 3) face(0, L, Y0 + f * F - .3f, Y0 + f * F + .3f, .2f);
  band(LB_Y + 4.0f, LB_Y + 4.5f, nr ? .30f : .35f), band(top - 1.4f, top - 1.0f, nr ? .22f : .3f);
}
void library_tower(const library_Quarter &q, int id) {
  std::vector<vec2> p{{LB_TX - LB_L, LB_TZ}, {LB_TX, LB_TZ}, {LB_TX, LB_TZ - LB_L}, {LB_TX - LB_W, LB_TZ - LB_L}, {LB_TX - LB_W, LB_TZ - LB_W}, {LB_TX - LB_L, LB_TZ - LB_W}};
  for (vec2 &c : p) c = {c.x * q.sx, c.y * q.sz};
  if (q.sx * q.sz < 0) std::reverse(p.begin(), p.end());
  for (int i = 0; i < 6; i++) library_face(p[i], p[(i + 1) % 6], id * 6 + i);
  const float top = LB_Y + LB_H;
  m.st = S(0x6a6c6a, M_ROOF, .9f);
  library_flat(q, LB_TX - LB_L, LB_TX, LB_TZ - LB_W, LB_TZ, top - 1.1f), library_flat(q, LB_TX - LB_W, LB_TX, LB_TZ - LB_L, LB_TZ - LB_W, top - 1.1f);
  m.st = S(0x767c7e, M_METAL, .5f, 0, .4f);
  library_box(q, {LB_TX - 40, top - 1.1f, LB_TZ - 13}, {LB_TX - 20, top + 1.6f, LB_TZ - 3}), library_box(q, {LB_TX - 13, top - 1.1f, LB_TZ - 40}, {LB_TX - 3, top + 1.6f, LB_TZ - 22});
  library_solid(q, {LB_TX - LB_L, -6, LB_TZ - LB_W}, {LB_TX, top, LB_TZ}, SF_CONCRETE), library_solid(q, {LB_TX - LB_W, -6, LB_TZ - LB_L}, {LB_TX, top, LB_TZ - LB_W}, SF_CONCRETE);
}
void library_tree(vec2 p, int kind, float h, int i) {  // on the ground, not on the deck
  const float y = ground(p.x, p.y) - .1f, turn = i * 2.4f, w = h * (kind == 7 ? .21f : .33f);
  if (nr) { k.treeAt(kind, at({p.x, y, p.y}), turn, w, h); return; }
  const Kit::TreeLook &l = Kit::treeLook(kind);
  const float foot = l.foot * h * .1f;
  const vec3 c{p.x, y + (foot + h) * .5f, p.y}, o{0, (h - foot) * .58f, 0};
  m.st = S((rgb(l.leaf[0]) + rgb(l.leaf[1]) + rgb(l.leaf[2])) * (1 / 3.f), M_LEAF, .9f, 0, .5f);
  for (int j = 0; j < 2; j++) {
    const vec3 u = vec3{cosf(turn + j * PI * .5f), 0, sinf(turn + j * PI * .5f)} * (w * 1.12f), a = norm(u) * .75f, up_{0, .45f, 0};
    const uint32_t v = m.vert(c - u - o, norm(up_ - a), {(float)j, 0});
    m.vert(c + u - o, norm(up_ + a), {j + 1.f, 0}), m.vert(c + u + o, norm(up_ * 2.4f + a), {j + 1.f, 1}), m.vert(c - u + o, norm(up_ * 2.4f - a), {(float)j, 1});
    m.tri(v, v + 1, v + 2), m.tri(v, v + 2, v + 3);
  }
}
void library_cage(const library_Quarter &q, float x, float z, bool along_x) {  // a hedge behind wire mesh in a frame of steel, as they stand all along the garden
  const float a = along_x ? 1.9f : .6f, b = along_x ? .6f : 1.9f, y = LB_Y, h = 2.3f;
  const vec3 lo{x - a, y, z - b}, hi{x + a, y + h, z + b};
  if (!nr) { m.st = S(0x3f5230, M_GRASS, .95f), library_box(q, lo + vec3{.05f, 0, .05f}, hi - vec3{.05f, .15f, .05f}); return; }
  m.st = S(0x3b5030, M_LEAF, .9f, 0, 1), library_box(q, lo + vec3{.14f, .1f, .14f}, hi - vec3{.14f, .22f, .14f});
  m.st = library_steel();
  for (float e : {-1.f, 1.f})
    for (float f : {-1.f, 1.f}) library_box(q, {x + e * a - .04f, y, z + f * b - .04f}, {x + e * a + .04f, y + h, z + f * b + .04f});
  library_box(q, {x - a, y + h - .07f, z - b}, {x + a, y + h, z - b + .06f}), library_box(q, {x - a, y + h - .07f, z + b - .06f}, {x + a, y + h, z + b});
  library_box(q, {x - a, y + h - .07f, z - b}, {x - a + .06f, y + h, z + b}), library_box(q, {x + a - .06f, y + h - .07f, z - b}, {x + a, y + h, z + b});
  m.st = S(0x9aa2a6, M_FENCE, .5f);
  auto mesh = [&](vec2 A, vec2 B) { const float L = len(B - A); m.quadUV({A.x * q.sx, y, A.y * q.sz}, {B.x * q.sx, y, B.y * q.sz}, {B.x * q.sx, y + h, B.y * q.sz}, {A.x * q.sx, y + h, A.y * q.sz}, {0, 0, L, h}); };
  mesh({x - a, z + b}, {x + a, z + b}), mesh({x + a, z - b}, {x - a, z - b}), mesh({x + a, z + b}, {x + a, z - b}), mesh({x - a, z - b}, {x - a, z + b});
  library_solid(q, lo, hi, SF_METAL);
}
void library_seat(const library_Quarter &q, float x, float z, float a, float b) {  // a block of wood one sits on, or slides along
  m.st = S(0x6e5a44, M_WOOD, .6f);
  const float y = LB_Y;
  library_box(q, {x - a, y + .06f, z - b}, {x + a, y + .46f, z + b}), library_solid(q, {x - a, y, z - b}, {x + a, y + .46f, z + b}, SF_WOOD, true);
  m.st = library_steel(), library_box(q, {x - a - .02f, y + .40f, z - b - .02f}, {x + a + .02f, y + .45f, z + b + .02f}, 0);
  for (float e : {-1.f, 1.f}) {
    const vec3 p = a > b ? vec3{(x - a) * q.sx, y + .47f, (z + e * b) * q.sz} : vec3{(x + e * a) * q.sx, y + .47f, (z - b) * q.sz}, r = a > b ? vec3{(x + a) * q.sx, y + .47f, (z + e * b) * q.sz} : vec3{(x + e * a) * q.sx, y + .47f, (z + b) * q.sz};
    k.rail({at(p), at(r)}, SF_METAL, "Deck Ledge");
  }
}
void library_steps(const library_Quarter &q) {
  const float run = LB_N * LB_T;
  if (!nr) {  // slopes that look like them
    const float X = LB_X * q.sx, Z = LB_Z * q.sz, A = (LB_X + run) * q.sx, B = (LB_Z + run) * q.sz;
    m.st = S(0x6f6457, M_WOOD, .75f);
    if (q.sx * q.sz > 0) m.quad({0, LB_LOW, B}, {A, LB_LOW, B}, {X, LB_Y, Z}, {0, LB_Y, Z}), m.quad({A, LB_LOW, B}, {A, LB_LOW, 0}, {X, LB_Y, 0}, {X, LB_Y, Z});
    else m.quad({A, LB_LOW, B}, {0, LB_LOW, B}, {0, LB_Y, Z}, {X, LB_Y, Z}), m.quad({A, LB_LOW, 0}, {A, LB_LOW, B}, {X, LB_Y, Z}, {X, LB_Y, 0});
    return;
  }
  m.st = library_deck();
  for (int i = 0; i < LB_N; i++) {
    const float y = LB_Y - i * LB_R, a = LB_X + i * LB_T, b = LB_Z + i * LB_T;
    library_wz(q, b + LB_T, 0, a + LB_T, y - LB_R, y, 1), library_wx(q, a + LB_T, 0, b + LB_T, y - LB_R, y, 1);
    library_flat(q, 0, a + LB_T, b, b + LB_T, y), library_flat(q, a, a + LB_T, 0, b, y, true);
    library_solid(q, {LB_X, LB_LOW - .5f, LB_Z}, {a + LB_T, y, b + LB_T});  // round the corner of the deck
  }
  const float X0 = std::min(0.f, LB_X * q.sx), X1 = std::max(0.f, LB_X * q.sx), Z0 = std::min(0.f, LB_Z * q.sz), Z1 = std::max(0.f, LB_Z * q.sz);
  if (q.sz > 0) steps(X0, X1, LB_Z, LB_Z + run, LB_LOW, LB_Y, 0, library_deck(), false); else steps(X0, X1, -LB_Z - run, -LB_Z, LB_LOW, LB_Y, 3, library_deck(), false);
  if (q.sx > 0) steps(LB_X, LB_X + run, Z0, Z1, LB_LOW, LB_Y, 2, library_deck(), false); else steps(-LB_X - run, -LB_X, Z0, Z1, LB_LOW, LB_Y, 1, library_deck(), false);
}
void library_handrail(const library_Quarter &q, float c, bool side) {  // a pipe down the stairs, from just before the top one to the pavement
  auto low = [&](float t) { const float x = side ? LB_X + t : c, z = side ? c : LB_Z + t; return ground(x * q.sx, z * q.sz); };
  auto high = [&](float t) { return t < 0 ? LB_Y : LB_Y - (floorf(t / LB_T) + 1) * LB_R; };
  float t = 2;
  while (t < LB_N * LB_T - .6f && high(t) > low(t) + .1f) t += .26f;
  const float y1 = LB_Y - (t / LB_T) * LB_R + .88f, y0 = LB_Y + .88f;
  auto p = [&](float s_, float y) { return at(side ? vec3{(LB_X + s_) * q.sx, y, c * q.sz} : vec3{c * q.sx, y, (LB_Z + s_) * q.sz}); };
  k.pipeRail(p(0, y0), p(t, y1), .032f, library_steel(), "Handrail", 2.4f);
}
void library_quarter(const library_Quarter &q, int id) {
  const float low = -6;
  library_steps(q), library_tower(q, id);
  // ---- the deck: round the garden and round the way down to the doors
  m.st = library_deck();
  library_flat(q, 0, LB_GX, LB_GZ, LB_Z, LB_Y), library_flat(q, LB_GX, LB_WX, 0, LB_Z, LB_Y), library_flat(q, LB_WX, LB_VX, LB_VZ, LB_Z, LB_Y), library_flat(q, LB_VX, LB_X, 0, LB_Z, LB_Y);
  library_solid(q, {0, low, LB_GZ}, {LB_GX, LB_Y, LB_Z}), library_solid(q, {LB_GX, low, 0}, {LB_WX, LB_Y, LB_Z}), library_solid(q, {LB_WX, low, LB_VZ}, {LB_VX, LB_Y, LB_Z}), library_solid(q, {LB_VX, low, 0}, {LB_X, LB_Y, LB_Z});
  // the garden, as deep as the ground allows: grass, ferns, pines; round it the reading rooms behind dark glass
  m.st = library_glass();
  library_wz(q, LB_GZ, 0, LB_GX, -4, LB_Y - .5f, -1), library_wx(q, LB_GX, 0, LB_GZ, -4, LB_Y - .5f, -1);
  m.st = S(0x8b9598, M_METAL, .4f, 0, .5f), library_wz(q, LB_GZ, 0, LB_GX, LB_Y - .5f, LB_Y, -1), library_wx(q, LB_GX, 0, LB_GZ, LB_Y - .5f, LB_Y, -1);
  if (nr) {
    for (int i = 0; i < 16; i++) library_box(q, {i * 6.f, -4, LB_GZ - .25f}, {i * 6.f + .3f, LB_Y - .5f, LB_GZ}, 4 | 8 | (q.sz > 0 ? 32 : 16));
    for (int i = 0; i < 5; i++) library_box(q, {LB_GX - .25f, -4, i * 6.f}, {LB_GX, LB_Y - .5f, i * 6.f + .3f}, 4 | 8 | (q.sx > 0 ? 2 : 1));
  }
  floor(std::min(0.f, LB_GX * q.sx), std::min(0.f, LB_GZ * q.sz), std::max(0.f, LB_GX * q.sx), std::max(0.f, LB_GZ * q.sz), S(0x55662f, M_GRASS, .95f), .14f, nr ? 13 : 47);
  Rng r(id * 9 + 2);
  for (int i = 0; i < 21; i++) {
    const vec2 p{(6 + (i % 7) * 12.8f + r.r(-3, 3)) * q.sx, (4 + (i / 7) * 8.4f + r.r(-1.5f, 1.5f)) * q.sz};
    const bool pine = !r.chance(.2f);
    library_tree(p, pine ? 7 : 2, pine ? r.r(13.5f, 18) : r.r(7, 9.5f), i + id * 3);
  }
  library_rail({0, LB_GZ * q.sz}, {LB_GX * q.sx, LB_GZ * q.sz}, LB_Y, 2.7f), library_rail({LB_GX * q.sx, LB_GZ * q.sz}, {LB_GX * q.sx, 0}, LB_Y, 2.7f);
  for (int i = 0; i < 12; i++) if (i % 4 != 3) library_cage(q, 4.f + i * 7.6f, LB_GZ + 3, true);
  // the way down
  m.st = stone(0xaaa69c, 1.2f, .008f), library_wz(q, LB_VZ, LB_WX, LB_VX, low + 4, LB_Y, -1);
  m.st = library_glass(), library_wx(q, LB_WX, 0, LB_VZ, low + 4, LB_Y - .9f, 1), m.st = library_deck(), library_wx(q, LB_WX, 0, LB_VZ, LB_Y - .9f, LB_Y, 1);
  {
    const float x0 = std::min((LB_WX + 2) * q.sx, LB_VX * q.sx), x1 = std::max((LB_WX + 2) * q.sx, LB_VX * q.sx), z0 = std::min(0.f, LB_VZ * q.sz), z1 = std::max(0.f, LB_VZ * q.sz);
    steps(x0, x1, z0, z1, .44f, LB_Y, q.sx > 0 ? 1 : 2, S(0x756a5d, M_WOOD, .75f));
    m.st = library_deck(), library_flat(q, LB_WX, LB_WX + 2, 0, LB_VZ, .44f), library_solid(q, {LB_WX, low, 0}, {LB_WX + 2.05f, .44f, LB_VZ});
  }
  library_rail({LB_WX * q.sx, 0}, {LB_WX * q.sx, LB_VZ * q.sz}, LB_Y, 1.2f), library_rail({LB_WX * q.sx, LB_VZ * q.sz}, {LB_VX * q.sx, LB_VZ * q.sz}, LB_Y, 1.2f);
  if (id == 0) {  // between the deck and the avenue, which runs away from it: planes in rows
    for (int j = 0; j < 3; j++)
      for (int i = 0; i < 13; i++) {
        const float x = -134 + i * 9.f, z = -104 - j * 9.f;
        if (z > -134 + (x + 132) * .135f + 4) library_tree({x, z}, 0, 9.5f + (i * 7 + j * 5) % 5 * .5f, i + j * 13);
      }
  }
  if (!nr) return;
  m.st = library_steel();
  for (int i = 0; i < 4; i++) library_box(q, {LB_WX, .44f, .1f + i * 2.4f}, {LB_WX + .12f, LB_Y - .9f, .2f + i * 2.4f});
  library_box(q, {LB_WX, 2.7f, 0}, {LB_WX + .14f, 2.9f, LB_VZ});
  for (int i = 0; i < 3; i++) library_seat(q, 14.f + i * 30, 52, 3.2f, .45f);
  library_seat(q, 164, 20, .45f, 3.2f), library_seat(q, 164, 52, .45f, 3.2f), library_seat(q, 112, 30, 3.2f, .45f);
  for (float x : {16.f, 72.f, 134.f}) library_handrail(q, x, false);
  for (float z : {22.f, 58.f}) library_handrail(q, z, true);
  // tall lights on the deck
  for (vec2 p : {vec2{44, 62}, vec2{92, 44}, vec2{132, 30}}) {
    m.st = library_steel(), m.cyl({p.x * q.sx, LB_Y, p.y * q.sz}, {p.x * q.sx, LB_Y + 7, p.y * q.sz}, .09f, .06f, 7, false);
    m.st = S(0x9a9c98, M_MONUMENT, .86f, .9f, 0), m.cyl({p.x * q.sx, LB_Y + 7, p.y * q.sz}, {p.x * q.sx, LB_Y + 7.5f, p.y * q.sz}, .16f, .16f, 7);
    solidRound({p.x * q.sx, 0, p.y * q.sz}, .1f, LB_Y - .2f, LB_Y + 7.5f, SF_METAL, true);
  }
  lamp({92 * q.sx, LB_Y + 7.2f, 44 * q.sz}, vec3{.95f, .92f, .82f} * 7, 26);
}
void library() {
  const library_Quarter q{part % 2 ? 1.f : -1.f, part < 2 ? -1.f : 1.f};
  library_quarter(q, part);
}
