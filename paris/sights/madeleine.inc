// The church of the Madeleine: a Roman temple on a podium 4 m high, 52 Corinthian columns round a closed hall without windows. z runs south, down the Rue Royale to the obelisk.

// A fluted column with a leafy head in some 300 triangles, there are fifty of them; p: the middle of its foot. Six sides from afar.
void madeleine_column(vec3 p, float r, float h, int F = 18) {
  const float cap = r * 2.36f, y1 = h - cap;
  if (!nr) {
    m.cyl(p, p + vec3{0, y1, 0}, r * 1.02f, r * .86f, 6, false), m.cyl(p + vec3{0, y1, 0}, p + vec3{0, h, 0}, r * .92f, r * 1.42f, 4, false);
    return;
  }
  box({p.x - r * 1.38f, p.y, p.z - r * 1.38f}, {p.x + r * 1.38f, p.y + r * .30f, p.z + r * 1.38f}, 4);
  lathe(p, {{r * 1.34f, r * .30f}, {r * 1.36f, r * .48f}, {r * 1.13f, r * .66f}, {r * 1.17f, r * .86f}, {r, r * .98f}}, 10);
  for (int i = 0; i < F; i++) {
    auto q = [&](float t, float f, float R, float y) { return p + vec3{cosf(t) * R * f, y, sinf(t) * R * f}; };
    const float a = TAU * i / F, b = TAU * (i + .5f) / F, c = TAU * (i + 1) / F, y0 = r * .98f, R1 = r * .86f;
    m.quad(q(b, .91f, r, y0), q(a, 1, r, y0), q(a, 1, R1, y1), q(b, .91f, R1, y1)), m.quad(q(c, 1, r, y0), q(b, .91f, r, y0), q(b, .91f, R1, y1), q(c, 1, R1, y1));
  }
  const vec3 o = p + vec3{0, y1, 0};
  lathe(o, {{r * .96f, -r * .08f}, {r * .96f, r * .08f}, {r * .84f, r * .14f}, {r * .88f, r * 1.3f}, {r * 1.20f, r * 2.08f}}, 8);
  auto leaf = [&](float a, float w, float ya, float yb, float ra, float out) {
    const vec3 e{cosf(a), 0, sinf(a)}, s_{e.z * w, 0, -e.x * w}, A = o + e * ra + vec3{0, ya, 0}, B = o + e * (ra + out * .25f) + vec3{0, lerp(ya, yb, .74f), 0}, C = o + e * (ra + out) + vec3{0, yb, 0};
    m.quad(A - s_, A + s_, B + s_, B - s_), m.quad(B - s_, B + s_, C + s_ * .6f, C - s_ * .6f);
  };
  for (int i = 0; i < 8; i++) leaf(TAU * i / 8, r * .34f, r * .12f, r * .90f, r * .90f, r * .36f), leaf(TAU * (i + .5f) / 8, r * .34f, r * .5f, r * 1.48f, r * .92f, r * .40f);
  for (int i = 0; i < 4; i++) leaf(TAU * (i + .5f) / 4, r * .20f, r * 1.3f, r * 2.10f, r * .96f, r * .78f);
  box({p.x - r * 1.36f, p.y + h - r * .28f, p.z - r * 1.36f}, {p.x + r * 1.36f, p.y + h, p.z + r * 1.36f}, 8);
}
// A figure of a relief in few triangles, looking along +z. kind 0 stands, 1 lifts an arm, 2 kneels, 3 sits on the ground leaning towards +x; wings: an angel.
void madeleine_man(vec3 p, float h, float turn, int kind = 0, bool wings = false) {
  const mat4 keep = m.X;
  m.X = m.X * mAt(p, -turn) * mStretch({h, h, h});
  auto limb = [&](vec3 a, vec3 b, float r0, float r1) { m.cyl(a, b, r0, r1, nr ? 5 : 3, false); };
  if (!nr) {
    if (kind == 3) m.cyl({-.45f, .1f, 0}, {.25f, .42f, 0}, .12f, .15f, 4, false);
    else m.cyl({0, 0, 0}, {0, kind == 2 ? .66f : .97f, 0}, .19f, .07f, 4, false);
    m.X = keep;
    return;
  }
  vec3 s_{0, .76f, 0};  // the shoulders
  if (kind == 2) s_.y = .50f, limb({0, .10f, .02f}, {0, .13f, -.28f}, .11f, .06f), lathe({0, 0, 0}, {{.17f, 0}, {.13f, .22f}, {.14f, .46f}, {.05f, .58f}}, 7);
  else if (kind == 3) s_ = {.18f, .42f, 0}, limb({-.05f, .10f, .04f}, {-.38f, .24f, .06f}, .11f, .08f), limb({-.38f, .24f, .06f}, {-.62f, .04f, .06f}, .07f, .05f), limb({-.05f, .10f, 0}, {.18f, .44f, 0}, .12f, .13f), limb({.18f, .44f, 0}, {.22f, .52f, 0}, .10f, .04f);
  else lathe({0, 0, 0}, {{.17f, 0}, {.12f, .24f}, {.11f, .48f}, {.145f, .74f}, {.05f, .85f}}, 7);
  m.ball(s_ + vec3{.02f * (kind == 3), .16f, .01f}, {.058f, .076f, .066f}, 6, 5);
  for (float e : {-1.f, 1.f}) {
    const vec3 a = s_ + vec3{e * .13f, .01f, 0}, b = kind == 1 && e > 0 ? a + vec3{.10f, .13f, .06f} : a + vec3{e * .06f, -.19f, .05f}, c = kind == 1 && e > 0 ? b + vec3{-.02f, .20f, .04f} : kind == 2 ? s_ + vec3{e * .03f, -.06f, .22f} : b + vec3{-e * .06f, -.12f, .10f};
    limb(a, b, .044f, .035f), limb(b, c, .035f, .026f);
    if (!wings) continue;
    const vec3 A = s_ + vec3{e * .05f, .04f, -.06f}, B = s_ + vec3{e * .34f, .30f, -.10f}, C = s_ + vec3{e * .46f, -.12f, -.10f}, D = s_ + vec3{e * .12f, -.34f, -.06f};
    if (e > 0) m.quad(D, C, B, A); else m.quad(A, B, C, D);
  }
  m.X = keep;
}
// The flat gable of a temple front that looks along +z: a field `deep` metres behind the face zf, and over it a sloping cornice in two steps. w: half its width at the eaves, y: top of the level cornice, back: where its roof begins.
void madeleine_gable(float w, float y, float rise, float zf, float back, float t, float deep, Finish field) {
  const Finish trim = m.st;
  m.st = field;
  sheet({{-w, y, zf - deep}, {w, y, zf - deep}, {0, y + rise, zf - deep}});
  m.st = trim;
  auto slab = [&](float lo, float hi, float z, float e) {  // from lo to hi above the line of the slope, its front at z, e metres longer at the eaves
    const vec3 A{-w - e, y - e * rise / w, 0}, T{0, y + rise, 0}, B{w + e, y - e * rise / w, 0};
    for (int k_ = 0; k_ < 2; k_++) {
      const vec3 a = k_ ? T : A, b = k_ ? B : T;
      auto q = [&](vec3 p, float up, float z_) { return vec3{p.x, std::max(y + .01f, p.y + up), z_}; };
      m.quad(q(a, lo, z), q(b, lo, z), q(b, hi, z), q(a, hi, z)), m.quad(q(a, lo, zf - deep), q(b, lo, zf - deep), q(b, lo, z), q(a, lo, z)), m.quad(q(a, hi, z), q(b, hi, z), q(b, hi, back), q(a, hi, back));
    }
  };
  if (nr) slab(0, t * .45f, zf - .5f, 0), slab(t * .45f, t * .75f, zf - .1f, 0), slab(t * .75f, t, zf + .15f, .15f);
  else slab(0, t, zf, 0);
}
void madeleine() {
  const float S_ = 5, HX = 17.5f, HZ = 47.5f, R = .98f, F = 4.2f, H = 19.5f, YC = F + H, YE = YC + 4.1f;      // the axes of the columns; the floor, the heads of the columns, the top of the cornice
  const float PX = 20.4f, PZ = 50.4f, WX = 12.5f, ZF = 37.5f, ZB = -42.5f, EX = HX + .86f, EZ = HZ + .86f, rise = 5.9f;  // podium; hall; the beam on the columns; the gable
  const float fl = .021f, low = -2.2f, sw = 17.7f;                                                                       // sw: half the width of the stairs
  const Finish wall = stone(0xc6bca7, .72f, fl), trim = carved(0xd3c9b5, fl * 1.05f), shaft = carved(0xcfc5b1, fl * 1.1f), relief = carved(0xc7bca6, fl * 1.15f), inner = stone(0xb3a994, .72f, .018f), shade = carved(0x9f957f, .016f), stair = stone(0xbdb3a0, 0, .015f), roof = lead(0x87948f);
  const auto podium = Site::box(-PX, -PZ, PX, PZ), beam = Site::box(-EX, -EZ, EX, EZ), hall = Site::box(-WX, ZB, WX, ZF);
  // frames of the four sides: 0 south, 1 east, 2 north, 3 west; z' = 0 is the axis of the building
  auto sideTurn = [](int q) { return -q * PI / 2; };

  // ---- the podium with its stairs ----
  m.st = wall, prism(podium, low, F, false);
  m.st = trim;
  if (nr) mould(podium, {{0, low}, {.42f, low}, {.42f, .55f}, {.28f, .72f}, {.10f, .86f}, {0, .90f}}), mould(podium, {{0, F - .62f}, {.10f, F - .55f}, {.32f, F - .32f}, {.36f, F - .05f}, {.30f, F}, {0, F + .005f}});
  else mould(podium, {{.3f, low}, {.3f, .8f}, {0, .9f}}), mould(podium, {{0, F - .6f}, {.35f, F - .3f}, {.35f, F}, {0, F + .01f}});
  m.st = stone(0xb4aa97, .9f, .012f);
  m.quad({-PX, F, PZ}, {PX, F, PZ}, {PX, F, -PZ}, {-PX, F, -PZ});
  solid({-PX, low, -PZ}, {PX, F, PZ});
  const Finish riser = stone(0x8f8674, 0, .011f);
  auto flight = [&](float x0, float x1, float z0, float z1, float y0, float y1) {  // up from z0 (low) to z1; risers a little darker than treads, so that one sees the steps from the street
    const int n = nr ? std::max(1, (int)roundf((y1 - y0) / .16f)) : 3;
    const bool back = z1 > z0;
    for (int i = 0; i < n; i++) {
      const float a = lerp(z0, z1, (float)i / n), b = lerp(z0, z1, (i + 1.f) / n), h0 = i ? lerp(y0, y1, (float)i / n) : y0 - .6f, h1 = lerp(y0, y1, (i + 1.f) / n), l = back ? x1 : x0, r = back ? x0 : x1;
      m.st = nr ? riser : stair, m.quad({l, h0, a}, {r, h0, a}, {r, h1, a}, {l, h1, a});
      m.st = stair, m.quad({l, h1, a}, {r, h1, a}, {r, h1, b}, {l, h1, b});
    }
    steps(x0, x1, std::min(z0, z1), std::max(z0, z1), y0, y1, back ? 3 : 0, stair, false);
  };
  const float gf = ground(0, 62.6f) - .06f, gb = ground(0, -58.9f) - .06f, mid = (F + gf) * .5f;
  flight(-sw, sw, PZ + 4.6f, PZ, mid, F), flight(-sw, sw, PZ + 12.2f, PZ + 7.6f, gf, mid);
  m.st = stair, m.quad({-sw, mid, PZ + 7.6f}, {sw, mid, PZ + 7.6f}, {sw, mid, PZ + 4.6f}, {-sw, mid, PZ + 4.6f}), solid({-sw, low, PZ}, {sw, mid, PZ + 7.6f});
  flight(-sw, sw, -PZ - 8.5f, -PZ, gb, F);
  for (float e : {-1.f, 1.f})
    for (float z_ : {-1.f, 1.f}) {  // the blocks beside the stairs
      const float x0 = e > 0 ? sw : -PX, x1 = e > 0 ? PX : -sw, z0 = z_ > 0 ? PZ - .4f : -PZ - 8.8f, z1 = z_ > 0 ? PZ + 12.5f : -PZ + .4f;
      m.st = wall, box({x0, low, z0}, {x1, F, z1}, 4), solid({x0, low, z0}, {x1, F, z1});
      m.st = trim;
      const auto o = Site::box(x0, z0, x1, z1);
      if (nr) mould(o, {{0, low}, {.30f, low}, {.30f, .55f}, {.10f, .82f}, {0, .86f}}), mould(o, {{0, F - .62f}, {.10f, F - .55f}, {.32f, F - .32f}, {.37f, F + .03f}, {0, F + .035f}});
      else mould(o, {{0, F - .6f}, {.35f, F - .3f}, {.35f, F + .03f}, {0, F + .04f}});
    }
  if (nr)  // small windows of the vaults below, in the long sides
    for (int e = 1; e < 4; e += 2) {
      Turned t(*this, {0, 0, 0}, sideTurn(e));
      for (int i = 0; i < 9; i++) {
        const float c = (i - 4) * S_ * 2;
        m.st = trim, box({c - .95f, 1.35f, PX}, {c + .95f, 1.55f, PX + .08f}, 16), box({c - .95f, 2.65f, PX}, {c + .95f, 2.85f, PX + .08f}, 16), box({c - .95f, 1.55f, PX}, {c - .75f, 2.65f, PX + .08f}, 16 | 4 | 8), box({c + .75f, 1.55f, PX}, {c + .95f, 2.65f, PX + .08f}, 16 | 4 | 8);
        m.st = dark(), sheet({{c - .75f, 1.55f, PX + .03f}, {c + .75f, 1.55f, PX + .03f}, {c + .75f, 2.65f, PX + .03f}, {c - .75f, 2.65f, PX + .03f}});
      }
    }

  // ---- the columns ----
  m.st = shaft;
  auto col = [&](float x, float z) { madeleine_column({x, F, z}, R, H), solidRound({x, 0, z}, R * 1.25f, F - .5f, YC); };
  for (int i = 0; i < 8; i++) col(-HX + i * S_, HZ), col(-HX + i * S_, -HZ);
  for (int i = 1; i < 19; i++) col(-HX, -HZ + i * S_), col(HX, -HZ + i * S_);

  // ---- what they carry ----
  m.st = trim;
  if (nr) {
    mould(beam, {{0, YC}, {0, YC + .42f}, {.06f, YC + .43f}, {.06f, YC + .90f}, {.12f, YC + .91f}, {.12f, YC + 1.38f}, {.30f, YC + 1.52f}, {.30f, YC + 1.68f}, {.04f, YC + 1.70f}});
    m.st = relief, mould(beam, {{.04f, YC + 1.70f}, {.04f, YC + 2.72f}});
    m.st = trim, mould(beam, {{.04f, YC + 2.72f}, {.22f, YC + 2.80f}, {.26f, YC + 3.12f}, {1.02f, YC + 3.14f}, {1.05f, YC + 3.55f}, {1.16f, YC + 3.62f}, {1.38f, YC + 3.95f}, {1.38f, YE}, {0, YE + .02f}});
  } else mould(beam, {{0, YC}, {.1f, YC + 1.6f}, {.05f, YC + 2.7f}, {1.05f, YC + 3.2f}, {1.35f, YE}, {0, YE + .02f}});
  for (int q = 0; q < 4; q++) {
    Turned t(*this, {0, 0, 0}, sideTurn(q));
    const bool end = q == 0 || q == 2;
    const float L = end ? EX : EZ, Z = end ? EZ : EX, l = L - 1.72f, zi = Z - 1.72f, zw = q == 0 ? ZF : q == 2 ? -ZB : WX;  // the beam is 1.72 wide; behind it the ceiling as far as the wall
    m.st = shade;
    m.quad({-L, YC, zi}, {L, YC, zi}, {L, YC, Z}, {-L, YC, Z});
    m.quad({l, YC, zi}, {-l, YC, zi}, {-l, YC + .95f, zi}, {l, YC + .95f, zi});
    const float cl = end ? l : ZF;                                                                                  // the corners belong to the two ends
    m.quad({end ? -cl : q == 1 ? -ZF : ZB, YC + .95f, zw}, {end ? cl : q == 1 ? -ZB : ZF, YC + .95f, zw}, {end ? cl : q == 1 ? -ZB : ZF, YC + .95f, zi}, {end ? -cl : q == 1 ? -ZF : ZB, YC + .95f, zi});
    if (!nr) continue;
    m.st = inner;
    const int n = end ? 8 : 20;
    for (int i = end ? 1 : 2; i < n - 1; i++) {  // a beam from each column to the wall
      const float x = (i - (n - 1) * .5f) * S_;
      box({x - .62f, YC + .02f, zw}, {x + .62f, YC + .95f, zi}, 8 | 16 | 32);
    }
    if (q == 0) box({-l, YC + .02f, HZ - S_ - .62f}, {l, YC + .95f, HZ - S_ + .62f}, 8 | 1 | 2);
    m.st = trim;
    const int M = (int)(L * 2 / 1.25f);  // brackets under the cornice
    for (int i = 0; i <= M; i++) { const float x = -L + L * 2 * i / M; box({x - .20f, YC + 2.84f, Z + .22f}, {x + .20f, YC + 3.13f, Z + .92f}, 16 | 8); }
    m.st = relief;  // garlands along the frieze, and a head over each column
    const int G = end ? 7 : 19;
    for (int i = 0; i < G; i++)
      for (float e : {-.25f, .25f}) louvre_ring({(i - (G - 1) * .5f + e) * S_, YC + 2.62f, Z + .04f}, .52f, .26f, .12f, 5, PI, TAU);
    for (int i = 0; i <= G; i++) { const float x = (i - G * .5f) * S_; box({x - .20f, YC + 1.95f, Z + .04f}, {x + .20f, YC + 2.6f, Z + .22f}, 16); }
    if (end) continue;
    m.st = trim;  // small palm leaves along the gutter
    for (int i = 0; i < 38; i++) { const float x = (i - 18.5f) * 2.5f; m.quad({x - .22f, YE, Z + 1.28f}, {x + .22f, YE, Z + 1.28f}, {x + .16f, YE + .55f, Z + 1.22f}, {x - .16f, YE + .55f, Z + 1.22f}); }
  }

  // ---- roof and gables ----
  const float gw = EX + 1.38f;
  m.st = roof;
  m.quad({gw, YE, EZ}, {gw, YE, -EZ}, {0, YE + rise, -EZ}, {0, YE + rise, EZ}), m.quad({-gw, YE, -EZ}, {-gw, YE, EZ}, {0, YE + rise, EZ}, {0, YE + rise, -EZ});
  for (int q = 0; q < 2; q++) {
    Turned t(*this, {0, 0, 0}, q * PI);
    m.st = trim;
    madeleine_gable(gw, YE, rise, EZ + 1.38f, EZ - 1.5f, .95f, 1.5f, stone(0xc2b8a3, q ? .72f : 0, fl));
    if (nr) {  // brackets under the slopes as well
      const float a = atanf(rise / gw);
      for (float e : {-1.f, 1.f})
        for (int i = 1; i < 15; i++) {
          const float x = e * (gw - i * 1.31f), y = YE + rise * (1 - fabsf(x) / gw);
          m.quad({x - .2f, y - .28f + e * .2f * tanf(a), EZ + .55f}, {x + .2f, y - .28f - e * .2f * tanf(a), EZ + .55f}, {x + .2f, y - e * .2f * tanf(a), EZ + .55f}, {x - .2f, y + e * .2f * tanf(a), EZ + .55f});
        }
    }
  }
  {  // the Last Judgement: Christ, angels with trumpets, on his right the blessed, on his left the damned; the gable at the back is bare
    m.st = relief;
    const float z = EZ + .55f, y = YE + .02f;
    struct M_ { float x, h, turn; int kind; bool wings; };
    static const M_ T[] = {{0, 4.75f, 0, 1, false}, {-2.0f, 4.2f, .35f, 1, true}, {2.0f, 4.2f, -.35f, 1, true}, {-3.9f, 3.8f, .5f, 0, false}, {3.7f, 4.1f, .6f, 2, false}, {-5.5f, 3.6f, .2f, 0, true}, {5.6f, 3.6f, .4f, 1, true}, {-7.1f, 3.3f, .5f, 0, false}, {7.3f, 3.2f, .5f, 0, false},
                          {-8.6f, 2.9f, .3f, 1, false}, {8.8f, 2.8f, .9f, 0, false}, {-10.1f, 3.3f, .6f, 2, false}, {10.2f, 3.2f, -.6f, 2, false}, {-11.7f, 2.9f, .6f, 2, false}, {11.8f, 2.8f, .4f, 2, false}, {-14.0f, 2.3f, 0, 3, false}, {14.2f, 2.3f, PI, 3, false}};
    for (const M_ &q : T) madeleine_man({q.x, y, z}, q.h, q.turn, q.kind, q.wings);
    if (nr) box({-1.1f, y, z - .6f}, {1.1f, y + .35f, z + .4f}, 4), louvre_ring({0, y + 4.35f, z - .5f}, .62f, .16f, .1f, 10, 0, TAU);
  }

  // ---- the hall: a wall without windows, a saint in a niche behind every opening of the colonnade, 32 of them and two beside the door ----
  auto niche = [&](float c, float sill, float w, float spring, float z) {  // hollow, and who stands in it
    const float r = w * .5f, d = .85f;
    const int N = 6;
    m.st = shade;
    for (int j = 0; j < N; j++) {
      auto p = [&](int i, float y) { const float a = PI * i / N; return vec3{c - cosf(a) * r, y, z - sinf(a) * r * d}; };
      m.quad(p(j, sill), p(j + 1, sill), p(j + 1, spring), p(j, spring));
      for (int k_ = 0; k_ < 3; k_++) {
        auto s_ = [&](int i, int k__) { const float a = PI * i / N, b = PI / 2 * k__ / 3; return vec3{c - cosf(a) * cosf(b) * r, spring + sinf(b) * r, z - sinf(a) * cosf(b) * r * d}; };
        if (k_ < 2) m.quad(s_(j, k_), s_(j + 1, k_), s_(j + 1, k_ + 1), s_(j, k_ + 1)); else sheet({s_(j, 2), s_(j + 1, 2), s_(j, 3)});
      }
    }
    m.quad({c - r, sill, z}, {c + r, sill, z}, {c + r, sill, z - r * d}, {c - r, sill, z - r * d});
    m.st = trim;
    louvre_ring({c, spring, z}, r, .26f, .12f, 8);
    for (float e : {-1.f, 1.f}) box({c + e * (r + .13f) - .13f, sill, z}, {c + e * (r + .13f) + .13f, spring, z + .12f}, 16 | 4 | 8);
    box({c - r - .5f, sill - .35f, z}, {c + r + .5f, sill, z + .38f}, 16);
    m.st = relief, box({c - .5f, sill, z - .75f}, {c + .5f, sill + .25f, z + .05f}, 4);
  };
  for (int q = 0; q < 4; q++) {
    Turned t(*this, {0, 0, 0}, sideTurn(q));
    const bool end = q == 0 || q == 2;
    const float Z = q == 0 ? ZF : q == 2 ? -ZB : WX, x0 = end ? -WX : q == 1 ? -ZF : ZB, x1 = end ? WX : q == 1 ? -ZB : ZF, y1 = YC + .95f, sill = F + 5.2f, w = 2.0f, sp = sill + 3.4f;
    if (!nr) {
      m.st = inner, m.quad({x0, F, Z}, {x1, F, Z}, {x1, y1, Z}, {x0, y1, Z});
      if (end) continue;
      m.st = shade;
      for (int i = 0; i < 16; i++) { const float c = x0 + (i + .5f) * S_; m.quad({c - 1, sill, Z + .15f}, {c + 1, sill, Z + .15f}, {c + 1, sp + .8f, Z + .15f}, {c - 1, sp + .8f, Z + .15f}); }
      continue;
    }
    m.st = inner;
    if (!end) {
      pierced(x0, x1, F, y1, Z, 16, w, sill, sp);
      for (int i = 0; i < 16; i++) niche(x0 + (i + .5f) * S_, sill, w, sp, Z), louvre_man({x0 + (i + .5f) * S_, sill + .25f, Z - .30f}, 3.1f, 0, i + q);
    } else if (q == 0) {
      const float c = 8.4f, e = 11.2f;  // a niche on each side of the door
      pierced(-e, -c + (e - c), F, y1, Z, 1, w, sill, sp), pierced(c - (e - c), e, F, y1, Z, 1, w, sill, sp);
      m.st = inner, m.quad({-WX, F, Z}, {-e, F, Z}, {-e, y1, Z}, {-WX, y1, Z}), m.quad({e, F, Z}, {WX, F, Z}, {WX, y1, Z}, {e, y1, Z}), m.quad({-c + (e - c), F, Z}, {c - (e - c), F, Z}, {c - (e - c), y1, Z}, {-c + (e - c), y1, Z});
      for (float s_ : {-1.f, 1.f}) niche(s_ * c, sill, w, sp, Z), louvre_man({s_ * c, sill + .25f, Z - .30f}, 3.1f, 0, s_ > 0);
    } else m.quad({x0, F, Z}, {x1, F, Z}, {x1, y1, Z}, {x0, y1, Z});
    m.st = trim;
    if (end) for (float e : {-1.f, 1.f}) box({e * (WX - .75f) - .8f, F, Z}, {e * (WX - .75f) + .8f, y1, Z + .22f}, 16 | 4 | 8);
  }
  if (nr) m.st = trim, mould(hall, {{.5f, F}, {.5f, F + 1.0f}, {.36f, F + 1.15f}, {.30f, F + 1.5f}, {0, F + 1.6f}}), mould(hall, {{0, YC - .5f}, {.1f, YC - .45f}, {.3f, YC - .1f}, {.3f, YC + .2f}, {0, YC + .25f}}), mould(hall, {{0, F + 12.0f}, {.16f, F + 12.05f}, {.16f, F + 12.35f}, {0, F + 12.4f}});
  solid({-WX, F - .5f, ZB}, {WX, YC, ZF});

  // ---- the bronze doors, 10.5 m high, with the Ten Commandments ----
  {
    const float dw = 2.6f, dh = 10.5f, Z = ZF;
    m.st = trim;
    const float o = nr ? .35f : .3f;
    for (float e : {-1.f, 1.f}) box({e * (dw + .45f) - .45f, F, Z}, {e * (dw + .45f) + .45f, F + dh, Z + o + .28f}, 16 | 4 | 8);
    box({-dw - .9f, F + dh, Z}, {dw + .9f, F + dh + .9f, Z + o + .28f}, 16), box({-dw - 1.5f, F + dh + .9f, Z}, {dw + 1.5f, F + dh + 1.5f, Z + 1.35f}, 16);
    if (nr) for (float e : {-1.f, 1.f}) box({e * (dw + 1.15f) - .22f, F + dh - .9f, Z}, {e * (dw + 1.15f) + .22f, F + dh + .9f, Z + .95f}, 16);
    const Finish br = S(0x39443a, M_METAL, .5f, .010f, .45f), br2 = S(0x4d5a4a, M_METAL, .45f, .012f, .5f);
    m.st = br, sheet({{-dw, F, Z + .06f}, {dw, F, Z + .06f}, {dw, F + dh, Z + .06f}, {-dw, F + dh, Z + .06f}});
    if (nr) {
      m.st = br2;
      box({-.07f, F, Z + .06f}, {.07f, F + 8.0f, Z + .20f}, 16 | 4), box({-dw, F + 8.0f, Z + .06f}, {dw, F + 8.25f, Z + .24f}, 16);
      for (float e : {-1.f, 1.f}) box({e * (dw - .12f) - .12f, F, Z + .06f}, {e * (dw - .12f) + .12f, F + dh, Z + .18f}, 16 | 4 | 8);
      Rng r(11);
      for (int c = 0; c < 2; c++)
        for (int l = 0; l < 5; l++) {
          const float x = c ? .28f : -dw + .36f, X = x + dw - .64f, y = l < 4 ? F + .45f + l * 1.86f : F + 8.45f, Y = y + (l < 4 ? 1.62f : 1.75f);
          m.st = br2, box({x, y, Z + .06f}, {X, y + .09f, Z + .15f}, 16), box({x, Y - .09f, Z + .06f}, {X, Y, Z + .15f}, 16), box({x, y, Z + .06f}, {x + .09f, Y, Z + .15f}, 16), box({X - .09f, y, Z + .06f}, {X, Y, Z + .15f}, 16);
          for (int i = 0; i < 3; i++) {
            const float px = lerp(x + .42f, X - .42f, i / 2.f) + r.r(-.08f, .08f), h = r.r(.80f, 1.12f), lean = r.r(-.14f, .14f), e = r.chance(.5f) ? 1.f : -1.f;
            m.cyl({px, y + .10f, Z + .05f}, {px + lean, y + h, Z + .10f}, .22f, .13f, 5, false), m.ball({px + lean * 1.2f, y + h + .10f, Z + .13f}, {.08f, .11f, .08f}, 5, 4);
            m.cyl({px + lean + e * .10f, y + h - .06f, Z + .12f}, {px + lean + e * .34f, y + h + r.r(-.35f, .25f), Z + .14f}, .05f, .04f, 3, false);
          }
        }
    }
  }
  if (!nr) return;
  lamp({0, F + 6, HZ - 5}, vec3{1, .76f, .46f} * 10, 34), lamp({0, F + 6, -HZ + 2.5f}, vec3{1, .76f, .46f} * 7, 26);
  for (float e : {-1.f, 1.f}) for (float z : {-22.f, 14.f}) lamp({e * 15, F + 3.5f, z}, vec3{1, .76f, .46f} * 6, 26);

  // ---- the flower market on its east side: green huts with awnings ----
  static const unsigned bloom[6] = {0xc8384a, 0xe8b83a, 0xe8e2d8, 0xb04a9a, 0xe07a3a, 0x7a5ab8};
  Rng r(4);
  for (int i = 0; i < 5; i++) {
    const float z = -20 + i * 10.f, x0 = 27.6f, x1 = 30.4f, y0 = ground(29, z), L = 3.1f;
    const Finish green = S(0x2a4f40, M_PLAIN, .6f), leaf_ = S(0x3f6a34, M_PLAIN, .9f);
    m.st = green;
    box({x0, y0 - .4f, z - L}, {x1, y0 + 2.6f, z + L}, 4);
    box({x0 - .25f, y0 + 2.6f, z - L - .25f}, {x1 + .25f, y0 + 2.78f, z + L + .25f}), hip(x0 - .1f, z - L - .1f, x1 + .1f, z + L + .1f, y0 + 2.78f, 1.4f, .7f, green);
    solid({x0, y0 - .5f, z - L}, {x1, y0 + 3.0f, z + L});
    Turned t(*this, {x1, y0, z}, -PI / 2);  // open towards the street
    m.st = dark(0x181c18), sheet({{-L + .35f, .85f, .03f}, {L - .35f, .85f, .03f}, {L - .35f, 2.25f, .03f}, {-L + .35f, 2.25f, .03f}});
    m.st = S(i & 1 ? 0x2c5a44 : 0xd8d2c0, M_CLOTH, .9f);
    m.quad({-L, 1.98f, 1.7f}, {L, 1.98f, 1.7f}, {L, 2.5f, .02f}, {-L, 2.5f, .02f}), m.quad({L, 1.97f, 1.7f}, {-L, 1.97f, 1.7f}, {-L, 2.49f, .02f}, {L, 2.49f, .02f});
    m.st = wood(0x5a4630), box({-L, 0, .05f}, {L, .42f, 1.35f}, 4 | 16), box({-L, .42f, .05f}, {L, .78f, .7f}, 4 | 16);
    for (int row = 0; row < 2; row++) {
      const float y = row ? .78f : .42f, z_ = row ? .38f : 1.0f;
      m.st = leaf_, box({-L + .1f, y, z_ - .24f}, {L - .1f, y + .16f, z_ + .24f}, 4 | 16);
      for (int j = 0; j < 7; j++) m.st = S(bloom[r.i(6)], M_PLAIN, .9f), m.ball({-L + .45f + j * (L * 2 - .9f) / 6, y + .2f, z_}, {.38f, .20f, .26f}, 6, 3);
    }
  }
}
