// The arena of Bercy, 1984: a pyramid with its top cut off, lawns at 45 degrees on its four sides, glass at its corners, and a roof hung from blue steel on four round towers of concrete.
// z runs north east, to the square before the Rue de Bercy; the river is behind it, the park on the left.
static constexpr float BC_B = 62, BC_T = 40, BC_Y0 = .9f, BC_Y1 = 22.9f;  // the lawns: where they begin and end, out from the middle and up
static constexpr float BC_C = 43.8f, BC_H = 24.5f, BC_E = 63.64f;         // the towers, out along both axes; the glass corners: their height, how far out along the diagonal
static Finish bercy_concrete() { return stone(0xb3aea4, 1.25f, .014f); }
static Finish bercy_blue() { return S(0x2c56a0, M_METAL, .45f, 0, .25f); }
static vec2 bercy_turn(vec2 p, float a) { return {p.x * cosf(a) - p.y * sinf(a), p.x * sinf(a) + p.y * cosf(a)}; }
void bercy_tube(vec3 a, vec3 b, float r) { m.cyl(a, b, r, r, r > .2f ? 7 : 5, false); }
void bercy_truss(float x0, float x1, float z, float y0, float y1, float w, int n, float r) {  // a girder of tubes, square in section, along x
  const vec3 c[4] = {{0, y0, z - w}, {0, y0, z + w}, {0, y1, z + w}, {0, y1, z - w}};
  auto at_ = [&](int j, int i) { return vec3{lerp(x0, x1, (float)i / n), c[j & 3].y, c[j & 3].z}; };
  m.st = bercy_blue();
  if (!nr) {
    for (int j = 0; j < 4; j++) { const vec3 a = at_(j, 0), b = at_(j, n); box({a.x, a.y - .3f, a.z - .3f}, {b.x, a.y + .3f, a.z + .3f}); }
    m.st = lattice(0x2c56a0, .036f, .004f);
    for (int j = 0; j < 4; j++) {
      const vec3 a = at_(j, 0), b = at_(j, n), B = at_(j + 1, n), A = at_(j + 1, 0);
      panel(a, b, B, A, 0, 0, n, 1), panel(b, a, A, B, 0, 0, n, 1);
    }
    return;
  }
  for (int j = 0; j < 4; j++) {
    bercy_tube(at_(j, 0), at_(j, n), r);
    for (int i = 0; i <= n; i++) {
      bercy_tube(at_(j, i), at_(j + 1, i), r * .6f);
      if (i < n) bercy_tube(at_(i & 1 ? j : j + 1, i), at_(i & 1 ? j + 1 : j, i + 1), r * .6f);
    }
  }
}
void bercy_side(float a) {  // one of the four lawns, looking along +z of the frame it is drawn in; a: how far that is turned
  auto block_ = [&](float x0, float x1, float z0, float z1, float y0, float y1) {
    const vec2 p = bercy_turn({x0, z0}, a), q = bercy_turn({x1, z1}, a);
    solid({std::min(p.x, q.x), y0, std::min(p.y, q.y)}, {std::max(p.x, q.x), y1, std::max(p.y, q.y)});
  };
  const float X0 = 38, X1 = 30;
  const Finish con = bercy_concrete();
  // the lawn, with a strip of concrete under it and narrow ones across
  m.st = S(0x66793a, M_GRASS, .95f);
  const int n = nr ? 4 : 1;
  auto on = [&](float x, float t, float up = 0) { return vec3{x * lerp(X0, X1, t), lerp(BC_Y0, BC_Y1, t) + up, lerp(BC_B, BC_T, t) + up}; };
  for (int i = 0; i < n; i++)
    for (int j = 0; j < 2; j++) m.quad(on(j - 1.f, (float)i / n), on((float)j, (float)i / n), on((float)j, (i + 1.f) / n), on(j - 1.f, (i + 1.f) / n));
  m.st = con;
  m.quad({-X0, -2, BC_B}, {X0, -2, BC_B}, {X0, BC_Y0, BC_B}, {-X0, BC_Y0, BC_B});
  if (nr) {
    box({-X0, -2, BC_B}, {X0, BC_Y0 + .12f, BC_B + .35f}, 4 | 16);
    for (float t : {.333f, .667f}) { const vec3 A = on(-1, t, .06f), B = on(1, t, .06f), up_{0, .35f, -.35f}; m.quad(A, B, B + up_, A + up_); }
  }
  for (float s_ : {-1.f, 1.f}) {  // the cheeks at its two edges
    const float h = .85f, w = 1.5f;
    const vec3 O0 = on(s_, 0) + vec3{s_ * .3f, h, .3f}, O1 = on(s_, 1) + vec3{s_ * .3f, h, .3f}, I0 = O0 - vec3{s_ * w, 0, 0}, I1 = O1 - vec3{s_ * w, 0, 0}, d{0, h + .2f, 0};
    auto low = [](vec3 p) { return vec3{p.x, -2, p.z}; };
    if (s_ > 0) m.quad(I0, O0, O1, I1), m.quad(low(O0), low(O1), O1, O0), m.quad(I1 - d, I0 - d, I0, I1), m.quad(low(I0), low(O0), O0, I0);
    else m.quad(O0, I0, I1, O1), m.quad(low(O1), low(O0), O0, O1), m.quad(I0 - d, I1 - d, I1, I0), m.quad(low(O0), low(I0), I0, O0);
    // the flank of the glass corner, over the lawn
    const float t = (X0 + BC_B - BC_E * 1.41421f) / (X0 + BC_B - X1 - BC_T);
    const vec3 F = on(s_, t), G = on(s_, 1), Ft{F.x, BC_H, F.z}, Gt{G.x, BC_H, G.z};
    if (s_ > 0) m.quad(G, F, Ft, Gt); else m.quad(F, G, Gt, Ft);
  }
  // ---- over the lawn: a terrace, then a band of glass up to the roof
  m.quad({-X1, BC_Y1, BC_T}, {X1, BC_Y1, BC_T}, {X1, BC_Y1, 37}, {-X1, BC_Y1, 37});
  m.st = S(0x2a3238, M_METAL, .14f, 0, .85f), m.quad({-37, BC_Y1, 37}, {37, BC_Y1, 37}, {37, 31.5f, 37}, {-37, 31.5f, 37});
  m.st = S(0x3a3c3a, M_MONUMENT, .86f, .22f, 0), m.quad({-29, BC_Y1 + 1.0f, nr ? 37.05f : 37.15f}, {29, BC_Y1 + 1.0f, nr ? 37.05f : 37.15f}, {29, BC_Y1 + 3.4f, nr ? 37.05f : 37.15f}, {-29, BC_Y1 + 3.4f, nr ? 37.05f : 37.15f});
  m.st = bercy_blue();
  for (int i = 0, k_ = nr ? 20 : 10; i <= k_; i++) { const float x = -36.8f + 73.6f * i / k_, q = nr ? .12f : .28f; box({x - q, BC_Y1, 37}, {x + q, 31.5f, 37.35f}, 4 | 8 | 16); }
  box({-37, 26.8f, 37}, {37, 27.2f, 37.3f}, 16 | 1 | 2);
  if (nr) {
    m.st = library_steel();
    m.cyl({-X1, BC_Y1 + 1.0f, BC_T - .2f}, {X1, BC_Y1 + 1.0f, BC_T - .2f}, .05f, .05f, 5, false);
    for (int i = 0; i <= 12; i++) box({-X1 + i * 5.f - .04f, BC_Y1, BC_T - .24f}, {-X1 + i * 5.f + .04f, BC_Y1 + 1.0f, BC_T - .16f}, 4 | 8);
  }
  // too steep to climb: walls one behind the other, each higher than anybody can jump
  for (int i = 0; i < 8; i++) block_(-X0, X0, BC_T - 1, BC_B + .35f - i * 2.75f, -3, BC_Y0 + 2.75f * (i + 1));
}
void bercy_corner(int id, float turn) {  // looking along +z of the frame it is drawn in, turned by `turn`: a tower before a wall of glass, doors on both sides of it
  const float W = 13.72f, z = BC_E, R = 4.6f, zc = BC_C * 1.41421f;
  const Finish con = bercy_concrete(), pane = S(0x33414a, M_METAL, .12f, 0, .85f);
  static const float FL[5] = {-2, 5.0f, 11.4f, 17.8f, BC_H};
  Rng r(id * 7 + 1);
  for (int f = 0; f < 4; f++) {
    const int n = f && nr ? 8 : 4;
    for (int i = 0; i < n; i++) {
      const bool lit = r.chance(f ? .3f : .8f);
      m.st = lit ? S(0x3a4246, M_MONUMENT, .86f, f ? .28f : .5f, 0) : pane;
      m.quad({lerp(-W, W, (float)i / n), FL[f], z}, {lerp(-W, W, (i + 1.f) / n), FL[f], z}, {lerp(-W, W, (i + 1.f) / n), FL[f + 1], z}, {lerp(-W, W, (float)i / n), FL[f + 1], z});
    }
  }
  m.st = con;  // the edges of its floors
  for (int f = 1; f < 5; f++) box({-W, FL[f] - (f == 4 ? 1.3f : .55f), z}, {W, FL[f] + (f == 4 ? 0 : .25f), z + (nr ? .45f : .5f)}, 16 | 1 | 2);
  {  // its flat roof
    const float w1 = 10 / 1.41421f, z1 = 70 / 1.41421f;
    m.st = S(0x6d6e6a, M_ROOF, .9f), m.quad({-W, BC_H, z}, {W, BC_H, z}, {w1, BC_H, z1}, {-w1, BC_H, z1});
  }
  // the tower and what the roof stands on
  m.st = con, m.cyl({0, -3, zc}, {0, 27.4f, zc}, R, R, nr ? 28 : 12, false);
  m.st = carved(0x9f9b92, .012f);
  if (nr)
    for (float y : {6.2f, 12.6f, 19.0f, 25.4f}) lathe({0, y, zc}, {{R + .02f, 0}, {R + .14f, .05f}, {R + .14f, .45f}, {R + .02f, .5f}}, 28);
  m.st = con, lathe({0, 26.6f, zc}, {{R, 0}, {R + .5f, .5f}, {R + .5f, 1.4f}, {0, 1.41f}}, nr ? 28 : 12);
  m.st = bercy_blue();
  if (nr)
    for (int i = 0; i < 8; i++) { const float a = TAU * (i + .5f) / 8, b = TAU * (floorf(i * .5f) + .5f) / 4 + PI / 4; const float q = 2.2f * 1.41421f; bercy_tube({cosf(a) * 3.6f, 27.9f, zc + sinf(a) * 3.6f}, {cosf(b) * q, 30, zc + sinf(b) * q}, .22f); }
  else m.cyl({0, 27.9f, zc}, {0, 30, zc}, 3.4f, 2.6f, 6, false);
  if (!nr) { box({-W, 3.4f, z}, {W, 4.0f, z + 2.6f}, 16); return; }
  // ---- mullions, a roof of blue steel over the doors
  for (int i = 0; i <= 14; i++) {
    const float x = -W + 2 * W * i / 14;
    if (fabsf(x) < 3.2f) continue;
    m.st = i % 2 ? library_steel() : bercy_blue();
    const float q = i % 2 ? .04f : .11f;
    box({x - q, 4.4f, z}, {x + q, FL[4] - 1.3f, z + (i % 2 ? .12f : .30f)}, 4 | 8 | 16), box({x - q, -2, z}, {x + q, 4.4f, z + (i % 2 ? .12f : .22f)}, 4 | 8 | 16);
  }
  m.st = library_steel();
  for (int f = 1; f < 4; f++) box({-W, (FL[f] + FL[f + 1]) * .5f - .05f, z}, {W, (FL[f] + FL[f + 1]) * .5f + .05f, z + .10f}, 16 | 1 | 2);
  for (float s_ : {-1.f, 1.f}) {
    const float a = s_ > 0 ? 3.9f : -W, b = s_ > 0 ? W : -3.9f;
    const vec2 g0 = bercy_turn({(a + b) * .5f, z + .5f}, turn);
    const float y = ground(g0.x, g0.y);
    m.st = S(0x22262a, M_METAL, .4f, 0, .4f), box({a, y + 2.45f, z}, {b, y + 2.62f, z + .16f}, 16);
    for (int i = 0; i <= 9; i++) { const float x = lerp(a, b, i / 9.f); box({x - .05f, -2, z}, {x + .05f, y + 2.45f, z + .14f}, 16 | 4 | 8); }
    m.st = library_steel();
    for (int i = 0; i < 9; i++) { const float x = lerp(a, b, (i + .5f) / 9); m.cyl({x + (i % 2 ? -.42f : .42f), y + .75f, z + .14f}, {x + (i % 2 ? -.42f : .42f), y + 1.55f, z + .14f}, .025f, .025f, 5, false); }
    m.st = bercy_blue(), box({a, 3.55f, z}, {b, 3.75f, z + 3.6f}), bercy_tube({a, 3.65f, z + 3.6f}, {b, 3.65f, z + 3.6f}, .22f);
    for (int i = 0; i < 3; i++) { const float x = lerp(a, b, (i + .5f) / 3); bercy_tube({x, 3.7f, z + 3.4f}, {x, 7.6f, z + .3f}, .09f); }
  }
}
void bercy_forecourt() {  // planes in rows between the arena and the Rue de Bercy, and a fountain in steps, set at 45 degrees as everything about the corners is
  for (int j = 0; j < 4; j++)
    for (int i = 0; i < 9; i++) {
      const vec2 p{-44 + i * 10.5f, 88.f + j * 12};
      if (len(p - vec2{16, 113.5f}) < 22 || p.x + p.y > 164 || p.y - p.x > 146) continue;
      library_tree(p, 0, 9.5f + (i * 5 + j * 3) % 4 * .6f, i + j * 9);
    }
  for (int i = 0; i < 9; i++) library_tree({-108 + i * 9.5f, 36.5f + i * 9.5f}, 2, 8 + i % 3 * .5f, i + 40);
  const float cx = 16, cz = 113.5f, g_ = ground(cx, cz), y0 = g_ - 1.2f;
  const Finish slab = stone(0xb9b3a6, 1.2f, .010f), dark_ = stone(0x8b8780, 1.2f, .010f);
  const mat4 keep = m.X;
  m.X = m.X * mAt({cx, 0, cz}, PI / 4);
  static const float A[4] = {13.5f, 11, 8.5f, 5.5f}, Y[4] = {.32f, .64f, 1.28f, 2.3f};
  for (int i = 0; i < 4; i++) {
    const float y = g_ + Y[i];
    m.st = i % 2 ? dark_ : slab;
    if (nr || i > 1) box({-A[i], i ? g_ + Y[i - 1] - .1f : y0, -A[i]}, {A[i], y, A[i]}, 4);
    if (i >= 1) m.st = S(0x3c4a48, M_WATER, .06f, 0, .2f), m.quad({-A[i] + .5f, y + .02f, A[i] - .5f}, {A[i] - .5f, y + .02f, A[i] - .5f}, {A[i] - .5f, y + .02f, -A[i] + .5f}, {-A[i] + .5f, y + .02f, -A[i] + .5f});
    if (nr && i >= 2) {  // the water falls over the edge in the middle of each side
      m.st = trocadero_water();
      for (int e = 0; e < 4; e++) {
        Turned t(*this, {0, 0, 0}, e * PI / 2);
        for (int j = -7; j <= 7; j++) { const float x = j * A[i] * .115f + (j * 7 % 3) * .1f, w = .035f + (j * j % 3) * .02f; m.quad({x - w, g_ + Y[i - 1], A[i] + .12f}, {x + w, g_ + Y[i - 1], A[i] + .12f}, {x + w, y + .03f, A[i] + .03f}, {x - w, y + .03f, A[i] + .03f}); }
      }
    }
    solidTurned({cx, 0, cz}, A[i], A[i], PI / 4, y0, y);
  }
  m.X = keep;
  if (!nr) return;
  for (int e = 0; e < 4; e++)
    for (int i = 0; i < 2; i++) {
      const vec2 a = bercy_turn({-A[i], A[i]}, PI / 4 + e * PI / 2), b = bercy_turn({A[i], A[i]}, PI / 4 + e * PI / 2);
      k.rail({at({cx + a.x, g_ + Y[i] + .005f, cz + a.y}), at({cx + b.x, g_ + Y[i] + .005f, cz + b.y})}, SF_CONCRETE, "Fountain Ledge");
    }
  for (vec2 q : {vec2{-26, 78}, vec2{44, 78}, vec2{-26, 118}, vec2{52, 98}}) {  // long blocks of concrete to sit on
    const float y = ground(q.x, q.y);
    m.st = slab, box({q.x - 4, y - .5f, q.y - .5f}, {q.x + 4, y + .46f, q.y + .5f}, 4);
    solid({q.x - 4, y - .5f, q.y - .5f}, {q.x + 4, y + .46f, q.y + .5f});
    for (float s_ : {-.5f, .5f}) k.rail({at({q.x - 4, y + .47f, q.y + s_}), at({q.x + 4, y + .47f, q.y + s_})}, SF_CONCRETE, "Plaza Ledge");
  }
  lamp({cx, g_ + 5, cz}, vec3{.8f, .92f, 1} * 5, 18);
}
void bercy() {
  if (part == 1) { bercy_forecourt(); return; }
  const Finish con = bercy_concrete();
  for (int e = 0; e < 4; e++) {
    {
      Turned t(*this, {0, 0, 0}, e * PI / 2);
      bercy_side(e * PI / 2);
      bercy_truss(-58, 58, BC_C, 30, 35.4f, 2.2f, 18, .27f);
    }
    const float a = e * PI / 2 - PI / 4;
    Turned t(*this, {0, 0, 0}, a);
    bercy_corner(e, a);
    std::vector<vec2> p;
    for (vec2 q : {vec2{-13.72f, BC_E + .2f}, vec2{13.72f, BC_E + .2f}, vec2{7.1f, 49.5f}, vec2{-7.1f, 49.5f}}) p.push_back(bercy_turn(q, a));
    solidPrism(p, -3, BC_H);
    const vec2 c = bercy_turn({0, BC_C * 1.41421f}, a);
    solidRound({c.x, 0, c.y}, 4.65f, -3, 28);
  }
  solid({-BC_T, -3, -BC_T}, {BC_T, 34, BC_T});
  // ---- the roof: grey sheet with lights in it between the girders, lighter girders across
  m.st = zinc(0x8d979d);
  prism(Site::box(-41.4f, -41.4f, 41.4f, 41.4f), 31.5f, 33.0f);
  m.st = S(0x4d565c, M_METAL, .5f, 0, .4f), m.quad({-41.4f, 31.5f, -41.4f}, {41.4f, 31.5f, -41.4f}, {41.4f, 31.5f, 41.4f}, {-41.4f, 31.5f, 41.4f});
  for (int e = 0; e < 2; e++) {
    Turned t(*this, {0, 0, 0}, e * PI / 2);
    for (float z : {-14.6f, 14.6f}) {
      m.st = lattice(0x2c56a0, .07f, .003f);
      for (float w : {-.9f, .9f}) panel({-41.6f, 32.9f, z + w}, {41.6f, 32.9f, z + w}, {41.6f, 35.3f, z + w}, {-41.6f, 35.3f, z + w}, 0, 0, 30, 1), panel({41.6f, 32.9f, z + w}, {-41.6f, 32.9f, z + w}, {-41.6f, 35.3f, z + w}, {41.6f, 35.3f, z + w}, 0, 0, 30, 1);
      m.st = bercy_blue(), box({-41.6f, 35.1f, z - 1.2f}, {41.6f, 35.5f, z + 1.2f}, 4);
    }
  }
  for (int i = 0; i < 16; i++) library_tree({85.5f, -84 + i * 10.f}, 0, 9 + i % 3 * .7f, i);  // along the boulevard
  for (int i = 0; i < 12; i++) library_tree({-58 + i * 11.f, -88 + i * .4f}, 0, 9 + i % 4 * .5f, i + 20);
  for (float s_ : {-1.f, 1.f}) lamp({s_ * 50, 4.6f, 50}, vec3{.92f, .94f, 1} * 9, 26), lamp({s_ * 50, 4.6f, -50}, vec3{.92f, .94f, 1} * 9, 26);
}
