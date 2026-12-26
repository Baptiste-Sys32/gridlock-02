// The Place Vendome of 1702 with the bronze column of 1810 in its middle. z runs south west, to the Tuileries. Part 0 is the column; 1 to 4 are the uniform fronts round the square: 1 the south west
// corner with the middle of the west side, 2 the north west corner, 3 and 4 the same turned by half a circle.
struct vendome_Run {  // a straight piece of front, from a to b, left to right as seen from the square
  vec2 a, b;
  int n;        // bays
  bool col;     // half columns before a wall set back over an arcade that stands out, and a gable; else flat pilasters
  float jog;    // how far it stands out from the line of the roof
};
static Finish vendome_wall() { return stone(0xcdc3af, .48f, .018f); }
static Finish vendome_trim() { return carved(0xd9cfbc, .020f); }
static constexpr float VD_LOW = -1.4f, VD_G = 6.3f, VD_F = 6.95f, VD_C = 15.5f, VD_T = 17.2f, VD_D = 12;  // foot; top of the arcade, foot and head of the pilasters, top of the cornice; how deep the houses are

void vendome_dormer(float c, float z, bool round_, int id) {  // by turns a stone one with a round head and an eye of lead
  Turned t(*this, {c, VD_T, z});
  if (!nr) {
    m.st = round_ ? slate() : vendome_trim(), box({-.85f, 0, -1.6f}, {.85f, round_ ? 2.2f : 2.7f, 0}, 4 | 16);
    louvre_pane(0, round_ ? .7f : .6f, 1.0f, round_ ? 1.0f : 1.8f, .15f, false, id);
    return;
  }
  if (round_) {
    m.st = S(0x6d767d, M_METAL, .55f, 0, .2f);
    const int N = 10;
    const vec3 o{0, 1.35f, 0};
    std::vector<vec3> eye;
    for (int i = 0; i < N; i++) {
      const float a = TAU * i / N, b = TAU * (i + 1) / N;
      auto p = [&](float t_, float r, float z_) { return o + vec3{cosf(t_) * r, sinf(t_) * r * 1.1f, z_}; };
      m.quad(p(a, .52f, .02f), p(a, .86f, .10f), p(b, .86f, .10f), p(b, .52f, .02f));
      if (sinf((a + b) * .5f) > -.5f) m.quad(p(a, .86f, .10f), p(a, .86f, -1.7f), p(b, .86f, -1.7f), p(b, .86f, .10f));
      eye.push_back(p(a, .54f, .03f));
    }
    box({-.95f, 0, -.8f}, {.95f, .5f, .08f}, 4 | 16);
    m.st = dark(), sheet(eye);
    return;
  }
  m.st = vendome_trim();
  for (float e : {-1.f, 1.f}) box({e * .78f - .20f, 0, -.9f}, {e * .78f + .20f, 2.05f, .06f}, 4 | 16 | 8);
  louvre_ring({0, 2.05f, 0}, .58f, .40f, .06f, 7);
  box({-1.15f, 1.92f, 0}, {-.58f, 2.08f, .16f}, 16), box({.58f, 1.92f, 0}, {1.15f, 2.08f, .16f}, 16);
  m.st = slate();
  for (int i = 0; i < 5; i++) { const float a = PI * i / 5, b = PI * (i + 1) / 5; m.quad({cosf(a) * 1.0f, 2.05f + sinf(a) * 1.0f, .07f}, {cosf(a) * 1.0f, 2.05f + sinf(a) * 1.0f, -1.9f}, {cosf(b) * 1.0f, 2.05f + sinf(b) * 1.0f, -1.9f}, {cosf(b) * 1.0f, 2.05f + sinf(b) * 1.0f, .07f}); }
  m.quad({-.98f, 0, -1.9f}, {-.98f, 0, 0}, {-.98f, 2.05f, 0}, {-.98f, 2.05f, -1.9f}), m.quad({.98f, 0, 0}, {.98f, 0, -1.9f}, {.98f, 2.05f, -1.9f}, {.98f, 2.05f, 0});
  louvre_pane(0, .35f, 1.18f, 2.28f, .02f, true, id);
}
void vendome_front(const vendome_Run &r, float sgn_, int id) {  // sgn_: -1 where the whole is turned by half a circle
  const vec2 d = r.b - r.a, u = d * (1 / len(d));
  const float L = len(d), P = L / r.n, w = 2.5f, spring = 4.15f, back = r.col ? -.5f : 0, e = nr ? .04f : .15f;
  Turned t(*this, {r.a.x, 0, r.a.y}, atan2f(d.y, d.x));
  const Finish wall = vendome_wall(), trim = vendome_trim();
  Rng rg(id * 17 + 3);
  // ---- the arcade: shop windows and gates, set deep; half round lights over them ----
  m.st = wall;
  if (nr) pierced(0, L, VD_LOW, VD_G, 0, r.n, w, VD_LOW, spring);
  else m.quad({0, VD_LOW, 0}, {L, VD_LOW, 0}, {L, VD_G, 0}, {0, VD_G, 0});
  static const unsigned paint_[4] = {0x23302a, 0x2a2420, 0x1e2226, 0x3a2c22};
  for (int i = 0; i < r.n; i++) {
    const float c = (i + .5f) * P;
    const vec2 q = r.a + u * c;
    const float g_ = ground(q.x * sgn_, q.y * sgn_);
    const bool gate = rg.chance(.22f), lit = !gate && rg.chance(.6f);
    const Finish glass = lit ? S(0x35312b, M_MONUMENT, .86f, .55f, 0) : dark(0x262b30), wood_ = S(paint_[rg.i(4)], M_PLAIN, .55f);
    if (!nr) { m.st = wall, archPane(c, w, VD_LOW, spring, .15f, gate ? wood_ : glass); continue; }
    m.st = carved(0xb5aa95, .014f), reveal(c, w, VD_LOW, spring, -.7f, 0);
    archPane(c, w, VD_LOW, spring, -.7f, glass);
    m.st = wood_;
    const float l = c - w * .5f, R = c + w * .5f;
    box({l, 3.45f, -.7f}, {R, 3.85f, -.48f}, 1 | 2 | 16);
    if (gate) {
      m.quad({l, VD_LOW, -.62f}, {R, VD_LOW, -.62f}, {R, 3.45f, -.62f}, {l, 3.45f, -.62f});
      box({c - .06f, VD_LOW, -.62f}, {c + .06f, 3.45f, -.52f}, 4 | 8 | 16);
      for (float s_ : {-1.f, 1.f}) box({c + s_ * .62f - .42f, g_ + .3f, -.62f}, {c + s_ * .62f + .42f, g_ + 1.3f, -.55f}, 16), box({c + s_ * .62f - .42f, g_ + 1.55f, -.62f}, {c + s_ * .62f + .42f, 3.2f, -.55f}, 16);
    } else {
      box({l, VD_LOW, -.7f}, {R, g_ + .55f, -.5f}, 1 | 2 | 4 | 16);
      for (float x : {-.42f, .42f}) box({c + x - .05f, g_ + .55f, -.7f}, {c + x + .05f, 3.45f, -.6f}, 4 | 8 | 16);
    }
    box({c - .05f, 3.85f, -.7f}, {c + .05f, 5.4f, -.62f}, 4 | 8 | 16);
    m.st = trim;
    louvre_ring({c, spring, 0}, w * .5f, .36f, .09f, 7);
    for (float s_ : {-1.f, 1.f}) box({c + s_ * (w * .5f + .22f) - .24f, spring - .28f, 0}, {c + s_ * (w * .5f + .22f) + .24f, spring, .13f}, 16);
    box({c - .26f, 5.32f, 0}, {c + .26f, VD_G, .24f}, 16 | 8), m.ball({c, 5.78f, .24f}, {.21f, .27f, .14f}, 6, 4);  // a mask on the keystone, each street god has his face
  }
  if (nr) {  // the foot of each pier
    m.st = wall;
    for (int i = 0; i <= r.n; i++) box({std::max(0.f, i * P - (P - w) * .5f), VD_LOW, 0}, {std::min(L, i * P + (P - w) * .5f), .72f, .12f}, 16 | 4);
  }
  // ---- two storeys behind one tall order ----
  m.st = wall, m.quad({0, VD_G, back}, {L, VD_G, back}, {L, VD_C, back}, {0, VD_C, back});
  if (r.col) m.st = trim, m.quad({0, VD_F, 0}, {L, VD_F, 0}, {L, VD_F, back}, {0, VD_F, back}), m.quad({0, VD_C, back}, {L, VD_C, back}, {L, VD_C, 0}, {0, VD_C, 0});
  {
    Turned in(*this, {0, 0, back});
    for (int i = 0; i < r.n; i++) {
      const float c = (i + .5f) * P;
      louvre_pane(c, 7.45f, 1.45f, 3.7f, e, false, id + i * 5), louvre_pane(c, 12.4f, 1.35f, 2.2f, e, false, id + i * 5 + 31);
      if (!nr) continue;
      m.st = trim;
      for (float s_ : {-1.f, 1.f}) box({c + s_ * .875f - .15f, 7.45f, 0}, {c + s_ * .875f + .15f, 11.15f, .13f}, 16 | 4 | 8), box({c + s_ * .815f - .14f, 12.4f, 0}, {c + s_ * .815f + .14f, 14.6f, .12f}, 16 | 4 | 8);
      box({c - 1.03f, 11.15f, 0}, {c + 1.03f, 11.45f, .13f}, 16), box({c - .20f, 11.05f, 0}, {c + .20f, 11.75f, .26f}, 16);
      box({c - .96f, 14.6f, 0}, {c + .96f, 14.86f, .12f}, 16), box({c - .16f, 14.52f, 0}, {c + .16f, 15.05f, .22f}, 16), box({c - 1.05f, 12.16f, 0}, {c + 1.05f, 12.4f, .24f}, 16);
      const float f = r.col ? .44f : .56f;  // the balcony of the great storey
      box({c - 1.2f, 7.10f, 0}, {c + 1.2f, 7.32f, f}, 16);
      m.st = S(0x1c2022, M_FENCE, .5f, 0, 1);
      m.quadUV({c - 1.15f, 7.3f, f - .05f}, {c + 1.15f, 7.3f, f - .05f}, {c + 1.15f, 8.3f, f - .05f}, {c - 1.15f, 8.3f, f - .05f}, {0, 0, 2.3f, .84f}), m.quadUV({c + 1.15f, 7.3f, f - .06f}, {c - 1.15f, 7.3f, f - .06f}, {c - 1.15f, 8.3f, f - .06f}, {c + 1.15f, 8.3f, f - .06f}, {2.3f, 0, 0, .84f});
    }
  }
  m.st = trim;
  for (int i = 0; i <= r.n; i++) {
    if (r.col) {
      const float x = clampf(i * P, .62f, L - .62f);
      if (!nr) { box({x - .42f, VD_F, back}, {x + .42f, VD_C, -.05f}, 4 | 8 | 16); continue; }
      box({x - .60f, VD_F, back}, {x + .60f, VD_F + .45f, .0f}, 16 | 4), louvre_column({x, VD_F + .45f, -.46f}, .44f, VD_C - VD_F - .45f);
      continue;
    }
    const float x = clampf(i * P, .44f, L - .44f);
    if (!nr) { m.quad({x - .42f, VD_F, .18f}, {x + .42f, VD_F, .18f}, {x + .42f, VD_C, .18f}, {x - .42f, VD_C, .18f}); continue; }
    box({x - .52f, VD_F, 0}, {x + .52f, VD_F + .5f, .34f}, 16 | 4), box({x - .41f, VD_F + .5f, 0}, {x + .41f, VD_C - 1.05f, .21f}, 16 | 4 | 8);
    box({x - .46f, VD_C - 1.05f, 0}, {x + .46f, VD_C - .22f, .27f}, 16 | 8), box({x - .58f, VD_C - .22f, 0}, {x + .58f, VD_C, .42f}, 16 | 8);
    for (float o : {-.27f, 0.f, .27f}) m.quad({x + o - .12f, VD_C - .98f, .28f}, {x + o + .12f, VD_C - .98f, .28f}, {x + o + .10f, VD_C - (o == 0 ? .30f : .50f), .44f}, {x + o - .10f, VD_C - (o == 0 ? .30f : .50f), .44f});
  }
  if (nr) {  // small blocks under the cornice
    const int M = r.n * 4;
    for (int i = 0; i < M; i++) { const float x = (i + .5f) * L / M; box({x - .13f, 16.72f, .18f}, {x + .13f, 16.96f, .66f}, 16 | 8); }
  }
  // ---- roof: dormers, or a gable with the arms of the king ----
  if (!r.col) {
    for (int i = 0; i < r.n; i++) if (nr || !(i & 1) || r.n < 4) vendome_dormer((i + .5f) * P, -r.jog - .22f, (i + id) & 1, id + i * 5 + 60);
    return;
  }
  Turned mid(*this, {L * .5f, 0, 0});
  m.st = trim;
  const float gw = L * .5f + .82f, rise = 2.95f;
  madeleine_gable(gw, VD_T, rise, .85f, -3.4f - r.jog, .55f, .6f, wall);
  m.st = carved(0xcfc5b1, .021f);
  if (!nr) { box({-1.0f, VD_T, .2f}, {1.0f, VD_T + 1.7f, .5f}, 4 | 16); return; }
  m.ball({0, VD_T + 1.02f, .34f}, {.62f, .78f, .22f}, 10, 6), box({-.5f, VD_T + 1.72f, .25f}, {.5f, VD_T + 1.95f, .6f}, 16);
  for (int i = 0; i < 5; i++) m.cyl({-.4f + i * .2f, VD_T + 1.95f, .45f}, {-.46f + i * .23f, VD_T + (i == 2 ? 2.4f : 2.25f), .5f}, .06f, .02f, 4, false);
  madeleine_man({-1.75f, VD_T, .42f}, 2.0f, .5f, 2), madeleine_man({1.75f, VD_T, .42f}, 2.0f, -.5f, 2), madeleine_man({-3.6f, VD_T, .42f}, 1.7f, 0, 3), madeleine_man({3.6f, VD_T, .42f}, 1.7f, PI, 3);
}
void vendome_side(bool corner, float sgn_, float end, int id) {  // corner: from the street in the south, over the corner and as far as beyond the middle of the west side; else from there to the street in the north. end: how far its front goes on along that street, to the next house
  Turned whole(*this, {0, 0, 0}, sgn_ < 0 ? PI : 0);
  const float X = 62.55f, Z = 69.2f, cx = 47.9f, cz = 54.5f, sx = 11.4f, M = 10.75f, D = VD_D, k_ = D * .41421f;
  std::vector<vendome_Run> run;
  std::vector<vec2> line, eaves;  // the fronts with all that stands out; the line of the roof
  auto add = [&](vec2 a, vec2 b, int n, bool col = false, float jog = 0) {
    const vec2 u = norm(b - a), o{-u.y, u.x};
    const vec2 A = a + o * jog, B_ = b + o * jog;
    run.push_back({A, B_, n, col, jog});
    if (line.empty() || len(line.back() - A) > .02f) line.push_back(A);
    line.push_back(B_);
  };
  auto diagonal = [&](vec2 a, vec2 b) { const vec2 d = b - a; add(a, a + d * .2f, 1), add(a + d * .2f, a + d * .8f, 3, true, .55f), add(a + d * .8f, b, 1); };
  std::vector<vec2> back;
  if (corner) {
    eaves = {{-sx, end}, {-sx, Z}, {-cx, Z}, {-X, cz}, {-X, -M}}, back = {{-X - D, -M}, {-X - D, cz + k_}, {-cx - k_, Z + D}, {-sx - D, Z + D}, {-sx - D, end}};
    add({-sx, end}, {-sx, Z}, (int)roundf((end - Z) / 4)), add({-sx, Z}, {-cx, Z}, 9), diagonal({-cx, Z}, {-X, cz}), add({-X, cz}, {-X, M}, 11);
    add({-X, M}, {-X, 6.5f}, 1, false, 1.0f), add({-X, 6.5f}, {-X, -6.5f}, 3, true, 1.55f), add({-X, -6.5f}, {-X, -M}, 1, false, 1.0f);
    line.push_back({-X, -M});
  } else {
    eaves = {{-X, -M}, {-X, -cz}, {-cx, -Z}, {-sx, -Z}, {-sx, -end}}, back = {{-sx - D, -end}, {-sx - D, -Z - D}, {-cx - k_, -Z - D}, {-X - D, -cz - k_}, {-X - D, -M}};
    add({-X, -M}, {-X, -cz}, 11), diagonal({-X, -cz}, {-cx, -Z}), add({-cx, -Z}, {-sx, -Z}, 9), add({-sx, -Z}, {-sx, -end}, (int)roundf((end - Z) / 4));
  }
  for (size_t i = 0; i < run.size(); i++) vendome_front(run[i], sgn_, id + (int)i * 7);
  const Finish wall = vendome_wall(), trim = vendome_trim();
  m.st = wall;
  for (size_t i = 0; i + 1 < line.size(); i++)  // the cheeks of what stands out
    if (const vec2 a = line[i], b = line[i + 1]; len(b - a) < 1.2f) m.quad({a.x, VD_LOW, a.y}, {b.x, VD_LOW, b.y}, {b.x, VD_C, b.y}, {a.x, VD_C, a.y});
  m.st = stone(0xb5aa96, .5f, 0);
  for (size_t i = 0; i + 1 < back.size(); i++) m.quad({back[i].x, VD_LOW, back[i].y}, {back[i + 1].x, VD_LOW, back[i + 1].y}, {back[i + 1].x, VD_T + .3f, back[i + 1].y}, {back[i].x, VD_T + .3f, back[i].y});
  {  // the bare end wall in the street
    const float z = corner ? end : -end, s_ = -sx;
    std::vector<vec3> p{{s_ - D, VD_LOW, z}, {s_, VD_LOW, z}, {s_, VD_T, z}, {s_ - 1.9f, 21.8f, z}, {s_ - 6, 23.4f, z}, {s_ - D, VD_T + .3f, z}};
    if (!corner) std::reverse(p.begin(), p.end());
    sheet(p);
  }
  m.st = trim;
  if (nr) {
    mould(line, {{0, VD_G - .08f}, {.12f, VD_G}, {.16f, VD_G + .30f}, {.42f, VD_G + .36f}, {.45f, VD_F - .04f}, {0, VD_F}}, false);
    mould(line, {{0, VD_C - .02f}, {.02f, VD_C + .34f}, {.09f, VD_C + .36f}, {.09f, VD_C + .72f}, {.20f, VD_C + .82f}, {.06f, VD_C + .86f}, {.06f, VD_C + 1.18f}, {.20f, VD_C + 1.24f}, {.22f, VD_C + 1.44f}, {.72f, VD_C + 1.46f}, {.76f, VD_C + 1.62f}, {.86f, VD_T}, {-2.4f, VD_T + .03f}}, false);
  } else mould(line, {{0, VD_G}, {.4f, VD_G + .3f}, {.4f, VD_F}, {0, VD_F}}, false), mould(line, {{0, VD_C}, {.1f, VD_C + 1.2f}, {.8f, VD_C + 1.5f}, {.85f, VD_T}, {-2.4f, VD_T + .03f}}, false);
  m.st = slate();
  mould(eaves, {{-.15f, VD_T}, {-1.9f, 21.8f}}, false), mould(eaves, {{-2.2f, 22.1f}, {-6, 23.4f}, {-D, VD_T + .3f}}, false);
  m.st = zinc();
  mould(eaves, {{-1.80f, 21.7f}, {-1.72f, 22.05f}, {-2.25f, 22.12f}}, false);
  // chimneys on the walls between the houses
  const float f = corner ? 1.f : -1.f;
  for (float x : {-23.6f, -39.8f}) louvre_stack(x, f * (Z + 5.6f), 21.5f, 26.2f, .55f, 1.6f);
  for (float z : {50.5f, 34.6f, 18.7f}) louvre_stack(-X - 5.6f, f * z, 21.5f, 26.2f, 1.6f, .55f);
  if (corner) louvre_stack(-X - 5.6f, 4.3f, 21.5f, 26.2f, 1.6f, .55f);
  // ---- what one bumps into ----
  auto block_ = [&](float x0, float z0, float x1, float z1) { solid({std::min(x0 * sgn_, x1 * sgn_), VD_LOW, std::min(z0 * sgn_, z1 * sgn_)}, {std::max(x0 * sgn_, x1 * sgn_), VD_T, std::max(z0 * sgn_, z1 * sgn_)}); };
  block_(-cx - k_, f * Z, -sx, f * (Z + D)), block_(-sx - D, f * (Z + D), -sx, f * end), block_(-X - D, corner ? -M : -cz - k_, -X, corner ? cz + k_ : -M);
  const vec2 c = vec2{-(cx + X) * .5f, f * (Z + cz) * .5f}, o = norm(vec2{1, -f}), q = c - o * (D * .5f), v = c + o * .27f;
  solidTurned({q.x * sgn_, 0, q.y * sgn_}, 12.9f, D * .5f, f * PI / 4, VD_LOW, VD_T), solidTurned({v.x * sgn_, 0, v.y * sgn_}, 6.25f, .3f, f * PI / 4, VD_LOW, VD_T);
  if (corner) block_(-X, -M, -X + 1, M), block_(-X, -6.5f, -X + 1.55f, 6.5f);
}

// An eagle with folded wings, 1.3 m high, looking along +z
void vendome_eagle(vec3 p, float turn) {
  Turned t(*this, p, turn);
  if (!nr) { box({-.4f, 0, -.35f}, {.4f, 1.25f, .35f}, 4); return; }
  m.ball({0, .55f, 0}, {.27f, .44f, .30f}, 9, 6), m.cyl({0, .80f, .08f}, {0, 1.14f, .16f}, .17f, .10f, 7, false), m.ball({0, 1.20f, .20f}, {.12f, .13f, .16f}, 7, 5), m.cyl({0, 1.20f, .32f}, {0, 1.10f, .46f}, .06f, .015f, 4, false);
  for (float e : {-1.f, 1.f}) {
    m.cyl({e * .12f, 0, .06f}, {e * .11f, .28f, .04f}, .07f, .10f, 5, false);
    const vec3 A{e * .14f, .30f, -.06f}, B{e * .42f, .18f, -.30f}, C{e * .86f, 1.02f, -.34f}, D{e * .62f, 1.36f, -.20f}, E{e * .16f, .92f, .02f};  // the wings half open
    if (e > 0) m.quad(A, B, C, D), m.quad(A, D, E, E + vec3{0, -.3f, 0}), m.quad(D, C, B, A), m.quad(E, D, A, E + vec3{0, -.3f, 0});
    else m.quad(B, A, D, C), m.quad(D, A, E + vec3{0, -.3f, 0}, E), m.quad(C, D, A, B), m.quad(A, D, E, E + vec3{0, -.3f, 0});
  }
  m.cyl({0, .35f, -.2f}, {0, .02f, -.46f}, .16f, .05f, 5, false);
}
void vendome_column() {
  const Finish skin = carved(0x3b4340, .040f), relief = carved(0x4b5450, .050f), deep = carved(0x2a302e, .028f), granite = stone(0x8d8983, .5f, .010f);
  auto ring = [](float h) { return Site::box(-h, -h, h, h); };
  const float low = -1.0f;
  // ---- two steps of granite inside a railing ----
  m.st = granite;
  box({-4.3f, low, -4.3f}, {4.3f, .30f, 4.3f}, 4), box({-3.75f, .30f, -3.75f}, {3.75f, .62f, 3.75f}, 4);
  solid({-4.3f, low, -4.3f}, {4.3f, .30f, 4.3f}), solid({-3.2f, .3f, -3.2f}, {3.2f, 6.6f, 3.2f}, SF_METAL), solidRound({0, 0, 0}, 1.95f, 6.6f, 37, SF_METAL);
  if (nr)
    for (int q = 0; q < 4; q++) {
      Turned t(*this, {0, 0, 0}, q * PI / 2);
      const float R = 5.3f, gy = .05f;
      m.st = granite;
      box({-R - .2f, low, R - .2f}, {-R + .2f, .95f, R + .2f}, 4), m.ball({-R, 1.05f, R}, {.17f, .17f, .17f}, 7, 5);
      m.st = iron();
      for (int i = 1; i < 6; i++) { const float x = -R + i * R / 3; m.cyl({x, low, R}, {x, 1.0f, R}, .04f, .035f, 5, false), m.ball({x, 1.05f, R}, {.06f, .08f, .06f}, 5, 4); }
      box({-R, .84f, R - .025f}, {R, .90f, R + .025f}, 1 | 2);
      m.st = S(0x1c2022, M_FENCE, .5f, 0, 1);
      m.quadUV({-R, gy - .2f, R}, {R, gy - .2f, R}, {R, .95f, R}, {-R, .95f, R}, {0, 0, R * 1.8f, .84f}), m.quadUV({R, gy - .2f, R - .012f}, {-R, gy - .2f, R - .012f}, {-R, .95f, R - .012f}, {R, .95f, R - .012f}, {R * 1.8f, 0, 0, .84f});
      const float a = q & 1 ? 1.f : 0.f, s_ = q < 2 ? 1.f : -1.f;
      solid({a ? s_ * R - .1f : -R, low, a ? -R : s_ * R - .1f}, {a ? s_ * R + .1f : R, 1.0f, a ? R : s_ * R + .1f}, SF_METAL, true);
    }
  // ---- the pedestal ----
  const float hw = 2.62f, y0 = .62f, y1 = 5.35f, y2 = 6.25f;
  m.st = skin;
  box({-hw, y0, -hw}, {hw, y2, hw}, 4 | 8);
  m.st = relief;
  if (nr) mould(ring(hw), {{.55f, y0}, {.55f, y0 + .42f}, {.42f, y0 + .55f}, {.46f, y0 + .70f}, {.12f, y0 + .98f}, {0, y0 + 1.02f}}), mould(ring(hw), {{0, y1}, {.10f, y1 + .06f}, {.12f, y1 + .22f}, {.40f, y1 + .40f}, {.44f, y1 + .62f}, {.55f, y1 + .78f}, {.55f, y2}, {-.9f, y2 + .02f}});
  else mould(ring(hw), {{.5f, y0}, {.5f, y0 + .6f}, {0, y0 + 1.0f}}), mould(ring(hw), {{0, y1}, {.5f, y1 + .5f}, {.55f, y2}, {-.9f, y2 + .02f}});
  Rng r(9);
  for (int q = 0; q < 4; q++) {
    Turned t(*this, {0, 0, 0}, -q * PI / 2);
    m.st = relief;
    vendome_eagle({hw - .1f, y2 + .02f, hw - .1f}, -PI / 4);
    const float Z = hw, a0 = y0 + 1.1f;
    if (!nr) { box({-2.1f, a0 + .3f, Z}, {2.1f, y1 - .4f, Z + .15f}, 16); continue; }
    for (int i = 0; i < 12; i++) {  // a garland of oak from eagle to eagle
      auto p = [&](int j) { const float x = -1.95f + 3.9f * j / 12; return vec3{x, y2 + .80f - .62f * (1 - x * x / 3.8f), hw - .05f}; };
      m.cyl(p(i), p(i + 1), i & 1 ? .08f : .15f, i & 1 ? .15f : .08f, 6, false);
    }
    if (q == 0) {  // the door to the stairs in the south, two Fames over it hold the tablet
      m.st = skin, box({-.85f, a0 - .4f, Z}, {.85f, a0 + 2.0f, Z + .10f}, 16);
      m.st = deep, sheet({{-.62f, a0 - .4f, Z + .13f}, {.62f, a0 - .4f, Z + .13f}, {.62f, a0 + 1.75f, Z + .13f}, {-.62f, a0 + 1.75f, Z + .13f}});
      m.st = relief, box({-1.05f, a0 + 2.15f, Z}, {1.05f, a0 + 3.3f, Z + .14f}, 16), madeleine_man({-1.6f, a0 + 1.75f, Z + .10f}, 1.55f, .5f, 1, true), madeleine_man({1.6f, a0 + 1.75f, Z + .10f}, 1.55f, -.5f, 1, true);
      m.st = deep;
      for (int i = 0; i < 5; i++) box({-.8f + .06f * (i & 1), a0 + 2.38f + i * .17f, Z + .14f}, {.8f - .05f * (i % 3), a0 + 2.45f + i * .17f, Z + .16f}, 16 | 1 | 2 | 4 | 8);
    }
    m.st = relief;
    for (int i = 0; i < 60; i++) {  // captured arms and uniforms, heaped up
      const float x = r.r(-2.05f, 2.05f), y = a0 + r.r(.25f, 3.15f), s_ = r.r(.75f, 1.05f), h = r.r(.09f, .2f);
      if (q == 0 && fabsf(x) < 1.15f) continue;
      switch (i % 6) {
        case 0: m.ball({x, y, Z}, {.24f * s_, .20f * s_, h}, 7, 4), box({x - .28f * s_, y - .20f * s_, Z}, {x + .28f * s_, y - .13f * s_, Z + h * .7f}, 16); break;      // a helmet
        case 1: { const float a = r.r(-1.1f, 1.1f), l = r.r(.5f, .9f); m.cyl({x - sinf(a) * l, y - cosf(a) * l * .8f, Z + .05f}, {x + sinf(a) * l, y + cosf(a) * l * .8f, Z + .09f}, .055f, .035f, 4, false); break; }  // a gun
        case 2: m.cyl({x, y, Z - .02f}, {x, y, Z + h}, .27f * s_, .24f * s_, 9), m.ball({x, y, Z + h}, {.09f, .09f, .06f}, 5, 3); break;                                   // a drum, a shield
        case 3: box({x - .22f * s_, y - .30f * s_, Z}, {x + .22f * s_, y + .26f * s_, Z + h}, 16), m.cyl({x - .22f * s_, y + .2f * s_, Z + .06f}, {x - .40f * s_, y - .28f * s_, Z + .08f}, .08f, .06f, 4, false), m.cyl({x + .22f * s_, y + .2f * s_, Z + .06f}, {x + .40f * s_, y - .28f * s_, Z + .08f}, .08f, .06f, 4, false); break;  // a coat
        case 4: { const float a = r.r(-.9f, .9f); m.quad({x, y - .3f, Z + .06f}, {x + .55f * cosf(a), y - .3f + .55f * sinf(a), Z + .14f}, {x + .5f * cosf(a), y + .15f + .5f * sinf(a), Z + .10f}, {x, y + .15f, Z + .05f}); break; }  // a flag
        default: m.cyl({x - .32f * s_, y - .1f, Z + .07f}, {x + .32f * s_, y + .12f, Z + .10f}, .11f, .08f, 6), m.cyl({x - .4f * s_, y - .13f, Z + .07f}, {x - .32f * s_, y - .1f, Z + .07f}, .05f, .12f, 6, false);  // a barrel
      }
    }
  }
  // ---- the shaft: a wreath, the war of 1805 in a band that winds up 22 times, the head ----
  const float B0 = y2, S0 = 7.75f, S1 = 34.9f, R0 = 1.84f, R1 = 1.62f;
  m.st = skin;
  if (nr) {
    m.st = relief, lathe({0, B0, 0}, {{2.55f, 0}, {2.55f, .32f}, {2.36f, .36f}, {2.50f, .60f}, {2.50f, .86f}, {2.30f, 1.10f}, {2.02f, 1.16f}, {2.0f, 1.34f}, {R0, 1.5f}}, 24);
    for (int i = 0; i < 24; i++) { const float a = TAU * i / 24; m.ball({cosf(a) * 2.42f, B0 + .73f, sinf(a) * 2.42f}, {.17f, .15f, .17f}, 5, 3); }
    m.st = deep, lathe({0, 0, 0}, {{R0, S0}, {R1, S1}}, 28);
  } else lathe({0, 0, 0}, {{2.5f, B0}, {2.5f, B0 + .9f}, {R0, S0}}, 10), m.st = carved(0x3f4744, .042f), lathe({0, 0, 0}, {{R0 + .08f, S0}, {R1 + .08f, S1}}, 12);
  auto rad = [&](float y) { return lerp(R0, R1, (y - S0) / (S1 - S0)); };
  const int turns = 22;
  const float pitch = (S1 - S0 - .3f) / (turns + 1);
  auto at_ = [&](float a, float y, float out) { return vec3{cosf(a) * (rad(y) + out), y, -sinf(a) * (rad(y) + out)}; };  // the angle runs to the right as seen from outside
  m.st = relief;
  if (nr) {
    const int N = 20;
    for (int i = 0; i < turns * N; i++) {  // the cord between two turns of the band
      const float a = TAU * i / N, b = TAU * (i + 1) / N, ya = S0 + .1f + pitch * i / N, yb = S0 + .1f + pitch * (i + 1) / N;
      m.quad(at_(a, ya, .10f), at_(b, yb, .10f), at_(b, yb + .13f, .10f), at_(a, ya + .13f, .10f)), m.quad(at_(a, ya + .13f, .10f), at_(b, yb + .13f, .10f), at_(b, yb + .13f, 0), at_(a, ya + .13f, 0)), m.quad(at_(a, ya, 0), at_(b, yb, 0), at_(b, yb, .10f), at_(a, ya, .10f));
    }
    const int M = 17;
    for (int i = 2; i < turns * M; i++) {  // soldiers, horses, guns and houses on it
      const float a = TAU * (i + r.r(-.18f, .18f)) / M, y = S0 + .24f + pitch * i / M;
      const int k_ = r.i(9);
      auto P = [&](float x, float h, float out) { return at_(a + x / rad(y), y + h, out); };  // x metres to the right along the band
      if (k_ == 0) {  // a horse and its rider
        m.quad(P(-.30f, .30f, .02f), P(.26f, .30f, .02f), P(.30f, .52f, .11f), P(-.30f, .52f, .11f)), m.quad(P(-.30f, .52f, .11f), P(.30f, .52f, .11f), P(.24f, .62f, .02f), P(-.26f, .60f, .02f)), m.quad(P(.20f, .48f, .08f), P(.36f, .50f, .08f), P(.44f, .80f, .08f), P(.30f, .84f, .08f));
        for (float x : {-.26f, .20f}) m.quad(P(x, 0, .07f), P(x + .08f, 0, .07f), P(x + .09f, .34f, .08f), P(x - .01f, .34f, .08f));
        m.quad(P(-.10f, .55f, .09f), P(.10f, .55f, .09f), P(.12f, .88f, .10f), P(-.08f, .88f, .10f));
      } else if (k_ == 1) {  // a tower, a tent, a tree
        const float w = r.r(.14f, .26f), h = r.r(.6f, .92f);
        m.quad(P(-w, 0, .06f), P(w, 0, .06f), P(w * .8f, h, .06f), P(-w * .8f, h, .06f)), m.quad(P(-w, h * .7f, .10f), P(w, h * .7f, .10f), P(w, h * .8f, .10f), P(-w, h * .8f, .10f));
      } else {  // a man
        const float h = r.r(.84f, .98f), l = r.r(-.05f, .05f);
        for (float e : {-1.f, 1.f}) {
          const float s_ = e < 0 ? 0 : 1;
          auto q = [&](vec2 u, float o) { return P(u.x, u.y, o); };
          const vec2 f{e * .13f, 0}, w{l + e * .09f, h * .48f}, s2{l * 1.6f + e * .15f, h * .80f}, m0{0, 0}, m1{l, h * .48f}, m2{l * 1.6f, h * .82f};
          if (s_ > 0) m.quad(q(m0, .10f), q(f, .02f), q(w, .02f), q(m1, .13f)), m.quad(q(m1, .13f), q(w, .02f), q(s2, .02f), q(m2, .14f));
          else m.quad(q(f, .02f), q(m0, .10f), q(m1, .13f), q(w, .02f)), m.quad(q(w, .02f), q(m1, .13f), q(m2, .14f), q(s2, .02f));
        }
        m.quad(P(l * 1.8f - .06f, h * .82f, .10f), P(l * 1.8f + .06f, h * .82f, .10f), P(l * 1.8f + .05f, h + .02f, .12f), P(l * 1.8f - .05f, h + .02f, .12f));
        if (k_ > 5) m.quad(P(.16f, h * .30f, .09f), P(.20f, h * .30f, .09f), P(.27f, h * 1.12f, .09f), P(.23f, h * 1.12f, .09f));  // a pike
      }
    }
  }
  m.st = relief;
  const float C = S1;
  lathe({0, C, 0}, nr ? std::vector<vec2>{{R1 + .10f, -.35f}, {R1 + .10f, -.22f}, {R1, -.15f}, {R1, .25f}, {R1 + .14f, .30f}, {R1 + .14f, .42f}, {R1 + .20f, .46f}, {R1 + .52f, .86f}, {R1 + .56f, 1.02f}} : std::vector<vec2>{{R1, -.2f}, {R1 + .1f, .4f}, {R1 + .5f, 1.02f}}, nr ? 28 : 12);
  box({-2.3f, C + 1.02f, -2.3f}, {2.3f, C + 1.55f, 2.3f});
  if (nr) mould(ring(2.3f), {{0, C + 1.30f}, {.14f, C + 1.40f}, {.14f, C + 1.58f}, {0, C + 1.60f}});
  for (int q = 0; q < 4 && nr; q++) {  // the rail round the gallery
    Turned t(*this, {0, 0, 0}, q * PI / 2);
    m.st = iron(0x2c3530), box({-2.25f, C + 2.42f, 2.19f}, {2.25f, C + 2.48f, 2.25f});
    for (int i = 0; i <= 10; i++) box({-2.25f + i * .45f - .02f, C + 1.55f, 2.20f}, {-2.21f + i * .45f, C + 2.42f, 2.24f}, 4 | 8);
  }
  m.st = skin;  // the lantern with its small dome; on it the emperor in the dress of Caesar, sword in one hand, the globe with Victory in the other
  lathe({0, C + 1.55f, 0}, nr ? std::vector<vec2>{{1.25f, 0}, {1.25f, .25f}, {1.12f, .32f}, {1.12f, 2.05f}, {1.30f, 2.20f}, {1.32f, 2.38f}, {1.15f, 2.45f}, {1.05f, 2.85f}, {.78f, 3.15f}, {.72f, 3.45f}, {.80f, 3.52f}, {.80f, 3.72f}, {0, 3.73f}} : std::vector<vec2>{{1.2f, 0}, {1.12f, 2.05f}, {1.3f, 2.35f}, {.8f, 3.2f}, {.8f, 3.72f}, {0, 3.73f}}, nr ? 18 : 8);
  if (nr) m.st = deep, box({-.4f, C + 1.8f, 1.0f}, {.4f, C + 3.3f, 1.16f}, 16);
  m.st = relief;
  const vec3 E{0, C + 5.27f, 0};
  figure(E, 3.75f, 0);
  if (nr) {
    m.cyl(E + vec3{.50f, 1.72f, .42f}, E + vec3{.62f, .35f, .62f}, .05f, .03f, 5), m.cyl(E + vec3{.36f, 1.70f, .42f}, E + vec3{.64f, 1.74f, .42f}, .04f, .04f, 4);
    m.ball(E + vec3{-.42f, 2.25f, .66f}, {.24f, .24f, .24f}, 9, 7), madeleine_man(E + vec3{-.42f, 2.46f, .66f}, .62f, 0, 1, true);
    m.quad(E + vec3{-.55f, 3.0f, -.18f}, E + vec3{-.75f, .3f, -.55f}, E + vec3{.55f, .25f, -.60f}, E + vec3{.45f, 3.0f, -.20f}), m.quad(E + vec3{.45f, 3.0f, -.20f}, E + vec3{.55f, .25f, -.60f}, E + vec3{-.75f, .3f, -.55f}, E + vec3{-.55f, 3.0f, -.18f});
  }
  for (float e : {-1.f, 1.f}) lamp({e * 4.2f, 1.6f, 4.2f * e}, vec3{1, .80f, .52f} * 9, 22);
}
void vendome() {
  if (part == 0) vendome_column();
  else {
    static const float end[4] = {95.7f, 83.2f, 95.0f, 96.2f};
    vendome_side(part & 1, part < 3 ? 1.f : -1.f, end[part - 1], part * 40);
  }
}
