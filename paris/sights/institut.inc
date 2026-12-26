// The Institut de France, once the College of the Four Nations, by Le Vau, 1662 to 1688: the chapel with its dome in the middle, two wings that curve round a forecourt, a square pavilion at the
// end of each by the river. x = 0 is the axis, the columns of the porch stand at z = 3.3, the dome over z = -15.
static constexpr float IN_YW = 12.2f, IN_YP = 17.6f, IN_DZ = -15;  // the eaves of the wings, of the chapel and the pavilions; the middle of the dome
static Finish institut_wall() { return stone(0xcabfaa, .5f, .021f); }
static Finish institut_trim() { return carved(0xd9d0be, .023f); }
static Finish institut_gilt() { return S(vec3{.93f, .69f, .26f}, M_METAL, .34f, .035f, .85f); }
static vec2 institut_arc(float s_, float t) {  // the front of a curved wing, t from the chapel (0) to the pavilion (1); s_ 1: the right one
  const float a = lerp(-79.8f, -21.2f, t) * PI / 180;
  return {s_ * (9.25f + cosf(a) * 26.8f), 22.5f + sinf(a) * 26.8f};
}
void institut_dome() {
  const vec3 D{0, 0, IN_DZ};
  const Finish wall = institut_wall(), trim = institut_trim(), gilt = institut_gilt(), pane = dark(nr ? 0x1b2126 : 0x2a2f34), skin = slate(0x3b424a);
  const int N = nr ? 32 : 14;
  const float Y0 = 18.6f, Y1 = 21.4f, Y2 = 29.6f, Y3 = 31.4f, YD = 32.4f, HD = 8.4f, R = 9.3f, RD = 9.1f, RL = 1.75f;  // the round base, the windows, their entablature, the foot of the dome and its height
  m.st = wall, lathe(D, {{R + 1.1f, Y0 - 1.4f}, {R + 1.1f, Y1 - .5f}}, N);
  m.st = trim, lathe(D, {{R + 1.1f, Y1 - .5f}, {R + 1.4f, Y1 - .25f}, {R + 1.4f, Y1}, {R, Y1 + .02f}}, N);
  m.st = wall, lathe(D, {{R, Y1}, {R, Y2}}, N);
  m.st = trim;
  lathe(D, nr ? std::vector<vec2>{{R, Y2}, {R + .25f, Y2 + .05f}, {R + .25f, Y2 + .8f}, {R + .55f, Y2 + 1.0f}, {R + 1.0f, Y2 + 1.35f}, {R + 1.05f, Y3}, {R - .1f, Y3 + .05f}, {R - .1f, YD - .15f}, {RD, YD}} : std::vector<vec2>{{R, Y2}, {R + 1.0f, Y2 + 1.3f}, {R + 1.0f, Y3}, {R - .1f, Y3 + .05f}, {RD, YD}}, N);
  for (int i = 0; i < 8; i++) {
    const float a = PI / 2 + TAU * i / 8, b = a + TAU / 16;  // a: a window, one of them on the axis; b: a pier with two columns
    {
      Turned t(*this, {D.x + cosf(a) * (R - .05f), 0, D.z + sinf(a) * (R - .05f)}, a - PI / 2);
      m.st = trim;
      if (nr) {
        invalides_hole(Y1 + 1.0f, 2.3f, 5.6f, .36f, .3f, pane);
        m.st = trim, box({-1.75f, Y1 + 6.95f, 0}, {1.75f, Y1 + 7.25f, .5f}, 16), box({-.3f, Y1 + 6.3f, .1f}, {.3f, Y1 + 7.0f, .45f}, 16);
        m.st = S(0xb9b2a2, M_PLAIN, .6f);
        for (float x : {-.4f, .4f}) box({x - .04f, Y1 + 1.0f, .04f}, {x + .04f, Y1 + 6.1f, .10f}, 16 | 4 | 8);
        for (float y : {2.3f, 3.6f, 4.9f}) box({-1.15f, Y1 + y, .04f}, {1.15f, Y1 + y + .08f, .10f}, 16 | 1 | 2);
      } else m.st = pane, sheet({{-1.3f, Y1 + 1.0f, .35f}, {1.3f, Y1 + 1.0f, .35f}, {1.3f, Y1 + 5.6f, .35f}, {0, Y1 + 6.7f, .35f}, {-1.3f, Y1 + 5.6f, .35f}});
    }
    Turned t(*this, {D.x, 0, D.z}, b - PI / 2);
    m.st = wall, box({-1.55f, Y1, R - .6f}, {1.55f, Y2, R + .35f}, 4 | 8 | 16);
    m.st = trim, box({-1.7f, Y2, R - .4f}, {1.7f, Y2 + .85f, R + 1.0f}, 16), box({-2.0f, Y2 + .85f, R - .4f}, {2.0f, Y3 + .04f, R + 1.6f}, 16);
    for (float e : {-1.f, 1.f}) if (nr) louvre_column({e * .85f, Y1, R + .65f}, .42f, Y2 - Y1); else box({e * .85f - .42f, Y1, R + .3f}, {e * .85f + .42f, Y2, R + 1.0f}, 4 | 8 | 16);
    if (nr) invalides_urn({0, Y3 + .04f, R + .7f}, 2.2f); else m.cyl({0, Y3, R + .7f}, {0, Y3 + 2, R + .7f}, .5f, .2f, 4, false);
  }
  // the dome: dark slate, gilded ribs, gilded garlands and shields between them
  auto B = bowl(RD, HD, nr ? 12 : 6, RL, .80f);
  for (vec2 &q : B) q.y += YD;
  m.st = skin, lathe(D, B, N);
  m.st = gilt;
  ribs(D, B, 8, nr ? 1.15f : 1.3f, nr ? .20f : .28f, PI / 2 + TAU / 16);
  if (nr) ribs(D, B, 8, .5f, .36f, PI / 2 + TAU / 16);
  lathe(D, {{RD + .06f, YD}, {RD + .22f, YD + .08f}, {RD + .2f, YD + .5f}, {RD - .1f, YD + .55f}}, N);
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
    c = c + norm(c - vec3{D.x, c.y - 4, D.z}) * (o * .45f);
    for (size_t i = 0; i < v.size(); i++) sheet({v[i], v[(i + 1) % v.size()], c});
  };
  for (int i = 0; i < 8; i++) {
    const float a = PI / 2 + TAU * i / 8;
    m.st = gilt;
    if (!nr) { patch(a, {{-1.1f, .12f}, {1.1f, .12f}, {1.2f, .34f}, {0, .44f}, {-1.2f, .34f}}, .28f); continue; }
    patch(a, {{-1.15f, .07f}, {1.15f, .07f}, {1.3f, .11f}, {-1.3f, .11f}}, .32f);  // a round window in a gilded frame of leaves
    std::vector<vec2> o, q;
    for (int j = 0; j < 10; j++) o.push_back({cosf(TAU * j / 10) * 1.05f, .235f + sinf(TAU * j / 10) * .105f}), q.push_back({cosf(TAU * j / 10) * .66f, .235f + sinf(TAU * j / 10) * .068f});
    patch(a, o, .24f);
    m.st = pane, patch(a, q, .46f), m.st = gilt;
    patch(a, {{-.7f, .35f}, {.7f, .35f}, {.35f, .41f}, {0, .43f}, {-.35f, .41f}}, .30f);
    const int S_ = 6;
    for (float t0 : {.60f, .80f}) {  // garlands from rib to rib
      const float W = wide(t0) * .30f, sag = t0 < .7f ? .085f : .06f;
      for (int j = 0; j < S_; j++) {
        const float u = (float)j / S_, v = (j + 1.f) / S_, xu = lerp(-W, W, u), xv = lerp(-W, W, v), hu = t0 - sag * (1 - (2 * u - 1) * (2 * u - 1)), hv = t0 - sag * (1 - (2 * v - 1) * (2 * v - 1)), wu = .014f + .018f * sinf(PI * u), wv = .014f + .018f * sinf(PI * v);
        patch(a, {{xu, hu - wu}, {xv, hv - wv}, {xv, hv + wv}, {xu, hu + wu}}, .22f);
      }
      patch(a, {{-.28f, t0 - sag - .05f}, {.28f, t0 - sag - .05f}, {.28f, t0 - sag + .03f}, {-.28f, t0 - sag + .03f}}, .34f);
    }
  }
  // the lantern: a gallery, eight small columns, a little dome, ball and cross
  const float YL = YD + HD;
  m.st = trim, lathe(D, {{RL, YL - .3f}, {RL + .75f, YL}, {RL + .75f, YL + .35f}, {1.0f, YL + .4f}}, nr ? 20 : 8);
  if (nr) {
    m.st = gilt;
    for (int i = 0; i < 16; i++) { const float a = TAU * i / 16; m.cyl(D + vec3{cosf(a) * (RL + .62f), YL + .35f, sinf(a) * (RL + .62f)}, D + vec3{cosf(a) * (RL + .62f), YL + 1.1f, sinf(a) * (RL + .62f)}, .045f, .045f, 4, false); }
    lathe(D, {{RL + .56f, YL + 1.1f}, {RL + .70f, YL + 1.1f}, {RL + .70f, YL + 1.2f}, {RL + .56f, YL + 1.2f}}, 16);
  }
  m.st = pane, lathe(D, {{.85f, YL + .3f}, {.85f, YL + 3.4f}}, nr ? 8 : 5);
  m.st = trim;
  for (int i = 0; i < 8; i++) {
    const float a = TAU * (i + .5f) / 8;
    const vec3 p = D + vec3{cosf(a) * 1.35f, YL + .35f, sinf(a) * 1.35f};
    if (nr) lathe(p, {{.22f, 0}, {.16f, .2f}, {.14f, 2.6f}, {.24f, 3.0f}}, 6); else if (i & 1) box(p - vec3{.22f, 0, .22f}, p + vec3{.22f, 3.0f, .22f}, 4 | 8);
  }
  lathe(D, {{1.1f, YL + 3.35f}, {1.75f, YL + 3.5f}, {1.8f, YL + 3.8f}, {1.35f, YL + 3.85f}}, nr ? 16 : 8);
  m.st = gilt, lathe(D, {{1.4f, YL + 3.8f}, {1.32f, YL + 4.4f}, {.95f, YL + 5.1f}, {.35f, YL + 5.6f}, {.12f, YL + 6.0f}}, nr ? 14 : 6);
  m.ball(D + vec3{0, YL + 6.25f, 0}, {.34f, .34f, .34f}, nr ? 9 : 5, nr ? 7 : 3);
  box(D + vec3{-.06f, YL + 6.5f, -.06f}, D + vec3{.06f, YL + 8.2f, .06f}, 4), box(D + vec3{-.5f, YL + 7.4f, -.06f}, D + vec3{.5f, YL + 7.54f, .06f});
}
void institut_porch() {
  const Finish wall = institut_wall(), trim = institut_trim();
  const float YB = 1.6f, YC = 15.0f, YE = IN_YP, low = -1.5f, F = 1.0f;  // the heads of the pedestals, of the columns, the cornice; the sill of the door
  // the body of the chapel, a deep block with the porch before it
  const std::vector<vec2> P{{-13.6f, -3}, {-9, -3}, {-9, 2.2f}, {9, 2.2f}, {9, -3}, {13.6f, -3}, {13.6f, -27}, {-13.6f, -27}};
  m.st = wall, prism(P, low, YE, false);
  m.st = lead(), prism(P, YE, YE, true, false);
  m.st = trim;
  mould(P, {{0, low}, {.3f, low}, {.3f, YB - .3f}, {.18f, YB}, {0, YB + .02f}});
  mould(P, nr ? std::vector<vec2>{{0, YC}, {.10f, YC + .02f}, {.10f, YC + .8f}, {.18f, YC + .85f}, {.05f, YC + .9f}, {.05f, YE - 1.05f}, {.30f, YE - .95f}, {.75f, YE - .6f}, {.80f, YE - .15f}, {.92f, YE - .06f}, {.92f, YE}, {-.4f, YE + .04f}} : std::vector<vec2>{{0, YC}, {.15f, YC + .1f}, {.15f, YE - 1.0f}, {.9f, YE - .5f}, {.9f, YE}, {-.4f, YE + .04f}});
  // an attic with a low roof carries the drum
  m.st = wall, prism(Site::box(-12.6f, -26.4f, 12.6f, -3.6f), YE, 19.2f, false);
  m.st = trim, cornice(Site::box(-12.6f, -26.4f, 12.6f, -3.6f), 19.4f, .35f, .5f);
  m.st = slate(0x4b535c), hip(-12.8f, -26.6f, 12.8f, -3.4f, 19.4f, 5, 1.3f, lead());
  institut_dome();
  // two pairs of tall columns on pedestals, a beam and a gable over them
  for (float s_ : {-1.f, 1.f}) {
    m.st = trim;
    box({s_ * 4.4f - 2.5f, low, 2.2f}, {s_ * 4.4f + 2.5f, YB, 4.3f}, 4 | 16), solid({s_ * 4.4f - 2.5f, low, 2.2f}, {s_ * 4.4f + 2.5f, YB, 4.3f});
    if (nr) box({s_ * 4.4f - 2.6f, YB - .25f, 2.2f}, {s_ * 4.4f + 2.6f, YB, 4.4f}, 16);
    for (float x : {2.95f, 5.85f}) { m.st = trim, pantheon_column({s_ * x, YB, 3.3f}, .66f, YC - YB), solidRound({s_ * x, 0, 3.3f}, .8f, low, YC); if (nr) pilaster({s_ * x, YB, 2.2f}, 1.2f, YC - YB, .16f); }
    m.st = trim, pilaster({s_ * 8.2f, YB, 2.2f}, 1.3f, YC - YB, nr ? .22f : .3f);
    for (float x : {9.9f, 12.8f}) pilaster({s_ * x, YB, -3}, 1.2f, YC - YB, nr ? .22f : .3f);
    {  // the flank of the porch and the narrow front beside it: a niche with a window over it
      Turned t(*this, {s_ * 11.35f, 0, -3});
      m.st = trim, opening({0, 3.2f, 0}, 1.4f, 4.2f, true, carved(0x9b917d, .012f), .28f, nr ? .16f : .3f);
      invalides_pane(0, 10.0f, 1.5f, 3.0f, nr ? .035f : .16f, false, 20 + (s_ > 0));
      if (nr) m.st = trim, invalides_frame(0, {10.0f, 3.0f, 1.5f, false}, 0, true), figure({0, 3.3f, .35f}, 2.4f, 0);
    }
  }
  const std::vector<vec2> E{{-7.0f, 2.2f}, {-7.0f, 4.05f}, {7.0f, 4.05f}, {7.0f, 2.2f}};
  m.st = trim;
  mould(E, nr ? std::vector<vec2>{{0, YC}, {.08f, YC + .02f}, {.08f, YC + .8f}, {.16f, YC + .85f}, {.03f, YC + .9f}, {.03f, YE - 1.05f}, {.30f, YE - .95f}, {.75f, YE - .6f}, {.80f, YE - .15f}, {.92f, YE - .06f}, {.92f, YE}, {0, YE + .02f}} : std::vector<vec2>{{0, YC}, {.1f, YE - 1.0f}, {.9f, YE - .5f}, {.9f, YE}, {0, YE + .02f}}, false);
  m.st = carved(0xa79d89, .014f), m.quad({-7, YC, 2.2f}, {7, YC, 2.2f}, {7, YC, 4.05f}, {-7, YC, 4.05f});
  m.st = trim, pediment(-7.4f, 7.4f, YE, 3.7f, -3.4f, 4.75f, .5f);
  if (nr) {
    m.st = carved(0xc9bfaa, .023f);
    m.ball({0, YE + 1.5f, 4.35f}, {.85f, 1.0f, .3f}, 10, 7);  // the arms in the gable, a seated figure on either side
    for (float e : {-1.f, 1.f}) louvre_man({e * 1.9f, YE + .1f, 4.45f}, 2.0f, e * -.4f, 2), louvre_man({e * 3.4f, YE + .1f, 4.45f}, 1.35f, e * -.4f, 1);
    for (float e : {-1.f, 1.f}) for (int i = 0; i < 2; i++) figure({e * (8.2f + i * 3.1f), YE + .5f, i ? -2.6f : 2.0f}, 2.7f, e * .2f, i ? STAND : RAISE), box({e * (8.2f + i * 3.1f) - .5f, YE, (i ? -2.6f : 2.0f) - .5f}, {e * (8.2f + i * 3.1f) + .5f, YE + .5f, (i ? -2.6f : 2.0f) + .5f}, 4);
  } else m.st = carved(0xc9bfaa, .023f), box({-1.6f, YE + .1f, 4.0f}, {1.6f, YE + 2.4f, 4.5f}, 16 | 4);
  {  // the great door, a tall round-headed window over it
    Turned t(*this, {0, 0, 2.2f});
    m.st = trim, opening({0, F, 0}, 2.7f, 5.8f, false, wood(0x3f2a1b), .42f, nr ? .3f : .35f);
    if (nr) {
      box({-2.0f, F + 6.3f, 0}, {2.0f, F + 6.75f, .6f}, 16);
      m.st = wood(0x5a3e29); for (float e : {-1.f, 1.f}) for (int j = 0; j < 3; j++) box({e * .67f - .48f, F + .4f + j * 1.75f, .03f}, {e * .67f + .48f, F + 1.85f + j * 1.75f, .09f}, 16);
      m.st = trim, invalides_hole(9.0f, 2.2f, 4.8f, .32f, .22f, dark());
    } else m.st = dark(), sheet({{-1.1f, 9, .3f}, {1.1f, 9, .3f}, {1.1f, 13, .3f}, {0, 13.8f, .3f}, {-1.1f, 13, .3f}});
  }
  const float g_ = ground(0, 5) - .05f;
  steps(-1.9f, 1.9f, 2.9f, 5.3f, g_, F, 0, stone(0xc6bdab, 0, .012f));
  m.st = stone(0xc6bdab, 0, .012f), box({-1.9f, low, 2.2f}, {1.9f, F, 2.9f}, 4 | 16), solid({-1.9f, low, 2.2f}, {1.9f, F, 2.9f});
  solid({-9, low, -3}, {9, YE, 2.2f}), solid({-13.6f, low, -27}, {13.6f, YE, -3});
}
void institut() {
  const Finish wall = institut_wall(), trim = institut_trim();
  const louvre_Rows W{{0, 6.2f, 2.3f, .9f, 5.0f, LV_ARCADE, 0, LV_PILASTER, .7f}, {6.2f, IN_YW, 1.7f, 7.5f, 10.5f, LV_RECT, LV_HOOD, LV_PILASTER, 1.1f}};
  const louvre_Rows Q{{0, 5.8f, 2.4f, .9f, 4.8f, LV_ARCADE, 0, 0, .6f}, {5.8f, 12.4f, 1.8f, 7.2f, 11.0f, LV_RECT, LV_BOTH, 0, 0}, {12.4f, IN_YP, 1.7f, 13.2f, 15.3f, LV_RECT, LV_FRAME, 0, 1.6f}, {5.8f, 16.0f, 0, 0, 0, 0, 0, LV_PILASTER, 0}};
  const std::vector<justice_Row> C_{{1.5f, 2.6f, 1.5f, 1}, {5.6f, 3.0f, 1.4f, 0}, {9.4f, 1.8f, 1.3f, 0}};  // the plain fronts of the college to the streets behind
  const float low = -1.5f;
  institut_porch();
  for (float s_ : {-1.f, 1.f}) {
    const int id = s_ > 0 ? 0 : 400, B = 7;
    auto run = [&](std::vector<vec2> p) { if (s_ < 0) { std::reverse(p.begin(), p.end()); for (vec2 &q : p) q.x = -q.x; } return p; };  // lines are given for the right side
    // the curved wing: seven bays, then a straight one up to the pavilion
    std::vector<vec2> p{{13.6f, -4.1f}};
    for (int i = 0; i <= B; i++) p.push_back(institut_arc(1, (float)i / B));
    p.push_back({45, 12.8f}), p = run(p);
    for (size_t i = 0; i + 1 < p.size(); i++) if (len(p[i + 1] - p[i]) > 2) louvre_face(p[i], p[i + 1], W, 0, 3.7f, 100 + id + (int)i * 11, -1, low); else m.st = wall, m.quad({p[i].x, low, p[i].y}, {p[i + 1].x, low, p[i + 1].y}, {p[i + 1].x, IN_YW, p[i + 1].y}, {p[i].x, IN_YW, p[i].y});
    louvre_bands(p, W, 0, .45f, false);
    for (size_t i = 0; i + 1 < p.size(); i++) {
      if (len(p[i + 1] - p[i]) < 2) continue;
      if (nr) louvre_rail(p[i], p[i + 1], IN_YW + .02f, 1.2f); else m.st = trim, mould({p[i], p[i + 1]}, {{.1f, IN_YW}, {.1f, IN_YW + 1.2f}, {-.4f, IN_YW + 1.2f}}, false);
      if (i > 0) { m.st = trim; const vec2 c = p[i]; box({c.x - .35f, IN_YW, c.y - .35f}, {c.x + .35f, IN_YW + 1.35f, c.y + .35f}, 4); if (nr || i % 2) invalides_urn({c.x, IN_YW + 1.35f, c.y}, 1.9f); }
      justice_slab(p[i], p[i + 1], 6, low, IN_YW);
    }
    // the roof of the wing and what lies behind it. To the right it reaches Rue de Seine, to the left the courts of the college
    std::vector<vec2> o;
    for (vec2 q : p) o.push_back(q);
    if (s_ > 0) for (vec2 q : {vec2{45, 6}, vec2{35.5f, -3}, vec2{26.5f, -14}, vec2{19.5f, -29}, vec2{13.6f, -29}}) o.push_back(q);
    else { std::vector<vec2> k_{{-13.6f, -22}, {-24, -18}, {-35, -6}, {-45, 2}}; k_.insert(k_.end(), p.begin(), p.end()); o = k_; }
    louvre_roof(o, true, IN_YW + .05f, 2.8f, 3.2f);
    if (s_ > 0) {
      const vec2 back[] = {{45, 10.4f}, {45, 6}, {35.5f, -3}, {26.5f, -14}, {19.5f, -29}};
      for (int i = 0; i < 4; i++) {
        const vec2 a = back[i], b = back[i + 1];
        justice_face(a, b, low, IN_YW, (int)(len(b - a) / 4.0f), C_, 700 + i * 20, wall), justice_slab(a, b, i ? 5 : 2, low, IN_YW);
        m.st = trim, mould({a, b}, {{0, IN_YW - .6f}, {.5f, IN_YW - .2f}, {.5f, IN_YW + .05f}, {-.3f, IN_YW + .07f}}, false);
      }
      solid({14, low, -28}, {21, IN_YW, -4});
    }
    // the pavilion by the river
    const float x0 = s_ > 0 ? 45.f : -64.f, x1 = x0 + 19, z0 = 10.4f, z1 = 29.4f, cx = (x0 + x1) * .5f;
    const vec2 c[4] = {{x0, z1}, {x1, z1}, {x1, z0}, {x0, z0}};
    for (int e = 0; e < 4; e++) {
      const vec2 a = c[e], b = c[(e + 1) % 4];
      if (e == 2 && s_ < 0) { windows({a.x, 0, a.y}, {b.x, 0, b.y}, 0, IN_YP, 4, 3.6f, rgb(0xcabfaa), 40, HS_STONE), m.st = wall, m.quad({a.x, low, a.y}, {b.x, low, b.y}, {b.x, 0, b.y}, {a.x, 0, a.y}); continue; }
      louvre_face(a, b, Q, 0, 4.75f, 200 + id + e * 40, -1, low);
    }
    louvre_bands({c[0], c[1], c[2], c[3]}, Q, 0, .55f, true);
    invalides_crown(x0 - .1f, z0 - .1f, x1 + .1f, z1 + .1f, IN_YP, nr ? std::vector<vec2>{{0, 0}, {.7f, 2.6f}, {1.9f, 5.4f}, {4.6f, 9.4f}} : std::vector<vec2>{{0, 0}, {1.9f, 5.4f}, {4.6f, 9.4f}}, true);
    m.st = lead(), box({cx - 3.2f, IN_YP + 9.6f, 16.7f}, {cx + 3.2f, IN_YP + 10.4f, 23.1f}, 4);
    for (int e = 0; e < 4; e++) if (e != 2 || s_ > 0) louvre_dormers(c[e], c[(e + 1) % 4], IN_YP, 6.33f, 2.2f, 1, 300 + id + e * 9);
    for (float x : {x0 + 3.6f, x1 - 3.6f}) louvre_stack(x, 19.9f, IN_YP + 3, IN_YP + 12.2f, .65f, 1.8f);
    solid({x0, low, z0}, {x1, IN_YP, z1});
    if (nr) lamp({s_ * 39, 7.0f, 17}, vec3{1, .80f, .52f} * 8, 26);
  }
  // the ranges of the college behind the chapel, along Rue Mazarine, and a small house that closes the gap beside the left pavilion
  const vec2 R[4] = {{19.5f, -29}, {-5, -29}, {-15, -32.5f}, {-27.5f, -46}};
  for (int i = 0; i < 3; i++) {
    const vec2 a = R[i], b = R[i + 1];
    justice_face(a, b, low, IN_YW, (int)(len(b - a) / 4.0f), C_, 800 + i * 20, wall);
    m.st = trim, mould({a, b}, {{0, IN_YW - .6f}, {.5f, IN_YW - .2f}, {.5f, IN_YW + .05f}, {-.3f, IN_YW + .07f}}, false);
    justice_slab(a, b, 9, low, IN_YW);
  }
  louvre_roof({{19.5f, -29}, {-5, -29}, {-15, -32.5f}, {-27.5f, -46}, {-34.1f, -39.9f}, {-21, -25.5f}, {-13.6f, -20}, {19.5f, -20}}, true, IN_YW + .05f, 2.8f, 3.2f);
  m.st = wall, m.quad({-27.5f, 0, -46}, {-34.1f, 0, -39.9f}, {-34.1f, IN_YW, -39.9f}, {-27.5f, IN_YW, -46});
  const std::vector<vec2> S_{{-64, 26}, {-64, 11}, {-67.6f, 11.6f}, {-74.4f, 22.6f}};
  m.st = zinc(), prism(S_, 11.8f, 11.8f, true, false);
  justice_face({-74.4f, 22.6f}, {-64, 26}, low, 11.8f, 3, {{1.2f, 2.8f, 1.5f, 1}, {5.4f, 2.8f, 1.3f, 0}, {9.0f, 1.8f, 1.2f, 0}}, 900, wall);
  m.st = trim, mould({{-74.4f, 22.6f}, {-64, 26}}, {{0, 11.2f}, {.4f, 11.6f}, {.4f, 11.8f}, {-.3f, 11.84f}}, false);
  solidPrism(S_, low, 11.8f);
  if (nr) lamp({0, 6.5f, 9}, vec3{1, .80f, .52f} * 8, 24), lamp({-55, 7, 33}, vec3{1, .80f, .52f} * 6, 20), lamp({55, 7, 33}, vec3{1, .80f, .52f} * 6, 20);
}
