// The Hotel des Invalides as in 2002. x = 0 is the axis, the gilded dome stands over the origin, z runs north to the Esplanade; the ground falls by nearly four metres on the way there.
//   part 0 the church of the dome with its forecourt; 1 the soldiers' church and the south side of the great court; 2 the two long sides of that court; 3 its north side and the great portal;
//   4, 5 the north front with its corner pavilions, east and west; 6, 7 the ranges behind them; 8 the forecourt with moat, guns and gate.
struct invalides_Row {  // one row of windows: height of the sill, height, width, round head or not
  float sill, h, w;
  bool round;
};
static constexpr float INV_B = -.7f, INV_YC = INV_B + 16.6f, INV_RISE = 8.0f;  // the level that the storeys of the great block are counted from, the top of its cornice, how high the slates rise above it
static Finish invalides_stone() { return stone(0xc9bea8, .5f, .019f); }
static Finish invalides_trim() { return carved(0xd9cfbc, .021f); }
static Finish invalides_shade() { return carved(0x988d79, .014f); }

// A window as the houses have them, glass, bars, curtains and lights, cut to the shape given; middle of its sill at (c, y) on a wall at depth z. id: which one, so that they differ.
void invalides_pane(float c, float y, float w, float h, float z, bool round_, int id) {
  const Finish keep = m.st;
  m.st = CityKit::front(rgb(0xb9ad98), HS_BRICK, 0, 15);  // of that pattern only the window itself falls on the shape
  const float u = 64 * 9 + (id % 24 + .5f) * 64 / 24, v = 2.9f * (1 + id / 24 % 12) + .74f;
  const uint32_t i0 = (uint32_t)m.out->v.size();
  int n = 0;
  auto put = [&](float x, float q) { m.vert({c + x, y + q, z}, {0, 0, 1}, {u + x * 1.31f / w, v + q * 1.67f / h}), n++; };
  put(-w * .5f, 0), put(w * .5f, 0);
  if (round_) {
    const int seg = nr ? 7 : 3;
    for (int j = 0; j <= seg; j++) put(cosf(PI * j / seg) * w * .5f, h - w * .5f + sinf(PI * j / seg) * w * .5f);
  } else put(w * .5f, h), put(-w * .5f, h);
  for (int j = 1; j + 1 < n; j++) m.tri(i0, i0 + j, i0 + j + 1);
  m.st = keep;
}
// A raised band round the head of an arch: r its inner radius, t how wide, out how far it stands off.
void invalides_ring(vec3 c, float r, float t, float out, int seg, float a0 = 0, float a1 = PI) {
  for (int i = 0; i < seg; i++) {
    const float a = a0 + (a1 - a0) * i / seg, b = a0 + (a1 - a0) * (i + 1) / seg, R = r + t;
    auto p = [&](float q, float s_, float z) { return c + vec3{cosf(q) * s_, sinf(q) * s_, z}; };
    m.quad(p(a, r, out), p(a, R, out), p(b, R, out), p(b, r, out)), m.quad(p(a, R, 0), p(b, R, 0), p(b, R, out), p(a, R, out));
  }
}
// A dark round-headed window with its frame, in fewer triangles than opening(): the middle of its sill at (0, y) on a wall at z = 0.
void invalides_hole(float y, float w, float h, float frame, float out, Finish pane) {
  const float sp = y + h - w * .5f;
  for (float e : {-1.f, 1.f}) box({e * (w + frame) * .5f - frame * .5f, y, 0}, {e * (w + frame) * .5f + frame * .5f, sp, out}, 16 | 4 | 8);
  invalides_ring({0, sp, 0}, w * .5f, frame, out, 7);
  const Finish keep = m.st;
  std::vector<vec3> p{{-w * .5f, y, .04f}, {w * .5f, y, .04f}};
  for (int i = 0; i <= 7; i++) p.push_back({cosf(PI * i / 7) * w * .5f, sp + sinf(PI * i / 7) * w * .5f, .04f});
  m.st = pane, sheet(p), m.st = keep;
}
// What stands round a window, near only. cap: a small cornice over it.
void invalides_frame(float c, const invalides_Row &r, float y, bool cap) {
  const float w = r.w * .5f, h = r.round ? r.h - w : r.h, s_ = y + r.sill;
  for (float e : {-1.f, 1.f}) box({c + e * (w + .15f) - .15f, s_, 0}, {c + e * (w + .15f) + .15f, s_ + h, .14f}, 16 | 4 | 8);
  if (r.round) invalides_ring({c, s_ + h, 0}, w, .30f, .14f, 6), box({c - .2f, s_ + r.h - .02f, 0}, {c + .2f, s_ + r.h + .5f, .24f}, 16);
  else box({c - w - .30f, s_ + h, 0}, {c + w + .30f, s_ + h + .30f, .14f}, 16);
  if (cap) box({c - w - .5f, s_ + h + .30f, 0}, {c + w + .5f, s_ + h + .55f, .38f}, 16);
  box({c - w - .42f, s_ - .24f, 0}, {c + w + .42f, s_, .26f}, 16);
}
// A plain front from a to b (x, z), left to right as seen from outside, with n bays of windows in rows counted from y.
void invalides_face(vec2 a, vec2 b, float foot, float y, float top, int n, const std::vector<invalides_Row> &R, int id, Finish wall, bool cap = false) {
  const vec2 d = b - a;
  const float L = len(d);
  Turned t(*this, {a.x, 0, a.y}, atan2f(d.y, d.x));
  m.st = wall, m.quad({0, foot, 0}, {L, foot, 0}, {L, top, 0}, {0, top, 0});
  for (size_t j = 0; j < R.size(); j++)
    for (int i = 0; i < n; i++) {
      const float c = (i + .5f) * L / n;
      invalides_pane(c, y + R[j].sill, R[j].w, R[j].h, nr ? .035f : .16f, R[j].round, id + i * 5 + (int)j * 37);
      if (nr) m.st = invalides_trim(), invalides_frame(c, R[j], y, cap && j == 1);
    }
}
// One of the stone dormers over the eaves: a round window in a trophy of armour. p: middle of its foot on the line of the wall; it looks the way that Turned turn does.
void invalides_dormer(vec3 p, float turn) {
  Turned t(*this, p, turn);
  m.st = invalides_trim();
  if (!nr) {
    box({-1.2f, 0, -2.0f}, {1.2f, 2.5f, -.1f}, 4 | 16), box({-.6f, 2.5f, -1.2f}, {.6f, 3.4f, -.1f}, 4 | 16);
    m.st = dark(0x2b3035), sheet({{-.6f, .8f, .06f}, {.6f, .8f, .06f}, {.6f, 2.0f, .06f}, {-.6f, 2.0f, .06f}});
    return;
  }
  box({-1.5f, 0, -.8f}, {1.5f, .35f, .12f}, 4 | 16), box({-1.05f, .35f, -2.2f}, {1.05f, 2.15f, 0}, 4 | 16);
  std::vector<vec3> cap{{-1.05f, 2.15f, 0}, {1.05f, 2.15f, 0}};
  const int S_ = 6;
  for (int i = 1; i < S_; i++) cap.push_back({1.05f * cosf(PI * i / S_), 2.15f + .62f * sinf(PI * i / S_), 0});
  sheet(cap);
  for (int i = 0; i < S_; i++) {
    const float a = PI * i / S_, b = PI * (i + 1) / S_;
    const vec3 A{1.05f * cosf(a), 2.15f + .62f * sinf(a), 0}, B{1.05f * cosf(b), 2.15f + .62f * sinf(b), 0}, back{0, 0, -1.8f}, o{0, 0, .22f};
    m.quad(A + o, B + o, B + back, A + back);
    m.quad(A * .84f + vec3{0, .33f, .22f}, A + o, B + o, B * .84f + vec3{0, .33f, .22f});
  }
  for (int i = 0; i < 8; i++) {  // the frame of the round window
    const float a = TAU * i / 8, b = TAU * (i + 1) / 8;
    auto q = [&](float u, float r, float z) { return vec3{cosf(u) * r, 1.30f + sinf(u) * r, z}; };
    m.quad(q(a, .52f, .16f), q(a, .74f, .10f), q(b, .74f, .10f), q(b, .52f, .16f));
  }
  std::vector<vec3> eye;
  for (int i = 0; i < 8; i++) eye.push_back({cosf(TAU * i / 8) * .56f, 1.30f + sinf(TAU * i / 8) * .56f, .05f});
  m.st = dark(), sheet(eye), m.st = carved(0xcabfaa, .020f);
  for (float e : {-1.f, 1.f}) {  // flags and pikes to both sides, a shield at the foot
    const vec3 A{e * .95f, .5f, .02f}, B{e * 1.9f, .55f, -.1f}, C{e * 1.55f, 2.1f, -.1f}, D_{e * 1.0f, 2.3f, .02f};
    if (e > 0) m.quad(A, B, C, D_); else m.quad(B, A, D_, C);
    m.cyl({e * .7f, 2.2f, -.05f}, {e * 1.5f, 3.5f, -.1f}, .07f, .03f, 4, false);
  }
  m.ball({0, 3.05f, -.05f}, {.34f, .44f, .36f}, 7, 5), m.cyl({0, 3.3f, -.1f}, {0, 3.9f, -.35f}, .10f, .03f, 4, false);
}
// A roof over a rectangle that rises in steps of a profile (in from the eaves, up from them), closed flat: steep and slightly curved, as over the pavilions.
void invalides_crown(float x0, float z0, float x1, float z1, float y, const std::vector<vec2> &p, bool rail = false) {
  m.st = slate();
  for (size_t i = 0; i + 1 < p.size(); i++) {
    const float a = p[i].x, b = p[i + 1].x, ya = y + p[i].y, yb = y + p[i + 1].y;
    const vec3 A{x0 + a, ya, z1 - a}, B{x1 - a, ya, z1 - a}, C{x1 - a, ya, z0 + a}, D{x0 + a, ya, z0 + a}, A_{x0 + b, yb, z1 - b}, B_{x1 - b, yb, z1 - b}, C_{x1 - b, yb, z0 + b}, D_{x0 + b, yb, z0 + b};
    m.quad(A, B, B_, A_), m.quad(B, C, C_, B_), m.quad(C, D, D_, C_), m.quad(D, A, A_, D_);
  }
  const float e = p.back().x, Y = y + p.back().y;
  m.st = lead();
  box({x0 + e - .25f, Y - .2f, z0 + e - .25f}, {x1 - e + .25f, Y + .3f, z1 - e + .25f}, 4);
  if (rail && nr) {
    const vec2 c[4] = {{x0 + e, z1 - e}, {x1 - e, z1 - e}, {x1 - e, z0 + e}, {x0 + e, z0 + e}};
    for (int i = 0; i < 4; i++) m.cyl({c[i].x, Y + .3f, c[i].y}, {c[i].x, Y + 1.5f, c[i].y}, .22f, .06f, 6, false), m.ball({c[i].x, Y + 1.3f, c[i].y}, {.3f, .36f, .3f}, 6, 5);
  }
}
// The roof of a wing between its neighbours: two slopes and a ridge.
void invalides_ridge(float x0, float z0, float x1, float z1, float y, float rise, bool alongX) {
  const float o = .35f;
  m.st = slate();
  if (alongX) gable(x0, z0 - o, x1, z1 + o, y, rise, true, slate()); else gable(x0 - o, z0, x1 + o, z1, y, rise, false, slate());
  if (!nr) return;
  m.st = lead();
  const float cx = (x0 + x1) * .5f, cz = (z0 + z1) * .5f;
  if (alongX) box({x0, y + rise - .15f, cz - .18f}, {x1, y + rise + .1f, cz + .18f}, 4 | 1 | 2); else box({cx - .18f, y + rise - .15f, z0}, {cx + .18f, y + rise + .1f, z1}, 4 | 16 | 32);
}
// The mouldings that run along the fronts of the great block: storeys and cornice. From a to b, left to right from outside.
void invalides_bands(const std::vector<vec2> &p, float foot, bool ring, bool court) {
  const float B = INV_B;
  m.st = invalides_trim();
  if (nr) {
    mould(p, {{0, foot}, {.22f, foot}, {.22f, B + (court ? .5f : .9f)}, {0, B + (court ? .62f : 1.05f)}}, ring);
    if (!court) mould(p, {{0, B + 6.1f}, {.16f, B + 6.15f}, {.16f, B + 6.45f}, {.26f, B + 6.5f}, {.26f, B + 6.65f}, {0, B + 6.68f}}, ring), mould(p, {{0, B + 11.45f}, {.14f, B + 11.5f}, {.14f, B + 11.75f}, {0, B + 11.78f}}, ring);
    else mould(p, {{0, B + 7.05f}, {.14f, B + 7.1f}, {.14f, B + 7.5f}, {.38f, B + 7.62f}, {.38f, B + 7.85f}, {0, B + 7.88f}}, ring);
    mould(p, {{0, B + 15.1f}, {.12f, B + 15.15f}, {.12f, B + 15.5f}, {.30f, B + 15.6f}, {.65f, B + 15.95f}, {.70f, B + 16.35f}, {.85f, INV_YC - .06f}, {.85f, INV_YC}, {-.4f, INV_YC + .05f}}, ring);
  } else {
    if (court) mould(p, {{.25f, B + 7.2f}, {.25f, B + 7.85f}, {0, B + 7.9f}}, ring);
    else mould(p, {{.2f, B + 6.1f}, {.2f, B + 6.7f}, {0, B + 6.75f}}, ring);
    mould(p, {{0, B + 15.4f}, {.8f, INV_YC - .4f}, {.8f, INV_YC}, {-.4f, INV_YC + .05f}}, ring);
  }
}
// One stretch of the two storeys of arches round the great court, from a to b, left to right as seen from the court, n arches; galleries behind them, the lower one to walk in. thick: of the
// piers; ends: 1 close the gallery at a, 2 at b; gate: the middle arch leads on through the building. Its solids come with it, but for the wall behind the gallery.
void invalides_arcade(vec2 a, vec2 b, int n, float thick, float back, int ends, bool gate, int id) {
  const vec2 d = b - a;
  const float L = len(d), P = L / n, B = INV_B, w = gate ? 3.6f : std::min(2.9f, P - 1.1f), sp = B + (gate ? 4.7f : 5.0f), sp2 = B + 12.3f, foot = -2.2f, F2 = B + 7.88f, turn = atan2f(d.y, d.x), w2 = std::min(w, 2.9f);
  const Finish wall = invalides_stone(), trim = invalides_trim(), shade = invalides_shade();
  Turned t(*this, {a.x, 0, a.y}, turn);
  m.st = wall;
  if (!nr) {
    m.quad({0, foot, 0}, {L, foot, 0}, {L, B + 15.4f, 0}, {0, B + 15.4f, 0});
    for (int i = 0; i < n; i++)
      for (int e = 0; e < 2; e++) {
        const float c = (i + .5f) * P, y0 = e ? F2 + .6f : B - .2f, s_ = e ? sp2 : sp, W = (e ? w2 : w) * .5f;
        m.st = carved(e ? 0x81765f : 0x6f6552, .012f);
        sheet({{c - W, y0, .15f}, {c + W, y0, .15f}, {c + W, s_, .15f}, {c + W * .6f, s_ + W * .8f, .15f}, {c - W * .6f, s_ + W * .8f, .15f}, {c - W, s_, .15f}});
      }
    return;
  }
  pierced(0, L, foot, B + 7.1f, 0, n, w, foot, sp), pierced(0, L, B + 7.1f, B + 15.4f, 0, n, w2, F2, sp2);
  m.st = shade;
  {
    Turned r(*this, {0, 0, 0}, PI);
    pierced(-L, 0, foot, B + 7.0f, thick, n, w, foot, sp);
  }
  for (int i = 0; i < n; i++) {
    const float c = (i + .5f) * P;
    m.st = wall, reveal(c, w, foot, sp, -thick, 0), reveal(c, w2, F2, sp2, -thick, 0);
    m.st = trim;
    for (float e : {-1.f, 1.f}) {
      const float x = c + e * (w * .5f + (P - w) * .25f), h = (P - w) * .25f + .06f;
      box({x - h, sp - .32f, -.02f}, {x + h, sp, .14f}, 16);
      const float x2 = c + e * (w2 * .5f + (P - w2) * .25f), h2 = (P - w2) * .25f + .06f;
      box({x2 - h2, sp2 - .28f, -.02f}, {x2 + h2, sp2, .13f}, 16);
    }
    box({c - .22f, sp + w * .5f - .05f, 0}, {c + .22f, sp + w * .5f + .55f, .20f}, 16), box({c - .2f, sp2 + w2 * .5f - .05f, 0}, {c + .2f, sp2 + w2 * .5f + .5f, .18f}, 16);
    box({c - w2 * .5f, F2 + .86f, -.45f}, {c + w2 * .5f, F2 + 1.02f, -.15f}, 1 | 2 | 16), box({c - w2 * .5f, F2, -.42f}, {c + w2 * .5f, F2 + .14f, -.18f}, 1 | 2 | 4 | 16);  // the rail of the upper gallery
    for (int j = 0; j < 7; j++) { const float x = c + (j - 3) * w2 / 7; m.quad({x - .09f, F2 + .14f, -.22f}, {x + .09f, F2 + .14f, -.22f}, {x + .09f, F2 + .86f, -.22f}, {x - .09f, F2 + .86f, -.22f}); }
  }
  for (int i = 0; i <= n; i++) {
    const float l = i ? i * P - (P - w) * .5f : 0, r = i < n ? i * P + (P - w) * .5f : L, x = (l + r) * .5f;
    const vec2 c = a + d * (x / L) + vec2{d.y, -d.x} * (thick * .5f / L);
    solidTurned({c.x, 0, c.y}, (r - l) * .5f, thick * .5f, turn, foot, INV_YC);
  }
  // the galleries: back walls with doors and windows, ceilings, and a wall across where they end
  const float z = -back;
  m.st = shade;
  if (gate) pierced(0, L, foot, B + 7.0f, z, 1, w, foot, sp); else m.quad({0, foot, z}, {L, foot, z}, {L, B + 7.0f, z}, {0, B + 7.0f, z});
  m.quad({0, B + 7.8f, z}, {L, B + 7.8f, z}, {L, B + 15.0f, z}, {0, B + 15.0f, z});
  for (float y : {B + 7.0f, B + 15.0f}) m.quad({0, y, z}, {L, y, z}, {L, y, -thick}, {0, y, -thick});
  for (int e = 0; e < 2; e++) {
    if (!(ends & (e + 1))) continue;
    const float x = e ? L - .02f : .02f;
    for (vec2 y : {vec2{foot, B + 7.0f}, vec2{B + 7.8f, B + 15.0f}})
      if (e) m.quad({x, y.x, z}, {x, y.x, -thick}, {x, y.y, -thick}, {x, y.y, z}); else m.quad({x, y.x, -thick}, {x, y.x, z}, {x, y.y, z}, {x, y.y, -thick});
  }
  for (int i = 0; i < n; i++) {
    const float c = (i + .5f) * P;
    if (!gate) {
      m.st = i % 3 == 1 ? wood(0x3f3226) : dark(0x262a2c);
      const float g_ = -.9f, h = i % 3 == 1 ? 3.3f : 2.3f, s_ = i % 3 == 1 ? g_ : g_ + 1.3f;
      sheet({{c - .75f, s_, z + .04f}, {c + .75f, s_, z + .04f}, {c + .75f, s_ + h, z + .04f}, {c - .75f, s_ + h, z + .04f}});
    }
    invalides_pane(c, F2 + 1.2f, 1.4f, 3.0f, z + .04f, false, id + i * 7);
  }
}
void invalides_urn(vec3 p, float h) {  // a stone vase with a flame, on the posts of gates
  m.st = invalides_trim();
  if (nr) lathe(p, {{h * .24f, 0}, {h * .24f, h * .08f}, {h * .10f, h * .14f}, {h * .12f, h * .22f}, {h * .32f, h * .42f}, {h * .34f, h * .56f}, {h * .26f, h * .60f}, {h * .20f, h * .68f}, {h * .15f, h * .84f}, {h * .02f, h}}, 14);
  else m.cyl(p, p + vec3{0, h, 0}, h * .28f, h * .12f, 4, false);
}
void invalides_cannon(vec3 p, float turn) {  // an old gun of bronze on its carriage; the barrel points along +z of Turned turn
  Turned t(*this, p, turn);
  m.st = bronze(0x6b8a74);
  if (!nr) { m.cyl({0, .9f, -1}, {0, 1.2f, 1.7f}, .28f, .22f, 5, false), box({-.6f, 0, -1.2f}, {.6f, .8f, .5f}, 4); return; }
  m.cyl({0, .92f, -1.15f}, {0, 1.05f, -.2f}, .25f, .22f, 10, false), m.cyl({0, 1.05f, -.2f}, {0, 1.26f, 1.75f}, .20f, .15f, 10, false), m.cyl({0, 1.24f, 1.62f}, {0, 1.27f, 1.86f}, .21f, .19f, 10), m.ball({0, .90f, -1.25f}, {.20f, .20f, .2f}, 8, 6);
  m.cyl({-.42f, 1.06f, .1f}, {.42f, 1.06f, .1f}, .08f, .08f, 6);
  m.st = S(0x47523f, M_WOOD, .7f);
  for (float e : {-1.f, 1.f}) {
    box({e * .36f - .06f, .35f, -.5f}, {e * .36f + .06f, .98f, .55f}), box({e * .36f - .06f, .12f, -1.7f}, {e * .36f + .06f, .55f, -.45f});
    m.cyl({e * .52f, .55f, .1f}, {e * .62f, .55f, .1f}, .55f, .55f, 12);
  }
}
// A low wall along a line on sloping ground, h high; rail: iron bars on it.
void invalides_wall(vec2 a, vec2 b, float h, bool rail, float thick = .5f) {
  const vec2 d = b - a;
  const float L0 = len(d);
  if (L0 < .5f) return;
  const int n = std::max(1, (int)roundf(L0 / (nr ? 8 : 24)));
  const float turn = atan2f(d.y, d.x), L = L0 / n;
  for (int i = 0; i < n; i++) {
    const vec2 p = a + d * ((float)i / n), q = a + d * ((i + 1.f) / n), c = (p + q) * .5f;
    const float ya = ground(p.x, p.y), yb = ground(q.x, q.y), y = std::max(ya, yb) + h, lo = std::min(ya, yb) - .5f;
    Turned t(*this, {p.x, 0, p.y}, turn);
    m.st = stone(0xc0b5a0, .4f, .008f);
    box({0, lo, -thick * .5f}, {L, y, thick * .5f}, 4);
    if (nr) m.st = invalides_trim(), box({0, y, -thick * .5f - .08f}, {L, y + .16f, thick * .5f + .08f});
    if (rail) {
      m.st = S(0x20282a, M_METAL, .5f, 0, .4f);
      if (nr) box({-.08f, y + .16f, -.08f}, {.08f, y + 2.5f, .08f}, 4), m.cyl({0, y + 2.5f, 0}, {0, y + 2.85f, 0}, .10f, .01f, 4, false), box({0, y + 2.0f, -.03f}, {L, y + 2.07f, .03f});
      m.st = S(0x20282a, M_FENCE, .5f, 0, 1);
      m.quadUV({0, y + .1f, 0}, {L, y + .1f, 0}, {L, y + 2.3f, 0}, {0, y + 2.3f, 0}, {0, 0, L * .75f, .84f}), m.quadUV({L, y + .1f, -.012f}, {0, y + .1f, -.012f}, {0, y + 2.3f, -.012f}, {L, y + 2.3f, -.012f}, {L * .75f, 0, 0, .84f});
    }
    solidTurned({c.x, 0, c.y}, L * .5f, thick * .5f, turn, lo, y + (rail ? 2.3f : .16f), SF_CONCRETE, rail);
  }
}
// A simple wing with painted windows, for the buildings round the back: outline, eaves, slates.
void invalides_wing(float x0, float z0, float x1, float z1, float H, float rise, int floors, int id, int skip = 0) {  // skip: walls that nobody sees, as for box()
  const float lo = std::min(std::min(ground(x0, z0), ground(x1, z0)), std::min(ground(x0, z1), ground(x1, z1))) - .8f, y0 = lo + .8f;
  const vec3 col = rgb(0xc9bea8);
  auto side = [&](vec2 a, vec2 b, int k_) {
    windows({a.x, 0, a.y}, {b.x, 0, b.y}, y0, H, floors, 3.4f, col, id + k_, HS_STONE);
    m.st = invalides_stone(), m.quad({a.x, lo, a.y}, {b.x, lo, b.y}, {b.x, y0, b.y}, {a.x, y0, a.y});
  };
  if (!(skip & 32)) side({x0, z1}, {x1, z1}, 0);
  if (!(skip & 16)) side({x1, z0}, {x0, z0}, 1);
  if (!(skip & 2)) side({x1, z1}, {x1, z0}, 2);
  if (!(skip & 1)) side({x0, z0}, {x0, z1}, 3);
  m.st = invalides_trim();
  const auto ring = Site::box(x0, z0, x1, z1);
  mould(ring, {{0, H - .5f}, {.5f, H - .15f}, {.5f, H}, {-.3f, H + .02f}});
  m.st = slate();
  const float run = std::min(x1 - x0, z1 - z0) * .5f + .3f;
  hip(x0 - .3f, z0 - .3f, x1 + .3f, z1 + .3f, H, run, rise, lead());
  solid({x0, lo, z0}, {x1, H, z1});
}

// ---- part 0: the church of the dome, by Hardouin-Mansart, and its forecourt to the south ----
void invalides_dome(vec3 D) {  // the drum, the gilded dome, the lantern and the spire over the middle D
  const Finish wall = invalides_stone(), trim = invalides_trim(), pane = dark(nr ? 0x1b2024 : 0x2a2e32);
  const Finish gilt = S(vec3{.93f, .69f, .26f}, M_METAL, .34f, .035f, .85f), skin = S(vec3{.40f, .35f, .24f}, M_METAL, .62f, .03f, .35f);
  const int N = nr ? 40 : 18;
  const float Y0 = 28.4f, Y1 = 33.6f, HC = 11.0f, Y2 = Y1 + HC, Y3 = Y2 + 2.3f, Y4 = 55.6f, YD = 57.0f, HD = 25.0f, RD = 13.1f, RL = 3.3f;  // roof of the church, foot of the columns, their top, the gallery, top of the attic, foot of the dome and its height
  auto out = [](float a) { return a - PI / 2; };
  m.st = wall, lathe(D, {{15.6f, Y0 - 1}, {15.6f, Y1 - .8f}}, N);
  m.st = trim, lathe(D, {{15.6f, Y1 - .8f}, {16.1f, Y1 - .5f}, {16.1f, Y1}, {12.8f, Y1 + .02f}}, N);
  m.st = wall, lathe(D, {{12.9f, Y1}, {12.9f, Y2}}, N);
  m.st = trim;
  if (nr) lathe(D, {{12.9f, Y2}, {13.3f, Y2 + .02f}, {13.3f, Y2 + .9f}, {13.4f, Y2 + 1.4f}, {14.1f, Y2 + 1.8f}, {14.15f, Y3}, {12.6f, Y3 + .02f}}, N);
  else lathe(D, {{12.9f, Y2}, {13.4f, Y2 + .3f}, {14.1f, Y3 - .4f}, {14.1f, Y3}, {12.6f, Y3 + .02f}}, N);
  m.st = wall, lathe(D, {{12.75f, Y3}, {12.75f, Y4 - .7f}}, N);
  m.st = trim, lathe(D, nr ? std::vector<vec2>{{12.75f, Y4 - .7f}, {13.1f, Y4 - .5f}, {13.2f, Y4 - .2f}, {14.0f, Y4 + .1f}, {14.05f, Y4 + .6f}, {13.5f, Y4 + .65f}, {13.5f, YD - .1f}, {RD, YD}} : std::vector<vec2>{{12.75f, Y4 - .7f}, {14.0f, Y4 + .1f}, {14.0f, Y4 + .6f}, {13.4f, YD}, {RD - .1f, YD + .02f}}, N);
  for (int i = 0; i < 12; i++) {
    const float a = PI / 2 + TAU * i / 12, b = a + TAU / 24;  // a: the piers, one of them on the axis; b: the windows between them
    const bool big = i % 3 != 0;                             // eight of the twelve are buttresses with two columns more
    {
      Turned t(*this, {D.x + cosf(b) * 12.82f, 0, D.z + sinf(b) * 12.82f}, out(b));
      m.st = trim;
      if (nr) {
        invalides_hole(Y1 + 1.6f, 2.1f, 7.6f, .34f, .24f, pane), invalides_hole(Y3 + 1.5f, 2.0f, 5.2f, .32f, .26f, pane);
        m.st = trim, box({-1.5f, Y1 + 9.7f, 0}, {1.5f, Y1 + 10.0f, .5f}, 16), box({-.35f, Y1 + 9.0f, .1f}, {.35f, Y1 + 10.0f, .45f}, 16);
      } else {
        m.st = pane, sheet({{-1.1f, Y1 + 1.6f, .15f}, {1.1f, Y1 + 1.6f, .15f}, {1.1f, Y1 + 8.6f, .15f}, {0, Y1 + 9.4f, .15f}, {-1.1f, Y1 + 8.6f, .15f}});
        sheet({{-1.0f, Y3 + 1.6f, .15f}, {1.0f, Y3 + 1.6f, .15f}, {1.0f, Y3 + 5.8f, .15f}, {0, Y3 + 6.6f, .15f}, {-1.0f, Y3 + 5.8f, .15f}});
      }
    }
    Turned t(*this, {D.x, 0, D.z}, out(a));
    const float w = big ? 1.95f : 1.7f, R = big ? 15.2f : 14.9f;
    m.st = wall, box({-w + .25f, Y1, 12.4f}, {w - .25f, Y2, R - .75f}, 4 | 8 | 16);
    m.st = trim;
    box({-w, Y2, 12.4f}, {w, Y2 + 1.35f, R + .6f}, 8 | 16);
    if (nr) box({-w - .35f, Y2 + 1.35f, 12.4f}, {w + .35f, Y2 + 1.8f, R + .95f}, 8 | 16), box({-w - .6f, Y2 + 1.8f, 12.4f}, {w + .6f, Y3 + .03f, R + 1.25f}, 16);
    else box({-w - .5f, Y2 + 1.35f, 12.4f}, {w + .5f, Y3 + .03f, R + 1.1f}, 16);
    for (float e : {-1.f, 1.f}) {
      auto col = [&](vec3 p, float r) {
        if (!nr) { m.cyl(p, p + vec3{0, HC, 0}, r * 1.1f, r, 5, false); return; }
        lathe(p, {{r * 1.35f, 0}, {r * 1.32f, r * .5f}, {r, r * .8f}, {r * .86f, HC - r * 2.6f}, {r * 1.4f, HC - r * .4f}}, 7);
        box({p.x - r * 1.42f, p.y + HC - r * .42f, p.z - r * 1.42f}, {p.x + r * 1.42f, p.y + HC, p.z + r * 1.42f}, 8);
      };
      col({e * 1.08f, Y1, R}, .58f);
      if (big && nr) col({e * 2.05f, Y1, 13.75f}, .52f);
    }
    // the attic: a scroll leans against it over every pier, with a stone torch on top
    const float s_ = big ? 1.0f : .85f, z0 = big ? 15.2f : 14.8f;
    m.st = wall;
    const std::vector<vec2> q = nr ? std::vector<vec2>{{z0, Y3}, {z0 - .1f, Y3 + 1.4f}, {13.9f, Y3 + 3.2f}, {13.45f, Y3 + 5.6f}, {13.75f, Y4 - .3f}} : std::vector<vec2>{{z0, Y3}, {13.8f, Y3 + 3.6f}, {13.6f, Y4 - .3f}};
    for (size_t j = 0; j + 1 < q.size(); j++) {
      m.quad({-s_, q[j].y, q[j].x}, {s_, q[j].y, q[j].x}, {s_, q[j + 1].y, q[j + 1].x}, {-s_, q[j + 1].y, q[j + 1].x});
      m.quad({s_, q[j].y, q[j].x}, {s_, q[j].y, 12.4f}, {s_, q[j + 1].y, 12.4f}, {s_, q[j + 1].y, q[j + 1].x}), m.quad({-s_, q[j].y, 12.4f}, {-s_, q[j].y, q[j].x}, {-s_, q[j + 1].y, q[j + 1].x}, {-s_, q[j + 1].y, 12.4f});
    }
    m.st = trim;
    box({-s_ - .2f, Y4 - .3f, 12.6f}, {s_ + .2f, Y4 + .62f, 14.35f}, 16);
    if (nr) lathe({0, Y4 + .6f, 13.75f}, {{.42f, 0}, {.2f, .5f}, {.5f, 1.4f}, {.3f, 1.9f}, {.05f, 2.9f}}, 6);
    else box({-.4f, Y4 + .6f, 13.35f}, {.4f, Y4 + 2.8f, 14.15f}, 4 | 8 | 16);
  }
  // the dome: lead, almost hidden under twelve gilded ribs and the gilded trophies between them
  auto B = bowl(RD, HD, nr ? 14 : 8, RL, .74f);
  for (vec2 &q : B) q.y += YD;
  m.st = skin, lathe(D, B, N);
  m.st = gilt;
  ribs(D, nr ? B : std::vector<vec2>{B[0], B[2], B[4], B[6], B[8]}, 12, nr ? 1.9f : 2.1f, nr ? .20f : .30f, PI / 2);
  if (nr) ribs(D, B, 12, .9f, .42f, PI / 2);
  auto on = [&](float a, float t, float o) {  // a point on the shell: t from its foot 0 to the lantern 1
    const float f = clampf(t, 0, 1) * (B.size() - 1);
    const int i = std::min((int)f, (int)B.size() - 2);
    const vec2 q = B[i] + (B[i + 1] - B[i]) * (f - i), g_ = norm(vec2{B[i + 1].y - B[i].y, B[i].x - B[i + 1].x});
    return vec3{D.x + cosf(a) * (q.x + g_.x * o), q.y + g_.y * o, D.z + sinf(a) * (q.x + g_.x * o)};
  };
  auto wide = [&](float t) { return B[std::min((int)(clampf(t, 0, 1) * (B.size() - 1) + .5f), (int)B.size() - 1)].x; };
  auto patch = [&](float a, std::vector<vec2> p, float o) {  // a flat ornament on it: outline (metres to the right, t), counter-clockwise from outside
    std::vector<vec3> v;
    vec3 c{0, 0, 0};
    for (vec2 q : p) v.push_back(on(a - q.x / wide(q.y), q.y, o)), c = c + v.back();
    c = c * (1.f / v.size());
    const vec3 n = norm(c - vec3{D.x, c.y - 4, D.z});
    c = c + n * (o * .45f);
    for (size_t i = 0; i < v.size(); i++) sheet({v[i], v[(i + 1) % v.size()], c});
  };
  for (int i = 0; i < 12; i++) {
    const float a = PI / 2 + TAU * (i + .5f) / 12;
    if (!nr) { patch(a, {{-1.7f, .07f}, {1.7f, .07f}, {1.5f, .45f}, {.8f, .84f}, {-.8f, .84f}, {-1.5f, .45f}}, .25f); continue; }
    patch(a, {{-1.5f, .035f}, {1.5f, .035f}, {1.7f, .06f}, {1.2f, .085f}, {-1.2f, .085f}, {-1.7f, .06f}}, .30f);              // the foot of the trophy
    for (float e : {-1.f, 1.f}) {
      auto M = [&](std::vector<vec2> p) { for (vec2 &q : p) q.x *= e; if (e < 0) std::reverse(p.begin(), p.end()); patch(a, p, .22f); };
      M({{.25f, .09f}, {1.9f, .20f}, {2.15f, .30f}, {1.6f, .27f}, {.9f, .19f}});                                              // flags, lances, wreaths
      M({{.4f, .24f}, {1.25f, .33f}, {1.75f, .46f}, {1.15f, .42f}, {.45f, .33f}});
      M({{.3f, .42f}, {.95f, .50f}, {1.25f, .60f}, {.8f, .58f}, {.3f, .50f}});
      M({{1.75f, .08f}, {2.35f, .06f}, {2.25f, .16f}, {1.85f, .15f}});
    }
    patch(a, {{-.75f, .10f}, {.75f, .10f}, {.95f, .17f}, {.7f, .235f}, {0, .255f}, {-.7f, .235f}, {-.95f, .17f}}, .34f);         // a shield
    patch(a, {{-.28f, .25f}, {.28f, .25f}, {.28f, .30f}, {-.28f, .30f}}, .26f);
    patch(a, {{-.55f, .29f}, {.55f, .29f}, {.8f, .37f}, {.5f, .42f}, {-.5f, .42f}, {-.8f, .37f}}, .36f);                       // a breastplate
    patch(a, {{-.35f, .43f}, {.35f, .43f}, {.48f, .49f}, {0, .53f}, {-.48f, .49f}}, .36f);                                       // a helmet
    patch(a, {{-.14f, .53f}, {.14f, .53f}, {.14f, .70f}, {-.14f, .70f}}, .22f), patch(a, {{-.75f, .64f}, {.75f, .64f}, {.6f, .74f}, {0, .78f}, {-.6f, .74f}}, .24f), patch(a, {{-.35f, .80f}, {.35f, .80f}, {.3f, .92f}, {-.3f, .92f}}, .2f);
    const vec3 w = on(a, .115f, .5f);
    m.ball(w + vec3{0, .1f, 0}, {.34f, .42f, .34f}, 6, 5);
  }
  // the lantern: a railing, four open arches between twelve little columns, and the spire
  const float YL = YD + HD;
  m.st = gilt, lathe(D, {{RL, YL - .35f}, {RL + .75f, YL}, {RL + .75f, YL + .45f}, {2.4f, YL + .5f}}, nr ? 24 : 12);
  if (nr) lathe(D, {{RL + .62f, YL + 1.35f}, {RL + .72f, YL + 1.35f}, {RL + .72f, YL + 1.5f}, {RL + .62f, YL + 1.5f}}, 24);
  if (nr) for (int i = 0; i < 24; i++) { const float a = TAU * i / 24; const vec3 p{D.x + cosf(a) * (RL + .67f), YL + .45f, D.z + sinf(a) * (RL + .67f)}; m.cyl(p, p + vec3{0, .9f, 0}, .05f, .05f, 4, false); }
  const float HL = 7.4f;
  m.st = pane, lathe(D, {{1.35f, YL + .4f}, {1.35f, YL + HL}}, nr ? 12 : 6);
  m.st = S(vec3{.80f, .64f, .34f}, M_METAL, .5f, .035f, .5f);
  for (int i = 0; i < 4; i++) {
    const float a = TAU * (i + .5f) / 4;
    Turned t(*this, {D.x, 0, D.z}, out(a));
    box({-.75f, YL + .4f, 1.0f}, {.75f, YL + HL, 2.2f}, 4 | 8 | 16);
    if (nr) for (float x : {-.62f, 0.f, .62f}) lathe({x, YL + .45f, 2.45f - fabsf(x) * .25f}, {{.24f, 0}, {.18f, .3f}, {.15f, HL - .7f}, {.26f, HL - .1f}}, 7);
  }
  for (int i = 0; i < 4; i++) {
    const float a = TAU * i / 4;
    Turned t(*this, {D.x, 0, D.z}, out(a));
    if (nr) invalides_ring({0, YL + HL - 1.35f, 1.55f}, .95f, .5f, .2f, 8);
    box({-1.3f, YL + HL - .45f, 1.0f}, {1.3f, YL + HL, 1.75f}, 8 | 16);
  }
  m.st = gilt;
  lathe(D, {{2.0f, YL + HL}, {2.75f, YL + HL + .15f}, {2.85f, YL + HL + .6f}, {2.3f, YL + HL + .7f}, {2.1f, YL + HL + 1.3f}, {1.75f, YL + HL + 1.4f}}, nr ? 20 : 10);
  if (nr) for (int i = 0; i < 4; i++) { const float a = TAU * (i + .5f) / 4; lathe({D.x + cosf(a) * 2.35f, YL + HL + .6f, D.z + sinf(a) * 2.35f}, {{.32f, 0}, {.20f, .9f}, {.27f, 1.45f}, {.10f, 1.65f}, {.14f, 1.8f}, {.02f, 2.0f}}, 5); }
  const float YS = YL + HL + 1.4f;
  lathe(D, {{1.75f, YS}, {1.35f, YS + .5f}, {1.05f, YS + 1.6f}, {.75f, YS + 4.6f}, {.42f, YS + 8.6f}, {.16f, YS + 12.0f}}, nr ? 12 : 6);
  if (nr) for (float y : {2.6f, 5.4f, 8.2f}) lathe(D, {{lerp(1.05f, .30f, (y - 1.6f) / 9), YS + y - .16f}, {lerp(1.22f, .48f, (y - 1.6f) / 9), YS + y}, {lerp(1.02f, .28f, (y - 1.6f) / 9), YS + y + .18f}}, 12);
  m.ball({D.x, YS + 12.35f, D.z}, {.42f, .42f, .42f}, nr ? 10 : 6, nr ? 8 : 4);
  const float Y = YS + 12.7f;
  box({D.x - .08f, Y, D.z - .08f}, {D.x + .08f, Y + 2.6f, D.z + .08f}, 4), box({D.x - .7f, Y + 1.55f, D.z - .08f}, {D.x + .7f, Y + 1.72f, D.z + .08f});
}
void invalides_domechurch() {
  const Finish wall = invalides_stone(), trim = invalides_trim(), shade = invalides_shade(), relief = carved(0xc6bba6, .021f);
  const float foot = -1.6f, F = 1.4f, C1 = 12.8f, E1 = 14.9f, C2 = 25.8f, E2 = 28.4f, TOP = 29.7f;  // floor; heads of the lower columns, their cornice; the upper ones, theirs; the parapet
  const float X0 = 28, X1 = 20.8f, X2 = 12.8f, S0 = 24.7f, S1 = 26.3f, S2 = 27.8f, ZN = 30.5f;
  const std::vector<vec2> Q{{-X0, ZN}, {X0, ZN}, {X0, -S0}, {X1, -S0}, {X1, -S1}, {X2, -S1}, {X2, -S2}, {-X2, -S2}, {-X2, -S1}, {-X1, -S1}, {-X1, -S0}, {-X0, -S0}};
  m.st = wall, prism(Q, foot, E2, false);
  m.st = trim;
  mould(Q, {{0, foot}, {.45f, foot}, {.45f, F - .25f}, {.3f, F}, {0, F + .02f}});
  if (nr) mould(Q, {{0, C1}, {.12f, C1 + .02f}, {.12f, C1 + .7f}, {.2f, C1 + .75f}, {.2f, C1 + 1.35f}, {.75f, C1 + 1.6f}, {.8f, E1 - .1f}, {.85f, E1}, {0, E1 + .06f}}), mould(Q, {{0, C2}, {.14f, C2 + .02f}, {.14f, C2 + .9f}, {.22f, C2 + .95f}, {.22f, C2 + 1.6f}, {.85f, C2 + 1.95f}, {.9f, E2 - .12f}, {1.0f, E2}, {0, E2 + .06f}});
  else mould(Q, {{0, C1}, {.2f, C1 + .3f}, {.85f, E1 - .3f}, {.85f, E1}, {0, E1 + .05f}}), mould(Q, {{0, C2}, {.25f, C2 + .4f}, {1.0f, E2 - .4f}, {1.0f, E2}, {0, E2 + .05f}});
  if (nr) mould(Q, {{0, E1 + .05f}, {.12f, E1 + .05f}, {.12f, E1 + .55f}, {0, E1 + .6f}});
  prism(Q, E2, TOP - .3f, false), mould(Q, {{0, TOP - .3f}, {.16f, TOP - .25f}, {.16f, TOP}, {-.6f, TOP}, {-.6f, E2}});
  invalides_crown(-X0 + .6f, -S0 + .6f, X0 - .6f, ZN - .6f, TOP - .8f, {{0, 0}, {12.0f, 4.6f}});
  solid({-X0, foot, -S0}, {X0, 30, ZN}), solid({-X1, foot, -S1}, {X1, 30, -S0}), solid({-X2, foot, -S2}, {X2, 30, -S1});

  auto pil = [&](float x, float z, float y, float h, float w = 1.35f) { m.st = trim; pilaster({x, y, z}, w, h, nr ? .22f : .3f); };
  auto win = [&](float x, float z, float y, float w, float h, bool cap) {
    Turned t(*this, {x, 0, z});
    invalides_pane(0, y, w, h, nr ? .04f : .16f, true, (int)(x * 7 + y * 3) & 255);
    if (!nr) return;
    m.st = trim, invalides_frame(0, {y, h, w, true}, 0, false);
    if (cap) pediment(-w * .5f - .75f, w * .5f + .75f, y + h + .75f, .95f, 0, .5f, .22f);
  };
  { // the front, to the south
    Turned t(*this, {0, 0, 0}, PI);
    for (float e : {-1.f, 1.f}) {
      for (float x : {21.8f, 27.0f}) pil(e * x, S0, F, C1 - F), pil(e * x, S0, E1 + .6f, C2 - E1 - .6f, 1.2f);
      for (float x : {13.8f, 19.8f}) pil(e * x, S1, F, C1 - F), pil(e * x, S1, E1 + .6f, C2 - E1 - .6f, 1.2f);
      win(e * 24.4f, S0, 4.4f, 1.9f, 5.2f, true), win(e * 24.4f, S0, 17.4f, 1.8f, 4.8f, false);
      win(e * 16.8f, S1, 4.4f, 2.0f, 5.6f, true), win(e * 16.8f, S1, 17.4f, 1.9f, 5.2f, true);
      win(e * 8.9f, S2, 17.4f, 1.9f, 5.2f, true);
      m.st = trim;
      if (nr) {  // a king in his niche: Charlemagne on one side, Saint Louis on the other
        opening({e * 8.9f, F + 1.9f, S2}, 2.2f, 5.6f, true, shade, .3f, .2f);
        box({e * 8.9f - .9f, F, S2}, {e * 8.9f + .9f, F + 1.9f, S2 + 1.3f}, 4 | 16);
        m.st = carved(0xe0d8c8, .02f), figure({e * 8.9f, F + 1.9f, S2 + .7f}, 3.7f, 0, e < 0 ? RAISE : STAND);
      } else m.st = shade, box({e * 8.9f - 1.1f, F + 1.9f, S2}, {e * 8.9f + 1.1f, F + 7.2f, S2 + .16f}, 16);
      m.st = trim;
      for (float x : {4.3f, 6.5f, 11.5f}) {
        const vec3 p{e * x, F, S2 + 1.35f}, q{e * x, E1 + .6f, S2 + 1.3f};
        if (nr)
          for (int k_ = 0; k_ < 2; k_++) {  // plain heads below, leafy ones above
            const float r = k_ ? .62f : .72f, h = k_ ? C2 - E1 - .6f : C1 - F, c = k_ ? r * 2.1f : r * .8f;
            const vec3 o = k_ ? q : p;
            box({o.x - r * 1.35f, o.y, o.z - r * 1.35f}, {o.x + r * 1.35f, o.y + r * .3f, o.z + r * 1.35f}, 4), box({o.x - r * 1.42f, o.y + h - r * .32f, o.z - r * 1.42f}, {o.x + r * 1.42f, o.y + h, o.z + r * 1.42f}, 8);
            lathe(o, {{r * 1.3f, r * .3f}, {r * 1.28f, r * .5f}, {r, r * .75f}, {r * .98f, h * .4f}, {r * .86f, h - c}, {r * (k_ ? 1.14f : 1.0f), h - c * .62f}, {r * (k_ ? 1.02f : 1.1f), h - c * .55f}, {r * 1.4f, h - r * .3f}}, 11);
          }
        else m.cyl(p, p + vec3{0, C1 - F, 0}, .75f, .68f, 6, false), m.cyl(q, q + vec3{0, C2 - E1 - .6f, 0}, .68f, .6f, 6, false);
        solidRound({-e * x, 0, -S2 - 1.35f}, .85f, foot, 14);
      }
      box({e * 11.5f - 1.1f, foot, S2}, {e * 11.5f + 1.1f, F, S2 + 2.3f}, 4 | 16);
      for (int k_ = 0; k_ < 2; k_++) {  // the entablature steps forward over the outer column
        const float y = k_ ? C2 : C1, yt = k_ ? E2 : E1;
        box({e * 11.5f - .95f, y, S2}, {e * 11.5f + .95f, yt - .7f, S2 + 2.15f}, 8 | 16), box({e * 11.5f - 1.6f, yt - .7f, S2}, {e * 11.5f + 1.6f, yt + .04f, S2 + 2.8f}, 16);
      }
      box({e * 11.5f - .95f, E1 + .04f, S2}, {e * 11.5f + .95f, E1 + .6f, S2 + 2.1f}, 4 | 16);
    }
    m.st = trim;  // the middle with the door
    box({-7.6f, foot, S2}, {7.6f, F, S2 + 2.6f}, 4 | 16);
    for (int k_ = 0; k_ < 2; k_++) {
      const float y = k_ ? C2 : C1, yt = k_ ? E2 : E1;
      box({-7.5f, y, S2}, {7.5f, yt - .7f, S2 + 2.15f}, 8 | 16), box({-8.2f, yt - .7f, S2}, {8.2f, yt + .05f, S2 + 2.85f}, 16);
      if (nr) for (int i = 0; i < 16; i++) box({-7.3f + i * .94f, yt - 1.0f, S2 + 2.15f}, {-6.8f + i * .94f, yt - .7f, S2 + 2.5f}, 16 | 8);
    }
    box({-7.5f, E1 + .05f, S2}, {7.5f, E1 + .6f, S2 + 2.1f}, 4 | 16);
    pediment(-7.8f, 7.8f, E2 + .05f, 3.7f, S2 - 4, S2 + 2.85f, .5f);
    opening({0, F, S2}, 3.5f, 8.2f, true, S(0x33443f, M_WOOD, .55f), .55f, .32f);
    if (nr) {
      m.st = gold(.01f);
      for (float e : {-1.f, 1.f}) for (int j = 0; j < 3; j++) box({e * .86f - .62f, F + .5f + j * 1.9f, S2 + .02f}, {e * .86f + .62f, F + .58f + j * 1.9f, S2 + .12f}, 16), box({e * .86f - .62f, F + 2.0f + j * 1.9f, S2 + .02f}, {e * .86f + .62f, F + 2.08f + j * 1.9f, S2 + .12f}, 16), m.ball({e * .86f, F + 1.28f + j * 1.9f, S2 + .08f}, {.34f, .42f, .10f}, 8, 4);
      m.st = shade, box({-.05f, F, S2 + .03f}, {.05f, F + 6.4f, S2 + .10f}, 16);
      m.st = relief;  // the arms of France in the gable between two angels
      m.ball({0, E2 + 1.75f, S2 + 2.35f}, {.85f, 1.05f, .3f}, 10, 8), m.ball({0, E2 + 3.0f, S2 + 2.4f}, {.45f, .3f, .3f}, 8, 6);
      for (float e : {-1.f, 1.f}) pantheon_man({e * 1.9f, E2 + .1f, S2 + 2.45f}, 2.2f, e * -.6f, 1), pantheon_man({e * 3.9f, E2 + .1f, S2 + 2.45f}, 1.6f, e * -.6f, 3);
    }
    win(0, S2, 17.0f, 3.0f, 7.2f, false);
    m.st = trim;
    if (nr) for (float e : {-1.f, 1.f}) pantheon_man({e * 11.5f, TOP, S2 + 1.0f}, 2.9f, e * .2f, 2), box({e * 11.5f - .7f, E2 + .03f, S2 + .3f}, {e * 11.5f + .7f, TOP, S2 + 1.7f}, 4 | 16);
    solid({-7.6f, foot, -S2 - 2.6f}, {7.6f, F, -S2});
    for (float e : {-1.f, 1.f}) solid({e * 11.5f - 1.1f, foot, -S2 - 2.3f}, {e * 11.5f + 1.1f, F, -S2});
  }
  steps(-6.9f, 6.9f, -33.4f, -S2 - 2.6f, -.35f, F, 3, stone(0xc6bba7, 0, .012f));
  for (int e = 0; e < 2; e++) {  // its two sides
    Turned t(*this, {0, 0, 0}, e ? PI / 2 : -PI / 2);
    const float s_ = e ? 1.f : -1.f;  // here x runs along the wall: north is to the right on the west side
    for (int i = 0; i < 5; i++) {
      const float x = s_ * (-19.0f + i * 10.95f);
      win(x, X0, 4.4f, 2.0f, 5.6f, true), win(x, X0, 17.4f, 1.9f, 5.2f, i & 1);
      for (float d : {-1.f, 1.f}) pil(x + d * 4.4f, X0, F, C1 - F), pil(x + d * 4.4f, X0, E1 + .6f, C2 - E1 - .6f, 1.2f);
    }
  }
  invalides_dome({0, 0, 0});
  // the sanctuary that joins it to the soldiers' church
  m.st = wall, prism(Site::box(-10, ZN, 10, 44), foot, 23.5f, false);
  m.st = trim, mould(Site::box(-10, ZN, 10, 44), {{0, 22.6f}, {.6f, 23.2f}, {.6f, 23.5f}, {0, 23.55f}});
  invalides_ridge(-10, ZN - 1, 10, 44, 23.5f, 5.5f, false);
  solid({-10, foot, ZN}, {10, 23, 44});
  // the forecourt: a railing with an open gate to Place Vauban, walls along its two sides, lamps
  invalides_wall({-36, -118.2f}, {-5, -118.2f}, .75f, true, .4f), invalides_wall({5, -118.2f}, {36, -118.2f}, .75f, true, .4f);
  invalides_wall({-36, -118.2f}, {-40.5f, -112}, .75f, true, .4f), invalides_wall({40.5f, -112}, {36, -118.2f}, .75f, true, .4f);
  invalides_wall({-40.5f, -112}, {-40.0f, -28}, 1.6f, false), invalides_wall({38.9f, -28}, {39.3f, -112}, 1.6f, false);
  invalides_wall({-40.0f, -28}, {-28, -26}, 1.6f, false), invalides_wall({28, -26}, {38.9f, -28}, 1.6f, false);
  for (float e : {-1.f, 1.f}) {
    const float y = ground(e * 5, -118);
    m.st = trim;
    block({e * 5 - .7f, y - .6f, -118.9f}, {e * 5 + .7f, y + 3.6f, -117.5f}), box({e * 5 - .9f, y + 3.6f, -119.1f}, {e * 5 + .9f, y + 3.95f, -117.3f});
    invalides_urn({e * 5, y + 3.95f, -118.2f}, 1.7f);
  }
  lamp({0, 5.5f, -31.5f}, vec3{1, .78f, .48f} * 7, 24);
}

// ---- part 1: the soldiers' church, its courts, and the south side of the great court with its portal ----
void invalides_soldiers() {
  const Finish wall = invalides_stone(), trim = invalides_trim(), shade = invalides_shade(), pane = dark(nr ? 0x1b2024 : 0x2a2e32);
  const float foot = -1.6f, B = INV_B, ZC = 111.4f;
  // the church, 25 m wide and long, slates over it
  m.st = wall, prism(Site::box(-12.6f, 44, 12.6f, 103), foot, 21.4f, false);
  m.st = trim, mould(Site::box(-12.6f, 44, 12.6f, 103), {{0, 20.3f}, {.6f, 21.0f}, {.6f, 21.4f}, {-.3f, 21.45f}});
  m.st = slate(), hip(-12.95f, 43.5f, 12.95f, 107.5f, 21.4f, 12.95f, 9.0f, lead());
  for (int e = 0; e < 2; e++) {
    Turned t(*this, {0, 0, 0}, e ? PI / 2 : -PI / 2);
    for (int i = 0; i < 8; i++) {
      const float x = (e ? 1.f : -1.f) * (50 + i * 6.8f);
      invalides_pane(x, 14.2f, 2.0f, 4.6f, 12.6f + (nr ? .04f : .16f), true, i * 11);
      if (nr) m.st = trim, box({x + 2.9f, foot, 12.6f}, {x + 3.9f, 19.5f, 13.3f}, 16 | 4);
    }
  }
  solid({-12.6f, foot, 44}, {12.6f, 21, 103});
  {  // a little bell turret on its ridge
    m.st = lead(), box({-1.3f, 29.5f, 88.7f}, {1.3f, 32.6f, 91.3f}, 4), m.st = pane;
    if (nr) for (int i = 0; i < 4; i++) { Turned t(*this, {0, 0, 90}, i * PI / 2); sheet({{-.7f, 30.9f, 1.34f}, {.7f, 30.9f, 1.34f}, {.7f, 32.3f, 1.34f}, {-.7f, 32.3f, 1.34f}}); }
    m.st = slate(), hip(-1.6f, 88.4f, 1.6f, 91.6f, 32.6f, 1.6f, 4.2f, lead());
  }
  // the two ranges on either side of its courts, and the wing that closes them to the south
  for (float e : {-1.f, 1.f}) {
    const float a = std::min(e * 32.2f, e * 45.4f), b = std::max(e * 32.2f, e * 45.4f);
    invalides_wing(a, 43, b, 99.5f, 13.5f, 6.5f, 3, 11 + (int)e, 32);
  }
  // the south range: front to the court, windows to the back
  invalides_face({45.4f, 98.6f}, {-45.4f, 98.6f}, foot, B, INV_YC, nr ? 20 : 14, {{1.4f, 3.4f, 1.6f, true}, {7.4f, 3.2f, 1.5f, false}, {12.2f, 2.2f, 1.4f, false}}, 40, wall);
  invalides_bands({{45.4f, 98.6f}, {-45.4f, 98.6f}}, foot, false, false);
  for (float e : {-1.f, 1.f}) {
    const vec2 a{e < 0 ? -27.5f : 7.6f, ZC}, b{e < 0 ? -7.6f : 27.5f, ZC};
    invalides_arcade(a, b, 5, .95f, 4.6f, 3, false, e < 0 ? 3 : 90), invalides_bands({a, b}, -2.2f, false, true);
    for (int i = 0; i < 3; i++) invalides_dormer({(a.x + b.x) * .5f + (i - 1) * 7.9f, INV_YC, ZC - .1f}, 0);
    invalides_corner(e, -1);
  }
  invalides_ridge(-28, 98.6f, 28, ZC, INV_YC, INV_RISE, true);
  solid({-45.4f, foot, 98.6f}, {45.4f, INV_YC, ZC - 4.6f});
  // the portal of the church in the middle: two orders of coupled columns, over the door the bronze Napoleon in his arch, a gable with the clock
  const float X = 7.6f, Z = ZC + .75f;
  const float C1 = B + 6.9f, E1 = B + 7.95f, C2 = B + 15.2f;
  m.st = wall, prism(Site::box(-X, ZC - 6, X, Z), foot, INV_YC + .3f, false);
  solid({-X, foot, ZC - 6}, {X, INV_YC, Z});
  Turned t(*this, {0, 0, Z}, 0);
  m.st = trim;
  for (float e : {-1.f, 1.f})
    for (float x : {2.75f, 4.15f, 6.75f}) {
      const float r = .48f, z = .75f;
      if (nr) column({e * x, B + 1.4f, z}, r, C1 - B - 1.4f, false), column({e * x, E1 + .5f, z}, r * .9f, C2 - E1 - .5f); else m.cyl({e * x, B, z}, {e * x, C1, z}, r * 1.1f, r, 5, false), m.cyl({e * x, E1, z}, {e * x, C2, z}, r, r, 5, false);
    }
  for (float e : {-1.f, 1.f}) box({e < 0 ? -7.6f : 2.1f, foot, 0}, {e < 0 ? -2.1f : 7.6f, B + 1.4f, 1.45f}, 4 | 16), solid({e < 0 ? -7.6f : 2.1f, foot, Z}, {e < 0 ? -2.1f : 7.6f, B + 1.4f, Z + 1.45f}), solid({e < 0 ? -7.4f : 2.2f, foot, Z}, {e < 0 ? -2.2f : 7.4f, 8, Z + 1.2f});
  box({-X, C1, 0}, {X, E1 - .35f, 1.3f}, 8 | 16), box({-X - .3f, E1 - .35f, 0}, {X + .3f, E1 + .05f, 1.75f}, 16), box({-X, E1 + .05f, 0}, {X, E1 + .5f, 1.25f}, 4 | 16);
  box({-X, C2, 0}, {X, INV_YC - .5f, 1.3f}, 8 | 16), box({-X - .3f, INV_YC - .5f, 0}, {X + .3f, INV_YC + .02f, 1.9f}, 16);
  pediment(-X - .1f, X + .1f, INV_YC + .02f, 3.6f, -5, 1.9f, .45f);
  opening({0, foot, 0}, 3.0f, 6.4f - foot, true, wood(0x4a3527), .4f, .25f);
  opening({0, E1 + .5f, 0}, 3.0f, 5.8f, true, shade, .35f, .25f);
  for (float e : {-1.f, 1.f}) opening({e * 5.45f, B + 2.2f, 0}, 1.3f, 3.6f, true, shade, .2f, .15f), opening({e * 5.45f, E1 + 1.4f, 0}, 1.3f, 3.8f, true, pane, .2f, .15f);
  if (nr) {
    m.st = trim, box({-.75f, E1 + .5f, .1f}, {.75f, E1 + 1.3f, 1.3f}, 4 | 16);
    m.st = bronze(0x3c4a3e), figure({0, E1 + 1.3f, .7f}, 3.5f, 0, STAND), m.cyl({-.28f, E1 + 4.72f, .72f}, {.28f, E1 + 4.72f, .72f}, .20f, .20f, 6);  // his hat worn across
    m.st = trim, invalides_ring({0, INV_YC + 1.75f, 1.45f}, .85f, .22f, .12f, 16, 0, TAU);
    std::vector<vec3> f;
    for (int i = 0; i < 16; i++) f.push_back({cosf(TAU * i / 16) * .86f, INV_YC + 1.75f + sinf(TAU * i / 16) * .86f, 1.50f});
    m.st = S(0xe9e2d0, M_PLAIN, .5f, .10f), sheet(f);
    m.st = S(0x23262a, M_METAL, .5f), box({-.03f, INV_YC + 1.7f, 1.52f}, {.03f, INV_YC + 2.42f, 1.55f}, 16), box({0, INV_YC + 1.72f, 1.52f}, {.48f, INV_YC + 1.78f, 1.55f}, 16);
    m.st = carved(0xc6bba6, .021f);
    for (float e : {-1.f, 1.f}) figure({e * 2.0f, INV_YC + .1f, 1.7f}, 2.0f, e * -.5f, WINGS), figure({e * 3.9f, INV_YC + .1f, 1.7f}, 1.25f, e * -.5f, SEATED);
  } else m.st = bronze(0x3c4a3e), m.cyl({0, E1 + 1.3f, .7f}, {0, E1 + 4.8f, .7f}, .6f, .25f, 5, false);
}
// The corner of the great court: a small pavilion stands out into it, a steep roof over the whole corner. sx: west 1, east -1; sz: north 1, south -1.
void invalides_corner(float sx, float sz) {
  const Finish wall = invalides_stone(), trim = invalides_trim(), pane = dark(nr ? 0x1b2024 : 0x2a2e32);
  const float x0 = 27.5f, x1 = 32.3f, z0 = sz > 0 ? 209.7f : 116.4f, z1 = sz > 0 ? 214.5f : 111.4f, zb = sz > 0 ? 227.6f : 98.6f, foot = -2.2f, B = INV_B;
  const vec2 a{sx * x1, z0}, c{sx * x0, z0}, b{sx * x0, z1};
  const bool flip = sx * sz > 0;  // so that its two walls run from left to right as seen from the court
  const std::vector<vec2> p = flip ? std::vector<vec2>{a, c, b} : std::vector<vec2>{b, c, a};
  for (int i = 0; i < 2; i++) {
    const vec2 d = p[i + 1] - p[i];
    const float L = len(d);
    Turned t(*this, {p[i].x, 0, p[i].y}, atan2f(d.y, d.x));
    m.st = wall, m.quad({0, foot, 0}, {L, foot, 0}, {L, INV_YC, 0}, {0, INV_YC, 0});
    m.st = trim;
    if (nr) opening({L * .5f, -.9f, 0}, 1.9f, 4.4f, true, wood(0x43372b), .3f, .15f);
    else m.st = pane, sheet({{L * .5f - .95f, -.9f, .15f}, {L * .5f + .95f, -.9f, .15f}, {L * .5f + .95f, 3.2f, .15f}, {L * .5f - .95f, 3.2f, .15f}});
    invalides_pane(L * .5f, B + 9.0f, 1.7f, 4.0f, nr ? .04f : .16f, true, (int)(sx + 2 * sz) + 60 + i);
    if (nr) m.st = trim, invalides_frame(L * .5f, {9.0f, 4.0f, 1.7f, true}, B, false);
  }
  invalides_bands(p, foot, false, true);
  const float xa = std::min(sx * x0, sx * 45.4f), xb = std::max(sx * x0, sx * 45.4f), za = std::min(z0, zb), zb_ = std::max(z0, zb);
  invalides_crown(xa - .3f, za - .3f, xb + .3f, zb_ + .3f, INV_YC, {{0, 0}, {1.2f, 3.4f}, {3.0f, 7.0f}, {5.6f, 10.2f}}, true);
  if (nr) {  // over the corner prancing horses among trophies
    m.st = carved(0xcabfaa, .020f);
    const float X = sx * (x0 + 1.0f), Z = z0 + sz * 1.0f;
    box({X - 1.1f, INV_YC, Z - 1.1f}, {X + 1.1f, INV_YC + 1.0f, Z + 1.1f}, 4), figure({X, INV_YC + 1.0f, Z}, 2.6f, atan2f(-sx, -sz), RIDER);
  }
  solid({std::min(sx * x0, sx * 45.4f), foot, za}, {std::max(sx * x0, sx * 45.4f), INV_YC, zb_});
}

// ---- part 2: the two long sides of the great court ----
void invalides_sides() {
  const float ZA = 116.4f, ZB = 155.4f, ZC = 170.4f, ZD = 209.7f, foot = -2.2f;
  const Finish wall = invalides_stone(), trim = invalides_trim();
  for (float e : {-1.f, 1.f}) {
    const float X = 32.3f, XM = 31.35f, turn = e > 0 ? PI / 2 : -PI / 2;
    auto P = [&](float x, float z) { return vec2{e * x, z}; };
    auto run = [&](float x, float za, float zb, int n, float thick, float back, int ends, int id) {  // from left to right as seen from the court
      const vec2 a = P(x, e > 0 ? za : zb), b = P(x, e > 0 ? zb : za);
      invalides_arcade(a, b, n, thick, back, e > 0 ? ends : (ends & 1) << 1 | ends >> 1, false, id), invalides_bands({a, b}, foot, false, true);
    };
    run(X, ZA, ZB, 9, .95f, 4.6f, 1, 5), run(XM, ZB, ZC, 3, 1.9f, 5.55f, 0, 60), run(X, ZC, ZD, 9, .95f, 4.6f, 2, 100);
    m.st = wall;
    for (int k_ = 0; k_ < 2; k_++) {  // the middle stands out a little: its two flanks, its gable
      Turned t(*this, {0, 0, k_ ? ZC : ZB}, k_ ? 0 : PI);
      const float s_ = k_ ? e : -e, a = std::min(s_ * XM, s_ * X), b = std::max(s_ * XM, s_ * X);
      m.quad({a, foot, 0}, {b, foot, 0}, {b, INV_YC, 0}, {a, INV_YC, 0});
    }
    {
      Turned t(*this, {e * XM, 0, 162.9f}, turn);
      m.st = trim, pediment(-7.6f, 7.6f, INV_YC + .02f, 3.3f, -4, .85f, .45f);
      m.st = carved(0xcabfaa, .020f);
      if (nr) m.ball({0, INV_YC + 1.4f, .45f}, {.8f, .9f, .3f}, 10, 8), figure({-2.0f, INV_YC + .1f, .6f}, 1.9f, .5f, WINGS), figure({2.0f, INV_YC + .1f, .6f}, 1.9f, -.5f, WINGS), figure({-4.0f, INV_YC + .1f, .6f}, 1.2f, .5f, SEATED), figure({4.0f, INV_YC + .1f, .6f}, 1.2f, -.5f, SEATED);
    }
    for (int i = 0; i < 4; i++) for (float z : {ZA, ZC}) invalides_dormer({e * (X + .1f), INV_YC, z + 6.5f + i * 8.67f}, turn);
    const float a = std::min(e * X, e * 45.4f), b = std::max(e * X, e * 45.4f);
    invalides_ridge(a, ZA, b, ZB, INV_YC, INV_RISE, false), invalides_ridge(a, ZC, b, ZD, INV_YC, INV_RISE, false);
    invalides_crown(std::min(e * XM, e * 45.4f) - .3f, ZB - .3f, std::max(e * XM, e * 45.4f) + .3f, ZC + .3f, INV_YC, {{0, 0}, {1.0f, 3.4f}, {2.6f, 7.0f}, {4.6f, 9.6f}});
    const vec2 p = P(45.4f, e > 0 ? ZD : ZA), q = P(45.4f, e > 0 ? ZA : ZD);  // the back, to the small courts
    windows({p.x, 0, p.y}, {q.x, 0, q.y}, -1.2f, INV_YC, 4, 4.0f, rgb(0xc9bea8), 21, HS_STONE);
    solid({std::min(e * 36.9f, e * 45.4f), foot, ZA}, {std::max(e * 36.9f, e * 45.4f), INV_YC, ZD});
    if (nr) for (int i = 0; i < 6; i++) { const float z = 122 + i * 6.2f + (i > 2 ? 44 : 0), x = e * 29.2f; invalides_cannon({x, ground(x, z), z}, turn); solidTurned({x, 0, z}, .7f, 1.6f, turn, -2, 1.0f); }
  }
  lamp({-28, 5, 163}, vec3{1, .76f, .46f} * 6, 26), lamp({28, 5, 163}, vec3{1, .76f, .46f} * 6, 26);
}

// ---- part 3: the north side of the court, the great portal and the front next to it ----
static const std::vector<invalides_Row> &invalides_rows() {
  static const std::vector<invalides_Row> R{{1.5f, 3.9f, 1.8f, true}, {7.5f, 3.1f, 1.55f, false}, {12.4f, 2.3f, 1.45f, false}};
  return R;
}
void invalides_portal() {
  const Finish wall = invalides_stone(), trim = invalides_trim(), shade = invalides_shade(), relief = carved(0xc6bba6, .021f);
  const float B = INV_B, foot = -2.6f, ZC = 214.4f, ZN = 227.6f, ZP = 233.2f, ZI = 230.9f, XP = 9.7f, W = 3.6f, SP = B + 4.7f;
  for (float e : {-1.f, 1.f}) {
    const vec2 a{e < 0 ? -7.6f : 27.5f, ZC}, b{e < 0 ? -27.5f : 7.6f, ZC};
    invalides_arcade(a, b, 5, .95f, 4.6f, e < 0 ? 2 : 1, false, e < 0 ? 140 : 170), invalides_bands({a, b}, -2.2f, false, true);
    for (int i = 0; i < 3; i++) invalides_dormer({(a.x + b.x) * .5f + (i - 1) * 7.9f, INV_YC, ZC + .1f}, PI);
    invalides_corner(e, 1);
    // the front beside the portal, as far as the parts to the left and right take over
    const vec2 p{e < 0 ? -46.6f : XP, ZN}, q{e < 0 ? -XP : 46.6f, ZN};
    invalides_face(p, q, foot, B, INV_YC, 9, invalides_rows(), e < 0 ? 200 : 250, wall), invalides_bands({p, q}, foot, false, false);
    for (int i = 0; i < 5; i++) invalides_dormer({e * (XP + 2.05f + i * 8.2f), INV_YC, ZN - .1f}, 0);
    solid({std::min(e * XP, e * 46.6f), foot, ZC + 4.6f}, {std::max(e * XP, e * 46.6f), INV_YC, ZN});
    solid({std::min(e * W * .5f, e * XP), foot, ZC + 4.6f}, {std::max(e * W * .5f, e * XP), INV_YC, ZI});
    solid({std::min(e * 6.7f, e * XP), foot, ZI}, {std::max(e * 6.7f, e * XP), INV_YC, ZP + .5f});
  }
  solid({-W * .5f, SP + W * .5f, ZC + 4.6f}, {W * .5f, INV_YC, ZI});
  invalides_ridge(-29, ZC, -XP, ZN, INV_YC, INV_RISE, true), invalides_ridge(XP, ZC, 29, ZN, INV_YC, INV_RISE, true);
  // the middle of the court side, with the way through
  invalides_arcade({7.6f, ZC - .85f}, {-7.6f, ZC - .85f}, 3, 1.8f, 5.45f, 0, true, 190), invalides_bands({{7.6f, ZC - .85f}, {-7.6f, ZC - .85f}}, -2.2f, false, true);
  m.st = wall;
  m.quad({7.6f, foot, ZC}, {7.6f, foot, ZC - .85f}, {7.6f, INV_YC, ZC - .85f}, {7.6f, INV_YC, ZC}), m.quad({-7.6f, foot, ZC - .85f}, {-7.6f, foot, ZC}, {-7.6f, INV_YC, ZC}, {-7.6f, INV_YC, ZC - .85f});
  {
    Turned t(*this, {0, 0, ZC - .85f}, PI);
    m.st = trim, pediment(-7.6f, 7.6f, INV_YC + .02f, 3.3f, -4, .85f, .45f);
    if (nr) m.st = relief, m.ball({0, INV_YC + 1.4f, .45f}, {.8f, .9f, .3f}, 10, 8), figure({-2.0f, INV_YC + .1f, .6f}, 1.9f, .5f, WINGS), figure({2.0f, INV_YC + .1f, .6f}, 1.9f, -.5f, WINGS);
  }
  m.st = shade, reveal(0, W, foot, SP, ZC + 4.6f, ZI);
  if (nr) {
    m.st = trim;
    for (int i = 0; i < 4; i++) { const float z = ZC + 5.6f + i * 3.2f; for (float e : {-1.f, 1.f}) box({e * W * .5f - .14f, foot, z - .3f}, {e * W * .5f + .14f, SP, z + .3f}, 4 | 8); }
  }
  // the great arch: a pavilion that stands out from the front, the arch breaks through its cornice as a round gable
  const float R = 6.7f, RO = 8.5f, S = B + 11.2f;
  const int seg = nr ? 24 : 10;
  m.st = wall;
  for (float e : {-1.f, 1.f}) {
    const float a = std::min(e * R, e * XP), b = std::max(e * R, e * XP);
    m.quad({a, foot, ZP}, {b, foot, ZP}, {b, S, ZP}, {a, S, ZP});
    if (e > 0) m.quad({XP, foot, ZP}, {XP, foot, ZN - .1f}, {XP, INV_YC, ZN - .1f}, {XP, INV_YC, ZP}); else m.quad({-XP, foot, ZN - .1f}, {-XP, foot, ZP}, {-XP, INV_YC, ZP}, {-XP, INV_YC, ZN - .1f});
  }
  for (int j = 0; j < seg; j++) {
    const float a = PI * j / seg, b = PI * (j + 1) / seg;
    auto p = [&](float t, float r, float z) { return vec3{cosf(t) * r, S + sinf(t) * r, z}; };
    m.st = wall, m.quad(p(a, R, ZP), p(a, RO, ZP), p(b, RO, ZP), p(b, R, ZP));
    const vec3 A = p(a, RO, ZP), C = p(b, RO, ZP);
    const float e = a + b < PI ? 1.f : -1.f, top = INV_YC;
    if (std::min(A.y, C.y) < top - .05f) {  // the wall beside it, up to the cornice
      const vec3 lo_ = e > 0 ? A : C, hi_ = e > 0 ? C : A;
      vec3 h = hi_;
      if (h.y > top) h = lerp(lo_, hi_, (top - lo_.y) / (hi_.y - lo_.y));
      if (e > 0) m.quad(lo_, {XP, lo_.y, ZP}, {XP, h.y, ZP}, h); else m.quad({-XP, lo_.y, ZP}, lo_, h, {-XP, h.y, ZP});
    }
    m.quad(p(a, RO + .5f, ZP), p(a, RO + .5f, ZN), p(b, RO + .5f, ZN), p(b, RO + .5f, ZP));  // the back of the round gable
    m.st = trim;
    m.quad(p(a, RO - .5f, ZP + .55f), p(a, RO + .5f, ZP + .65f), p(b, RO + .5f, ZP + .65f), p(b, RO - .5f, ZP + .55f)), m.quad(p(a, RO + .5f, ZP + .65f), p(a, RO + .5f, ZP), p(b, RO + .5f, ZP), p(b, RO + .5f, ZP + .65f)), m.quad(p(b, RO - .5f, ZP + .55f), p(b, RO - .5f, ZP), p(a, RO - .5f, ZP), p(a, RO - .5f, ZP + .55f));
    m.quad(p(a, R - .02f, ZP + .2f), p(a, R + .6f, ZP + .2f), p(b, R + .6f, ZP + .2f), p(b, R - .02f, ZP + .2f)), m.quad(p(a, R + .6f, ZP + .2f), p(a, R + .6f, ZP), p(b, R + .6f, ZP), p(b, R + .6f, ZP + .2f));
    if (nr && j % 2 == 0) { const float u = (a + b) * .5f; Turned t(*this, p(u, R + 1.15f, ZP), 0); m.st = relief, m.ball({0, 0, .05f}, {.34f, .34f, .26f}, 6, 5); }  // trophies on the arch
    m.st = shade, m.quad(p(a, R, ZP + .2f), p(b, R, ZP + .2f), p(b, R, ZI), p(a, R, ZI));
    m.st = carved(0xbcb19c, .018f), m.quad({cosf(b) * R, S, ZI}, {cosf(a) * R, S, ZI}, p(a, R, ZI), p(b, R, ZI));
  }
  m.st = shade;
  m.quad({-R, foot, ZP}, {-R, foot, ZI}, {-R, S, ZI}, {-R, S, ZP}), m.quad({R, foot, ZI}, {R, foot, ZP}, {R, S, ZP}, {R, S, ZI});
  for (float e : {-1.f, 1.f}) invalides_bands(e < 0 ? std::vector<vec2>{{-XP, ZN}, {-XP, ZP}, {-R, ZP}} : std::vector<vec2>{{R, ZP}, {XP, ZP}, {XP, ZN}}, foot, false, false);
  {  // in the niche: the way in, windows, and Louis XIV on horseback between Prudence and Justice
    Turned t(*this, {0, 0, ZI});
    m.st = stone(0xb5aa95, .5f, .017f);
    pierced(-R, R, foot, B + 9.2f, 0, 1, W, foot, SP);
    m.st = carved(0xbcb19c, .018f), m.quad({-R, B + 9.2f, 0}, {R, B + 9.2f, 0}, {R, S, 0}, {-R, S, 0});
    m.st = trim;
    if (nr) {
      invalides_ring({0, SP, 0}, W * .5f, .55f, .3f, 12), box({-.4f, SP + W * .5f - .1f, 0}, {.4f, SP + W * .5f + .9f, .5f}, 16);
      for (float e : {-1.f, 1.f}) box({e * (W * .5f + .28f) - .28f, foot, 0}, {e * (W * .5f + .28f) + .28f, SP, .3f}, 16 | 4);
    }
    for (float e : {-1.f, 1.f}) invalides_pane(e * 4.4f, B + 2.0f, 1.5f, 4.0f, nr ? .04f : .16f, true, 77), invalides_pane(e * 4.4f, B + 6.9f, 1.4f, 1.6f, nr ? .04f : .16f, false, 81);
    if (nr) m.st = trim, invalides_frame(-4.4f, {2.0f, 4.0f, 1.5f, true}, B, false), invalides_frame(4.4f, {2.0f, 4.0f, 1.5f, true}, B, false);
    m.st = trim;
    box({-R, B + 8.9f, 0}, {R, B + 9.6f, .9f}, 16);
    box({-2.6f, B + 9.6f, 0}, {2.6f, B + 10.9f, 1.2f}, 4 | 16);
    m.st = relief;
    if (nr) {
      {
        Turned h(*this, {0, B + 10.9f, .75f}, -PI / 2);
        figure({0, 0, 0}, 5.8f, 0, RIDER);
      }
      figure({-4.0f, B + 9.6f, .5f}, 3.6f, .5f, SEATED), figure({4.0f, B + 9.6f, .5f}, 3.6f, -.5f, SEATED);
    } else box({-1.6f, B + 10.9f, .2f}, {1.6f, B + 14.6f, 1.0f}, 4 | 16), box({-.5f, B + 14.6f, .2f}, {.5f, B + 16.2f, .9f}, 4 | 16);
  }
  m.st = trim;
  for (float e : {-1.f, 1.f}) {  // coupled flat columns with a piece of entablature under the arch; Mars and Minerva on their pedestals
    for (float x : {7.35f, 9.05f}) pilaster({e * x, B + 1.05f, ZP}, 1.05f, 8.9f, nr ? .3f : .35f);
    box({std::min(e * 6.6f, e * 9.85f), B + 9.95f, ZP}, {std::max(e * 6.6f, e * 9.85f), S - .35f, ZP + .45f}, 16), box({std::min(e * 6.45f, e * 10.1f), S - .35f, ZP}, {std::max(e * 6.45f, e * 10.1f), S + .02f, ZP + .75f}, 16);
    const float x = e * 12.4f, z = 233.0f, y = ground(x, z);
    block({x - 1.3f, y - .6f, z - 1.3f}, {x + 1.3f, y + 3.0f, z + 1.3f}), box({x - 1.5f, y + 3.0f, z - 1.5f}, {x + 1.5f, y + 3.3f, z + 1.5f});
    m.st = relief;
    if (nr) figure({x, y + 3.3f, z}, 4.3f, 0, SEATED), m.cyl({x + e * .9f, y + 3.3f, z + .4f}, {x + e * .7f, y + 8.0f, z + .2f}, .07f, .04f, 5, false); else m.cyl({x, y + 3.3f, z}, {x, y + 6.4f, z}, 1.0f, .4f, 5, false);
    m.st = trim;
  }
  invalides_crown(-XP - .3f, ZC - 1.1f, XP + .3f, ZI - .15f, INV_YC, {{0, 0}, {.6f, 3.4f}, {1.7f, 6.4f}, {3.4f, 8.7f}, {5.2f, 10.0f}}, true);
  m.st = lead();
  for (float e : {-1.f, 1.f}) box({std::min(e * 5.8f, e * XP), INV_YC - .3f, ZI - 1}, {std::max(e * 5.8f, e * XP), INV_YC + .06f, ZP}, 4 | 16);
  if (nr) flag({3.9f, INV_YC + 10.2f, 222}, 7, .5f);  // beside the axis: the spire of the dome shows over the middle
  lamp({0, 4.5f, 222.5f}, vec3{1, .74f, .44f} * 6, 14), lamp({0, 6, 236}, vec3{1, .78f, .48f} * 7, 26);
}

// ---- parts 4 and 5: the north front with its corner pavilion, e < 0 east, e > 0 west ----
void invalides_front(float e) {
  const Finish wall = invalides_stone();
  const float B = INV_B, foot = -2.6f, ZN = 227.6f, ZP = 231.9f, X0 = 46.6f, X1 = 84, X2 = 100.6f, X3 = 98.4f, ZM = 163;
  auto run = [&](vec2 a, vec2 b, int n, int id, bool cap = false) {  // given for the west; turned round for the east
    if (e < 0) { std::swap(a, b); a.x = -a.x, b.x = -b.x; }
    invalides_face(a, b, foot, B, INV_YC, n, invalides_rows(), id, wall, cap);
  };
  auto bands = [&](std::vector<vec2> p) { if (e < 0) { std::reverse(p.begin(), p.end()); for (vec2 &q : p) q.x = -q.x; } invalides_bands(p, foot, false, false); };
  const int id = e < 0 ? 300 : 420;
  run({X0, ZN}, {X1, ZN}, 9, id);
  run({X1, ZN}, {X1, ZP}, 1, id + 50), run({X1, ZP}, {X2, ZP}, 3, id + 60, true), run({X2, ZP}, {X2, 214.4f}, 3, id + 70, true);
  run({X3, 214.4f}, {X3, ZM}, 12, id + 80);
  {
    const float a = std::min(e * X2, e * X3), b = std::max(e * X2, e * X3);
    m.st = wall, m.quad({b, foot, 214.4f}, {a, foot, 214.4f}, {a, INV_YC, 214.4f}, {b, INV_YC, 214.4f});
  }
  bands({{X0, ZN}, {X1, ZN}, {X1, ZP}, {X2, ZP}, {X2, 214.4f}, {X3, 214.4f}, {X3, ZM}});
  if (nr) {  // rusticated corners
    m.st = invalides_trim();
    for (int j = 0; j < 17; j++) {
      const float y = B + 1.1f + j * .82f, w = j & 1 ? 1.0f : .7f;
      for (float x : {X1, X2}) box({std::min(e * x, e * (x + (x > 90 ? -w : w))) , y, ZP}, {std::max(e * x, e * (x + (x > 90 ? -w : w))), y + .72f, ZP + .10f}, 16);
      if (e > 0) box({X2, y, ZP - w}, {X2 + .10f, y + .72f, ZP + .10f}, 1); else box({-X2 - .10f, y, ZP - w}, {-X2, y + .72f, ZP + .10f}, 2);
    }
  }
  for (int i = 0; i < 4; i++) invalides_dormer({e * (X0 + 4.1f + i * 8.3f), INV_YC, ZN - .1f}, 0);
  for (int i = 0; i < 6; i++) invalides_dormer({e * (X3 - .1f), INV_YC, ZM + 4.3f + i * 8.6f}, e > 0 ? -PI / 2 : PI / 2);
  for (float d : {-4.2f, 4.2f}) invalides_dormer({e * (X1 + X2) * .5f + d, INV_YC, ZP - .1f}, 0);
  auto X = [&](float a, float b) { return vec2{std::min(e * a, e * b), std::max(e * a, e * b)}; };
  const vec2 r0 = X(45, X1 + 2), r1 = X(X1, X3), r2 = X(X1, X2), r3 = X(45.4f, X1);
  invalides_ridge(r0.x, 214.4f, r0.y, ZN, INV_YC, INV_RISE, true), invalides_ridge(r1.x, ZM, r1.y, 216, INV_YC, INV_RISE, false), invalides_ridge(r3.x, 156.6f, r3.y, 169.6f, INV_YC, INV_RISE, true);
  invalides_crown(r2.x - .3f, 214.1f, r2.y + .3f, ZP + .3f, INV_YC, {{0, 0}, {1.0f, 3.8f}, {2.6f, 7.4f}, {4.8f, 10.4f}}, true);
  // the walls of the small court behind it, which nobody gets into
  const vec3 col = rgb(0xc9bea8);
  auto in = [&](vec2 a, vec2 b) { windows({a.x, 0, a.y}, {b.x, 0, b.y}, -1.6f, INV_YC, 4, 4.0f, col, 33, HS_STONE); };
  in({r3.y, 214.4f}, {r3.x, 214.4f}), in({r3.x, 169.6f}, {r3.y, 169.6f});
  if (e > 0) in({X1, 169.6f}, {X1, 214.4f}); else in({-X1, 214.4f}, {-X1, 169.6f});
  solid({X(X0, X3).x, foot, ZM}, {X(X0, X3).y, INV_YC, ZN}), solid({r2.x, foot, 214.4f}, {r2.y, INV_YC, ZP});
  // beyond it: a plain wing along the boulevard and the wall there
  if (e < 0) invalides_wing(-141, 172, -128, 224, 11.5f, 5.0f, 3, 71); else invalides_wing(141, 172, 154, 224, 11.5f, 5.0f, 3, 73);
  if (e < 0) invalides_wall({-150.6f, 160}, {-150.6f, 228.6f}, .8f, true, .4f), invalides_wall({-150.6f, 228.6f}, {-109.8f, 232.5f}, .8f, true, .4f);
  else invalides_wall({196.2f, 228.6f}, {196.2f, 158}, .8f, true, .4f), invalides_wall({109.8f, 232.5f}, {196.2f, 228.6f}, .8f, true, .4f);
  if (nr) { const Finish grass = S(0x5c6f35, M_GRASS, .95f); if (e < 0) floor(-150.3f, 160, -144.4f, 228, grass, .06f, 6), floor(-124, 162, -103, 222, grass, .06f, 6); else floor(187, 158, 196, 228, grass, .06f, 6), floor(103, 162, 137, 222, grass, .06f, 6); }
}

// ---- parts 6 and 7: what lies behind, down to the south wall ----
void invalides_rear(float e) {
  const float foot = -2.2f, B = INV_B, X1 = 84, X3 = 98.4f, ZM = 163;
  const Finish wall = invalides_stone();
  auto X = [&](float a, float b) { return vec2{std::min(e * a, e * b), std::max(e * a, e * b)}; };
  vec2 a{X3, ZM}, b{X3, 114.5f};
  const int id = e < 0 ? 520 : 610;
  if (e < 0) std::swap(a, b), a.x = -a.x, b.x = -b.x;
  invalides_face(a, b, foot, B, INV_YC, 12, invalides_rows(), id, wall), invalides_bands({a, b}, foot, false, false);
  const vec2 r1 = X(X1, X3), r3 = X(45.4f, X1), r2 = X(X1, 100.6f);
  for (int i = 0; i < 6; i++) invalides_dormer({e * (X3 - .1f), INV_YC, 118.4f + i * 8.1f}, e > 0 ? -PI / 2 : PI / 2);
  // the south-west and south-east corner pavilions, the south range between them and the church
  const std::vector<vec2> q = e > 0 ? std::vector<vec2>{{98.4f, 114.5f}, {100.6f, 114.5f}, {100.6f, 96.5f}, {84, 96.5f}, {84, 98.6f}, {45.4f, 98.6f}} : std::vector<vec2>{{-45.4f, 98.6f}, {-84, 98.6f}, {-84, 96.5f}, {-100.6f, 96.5f}, {-100.6f, 114.5f}, {-98.4f, 114.5f}};
  for (size_t i = 0; i + 1 < q.size(); i++) { const float L = len(q[i + 1] - q[i]); invalides_face(q[i], q[i + 1], foot, B, INV_YC, std::max(1, (int)roundf(L / 5.6f)), L > 5 ? invalides_rows() : std::vector<invalides_Row>{}, id + 100 + (int)i * 20, wall); }
  invalides_bands(q, foot, false, false);
  invalides_ridge(r3.x, 98.6f, r3.y, 111.4f, INV_YC, INV_RISE, true), invalides_ridge(r1.x, 113, r1.y, ZM, INV_YC, INV_RISE, false);
  invalides_crown(r2.x - .3f, 96.2f, r2.y + .3f, 114.8f, INV_YC, {{0, 0}, {1.0f, 3.8f}, {2.6f, 7.4f}, {4.8f, 10.4f}}, true);
  const vec3 col = rgb(0xc9bea8);
  auto in = [&](vec2 p, vec2 q_) { windows({p.x, 0, p.y}, {q_.x, 0, q_.y}, -1.4f, INV_YC, 4, 4.0f, col, 35, HS_STONE); };
  in({r3.y, 156.6f}, {r3.x, 156.6f}), in({r3.x, 111.4f}, {r3.y, 111.4f});
  if (e > 0) in({X1, 111.4f}, {X1, 156.6f}); else in({-X1, 156.6f}, {-X1, 111.4f});
  solid({X(45.4f, X3).x, foot, 98.6f}, {X(45.4f, X3).y, INV_YC, ZM}), solid({r2.x, foot, 96.5f}, {r2.y, INV_YC, 114.5f});
  if (e < 0) {  // the infirmary: ranges round three courts
    invalides_wing(-54, -23, -43, 24, 10.6f, 5.4f, 3, 81), invalides_wing(-95, -23, -86, 62, 10.6f, 4.8f, 3, 82, 3), invalides_wing(-138, -23, -127, 62, 10.6f, 5.4f, 3, 83);
    invalides_wing(-127, 14, -95, 23, 10.6f, 4.8f, 3, 84, 3), invalides_wing(-127, 51, -95, 62, 10.6f, 5.4f, 3, 85, 3), invalides_wing(-127, -23, -95, -14, 10.6f, 4.8f, 3, 86, 3);
    invalides_wing(-86, 14, -54, 24, 10.6f, 5.0f, 3, 87, 3), invalides_wing(-86, -23, -54, -13, 10.6f, 5.0f, 3, 88, 3);
    invalides_wing(-141, 78, -128, 160, 11.5f, 5.0f, 3, 89);
    invalides_wall({-150.6f, -41}, {-150.6f, 160}, .8f, true, .4f), invalides_wall({-150.6f, -103}, {-150.6f, -41}, .8f, true, .4f);
    invalides_wall({-136.6f, -117.3f}, {-36, -117.3f}, .8f, true, .4f), invalides_wall({-150.6f, -103}, {-136.6f, -117.3f}, .8f, true, .4f);
    if (nr) floor(-150.3f, -41, -144.4f, 160, S(0x5c6f35, M_GRASS, .95f), .06f, 6), floor(-124, 68, -103, 156, m.st, .06f, 6);
    if (nr) invalides_wall({-129, -111.4f}, {-41, -111.6f}, .5f, false, .4f), invalides_wall({-144.4f, -97}, {-144.4f, -41}, .5f, false, .4f);
  } else {  // the governor's and the priests' houses
    invalides_wing(38, -22, 49.3f, 43, 10.6f, 5.4f, 3, 91), invalides_wing(87, -22, 98, 43, 10.6f, 5.4f, 3, 92, 3), invalides_wing(126.3f, -22, 138, 43, 10.6f, 5.4f, 3, 93);
    invalides_wing(49.3f, 32.4f, 87, 43, 10.6f, 5.2f, 3, 94, 3), invalides_wing(98, 32.4f, 126.3f, 43, 10.6f, 5.2f, 3, 95, 3), invalides_wing(49.3f, -22, 87, -11, 10.6f, 5.4f, 3, 96, 3), invalides_wing(98, -22, 126.3f, -11, 10.6f, 5.4f, 3, 97, 3);
    invalides_wing(141, 60, 154, 160, 11.5f, 5.0f, 3, 98);
    invalides_wall({196.2f, 158}, {196.2f, -103}, .8f, true, .4f), invalides_wall({196.2f, -103}, {181, -117}, .8f, true, .4f), invalides_wall({181, -117}, {36, -117.3f}, .8f, true, .4f);
    if (nr) floor(103, 50, 137, 156, S(0x5c6f35, M_GRASS, .95f), .06f, 6);
    if (nr) invalides_wall({41, -111.4f}, {175, -111}, .5f, false, .4f), invalides_wall({186.8f, -96}, {186.8f, 90}, .5f, false, .4f);
  }
}

// ---- part 8: the garden before the north front: the dry moat between low walls, old guns behind it, the gate to the Esplanade ----
void invalides_garden() {
  const Finish trim = invalides_trim();
  for (float e : {-1.f, 1.f}) {
    auto W = [&](std::vector<vec2> p, float h) {
      for (size_t i = 0; i + 1 < p.size(); i++) { vec2 a{e * p[i].x, p[i].y}, b{e * p[i + 1].x, p[i + 1].y}; if (e < 0) std::swap(a, b); invalides_wall(a, b, h, false, .55f); }
    };
    W({{101, 232.5f}, {109.8f, 232.5f}, {109.8f, 349.4f}, {50.4f, 359.6f}, {50.4f, 367.4f}, {14.5f, 367.4f}}, .85f);  // the outer wall of the moat
    if (nr) W({{100.6f, 249.4f}, {100.6f, 341.6f}, {41, 351.5f}, {41, 357.2f}, {14.5f, 357.2f}}, .7f);                 // the inner one, over which the guns look
    if (!nr) W({{100.6f, 341.6f}, {41, 351.5f}, {41, 357.2f}, {14.5f, 357.2f}}, .7f);
    for (int i = 0; i < 9; i++) {
      const float u = (i + .5f) / 9, x = e * lerp(97, 44, u), z = lerp(340.0f, 349.0f, u);
      invalides_cannon({x, ground(x, z) + .05f, z}, e * .165f), solidTurned({x, 0, z}, .7f, 1.6f, e > 0 ? .165f : -.165f, -6, ground(x, z) + 1.0f);
    }
    // the guard houses to both sides of the gate
    const float x = e * 10.6f, g_ = std::max(ground(x, 354), ground(x, 366)), y = g_ + 4.6f;
    const float x0 = x - 2.6f, x1 = x + 2.6f, z0 = 357.4f, z1 = 364.6f;
    m.st = invalides_stone(), prism(Site::box(x0, z0, x1, z1), g_ - 1.2f, y, false);
    solid({x0, g_ - 1.2f, z0}, {x1, y, z1});
    m.st = trim, cornice(Site::box(x0, z0, x1, z1), y, .45f, .6f), mould(Site::box(x0, z0, x1, z1), {{0, g_ - 1.2f}, {.15f, g_ - 1.2f}, {.15f, g_ + .5f}, {0, g_ + .55f}});
    invalides_crown(x0 - .2f, z0 - .2f, x1 + .2f, z1 + .2f, y, {{0, 0}, {.6f, 1.3f}, {1.7f, 2.4f}});
    for (int k_ = 0; k_ < 2; k_++) { Turned t(*this, {x, 0, k_ ? z0 : z1}, k_ ? PI : 0); if (nr) m.st = trim, opening({0, g_ + (k_ ? 0 : 1.0f), 0}, 1.2f, k_ ? 2.9f : 2.0f, true, k_ ? wood(0x3f3226) : dark(), .2f, .1f); }
    { Turned t(*this, {e > 0 ? x0 : x1, 0, 361}, e > 0 ? PI / 2 : -PI / 2); if (nr) m.st = trim, opening({0, g_, 0}, 1.2f, 2.9f, true, wood(0x3f3226), .2f, .1f); }
    invalides_urn({x, y + 2.7f, 361}, 2.2f);
    // the railing between them, its two halves open
    const float gx = e * 5.2f, gy = ground(gx, 366);
    if (e > 0) invalides_wall({5.2f, 366.6f}, {8.0f, 366.6f}, .4f, true, .3f); else invalides_wall({-8.0f, 366.6f}, {-5.2f, 366.6f}, .4f, true, .3f);
    m.st = trim, block({gx - .55f, gy - .6f, 366.05f}, {gx + .55f, gy + 3.4f, 367.15f}), box({gx - .7f, gy + 3.4f, 365.9f}, {gx + .7f, gy + 3.7f, 367.3f});
    invalides_urn({gx, gy + 3.7f, 366.6f}, 1.4f);
    invalides_wall({e > 0 ? 13.2f : -14.5f, 366.6f}, {e > 0 ? 14.5f : -13.2f, 366.6f}, .85f, false, .55f);
  }
}
void invalides() {
  switch (part) {
    case 0: invalides_domechurch(); break;
    case 1: invalides_soldiers(); break;
    case 2: invalides_sides(); break;
    case 3: invalides_portal(); break;
    case 4: invalides_front(-1); break;
    case 5: invalides_front(1); break;
    case 6: invalides_rear(-1); break;
    case 7: invalides_rear(1); break;
    default: invalides_garden(); break;
  }
}
