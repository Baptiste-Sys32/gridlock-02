// The Opera of Charles Garnier: from front to back the stairs, the block of the great foyer with its loggia (z 45 to 61), the staircase, the auditorium under its
// copper dome (round z = 0, a round pavilion on either side), the stage house with Apollo on its gable (z -24 to -52), the offices and their court. Part 0 is what
// lies before z = 20.
static constexpr unsigned OPERA_WALL = 0xcbbfa8, OPERA_TRIM = 0xd8ceb9, OPERA_COPPER = 0x5f8776;
static Finish opera_glass(bool lit) { return lit ? S(0x3a3735, M_MONUMENT, .86f, .8f, 0) : S(0x3c342c, M_METAL, .14f, 0, .85f); }  // dark by day; at night some have light behind them
// A round-headed window on a wall whose face is at z = 0 of the present frame, with fewer corners than opening(); c: the middle of its sill
void opera_window(vec3 c, float w, float h, Finish pane, float frame, float out) {
  const Finish wall = m.st;
  const int seg = nr ? 7 : 4;
  std::vector<vec2> in{{w * .5f, 0}}, o{{w * .5f + frame, 0}};  // its edge from the foot on the right over the head to the foot on the left
  for (int i = 0; i <= seg; i++) { const vec2 e{cosf(PI * i / seg), sinf(PI * i / seg)}; in.push_back(vec2{0, h - w * .5f} + e * (w * .5f)), o.push_back(vec2{0, h - w * .5f} + e * (w * .5f + frame)); }
  in.push_back({-w * .5f, 0}), o.push_back({-w * .5f - frame, 0});
  auto p = [&](vec2 q, float z) { return c + vec3{q.x, q.y, z}; };
  if (nr && frame > 0)
    for (size_t i = 0; i + 1 < in.size(); i++) m.quad(p(in[i], out), p(o[i], out), p(o[i + 1], out), p(in[i + 1], out)), m.quad(p(o[i], out), p(o[i], 0), p(o[i + 1], 0), p(o[i + 1], out)), m.quad(p(in[i], 0), p(in[i], out), p(in[i + 1], out), p(in[i + 1], 0));
  m.st = pane;
  std::vector<vec3> q{p(in.back(), .03f)};
  for (size_t i = 0; i + 1 < in.size(); i++) q.push_back(p(in[i], .03f));
  sheet(q);
  m.st = wall;
}
// A companion in a group or a bearer of lamps: a figure() with half its triangles, one arm up if `raise`
void opera_figure(vec3 p, float h, float turn, bool raise) {
  const mat4 keep = m.X;
  m.X = m.X * mAt(p, -turn) * mStretch({h, h, h});
  lathe({0, 0, 0}, {{.17f, 0}, {.12f, .36f}, {.10f, .60f}, {.13f, .76f}, {.05f, .84f}, {.04f, .88f}}, 7);
  m.ball({0, .93f, .01f}, {.055f, .068f, .062f}, 6, 4);
  auto limb = [&](vec3 a, vec3 b) { m.cyl(a, b, .038f, .028f, 5, false); };
  limb({-.12f, .79f, 0}, {-.16f, .60f, .05f}), limb({-.16f, .60f, .05f}, {-.05f, .56f, .16f});
  if (raise) limb({.12f, .79f, 0}, {.20f, .94f, .04f}), limb({.20f, .94f, .04f}, {.17f, 1.14f, .06f});
  else limb({.12f, .79f, 0}, {.17f, .61f, .04f}), limb({.17f, .61f, .04f}, {.13f, .46f, .12f});
  m.X = keep;
}
// A column of the great order, simpler than column() since there are so many
void opera_column(vec3 p, float r, float h, Finish shaft, Finish cap) {
  const Finish keep = m.st;
  m.st = shaft;
  if (!nr) { m.cyl(p, p + vec3{0, h, 0}, r * 1.05f, r * .95f, 6, false); m.st = keep; return; }
  const float c = r * 2.1f;
  box({p.x - r * 1.35f, p.y, p.z - r * 1.35f}, {p.x + r * 1.35f, p.y + r * .4f, p.z + r * 1.35f}, 4);
  lathe(p, {{r * 1.28f, r * .4f}, {r, r * .9f}, {r * .85f, h - c}}, r > .4f ? 12 : 8);
  m.st = cap, lathe(p, {{r * .9f, h - c}, {r * 1.15f, h - c * .62f}, {r * 1.02f, h - c * .58f}, {r * 1.45f, h - c * .1f}}, r > .4f ? 10 : 7);
  m.st = keep, box({p.x - r * 1.42f, p.y + h - c * .16f, p.z - r * 1.42f}, {p.x + r * 1.42f, p.y + h, p.z + r * 1.42f}, 8);
}
void opera_square(vec3 c, Finish pane) {  // a small window of the attic
  if (nr) box({c.x - .95f, c.y - .2f, c.z}, {c.x + .95f, c.y + 1.7f, c.z + .09f}, 16);
  const Finish keep = m.st;
  const float z = c.z + (nr ? .12f : .03f);
  m.st = pane, m.quad({c.x - .72f, c.y, z}, {c.x + .72f, c.y, z}, {c.x + .72f, c.y + 1.5f, z}, {c.x - .72f, c.y + 1.5f, z}), m.st = keep;
}
void opera_rail(float x, float z) {  // the parapet of one window
  box({x - 1.35f, 11.2f, z - .14f}, {x + 1.35f, 11.4f, z + .14f}, 16 | 4), box({x - 1.35f, 12.1f, z - .16f}, {x + 1.35f, 12.28f, z + .16f}, 16);
  for (int i = 0; i < 4; i++) m.cyl({x - 1.05f + i * .7f, 11.4f, z}, {x - 1.05f + i * .7f, 12.1f, z}, .14f, .09f, 5, false);
}
// One long side: a face at z = 0 of the present frame from -L/2 to L/2 with n bays; a rusticated ground floor, tall round-headed windows between pilasters, and with `attic` a low storey over the cornice.
void opera_wall(float L, int n, bool attic, int seed) {
  const float h = L * .5f, P = L / n;
  Rng r(seed + 40);
  m.st = stone(OPERA_WALL, .62f, .016f);
  m.quad({-h, -2.2f, 0}, {h, -2.2f, 0}, {h, attic ? 24.4f : 22.2f, 0}, {-h, attic ? 24.4f : 22.2f, 0});
  const Finish wall = m.st, trim = carved(OPERA_TRIM, .018f);
  box({-h, -2.2f, 0}, {h, 1.5f, .28f}, 16 | 4);
  for (int i = 0; i < n; i++) {
    const float c = -h + P * (i + .5f);
    m.st = trim;
    opera_window({c, 2.5f, 0}, 2.0f, 5.6f, opera_glass(r.chance(.3f)), .34f, .14f);
    opera_window({c, 12.4f, 0}, 2.3f, 6.6f, opera_glass(r.chance(.6f)), .36f, .2f);
    if (attic) opera_square({c, 22.1f, 0}, opera_glass(r.chance(.3f)));
    if (nr) {
      box({c - 1.5f, 19.0f, 0}, {c + 1.5f, 19.35f, .4f}, 16);
      m.st = gold(.01f), m.ball({c, 18.75f, .25f}, {.28f, .38f, .22f}, 5, 3);  // a gilded head on the keystone
      m.st = opera_glass(false), box({c - .05f, 12.4f, .03f}, {c + .05f, 18.4f, .10f}, 16 | 4), box({c - 1.1f, 16.2f, .03f}, {c + 1.1f, 16.35f, .11f}, 16);
      m.st = trim, opera_rail(c, .22f);
    }
  }
  for (int i = 0; i <= n; i++) {
    const float x = clampf(-h + P * i, -h + .62f, h - .62f);
    m.st = trim;
    if (nr) pilaster({x, 11.2f, 0}, .95f, 8.4f, .3f), m.st = wall, box({x - .62f, 1.5f, 0}, {x + .62f, 10.3f, .16f}, 16 | 4 | 8);
    else if (i % 2 == 0) box({x - .6f, 11.2f, 0}, {x + .6f, 19.8f, .3f}, 16 | 4 | 8);
  }
}
// A pavilion half round on a flank, with a dome of its own. s: 1 the one of the season ticket holders, -1 the one of the Emperor
void opera_round(int s) {
  const vec3 c{s * 40.f, 0, 0};
  const float R = 10.6f, a0 = (s > 0 ? 0 : PI) - 2.1f, a1 = a0 + 4.2f;
  const int seg = nr ? 30 : 12;
  const Finish wall = stone(OPERA_WALL, .62f, .016f), trim = carved(OPERA_TRIM, .018f);
  if (!nr) {
    m.st = wall, lathe(c, {{R, -2.2f}, {R, 20.4f}}, seg, a0, a1);
    m.st = trim, lathe(c, {{R, 20.4f}, {R + .8f, 21.5f}, {R - .5f, 21.6f}, {R - .5f, 25.1f}}, seg, 0, TAU);
  } else {
    m.st = wall, lathe(c, {{R + .3f, -2.2f}, {R + .3f, 1.5f}, {R, 1.6f}, {R, 10.3f}}, seg, a0, a1), lathe(c, {{R, 11.2f}, {R, 20.0f}}, seg, a0, a1), lathe(c, {{R - .5f, 21.6f}, {R - .5f, 24.4f}}, seg, a0, a1);
    m.st = trim;
    lathe(c, {{R, 10.3f}, {R + .5f, 10.6f}, {R + .5f, 11.2f}, {R, 11.22f}}, seg, a0, a1), lathe(c, {{R, 20.0f}, {R + .3f, 20.2f}, {R + .9f, 20.9f}, {R + .9f, 21.5f}, {R - .5f, 21.62f}}, seg, a0, a1);
    lathe(c, {{R - .5f, 24.4f}, {R - .1f, 24.7f}, {R - .1f, 25.1f}, {R - 1.4f, 25.2f}}, seg, 0, TAU);
  }
  for (int j = -3; j <= 2; j++) {
    const float st = .70f;
    if (j > -3) {
      Turned t(*this, c, -s * PI / 2 + j * st);
      m.st = trim;
      const bool door = j == 0;
      opera_window({0, door ? -.6f : 2.5f, R + .02f}, door ? 3.0f : 2.4f, door ? 8.6f : 5.8f, door ? wood(0x3a281a) : opera_glass(j & 1), .4f, .2f);
      opera_window({0, 12.4f, R + .02f}, 2.6f, 6.6f, opera_glass(j != 1), .4f, .2f);
      opera_square({0, 22.1f, R - .46f}, opera_glass(false));
      if (nr) {
        m.st = gold(.01f), m.ball({0, 18.8f, R + .3f}, {.3f, .4f, .24f}, 5, 3);
        m.st = trim, opera_rail(0, R + .3f);
      }
    }
    Turned t(*this, c, -s * PI / 2 + (j + .5f) * st);
    m.st = trim;
    if (nr) for (float x : {-.75f, .75f}) opera_column({x, 11.2f, R + .35f}, .34f, 8.8f, trim, trim);
    if (nr) m.st = wall, box({-1.3f, 1.5f, R - .1f}, {1.3f, 10.3f, R + .25f}, 16 | 4);
  }
  const std::vector<vec2> dome = bowl(R - 1.2f, 6.4f, nr ? 7 : 3, 1.3f);
  const vec3 d = c + vec3{0, 25.2f, 0};
  m.st = copper(OPERA_COPPER), lathe(d, dome, nr ? 28 : 12);
  if (nr) ribs(d, dome, 14, .5f, .16f);
  lathe(d + vec3{0, 6.4f, 0}, nr ? std::vector<vec2>{{1.3f, 0}, {1.3f, 1.3f}, {1.7f, 1.4f}, {1.1f, 2.1f}, {.25f, 2.8f}} : std::vector<vec2>{{1.3f, 0}, {1.5f, 1.4f}, {.25f, 2.8f}}, nr ? 12 : 5);
  m.st = gold(.02f), nr ? lathe(d + vec3{0, 9.2f, 0}, {{.25f, 0}, {.45f, .5f}, {.12f, 1.0f}, {0, 2.2f}}, 8) : m.cyl(d + vec3{0, 9.0f, 0}, d + vec3{0, 11.2f, 0}, .4f, .1f, 3, false);
  solidRound(c, R + .3f, -3, 25);
}
void opera_front() {
  const float W = 29, Z = 60, ZP = 60.9f, ZG = 45, XG = 35.1f, P = 7.75f, Y0 = 1.75f, w = 4.1f, spring = 6.75f;
  const float XP = 17.5f, back = 56.4f, zb = 54.6f;  // where the end pavilions begin; the doors under the arches; the back wall of the loggia
  const Finish wall = stone(OPERA_WALL, .62f, .022f), trim = carved(OPERA_TRIM, .024f), relief = carved(0xd8cdb6, .026f), gild = gold(.03f);
  const Finish green = S(0x3c5a4c, M_PLAIN, .35f), pink = S(0xa87464, M_PLAIN, .35f, .008f), panel = S(0x8a5442, M_PLAIN, .4f, .008f);
  auto pave = [&](int i) { return i == 0 || i == 6; };  // the bays of the end pavilions
  const std::vector<vec2> path{{-W, ZG}, {-W, ZP}, {-XP, ZP}, {-XP, Z}, {XP, Z}, {XP, ZP}, {W, ZP}, {W, ZG}};
  auto inset = [&](float d) { return std::vector<vec2>{{-W + d, ZG}, {-W + d, ZP - d}, {-XP - d, ZP - d}, {-XP - d, Z - d}, {XP + d, Z - d}, {XP + d, ZP - d}, {W - d, ZP - d}, {W - d, ZG}}; };
  // ---- the stairs, all round the front, wider in three goes
  const std::vector<vec2> top{{-31.2f, ZG}, {-31.2f, 58.5f}, {-25.5f, 65.3f}, {-16.5f, 65.3f}, {-16.5f, 72.5f}, {16.5f, 72.5f}, {16.5f, 65.3f}, {25.5f, 65.3f}, {31.2f, 58.5f}, {31.2f, ZG}};
  const int N = nr ? 9 : 3;
  const float run = 2.43f;
  std::vector<vec2> prof{{run, -1.2f}};
  for (int i = 0; i < N; i++) prof.push_back({run * (N - i) / N, .4f + (Y0 - .4f) * (i + 1) / N}), prof.push_back({run * (N - 1 - i) / N, .4f + (Y0 - .4f) * (i + 1) / N});
  prof.pop_back(), prof.push_back({0, Y0});
  m.st = stone(0xc4bba8, 0, .006f), mould(top, prof, false);
  m.st = stone(0xc9c0ae, .8f, .006f), prism(top, 0, Y0, true, false);
  if (nr) {
    solid({-16.5f, -1, 58}, {16.5f, Y0, 72.5f}), solid({-25.5f, -1, 58}, {25.5f, Y0, 65.3f}), solid({-31.2f, -1, ZG}, {31.2f, Y0, 58.5f});
    const Finish none = m.st;
    steps(-17.3f, 17.3f, 72.5f, 72.5f + run, .4f, Y0, 0, none, false);
    for (float s : {-1.f, 1.f}) {
      solidPrism({{s * 25.5f, 58.5f}, {s * 31.2f, 58.5f}, {s * 25.5f, 65.3f}}, -1, Y0);
      steps(s > 0 ? 16.5f : -16.5f - run, s > 0 ? 16.5f + run : -16.5f, 65.3f + run, 73.3f, .4f, Y0, s > 0 ? 2 : 1, none, false);
      steps(s > 0 ? 16.5f : -26.3f, s > 0 ? 26.3f : -16.5f, 65.3f, 65.3f + run, .4f, Y0, 0, none, false);
      steps(s > 0 ? 31.2f : -31.2f - run, s > 0 ? 31.2f + run : -31.2f, ZG, 59.2f, .4f, Y0, s > 0 ? 2 : 1, none, false);
      const vec2 a{s * 31.2f, 58.5f}, b{s * 25.5f, 65.3f}, o = norm(vec2{s * 6.8f, 5.7f}), mid = (a + b) * .5f + o * (run * .5f);  // the slanting flight
      const vec3 q = at({mid.x, 0, mid.y});
      const int i = k.solid(SOL_STEPS, {q.x, 0, q.z}, {run * .5f, 0, len(b - a) * .5f}, yaw + atan2f(-o.y, -o.x), base - .1f, base + .4f, base + Y0, SF_CONCRETE);
      k.sol[i].R = 9;
    }
  }
  // ---- the ground floor: seven arches
  m.st = wall;
  pierced(-2.5f * P, 2.5f * P, Y0 - .2f, 11.2f, Z, 5, w, Y0, spring);
  for (float s : {-1.f, 1.f}) {
    pierced(s > 0 ? XP : -W, s > 0 ? W : -XP, Y0 - .2f, 11.2f, ZP, 1, w, Y0, spring);
    if (s > 0) m.quad({XP, 0, Z}, {XP, 0, ZP}, {XP, 11.2f, ZP}, {XP, 11.2f, Z});  // the step between the two planes, on its inner side
    else m.quad({-XP, 0, ZP}, {-XP, 0, Z}, {-XP, 11.2f, Z}, {-XP, 11.2f, ZP});
  }
  for (int i = 0; i < 7; i++) {
    const float c = (i - 3) * P, z = pave(i) ? ZP : Z;
    m.st = wall, reveal(c, w, Y0, spring, back, z);
    archPane(c, w, Y0, spring, back, S(0x2c2118, M_METAL, .3f, .22f, .55f));
    if (nr) {
      m.st = S(0x5a4526, M_METAL, .4f, .05f, .7f);  // bronze gates
      for (int j = -2; j <= 2; j++) box({c + j * .95f - .06f, Y0, back + .03f}, {c + j * .95f + .06f, spring, back + .14f}, 16);
      box({c - w * .5f, spring - .1f, back + .03f}, {c + w * .5f, spring + .12f, back + .18f}, 16), box({c - w * .5f, Y0, back + .03f}, {c + w * .5f, Y0 + .9f, back + .10f}, 16);
      m.st = trim;
      const int n = 12;
      for (int j = 0; j < n; j++) {  // the archivolt
        const vec2 a = arch((float)j / n, w, false), b = arch((j + 1.f) / n, w, false), A = a * 1.2f, B = b * 1.2f;
        m.quad({c + a.x, spring + a.y, z + .14f}, {c + b.x, spring + b.y, z + .14f}, {c + B.x, spring + B.y, z + .14f}, {c + A.x, spring + A.y, z + .14f}), m.quad({c + A.x, spring + A.y, z + .14f}, {c + B.x, spring + B.y, z + .14f}, {c + B.x, spring + B.y, z}, {c + A.x, spring + A.y, z});
      }
      m.st = relief, m.ball({c, spring + w * .5f + .25f, z + .2f}, {.42f, .6f, .35f}, 7, 5);  // the keystone, a head
      for (float e : {-1.f, 1.f}) m.st = trim, box({c + e * w * .5f - .32f, spring - .28f, z}, {c + e * w * .5f + .32f, spring + .06f, z + .2f}, 16);
    }
  }
  for (int i = 0; i < 8; i++) {  // the piers: in the middle a statue with a medallion over it, before the pavilions a group on a pedestal
    const float c = (i - 3.5f) * P, z = i < 2 || i > 5 ? ZP : Z;
    solid({c - P * .5f + w * .5f, -1, back}, {c + P * .5f - w * .5f, 26, z});
    m.st = trim;
    if (nr) box({c - 1.7f, Y0 - .2f, z}, {c + 1.7f, Y0 + .7f, z + .22f}, 16 | 4);
    if (i < 2 || i > 5) {
      box({c - 1.45f, Y0 - .2f, z}, {c + 1.45f, Y0 + 2.0f, z + (nr ? 1.7f : 1.5f)}, 16 | 4), solid({c - 1.45f, -1, z}, {c + 1.45f, 6.5f, z + 1.7f});
      m.st = relief;
      if (nr) {
        box({c - 1.55f, Y0 + 1.75f, z}, {c + 1.55f, Y0 + 2.0f, z + 1.85f}, 16);
        figure({c, Y0 + 2.3f, z + .75f}, 4.1f, 0, i == 0 || i == 7 ? WINGS : RAISE);
        opera_figure({c - .85f, Y0 + 2.0f, z + 1.05f}, 3.0f, -.5f, i & 1), opera_figure({c + .85f, Y0 + 2.0f, z + 1.05f}, 3.0f, .5f, !(i & 1));
        box({c - 1.0f, Y0 + 2.0f, z}, {c + 1.0f, Y0 + 5.0f, z + .5f}, 16);
      } else box({c - 1.0f, Y0 + 2.0f, z}, {c + 1.0f, Y0 + 5.4f, z + 1.1f}, 16 | 4), box({c - .5f, Y0 + 5.4f, z}, {c + .5f, Y0 + 6.6f, z + .8f}, 16 | 4);
    } else {
      box({c - .75f, Y0 - .2f, z}, {c + .75f, Y0 + 1.7f, z + .95f}, 16 | 4), solid({c - .75f, -1, z}, {c + .75f, 5, z + .95f});
      m.st = relief;
      if (nr) figure({c, Y0 + 1.7f, z + .5f}, 2.9f, 0, i & 1 ? STAND : RAISE);
      else box({c - .45f, Y0 + 1.7f, z}, {c + .45f, Y0 + 4.4f, z + .6f}, 16 | 4);
      if (nr) m.st = trim, m.cyl({c, 8.7f, z - .02f}, {c, 8.7f, z + .2f}, 1.0f, .95f, 16), m.st = relief, m.ball({c, 8.7f, z + .2f}, {.45f, .6f, .22f}, 7, 5);
    }
  }
  m.st = trim, cornice(path, 11.2f, .6f, 1.0f, false);
  // ---- the loggia: pairs of tall columns, between them a lower order that carries a wall with the heads of the composers
  m.st = trim, m.quad({-W, 11.2f, ZP}, {W, 11.2f, ZP}, {W, 11.2f, zb}, {-W, 11.2f, zb});
  m.st = stone(0xcdb98e, 0, .050f), m.quad({-W, 11.2f, zb}, {W, 11.2f, zb}, {W, 22.2f, zb}, {-W, 22.2f, zb});  // its back wall, and its ceiling of gold mosaic
  m.quad({W - .25f, 11.2f, zb}, {W - .25f, 11.2f, ZP}, {W - .25f, 22.2f, ZP}, {W - .25f, 22.2f, zb}), m.quad({-W + .25f, 11.2f, ZP}, {-W + .25f, 11.2f, zb}, {-W + .25f, 22.2f, zb}, {-W + .25f, 22.2f, ZP});
  m.st = S(0xb88a3c, M_MONUMENT, .5f, .050f);
  m.quad({-W, 22.2f, zb}, {W, 22.2f, zb}, {W, 22.2f, ZP - .3f}, {-W, 22.2f, ZP - .3f});
  m.st = wall, m.quad({W - .25f, 11.2f, ZP}, {W, 11.2f, ZP}, {W, 22.2f, ZP}, {W - .25f, 22.2f, ZP}), m.quad({-W, 11.2f, ZP}, {-W + .25f, 11.2f, ZP}, {-W + .25f, 22.2f, ZP}, {-W, 22.2f, ZP});
  for (int i = 0; i < 7; i++) {
    const float c = (i - 3) * P, z = pave(i) ? ZP : Z, zs = z - 1.9f, a = c - P * .5f + 1.55f, b = c + P * .5f - 1.55f;
    m.st = trim;
    opera_window({c, 11.3f, zb}, 2.6f, 7.4f, opera_glass(true), .34f, .12f);
    if (nr) m.st = S(0x6a5230, M_METAL, .4f, 0, .6f), box({c - .06f, 11.3f, zb + .03f}, {c + .06f, 18.6f, zb + .1f}, 16 | 4), box({c - 1.3f, 16.0f, zb + .03f}, {c + 1.3f, 16.15f, zb + .11f}, 16), box({c - 1.3f, 13.6f, zb + .03f}, {c + 1.3f, 13.7f, zb + .1f}, 16);
    m.st = green;
    if (nr) balustrade({a, 11.2f, z - .75f}, {b, 11.2f, z - .75f}, 1.15f, .42f);
    else box({a, 11.2f, z - .8f}, {b, 12.3f, z - .7f}, 1 | 2 | 4 | 16);
    m.st = wall, box({c - 2.0f, 18.5f, zs - .8f}, {c + 2.0f, 22.2f, zs - .05f}, 1 | 2 | 8);
    m.st = trim, box({c - 2.0f, 17.8f, zs - .7f}, {c + 2.0f, 18.5f, zs + .25f}, 1 | 2);
    if (nr) m.st = relief, m.cyl({c, 20.35f, zs - .1f}, {c, 20.35f, zs + .16f}, 1.15f, 1.05f, 18);
    m.st = nr ? panel : gild, m.cyl({c, 20.35f, zs}, {c, 20.35f, zs + (nr ? .19f : .3f)}, nr ? .78f : .8f, nr ? .78f : .7f, nr ? 14 : 5);
    if (!nr) continue;
    m.st = gild, m.ball({c, 20.5f, zs + .3f}, {.30f, .40f, .30f}, 8, 5), m.ball({c, 20.0f, zs + .22f}, {.52f, .28f, .28f}, 7, 4);
    for (float e : {-1.f, 1.f}) {
      const float x = c + e * 1.62f;
      m.st = trim, box({x - .36f, 11.2f, zs - .55f}, {x + .36f, 12.35f, zs + .17f}, 4);
      m.st = pink, m.cyl({x, 12.35f, zs - .19f}, {x, 17.2f, zs - .19f}, .28f, .24f, 12, false);
      m.st = gild, lathe({x, 17.2f, zs - .19f}, {{.24f, 0}, {.36f, .3f}, {.33f, .36f}, {.42f, .6f}}, 10);
    }
  }
  for (int i = 0; i < 8; i++) {
    const float c = (i - 3.5f) * P, z = i < 2 || i > 5 ? ZP : Z, zs = z - 1.9f;
    m.st = wall, box({c - 1.875f, 11.2f, zs - .8f}, {c + 1.875f, 22.2f, zs}, 4 | 8);
    m.st = trim, box({c - 1.55f, 11.2f, z - 1.35f}, {c + 1.55f, 12.35f, z - .12f}, 4);
    for (float e : {-.92f, .92f}) opera_column({c + e, 12.35f, z - .75f}, .47f, 9.85f, trim, gild);
    if (!nr) m.st = gild, box({c - 1.55f, 21.2f, z - 1.35f}, {c + 1.55f, 22.2f, z - .27f}, 16 | 4 | 8);
  }
  // ---- what the columns carry, the attic over it with its crown of gilded masks, the round gables of the two pavilions
  const std::vector<vec2> E = inset(.25f), A = inset(.7f);
  auto face = [&](const std::vector<vec2> &p, float y0, float y1) {
    for (size_t i = 0; i + 1 < p.size(); i++) m.quad({p[i].x, y0, p[i].y}, {p[i + 1].x, y0, p[i + 1].y}, {p[i + 1].x, y1, p[i + 1].y}, {p[i].x, y1, p[i].y});
  };
  m.st = trim, face(E, 22.2f, 24.4f), cornice(E, 25.4f, 1.0f, 1.2f, false);
  if (nr) mould(E, {{0, 22.9f}, {.14f, 22.95f}, {.14f, 23.1f}, {0, 23.15f}}, false);
  m.st = wall, face(A, 25.4f, 30.2f);
  m.quad({W - .7f, 24, ZG}, {-W + .7f, 24, ZG}, {-W + .7f, 30.2f, ZG}, {W - .7f, 30.2f, ZG});
  m.st = trim, mould(A, {{0, 30.0f}, {.45f, 30.3f}, {.45f, 30.95f}, {0, 31.0f}}, false), m.quad({W - .3f, 30.0f, ZG}, {-W + .3f, 30.0f, ZG}, {-W + .3f, 31, ZG}, {W - .3f, 31, ZG});
  for (int i = 0; i < 7; i++) {
    const float c = (i - 3) * P, z = pave(i) ? ZP : Z;
    m.st = panel, box({c - 2.1f, 23.3f, z - .25f}, {c + 2.1f, 24.1f, z - .25f + (nr ? .06f : .15f)}, 16 | (nr ? 0 : 1 | 2 | 4 | 8));
    if (nr) {
      m.st = gild;
      box({c - 2.2f, 24.1f, z - .25f}, {c + 2.2f, 24.2f, z - .13f}, 16), box({c - 2.2f, 23.2f, z - .25f}, {c + 2.2f, 23.3f, z - .13f}, 16);
    }
    if (!pave(i)) {
      m.st = relief, box({c - 2.3f, 26.3f, z - .7f}, {c + 2.3f, 29.4f, z - (nr ? .56f : .5f)}, 16);
      if (nr) {  // a wreath between hanging garlands
        m.cyl({c, 27.9f, z - .6f}, {c, 27.9f, z - .32f}, .95f, .85f, 14);
        for (float e : {-1.f, 1.f}) {
          const vec3 v[5] = {{c + e * .85f, 28.5f, z - .45f}, {c + e * 1.2f, 27.6f, z - .4f}, {c + e * 1.6f, 27.3f, z - .4f}, {c + e * 2.0f, 27.7f, z - .4f}, {c + e * 2.2f, 28.8f, z - .45f}};
          for (int j = 0; j < 4; j++) m.cyl(v[j], v[j + 1], j ? .2f : .1f, j == 3 ? .1f : .2f, 5, false);
          m.cyl(v[4], v[4] + vec3{0, -2.1f, 0}, .1f, .14f, 5, false);
        }
        m.st = gild, m.ball({c, 27.9f, z - .32f}, {.4f, .5f, .18f}, 7, 5);
      }
    }
  }
  for (int i = 1; i < 7; i++) {
    const float c = (i - 3.5f) * P, z = i < 2 || i > 5 ? ZP : Z;
    m.st = trim, box({c - 1.1f, 25.4f, z - .7f}, {c + 1.1f, 30.1f, z - .25f}, 16 | 4 | 8);
    if (nr) m.st = relief, m.cyl({c, 28.2f, z - .27f}, {c, 28.2f, z - .1f}, .75f, .7f, 12), m.st = gild, m.ball({c, 28.2f, z - .1f}, {.35f, .45f, .16f}, 6, 4);
  }
  m.st = gild;
  for (size_t i = 0; i + 1 < A.size(); i++) {
    const vec2 a = A[i], b = A[i + 1], u = norm(b - a), o{-u.y, u.x};  // o: out of the wall
    if (len(b - a) < 2) continue;
    if (!nr) {
      const vec2 a_ = a + o * .62f, b_ = b + o * .62f;
      m.quad({a_.x, 30.3f, a_.y}, {b_.x, 30.3f, b_.y}, {b_.x, 30.8f, b_.y}, {a_.x, 30.8f, a_.y});
      continue;
    }
    const int n = (int)roundf(len(b - a) / 1.6f);
    for (int j = 0; j < n; j++) {
      const vec2 p = a + (b - a) * ((j + .5f) / n) + o * .5f;
      lathe({p.x, 30.62f, p.y}, {{.10f, -.36f}, {.28f, .05f}, {.02f, .38f}}, 6);
    }
  }
  for (float s : {-1.f, 1.f}) {
    const float c = s * 3 * P, z0 = ZP - .7f, z1 = ZP + .35f, R = 7.2f, half = asinf(4.9f / R);
    const int n = nr ? 14 : 6;
    m.st = trim;
    auto p = [&](int i, float r, float z) { const float a = -half + 2 * half * i / n; return vec3{c + sinf(a) * r, 25.4f + cosf(a) * r - cosf(half) * R, z}; };
    for (int i = 0; i < n; i++) m.quad(p(i, R, z1), p(i + 1, R, z1), p(i + 1, R + .55f, z1), p(i, R + .55f, z1)), m.quad(p(i, R + .55f, z1), p(i + 1, R + .55f, z1), p(i + 1, R + .55f, z0), p(i, R + .55f, z0)), m.quad(p(i, R, z0), p(i + 1, R, z0), p(i + 1, R, z1), p(i, R, z1));
    m.st = relief;
    if (nr) m.ball({c, 26.4f, ZP - .3f}, {.8f, 1.05f, .45f}, 9, 6), m.ball({c - 1.9f, 26.0f, ZP - .4f}, {1.2f, .6f, .4f}, 7, 4), m.ball({c + 1.9f, 26.0f, ZP - .4f}, {1.2f, .6f, .4f}, 7, 4);
    else box({c - 1.6f, 25.4f, ZP - .7f}, {c + 1.6f, 27.0f, ZP - .2f}, 16 | 4);
    // the gilded groups: Harmony and Poetry with their companions
    m.st = trim, box({c - 2.5f, 30.6f, ZP - 4.4f}, {c + 2.5f, 31.9f, ZP - 1.1f}, 4);
    m.st = gild;
    const vec3 g{c, 31.9f, ZP - 2.6f};
    figure(g + vec3{0, .5f, 0}, 5.6f, s * -.12f, WINGS);
    m.cyl(g + vec3{0, 0, 0}, g + vec3{0, .6f, 0}, 1.2f, .9f, nr ? 10 : 5);
    m.cyl(g + vec3{s * -.6f, 4.0f, .3f}, g + vec3{s * -1.3f, 7.0f, .5f}, .11f, .05f, nr ? 6 : 3), m.ball(g + vec3{s * -1.3f, 7.1f, .5f}, {.42f, .55f, .2f}, nr ? 8 : 5, nr ? 6 : 3);  // what she holds up
    if (nr) for (float e : {-1.f, 1.f}) e * s > 0 ? figure(g + vec3{e * 1.5f, 0, .5f}, 3.5f, e * .5f, SEATED) : opera_figure(g + vec3{e * 1.5f, 0, .5f}, 3.5f, e * .5f, true);
    else for (float e : {-1.f, 1.f}) m.cyl(g + vec3{e * 1.5f, 0, .5f}, g + vec3{e * 1.4f, 2.8f, .4f}, .75f, .4f, 5);
  }
  m.st = copper(OPERA_COPPER), hip(-W + 1.2f, ZG + .4f, W - 1.2f, Z - 1.3f, 30.6f, 6.4f, 2.8f, zinc());
  // ---- its two flanks, and the first bays of the wider block behind it
  for (int s : {-1, 1}) {
    {
      Turned t(*this, {s * W, 0, (ZG + ZP) * .5f}, -s * PI / 2);
      opera_wall(ZP - ZG, 3, false, s + 2);
    }
    {
      Turned t(*this, {s * XG, 0, (ZG + 20) * .5f}, -s * PI / 2);
      opera_wall(ZG - 20, 5, true, s + 12);
    }
    {
      Turned t(*this, {s * (W + XG) * .5f, 0, ZG}, 0);
      opera_wall(XG - W, 1, true, s + 22);
    }
    std::vector<vec2> o{{XG, ZG}, {XG, 20}};
    o.insert(o.begin(), {W, ZG});
    if (s < 0) { for (auto &q : o) q.x = -q.x; std::reverse(o.begin(), o.end()); }
    m.st = trim, cornice(o, 11.2f, .55f, .9f, false), cornice(o, 21.6f, .95f, 1.6f, false), cornice(o, 24.7f, .35f, .5f, false);
    const float in = .3f;
    balustrade({s * (XG - in), 24.7f, ZG - in}, {s * (XG - in), 24.7f, 20}, 1.0f, 1), balustrade({s * W, 24.7f, ZG - in}, {s * (XG - in), 24.7f, ZG - in}, 1.0f, 1);
    m.st = zinc(), s > 0 ? m.quad({16, 24.7f, ZG}, {XG, 24.7f, ZG}, {XG, 24.7f, 20}, {16, 24.7f, 20}) : m.quad({-XG, 24.7f, ZG}, {-16, 24.7f, ZG}, {-16, 24.7f, 20}, {-XG, 24.7f, 20});
  }
  solid({-W, -2, ZG}, {W, 31, back}), solid({-XG, -2, 20}, {XG, 26, ZG});
  // ---- the great staircase: a lower house with a roof of copper and glass, between the foyer and the dome
  m.st = wall, prism(Site::box(-16, 20, 16, ZG), 24.4f, 31.4f, false);
  m.st = trim, cornice(Site::box(-16, 20, 16, ZG), 32, .5f, .9f);
  m.st = copper(OPERA_COPPER), hip(-16.2f, 20, 16.2f, ZG, 32, 9, 4.2f, S(0x5a6a6c, M_METAL, .2f, 0, .7f));
  for (float s : {-1.f, 1.f}) {
    Turned t(*this, {s * 16, 0, 32.5f}, -s * PI / 2);
    m.st = trim;
    for (int i = -2; i <= 2; i++) opera_window({i * 4.6f, 26.4f, 0}, 2.4f, 4.2f, opera_glass(i & 1), .25f, .1f);
  }
  for (float x : {-15.5f, 0.f, 15.5f}) lamp({x, 14.2f, 57.0f}, vec3{1, .70f, .36f} * 5, 15);
  for (float x : {-21.f, 21.f}) lamp({x, 5.5f, 68.5f}, vec3{1, .74f, .42f} * 5, 18);
}
void opera_back() {
  const float XG = 35.1f, XS = 26.5f, ZS = -24, ZB = -52, ZE = -76;
  const Finish wall = stone(OPERA_WALL, .62f, .016f), trim = carved(OPERA_TRIM, .018f), relief = carved(0xd8cdb6, .02f), gild = gold(.03f);
  // ---- the flanks
  for (int s : {-1, 1}) {
    {
      Turned t(*this, {s * XG, 0, 14.5f}, -s * PI / 2);
      opera_wall(11, 2, true, s + 32);
    }
    {
      Turned t(*this, {s * XG, 0, (ZB - 9) * .5f}, -s * PI / 2);
      opera_wall(-9 - ZB, 7, true, s + 42);
    }
    {
      Turned t(*this, {s * (26 + XG) * .5f, 0, ZB}, PI);
      opera_wall(XG - 26, 2, true, s + 52);
    }
    for (int j = 0; j < 2; j++) {
      std::vector<vec2> o = j ? std::vector<vec2>{{XG, -9}, {XG, ZB}, {26, ZB}} : std::vector<vec2>{{XG, 20}, {XG, 9}};
      if (s < 0) { for (auto &q : o) q.x = -q.x; std::reverse(o.begin(), o.end()); }
      m.st = trim, cornice(o, 11.2f, .55f, .9f, false), cornice(o, 21.6f, .95f, 1.6f, false), cornice(o, 24.7f, .35f, .5f, false);
    }
    balustrade({s * (XG - .3f), 24.7f, 20}, {s * (XG - .3f), 24.7f, 10}, 1.0f, 1.3f), balustrade({s * (XG - .3f), 24.7f, -10}, {s * (XG - .3f), 24.7f, ZB + .3f}, 1.0f, 1.3f);
    balustrade({s * (XG - .3f), 24.7f, ZB + .3f}, {s * XS, 24.7f, ZB + .3f}, 1.0f, 1);
    opera_round(s);
  }
  solid({-XG, -3, ZB}, {XG, 26, 20});
  m.st = zinc(), m.quad({-XG, 24.7f, 20}, {XG, 24.7f, 20}, {XG, 24.7f, ZB}, {-XG, 24.7f, ZB});
  // ---- the dome of the auditorium
  const int seg = nr ? 44 : 20;
  m.st = wall, lathe({0, 0, 0}, {{19, 24.5f}, {19, 31.2f}}, seg);
  m.st = trim, lathe({0, 0, 0}, nr ? std::vector<vec2>{{19, 31.0f}, {19.9f, 31.7f}, {19.9f, 32.3f}, {18.7f, 32.4f}} : std::vector<vec2>{{19, 31.1f}, {19.9f, 32.2f}, {18.7f, 32.4f}}, seg);
  const std::vector<vec2> dome = bowl(18.7f, 11.0f, nr ? 8 : 5, 2.8f);
  m.st = copper(OPERA_COPPER), lathe({0, 32.4f, 0}, dome, seg);
  if (nr) ribs({0, 32.4f, 0}, dome, 20, .55f, .18f);
  for (int i = 0; i < 12; i++) {  // round windows in the drum and at the foot of the dome
    Turned t(*this, {0, 0, 0}, TAU * (i + .5f) / 12);
    const float z = nr ? 19.3f : 19.2f;
    if (nr) m.st = trim, m.cyl({0, 28, 18.9f}, {0, 28, 19.25f}, 1.35f, 1.25f, 12);
    m.st = opera_glass(false), sheet({{.4f, 27.0f, z}, {.95f, 27.6f, z}, {.95f, 28.4f, z}, {.4f, 29.0f, z}, {-.4f, 29.0f, z}, {-.95f, 28.4f, z}, {-.95f, 27.6f, z}, {-.4f, 27.0f, z}});
    if (nr) {
      m.st = copper(0x769f8c);
      m.cyl({0, 34.9f, 17.0f}, {0, 34.9f, 19.0f}, 1.05f, 1.0f, 10), m.st = opera_glass(false), m.cyl({0, 34.9f, 18.9f}, {0, 34.9f, 19.05f}, .7f, .7f, 10);
    }
  }
  m.st = copper(0x769f8c), lathe({0, 43.4f, 0}, {{2.8f, -.3f}, {3.4f, 0}, {3.4f, .4f}, {2.4f, .5f}, {2.4f, 2.3f}, {3.0f, 2.5f}, {2.0f, 3.3f}, {.5f, 4.0f}}, nr ? 14 : 5);
  m.st = gild, lathe({0, 47.4f, 0}, {{.5f, 0}, {.7f, .5f}, {.2f, 1.0f}, {0, 2.0f}}, nr ? 8 : 3);
  // ---- the stage house
  const float yE = 42, rise = 8.2f;
  m.st = wall, prism(Site::box(-XS, ZB, XS, ZS), 24.4f, yE, false);
  m.st = trim, cornice(Site::box(-XS, ZB, XS, ZS), yE + .3f, 1.1f, 1.7f), mould(Site::box(-XS, ZB, XS, ZS), {{0, 35.2f}, {.3f, 35.3f}, {.3f, 35.8f}, {0, 35.9f}});
  for (int s : {-1, 1}) {
    Turned t(*this, {s * XS, 0, (ZS + ZB) * .5f}, -s * PI / 2);
    for (int i = 0; i < 5; i++) m.st = trim, opera_window({(i - 2) * 5.4f, 26.8f, 0}, 2.8f, 7.4f, stone(0xb3a892, 0, .008f), .4f, .2f), opera_window({(i - 2) * 5.4f, 37.0f, 0}, 1.8f, 2.4f, opera_glass(false), .25f, .1f);
    if (nr) for (int i = 0; i < 6; i++) m.st = trim, box({(i - 2.5f) * 5.4f - .6f, 24.4f, 0}, {(i - 2.5f) * 5.4f + .6f, 40.8f, .35f}, 16 | 4);
  }
  for (int e = 0; e < 2; e++) {
    Turned t(*this, {0, 0, e ? ZB : ZS}, e * PI);
    for (int i = 0; i < 7; i++) m.st = trim, opera_window({(i - 3) * 7.0f, 37.0f, 0}, 2.2f, 2.8f, opera_glass(false), .3f, .15f);
    if (nr) for (int i = 0; i < 8; i++) m.st = trim, box({(i - 3.5f) * 7.0f - .6f, 24.4f, 0}, {(i - 3.5f) * 7.0f + .6f, 40.8f, .35f}, 16 | 4);
    m.st = trim, pediment(-XS, XS, yE + .3f, rise, -1.4f, .9f, .9f);
    m.st = relief, m.cyl({0, 46.0f, .3f}, {0, 46.0f, .75f}, 1.9f, 1.8f, nr ? 20 : 8);
    m.st = e ? relief : gild, nr ? m.ball({0, 46, .75f}, {.8f, 1.1f, .35f}, 10, 8) : m.cyl({0, 46, .75f}, {0, 46, 1.0f}, 1.0f, .9f, 6);
    if (nr)
      for (float x : {-1.f, 1.f}) m.st = relief, m.ball({x * 5.5f, 45.0f, .4f}, {3.0f, 1.0f, .35f}, 9, 5), m.ball({x * 11.5f, 43.9f, .4f}, {2.8f, .7f, .3f}, 9, 5);
  }
  m.st = slate(0x5d6a6b);
  m.quad({XS + .9f, yE + .3f, ZS - 1}, {XS + .9f, yE + .3f, ZB + 1}, {0, yE + rise + .6f, ZB + 1}, {0, yE + rise + .6f, ZS - 1}), m.quad({-XS - .9f, yE + .3f, ZB + 1}, {-XS - .9f, yE + .3f, ZS - 1}, {0, yE + rise + .6f, ZS - 1}, {0, yE + rise + .6f, ZB + 1});
  m.st = copper(OPERA_COPPER), box({-.5f, yE + rise + .3f, ZB + 1}, {.5f, yE + rise + .95f, ZS - 1}, 16 | 32 | 4);
  const vec3 top{0, yE + rise + 1.2f, ZS - .1f};  // Apollo with his lyre, Dance and Music beside him
  m.st = trim, box({-3, top.y - .5f, ZS - 1.5f}, {3, top.y + .5f, ZS + 1.1f}, 4);
  m.st = gild;
  figure(top + vec3{0, .5f, 0}, 4.6f, 0, RAISE);
  const vec3 ly = top + vec3{.8f, 5.6f, .3f};
  for (float e : {-1.f, 1.f}) m.cyl(ly, ly + vec3{e * .55f, .45f, 0}, .13f, .11f, nr ? 6 : 3, false), m.cyl(ly + vec3{e * .55f, .45f, 0}, ly + vec3{e * .4f, 1.25f, 0}, .11f, .07f, nr ? 6 : 3, false);
  m.cyl(ly + vec3{-.5f, 1.1f, 0}, ly + vec3{.5f, 1.1f, 0}, .07f, .07f, nr ? 5 : 3, false);
  m.st = nr ? gold(.015f) : gild;
  if (nr) for (float e : {-1.f, 1.f}) figure(top + vec3{e * 1.7f, .5f, .2f}, 3.2f, e * .5f, SEATED);
  else for (float e : {-1.f, 1.f}) m.cyl(top + vec3{e * 1.6f, .5f, 0}, top + vec3{e * 1.4f, 3.0f, 0}, .8f, .4f, 5);
  for (float e : {-1.f, 1.f}) m.st = trim, box({e * 25.6f - 1.3f, yE + .3f, ZS - 1.9f}, {e * 25.6f + 1.3f, yE + 1.7f, ZS + .9f}, 4), m.st = bronze(0x5a7a66), nr ? figure({e * 25.6f, yE + 1.7f, ZS - .6f}, 4.0f, e * .5f, RIDER) : m.cyl({e * 25.6f, yE + 1.7f, ZS - .6f}, {e * 25.6f, yE + 5.4f, ZS - .6f}, 1.0f, .4f, 5);  // Fame holding back Pegasus
  // ---- the offices behind it: two wings round a court that opens to the north
  const vec3 col = rgb(0xcfc4ae);
  const float H = 19.6f, X = 26, XI = 13, ZI = -63;
  for (int s : {-1, 1}) {
    const float a = s > 0 ? XI : -X, b = s > 0 ? X : -XI;
    auto face = [&](vec3 p, vec3 q, int seed) { windows(p, q, 0, H, 5, 2.9f, col, seed); m.st = wall, m.quad({p.x, -3, p.z}, {q.x, -3, q.z}, {q.x, 0, q.z}, {p.x, 0, p.z}); };
    s > 0 ? face({X, 0, ZB}, {X, 0, ZE}, 3) : face({-X, 0, ZE}, {-X, 0, ZB}, 4);
    s > 0 ? face({XI, 0, ZE}, {XI, 0, ZI}, 5) : face({-XI, 0, ZI}, {-XI, 0, ZE}, 6);
    face({b, 0, ZE}, {a, 0, ZE}, 7);
    m.st = trim;
    for (float x : {a, b}) box({x - (x == a ? .12f : .9f), -3, ZE - .12f}, {x + (x == a ? .9f : .12f), H - 1, ZE + .9f}, 4 | 8);
    solid({a, -3, ZE}, {b, 25, ZI});

  }
  windows({XI, 0, ZI}, {-XI, 0, ZI}, 0, H, 5, 2.9f, col, 8);
  m.st = wall, m.quad({XI, -3, ZI}, {-XI, -3, ZI}, {-XI, 0, ZI}, {XI, 0, ZI});
  solid({-X, -3, ZI}, {X, 25, ZB});
  const std::vector<vec2> u{{X, ZB}, {X, ZE}, {XI, ZE}, {XI, ZI}, {-XI, ZI}, {-XI, ZE}, {-X, ZE}, {-X, ZB}};
  m.st = trim, cornice(u, H + .3f, .7f, 1.1f, false), mould(u, {{0, 4.1f}, {.2f, 4.15f}, {.2f, 4.5f}, {0, 4.55f}}, false);
  m.st = slate();
  hip(-X, ZE, -XI, ZI + 6.5f, H + .3f, 2.4f, 4.4f, zinc()), hip(XI, ZE, X, ZI + 6.5f, H + .3f, 2.4f, 4.4f, zinc()), hip(-X, ZI, X, ZB + 2.4f, H + .3f, 2.4f, 4.4f, zinc());
  if (!nr) return;
  // ---- the yards: balustrades with bronze women who carry lamps, a gate at the back
  const Finish st = stone(0xc9bfab, 0, .008f);
  auto fence = [&](vec2 a, vec2 b, bool open) {  // open: with balusters, else a plain parapet
    const float L = len(b - a), y = std::min(ground(a.x, a.y), ground(b.x, b.y));
    m.st = st;
    const int n = std::max(1, (int)(L / 9));
    for (int i = 0; i < n; i++) {
      const vec2 p = a + (b - a) * ((float)i / n), q = a + (b - a) * ((i + 1.f) / n);
      const float g = std::max(ground(p.x, p.y), ground(q.x, q.y)), d = std::min(ground(p.x, p.y), ground(q.x, q.y));
      const mat4 keep = m.X;
      m.X = m.X * mAt({p.x, 0, p.y}, atan2f(q.y - p.y, q.x - p.x)), box({0, d - .5f, -.22f}, {len(q - p), g + .3f, .22f}, 4), m.X = keep;
      if (open) balustrade({p.x, g + .3f, p.y}, {q.x, g + .3f, q.y}, .95f, .8f);
      else m.X = keep * mAt({p.x, g + .3f, p.y}, atan2f(q.y - p.y, q.x - p.x)), box({0, 0, -.12f}, {len(q - p), .8f, .12f}, 4 | 8), box({0, .8f, -.2f}, {len(q - p), .98f, .2f}), box({-.3f, 0, -.3f}, {.3f, 1.15f, .3f}, 4), m.X = keep;
    }
    const vec2 c = (a + b) * .5f;
    solidTurned({c.x, 0, c.y}, L * .5f, .22f, atan2f(b.y - a.y, b.x - a.x), y - 1, y + 1.6f, SF_CONCRETE, true);
  };
  auto lady = [&](vec2 p, float turn) {
    const float g = ground(p.x, p.y);
    m.st = st, box({p.x - .5f, g - .6f, p.y - .5f}, {p.x + .5f, g + 1.7f, p.y + .5f}, 4), box({p.x - .6f, g + 1.7f, p.y - .6f}, {p.x + .6f, g + 1.9f, p.y + .6f});
    solid({p.x - .5f, g - 1, p.y - .5f}, {p.x + .5f, g + 1.9f, p.y + .5f});
    m.st = bronze(0x3c5046), opera_figure({p.x, g + 1.9f, p.y}, 2.3f, turn, true);
    m.cyl({p.x, g + 4.0f, p.y}, {p.x, g + 5.0f, p.y}, .06f, .05f, 6, false);
    m.st = S(0xffe2b0, M_GLOW, .4f, .25f);
    for (int i = 0; i < 3; i++) m.ball({p.x + .42f * cosf(i * 2.1f), g + 4.7f, p.y + .42f * sinf(i * 2.1f)}, {.2f, .24f, .2f}, 6, 4);
    m.ball({p.x, g + 5.2f, p.y}, {.24f, .28f, .24f}, 6, 4);
  };
  for (float s : {-1.f, 1.f}) {
    fence({s * 37, 43.5f}, {s * 61, 10}, true), fence({s * 61, 10}, {s * 61, 3}, true), fence({s * 61, -3}, {s * 61, -10}, true), fence({s * 61, -10}, {s * 39, -46}, false), fence({s * 26.5f, -76.5f}, {s * 17, -90}, false), fence({s * 17, -90}, {s * 3.2f, -90}, false);
    lady({s * 61, 10.0f}, s * PI / 2), lady({s * 61, -10.0f}, s * PI / 2), lady({s * 37, 43.5f}, s * .7f);
    if (s > 0) lamp({s * 57, 6, 0}, vec3{1, .74f, .42f} * 4, 15);
  }
}
void opera() { part ? opera_back() : opera_front(); }
