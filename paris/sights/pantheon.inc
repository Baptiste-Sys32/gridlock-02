// The Pantheon: a Greek cross 84 m wide with bare walls, a temple front of 22 columns to the west (z), and over the crossing, five metres behind the middle of the frame, a drum in a ring
// of 32 columns with the dome. The windows of the church were walled up in 1791.

// A fluted column with a leafy head, for the portico: p the middle of its foot.
void pantheon_column(vec3 p, float r, float h) {
  if (!nr) { m.cyl(p, p + vec3{0, h - r * 2, 0}, r, r * .86f, 6, false), m.cyl(p + vec3{0, h - r * 2, 0}, p + vec3{0, h, 0}, r * .9f, r * 1.4f, 4, false); return; }
  box({p.x - r * 1.36f, p.y, p.z - r * 1.36f}, {p.x + r * 1.36f, p.y + r * .32f, p.z + r * 1.36f}, 4);
  lathe(p, {{r * 1.30f, r * .32f}, {r * 1.36f, r * .46f}, {r * 1.16f, r * .60f}, {r * 1.20f, r * .76f}, {r * 1.02f, r * .86f}, {r, r * .96f}}, 12);
  const float y0 = p.y + r * .96f, y1 = p.y + h - r * 2.42f;
  const int F = 20;
  const float R[3] = {r, r * .955f, r * .85f}, Y[3] = {y0, lerp(y0, y1, .42f), y1};
  for (int j = 0; j < 2; j++)
    for (int i = 0; i < F; i++) {
      auto q = [&](float t, float f, int k_) { return vec3{p.x + cosf(t) * R[k_] * f, Y[k_], p.z + sinf(t) * R[k_] * f}; };
      const float a = TAU * i / F, b = TAU * (i + .5f) / F, c = TAU * (i + 1) / F;
      m.quad(q(b, .905f, j), q(a, 1, j), q(a, 1, j + 1), q(b, .905f, j + 1)), m.quad(q(c, 1, j), q(b, .905f, j), q(b, .905f, j + 1), q(c, 1, j + 1));
    }
  const float c = p.y + h - r * 2.42f;  // the head: a bell, two rows of leaves, a scroll under each corner of the slab
  lathe({p.x, c, p.z}, {{r * .86f, 0}, {r * .98f, r * .07f}, {r * .86f, r * .16f}, {r * .90f, r * 1.3f}, {r * 1.22f, r * 2.1f}}, 10);
  auto leaf = [&](float a, float w, float ya, float yb, float ra, float out) {
    const vec3 e{cosf(a), 0, sinf(a)}, s_{e.z * w, 0, -e.x * w}, o{p.x, c, p.z};
    const vec3 A = o + e * ra + vec3{0, ya, 0}, B = o + e * (ra + out * .25f) + vec3{0, lerp(ya, yb, .72f), 0}, C = o + e * (ra + out) + vec3{0, yb, 0};
    m.quad(A - s_, A + s_, B + s_, B - s_), m.quad(B - s_, B + s_, C + s_ * .6f, C - s_ * .6f);
  };
  for (int i = 0; i < 8; i++) leaf(TAU * i / 8, r * .33f, r * .16f, r * .92f, r * .90f, r * .36f), leaf(TAU * (i + .5f) / 8, r * .33f, r * .5f, r * 1.50f, r * .92f, r * .40f);
  for (int i = 0; i < 4; i++) leaf(TAU * (i + .5f) / 4, r * .20f, r * 1.3f, r * 2.14f, r * .96f, r * .74f);
  box({p.x - r * 1.34f, p.y + h - r * .30f, p.z - r * 1.34f}, {p.x + r * 1.34f, p.y + h, p.z + r * 1.34f}, 8);
}
// A man of stone in few triangles, for reliefs and gables: a robe, a head, arms. h: his height; kind picks what the arms do, 3: he sits.
void pantheon_man(vec3 p, float h, float turn, int kind = 0) {
  const mat4 keep = m.X;
  m.X = m.X * mAt(p, -turn) * mStretch({h, h, h});
  if (!nr) m.cyl({0, 0, 0}, {0, .95f, 0}, .17f, .07f, 4, false);
  else {
    if (kind == 3) lathe({0, 0, 0}, {{.24f, 0}, {.22f, .36f}, {.14f, .42f}, {.15f, .72f}, {.05f, .84f}}, 7), m.cyl({0, .40f, .05f}, {0, .36f, .30f}, .13f, .10f, 5, false), m.cyl({0, .38f, .28f}, {0, 0, .30f}, .11f, .13f, 5, false);
    else lathe({0, 0, 0}, {{.17f, 0}, {.12f, .24f}, {.11f, .48f}, {.145f, .74f}, {.05f, .85f}}, 7);
    m.ball({0, .92f, .01f}, {.056f, .075f, .064f}, 6, 5);
    for (float e : {-1.f, 1.f}) {
      const bool up = kind == 1 && e > 0, on_ = kind == 2;
      const vec3 a{e * .13f, .77f, 0}, b = up ? vec3{e * .22f, .92f, .06f} : vec3{e * .19f, .57f, .05f}, c = up ? vec3{e * .18f, 1.10f, .09f} : on_ ? vec3{e * .04f, .62f, .19f} : vec3{e * .15f, .42f, .13f};
      m.cyl(a, b, .042f, .034f, 4, false), m.cyl(b, c, .034f, .026f, 4, false);
    }
  }
  m.X = keep;
}
// Letters cut into stone, h high, the middle of the line at (x, y) on a wall that looks along +z. Only those that the building needs.
void pantheon_words(const char *t, float x, float y, float z, float h, float pitch, float bold = 1) {
  static const char *const G[26] = {"awe gi", 0, "txvpfbdj", "auxtjda", "eauy kn", 0, "txvpfbdjom", "au ey ko", "wc", 0, 0, "uae", "aumye", "auey", "bdjtxvpfb", "auxtnk", 0, "auxtnk me", "txvplnjdbf", "uy wc", "upfbdjty", 0, "ubmdy", "ue ay", 0, 0};  // lines over a grid of five by five points
  const int n = (int)strlen(t);
  const float s_ = h / 4, w = h * .062f * bold;
  for (int i = 0; i < n; i++) {
    const char *g_ = t[i] >= 'A' && t[i] <= 'Z' ? G[t[i] - 'A'] : nullptr;
    if (!g_) continue;
    auto at_ = [&](char c) { return vec2{x + (i - (n - 1) * .5f) * pitch + ((c - 'a') % 5 - 2) * s_ * .80f, y + ((c - 'a') / 5) * s_}; };
    for (const char *c = g_; c[0] && c[1]; c++) {
      if (c[0] == ' ' || c[1] == ' ') continue;
      const vec2 a = at_(c[0]), b = at_(c[1]), u = norm(b - a), q{-u.y * w, u.x * w}, e = u * (w * .6f);
      const vec2 A = a - e, B = b + e;
      m.quad({A.x - q.x, A.y - q.y, z}, {B.x - q.x, B.y - q.y, z}, {B.x + q.x, B.y + q.y, z}, {A.x + q.x, A.y + q.y, z});
    }
  }
}
void pantheon() {
  const float CZ = -5, HW = 20, TX = 42, ZF = 39, ZR = -49, FLOOR = 1.85f, YC = FLOOR + 19, YE = 25.05f, YT = 26.3f;  // middle and half width of the cross, its ends; the floor of the portico, the heads of its columns, the cornice, the top of the walls
  const float fl = .020f, low = -3.4f;
  const Finish wall = stone(0xcfc5b1, .62f, fl), trim = carved(0xd9d0be, fl * 1.1f), relief = carved(0xc6bca7, fl * 1.1f), filled = stone(0xd3cab8, .62f, fl), shade = carved(0x9a907c, .014f), inner = stone(0x988e7a, .62f, .013f), innerTrim = carved(0xa69c87, .014f);
  const Finish roof = lead(0x8a8f91), skin = lead(0x8b9092), pane = dark(nr ? 0x1c2126 : 0x2b3035), door = bronze(0x3a4236);

  // ---- the body ----
  const std::vector<vec2> P{{-HW, ZF}, {HW, ZF}, {HW, CZ + HW}, {TX, CZ + HW}, {TX, CZ - HW}, {HW, CZ - HW}, {HW, ZR}, {11.5f, ZR}, {11.5f, -53.4f}, {-11.5f, -53.4f}, {-11.5f, ZR}, {-HW, ZR}, {-HW, CZ - HW}, {-TX, CZ - HW}, {-TX, CZ + HW}, {-HW, CZ + HW}};
  m.st = wall, prism(P, low, YT, false);
  m.st = roof, prism(P, YT, YT, true, false);
  m.st = trim;
  if (nr) mould(P, {{0, low}, {.55f, low}, {.55f, 1.55f}, {.42f, 1.75f}, {.42f, 2.15f}, {.12f, 2.4f}, {0, 2.42f}});
  else mould(P, {{0, low}, {.55f, low}, {.55f, 2.0f}, {0, 2.42f}});
  if (nr) mould(P, {{0, YC}, {.10f, YC + .02f}, {.10f, YC + .7f}, {.22f, YC + .74f}, {.22f, YC + 1.3f}, {.40f, YC + 1.42f}, {.40f, YC + 1.6f}, {0, YC + 1.62f}});
  mould(P, nr ? std::vector<vec2>{{0, YE - 1.75f}, {.25f, YE - 1.6f}, {.30f, YE - 1.25f}, {.75f, YE - 1.1f}, {1.25f, YE - 1.0f}, {1.28f, YE - .45f}, {1.5f, YE - .08f}, {1.5f, YE}, {0, YE + .05f}} : std::vector<vec2>{{0, YE - 1.75f}, {1.4f, YE - .9f}, {1.5f, YE}, {0, YE + .05f}});
  // garlands all along under the entablature; the windows that were walled up, hardly to be seen; small gratings of the crypt
  struct Side { vec2 a, b; };
  const Side side[] = {{{HW, ZF}, {HW, CZ + HW}}, {{HW, CZ + HW}, {TX, CZ + HW}}, {{TX, CZ + HW}, {TX, CZ - HW}}, {{TX, CZ - HW}, {HW, CZ - HW}}, {{HW, CZ - HW}, {HW, ZR}}, {{HW, ZR}, {11.5f, ZR}}, {{11.5f, -53.4f}, {-11.5f, -53.4f}},
                       {{-11.5f, ZR}, {-HW, ZR}}, {{-HW, ZR}, {-HW, CZ - HW}}, {{-HW, CZ - HW}, {-TX, CZ - HW}}, {{-TX, CZ - HW}, {-TX, CZ + HW}}, {{-TX, CZ + HW}, {-HW, CZ + HW}}, {{-HW, CZ + HW}, {-HW, ZF}}};
  for (const Side &q : side) {
    const vec2 d = q.b - q.a;
    const float L = len(d);
    Turned t(*this, {q.a.x, 0, q.a.y}, atan2f(d.y, d.x));
    m.st = relief;
    if (!nr) { m.st = carved(0xaca18c, fl); box({0, YC - 2.2f, 0}, {L, YC - .5f, .15f}, 16); continue; }
    const int n = std::max(2, (int)roundf(L / 3.6f));
    box({0, YC - 2.75f, 0}, {L, YC - 2.5f, .10f}, 16);
    for (int i = 0; i < n; i++) {
      const float a = (i + .06f) * L / n, b = (i + .94f) * L / n;
      const int seg = 6;
      auto p = [&](int j, float up) { const float u = (float)j / seg; return vec2{lerp(a, b, u), YC - .55f - 1.25f * (1 - (2 * u - 1) * (2 * u - 1)) + up}; };
      for (int j = 0; j < seg; j++) {
        const float w0 = .15f + .20f * sinf(PI * j / seg), w1 = .15f + .20f * sinf(PI * (j + 1) / seg);
        const vec2 A = p(j, -w0), B = p(j + 1, -w1), C = p(j + 1, w1), D = p(j, w0), M0 = p(j, 0), M1 = p(j + 1, 0);
        m.quad({A.x, A.y, .02f}, {B.x, B.y, .02f}, {M1.x, M1.y, .30f}, {M0.x, M0.y, .30f}), m.quad({M0.x, M0.y, .30f}, {M1.x, M1.y, .30f}, {C.x, C.y, .02f}, {D.x, D.y, .02f});
      }
      const float k_ = (i + 0.f) * L / n;
      if (i) box({k_ - .16f, YC - 1.9f, 0}, {k_ + .16f, YC - .35f, .20f}, 16);
    }
    if (L < 12) continue;
    const int w = L > 30 ? 5 : 3;
    m.st = filled;
    for (int i = 0; i < w; i++) { const float c = (i + .5f) * L / w; if (w < 5 || i != 2) box({c - 1.9f, 6.2f, 0}, {c + 1.9f, 15.4f, .035f}, 16); }
    m.st = pane;
    for (int i = 0; i < w * 2; i++) { const float c = (i + .5f) * L / (w * 2); sheet({{c - .55f, 1.05f, .56f}, {c + .55f, 1.05f, .56f}, {c + .55f, 1.5f, .56f}, {c - .55f, 1.5f, .56f}}); }
  }
  for (float s_ : {-1.f, 1.f}) {  // a tall blind door in the end of each transept
    Turned t(*this, {s_ * TX, 0, CZ}, s_ > 0 ? -PI / 2 : PI / 2);
    m.st = trim;
    opening({0, 2.42f, 0}, 3.6f, 7.4f, false, stone(0xb9af9b, .62f, .016f), .55f, nr ? .22f : .3f);
    box({-3.0f, 10.4f, 0}, {3.0f, 11.0f, .75f}, 16);
  }
  { // the back: a porch over the way down to the crypt, a flight of steps on either side of it
    m.st = trim;
    box({-4.6f, low, -55.6f}, {4.6f, 1.6f, -53.4f}, 4 | 32);
    Turned t(*this, {0, 0, -53.4f}, PI);
    opening({0, 1.6f, 0}, 2.6f, 5.2f, true, wood(0x4d3a2a), .45f, nr ? .25f : .3f);
  }
  solid({-4.6f, low, -55.6f}, {4.6f, 1.6f, -53.4f});
  steps(4.6f, 12.0f, -55.6f, -53.4f, -.4f, 1.6f, 2, trim), steps(-12.0f, -4.6f, -55.6f, -53.4f, -1.1f, 1.6f, 1, trim);
  solid({-HW, low, ZR}, {HW, 26, ZF}), solid({-TX, low, CZ - HW}, {TX, 26, CZ + HW}), solid({-11.5f, low, -53.4f}, {11.5f, 26, ZR});

  // ---- low roofs over the four arms, behind the parapet ----
  m.st = roof;
  gable(-13, 14, 13, ZF - 2, YT, 3.6f, false, wall), gable(-13, ZR + 2, 13, CZ - 19, YT, 3.6f, false, wall);
  gable(-TX + 3, CZ - 13, -18, CZ + 13, YT, 3.6f, true, wall), gable(18, CZ - 13, TX - 3, CZ + 13, YT, 3.6f, true, wall);

  // ---- the portico ----
  const float XA[3] = {2.8f, 8.4f, 14.0f}, XW = 19.6f, ZA[3] = {53.7f, 48.1f, 42.5f}, r = .95f;
  m.st = stone(0xc4baa6, .5f, .014f);
  box({-21, low, ZF}, {21, FLOOR, 55.3f}, 4 | 16);
  solid({-21, low, ZF}, {21, FLOOR, 55.3f});
  for (float s_ : {-1.f, 1.f}) {
    const float a = s_ < 0 ? -21 : 17.6f, b = s_ < 0 ? -17.6f : 21;
    m.st = trim;
    block({a, low, 55.3f}, {b, FLOOR, 58.4f}, 4 | 16);
    if (nr) box({a - .12f, FLOOR - .3f, 55.3f}, {b + .12f, FLOOR + .06f, 58.52f}, 16);
  }
  const Finish tread = stone(0xcac1b0, 0, .012f);
  steps(-17.6f, 17.6f, 55.3f, 61.2f, -1.1f, FLOOR, 0, tread);
  steps(21, 27, 43.2f, 53, .1f, FLOOR, 2, tread), steps(-27, -21, 43.2f, 53, -1.4f, FLOOR, 1, tread);
  m.st = trim;
  for (float s_ : {-1.f, 1.f}) {
    for (int j = 0; j < 3; j++) {
      for (float x : XA) pantheon_column({s_ * x, FLOOR, ZA[j]}, r, 19), solidRound({s_ * x, 0, ZA[j]}, r * 1.15f, low, 20);
      if (j) pantheon_column({s_ * XW, FLOOR, ZA[j]}, r, 19), solidRound({s_ * XW, 0, ZA[j]}, r * 1.15f, low, 20);
    }
  }
  const std::vector<vec2> E{{-20.65f, ZF}, {-20.65f, 49.2f}, {-15.05f, 49.2f}, {-15.05f, 54.8f}, {15.05f, 54.8f}, {15.05f, 49.2f}, {20.65f, 49.2f}, {20.65f, ZF}};
  if (nr) mould(E, {{0, YC}, {0, YC + .7f}, {.12f, YC + .74f}, {.12f, YC + 1.3f}, {.32f, YC + 1.42f}, {.32f, YC + 1.6f}, {.04f, YC + 1.62f}, {.04f, YE - 1.75f}, {.25f, YE - 1.6f}, {.30f, YE - 1.25f}, {.75f, YE - 1.1f}, {1.25f, YE - 1.0f}, {1.28f, YE - .45f}, {1.5f, YE - .08f}, {1.5f, YE}, {0, YE + .05f}}, false);
  else mould(E, {{0, YC}, {0, YE - 1.75f}, {1.4f, YE - .9f}, {1.5f, YE}, {0, YE + .05f}}, false);
  {  // the ceiling, between beams from column to column
    const float y = YC + (nr ? 1.25f : .02f);
    m.st = shade;
    m.quad({-15.05f, y, 49.2f}, {15.05f, y, 49.2f}, {15.05f, y, 54.8f}, {-15.05f, y, 54.8f}), m.quad({-20.65f, y, ZF}, {20.65f, y, ZF}, {20.65f, y, 49.2f}, {-20.65f, y, 49.2f});
    if (nr) {
      m.st = innerTrim;
      for (int j = 0; j < 3; j++) { const float X = j ? 20.6f : 15.0f; box({-X, YC, ZA[j] - (j ? .8f : 1.05f)}, {X, y + .02f, ZA[j] + (j ? .8f : 1.05f)}, 8 | 1 | 2); }
      for (float s_ : {-1.f, 1.f}) {
        for (float x : XA) box({s_ * x - .8f, YC + .03f, ZF}, {s_ * x + .8f, y + .02f, 53.7f}, 8 | 16 | 32);
        box({s_ * XW - .8f, YC + .03f, ZF}, {s_ * XW + .8f, y + .02f, 48.1f}, 8 | 16 | 32);
      }
    }
  }
  m.st = roof;
  for (float s_ : {-1.f, 1.f}) { const float a = s_ < 0 ? -20.65f : 15, b = s_ < 0 ? -15 : 20.65f; m.quad({a, YE + .05f, 49.2f}, {b, YE + .05f, 49.2f}, {b, YE + .05f, ZF}, {a, YE + .05f, ZF}); }
  m.st = trim;
  pediment(-16.3f, 16.3f, YE + .05f, 6.5f, ZF - 2, 56.3f, .85f);
  if (nr) {  // under its slopes a row of teeth; the frieze of the gable: the Fatherland hands out wreaths to great men
    for (float s_ : {-1.f, 1.f})
      for (int i = 0; i < 30; i++) { const float u = (i + .6f) / 31, x = s_ * lerp(16.0f, 0, u), y = YE + .05f + 6.5f * u; box({x - .14f, y - .42f, 55.45f}, {x + .14f, y - .05f, 55.95f}, 16 | 8); }
    m.st = relief;
    for (int i = -8; i <= 8; i++) {
      const float x = i * 1.62f, room = 6.3f * (1 - fabsf(x) / 16.3f), h = std::min(room * .93f, i ? 4.1f : 5.6f);
      if (h > 1.25f) pantheon_man({x, YE + .1f, 55.62f}, h * (i & 1 ? .97f : .92f), i * -.10f, i ? (abs(i) > 5 ? 3 : i % 3 == 0 ? 1 : 2) : 1);
    }
    m.st = carved(0x4a4438, .006f);
    pantheon_words("AUX GRANDS HOMMES LA PATRIE RECONNAISSANTE", 0, YC + 1.76f, 54.8f + .075f, .66f, .655f);
  } else {
    m.st = relief;
    for (int i = -3; i <= 3; i++) { const float x = i * 3.1f, h = 5.2f * (1 - fabsf(x) / 14.5f); m.cyl({x, YE, 55.7f}, {x, YE + h, 55.5f}, 1.2f, .35f, 5, false); }
  }
  {  // the wall behind the columns: three doors of bronze, flat columns, scenes in relief
    Turned t(*this, {0, 0, ZF}, 0);
    m.st = inner, m.quad({-20.6f, FLOOR, .05f}, {20.6f, FLOOR, .05f}, {20.6f, YC + 1.2f, .05f}, {-20.6f, YC + 1.2f, .05f});
    m.st = innerTrim;
    opening({0, FLOOR, .05f}, 4.6f, 9.6f, false, door, .7f, .3f);
    box({-3.6f, FLOOR + 10.6f, 0}, {3.6f, FLOOR + 11.3f, .9f}, 16);
    for (float s_ : {-1.f, 1.f}) {
      m.st = innerTrim;
      opening({s_ * 11.2f, FLOOR, .05f}, 2.9f, 6.0f, false, door, .45f, .25f);
      if (nr) box({s_ * 11.2f - 2.2f, FLOOR + 6.6f, 0}, {s_ * 11.2f + 2.2f, FLOOR + 7.0f, .6f}, 16);
      for (float x : {5.6f, 16.8f}) pilaster({s_ * x, FLOOR, 0}, 1.5f, 19, .4f);
      m.st = innerTrim;
      box({s_ * 11.2f - 3.0f, 11.6f, 0}, {s_ * 11.2f + 3.0f, 14.8f, .16f}, 16);
      if (nr) for (int i = 0; i < 5; i++) pantheon_man({s_ * 11.2f - 2.2f + i * 1.1f, 11.75f, .22f}, 2.6f, (i - 2) * .3f, i % 3);
    }
    if (nr) {
      m.st = innerTrim, box({-3.0f, 14.2f, 0}, {3.0f, 17.2f, .16f}, 16);
      for (int i = 0; i < 5; i++) pantheon_man({-2.2f + i * 1.1f, 14.35f, .22f}, 2.5f, (i - 2) * -.3f, (i + 1) % 3);
      m.st = bronze(0x55604c);  // the panels of the great door
      for (int i = 0; i < 2; i++) for (int j = 0; j < 4; j++) box({i * 2.2f - 1.95f, FLOOR + .4f + j * 2.3f, .06f}, {i * 2.2f - .25f, FLOOR + 2.3f + j * 2.3f, .16f}, 16);
    }
  }

  // ---- the drum and the dome ----
  const vec3 D{0, 0, CZ};
  const int N = nr ? 44 : 24;
  const float YB = 30.6f, YG = 36.6f, HC = 11.2f, YK = YG + HC, YR = YK + 2.4f, YA = 57.2f, YD = 60.4f;  // the square base, the gallery and its columns, its top, the top of the attic, the foot of the dome
  std::vector<vec2> oct;
  for (vec2 q : {vec2{-11, 19.2f}, {11, 19.2f}, {19.2f, 11}, {19.2f, -11}, {11, -19.2f}, {-11, -19.2f}, {-19.2f, -11}, {-19.2f, 11}}) oct.push_back(q + vec2{0, CZ});
  m.st = wall, prism(oct, YT - .5f, YB, true);
  m.st = trim, mould(oct, {{0, YB - .7f}, {.45f, YB - .35f}, {.45f, YB}, {0, YB + .02f}});
  m.st = wall, lathe(D, {{18.4f, YB}, {18.4f, YG - .9f}}, N);
  m.st = trim, lathe(D, {{18.4f, YG - .9f}, {18.95f, YG - .55f}, {18.95f, YG - .1f}, {17.9f, YG}, {12.2f, YG}}, N);
  m.st = pane;
  for (int i = 0; i < 16; i++) {  // small openings below the gallery
    const float a = TAU * (i + .5f) / 16;
    Turned t(*this, {cosf(a) * 18.4f, 0, CZ + sinf(a) * 18.4f}, a - PI / 2);
    if (nr) sheet({{-.7f, 32.2f, .04f}, {.7f, 32.2f, .04f}, {.7f, 34.2f, .04f}, {-.7f, 34.2f, .04f}});
  }
  m.st = shade, lathe(D, {{12.4f, YG}, {12.4f, YK}}, nr ? 32 : 16);
  for (int i = 0; i < 16; i++) {
    const float a = TAU * (i + .5f) / 16;
    Turned t(*this, {cosf(a) * 12.33f, 0, CZ + sinf(a) * 12.33f}, a - PI / 2);
    m.st = trim;
    if (!nr) { m.st = pane, sheet({{-.95f, YG + 1.4f, .3f}, {.95f, YG + 1.4f, .3f}, {.95f, YG + 8.4f, .3f}, {-.95f, YG + 8.4f, .3f}}); continue; }
    invalides_hole(YG + 1.4f, 1.9f, 7.4f, .3f, .22f, pane);
  }
  for (int i = 0; i < 4; i++) {  // four solid piers with the stairs in them interrupt the ring
    const float a = TAU * (i + .5f) / 4;
    Turned t(*this, {cosf(a) * 12, 0, CZ + sinf(a) * 12}, a - PI / 2);
    m.st = wall;
    box({-2.3f, YG, 0}, {2.3f, YK, 3.95f}, 4 | 8 | 16);
    m.st = pane;
    if (nr) sheet({{-.6f, YG, 3.99f}, {.6f, YG, 3.99f}, {.6f, YG + 2.6f, 3.99f}, {-.6f, YG + 2.6f, 3.99f}});
  }
  m.st = trim;
  for (int i = 0; i < 32; i++) {
    const float a = TAU * (i + .5f) / 32;
    const vec3 p{cosf(a) * 16.2f, YG, CZ + sinf(a) * 16.2f};
    if (!nr) { m.cyl(p, p + vec3{0, HC, 0}, .66f, .62f, 5, false); continue; }
    lathe(p, {{.86f, 0}, {.84f, .35f}, {.62f, .5f}, {.53f, HC - 1.4f}, {.60f, HC - 1.35f}, {.58f, HC - .9f}, {.86f, HC - .18f}}, 8);
    Turned t(*this, p, a);
    box({-.84f, HC - .2f, -.84f}, {.84f, HC, .84f}, 8);
  }
  m.st = shade;
  {  // the ceiling of the gallery, seen from below
    const int n = nr ? 32 : 16;
    for (int i = 0; i < n; i++) {
      const float a = TAU * i / n, b = TAU * (i + 1) / n;
      auto q = [&](float t, float R) { return vec3{cosf(t) * R, YK, CZ + sinf(t) * R}; };
      m.quad(q(a, 12.3f), q(a, 16.95f), q(b, 16.95f), q(b, 12.3f));
    }
  }
  m.st = trim;
  if (nr) lathe(D, {{16.9f, YK}, {16.9f, YK + .55f}, {17.0f, YK + .58f}, {17.0f, YK + .95f}, {16.86f, YK + 1.0f}, {16.86f, YK + 1.45f}, {17.2f, YK + 1.6f}, {17.75f, YK + 1.75f}, {17.8f, YK + 2.2f}, {17.95f, YR}, {12.4f, YR + .02f}}, N);
  else lathe(D, {{16.9f, YK}, {16.9f, YK + 1.45f}, {17.9f, YR - .4f}, {17.9f, YR}, {12.4f, YR + .02f}}, N);
  if (nr) {
    lathe(D, {{16.95f, YR}, {16.95f, YR + .25f}, {16.65f, YR + .25f}, {16.65f, YR}}, N), lathe(D, {{16.62f, YR + 1.2f}, {17.0f, YR + 1.2f}, {17.0f, YR + 1.42f}, {16.62f, YR + 1.42f}, {16.62f, YR + 1.2f}}, N);
    for (int i = 0; i < 160; i++) { const float a = TAU * i / 160; const vec3 p{cosf(a) * 16.8f, YR + .25f, CZ + sinf(a) * 16.8f}; if (i % 10) m.cyl(p, p + vec3{0, .96f, 0}, .13f, .09f, 4, false); else { Turned t(*this, p, a); box({-.22f, 0, -.32f}, {.22f, 1.22f, .32f}, 4); } }
  } else lathe(D, {{16.95f, YR}, {16.95f, YR + 1.4f}, {16.6f, YR + 1.4f}, {16.6f, YR}}, N);
  m.st = wall, lathe(D, {{12.4f, YR}, {12.4f, YA}}, nr ? 48 : 24);
  for (int i = 0; i < 16; i++) {  // the attic over the gallery: round-headed windows between flat columns
    const float a = TAU * (i + .5f) / 16, b = TAU * i / 16;
    {
      Turned t(*this, {cosf(a) * 12.38f, 0, CZ + sinf(a) * 12.38f}, a - PI / 2);
      m.st = trim;
      if (nr) invalides_hole(YR + 1.5f, 2.1f, 4.2f, .32f, .24f, pane);
      else m.st = pane, sheet({{-1.1f, YR + 1.6f, .15f}, {1.1f, YR + 1.6f, .15f}, {1.1f, YR + 5.4f, .15f}, {-1.1f, YR + 5.4f, .15f}});
    }
    if (!nr) continue;
    Turned t(*this, {cosf(b) * 12.3f, 0, CZ + sinf(b) * 12.3f}, b - PI / 2);
    m.st = trim, pilaster({0, YR, 0}, .85f, YA - YR, .28f);
  }
  m.st = trim;
  lathe(D, nr ? std::vector<vec2>{{12.4f, YA - .5f}, {12.75f, YA - .3f}, {12.8f, YA + .1f}, {13.35f, YA + .35f}, {13.4f, YA + .85f}, {12.8f, YA + .95f}, {12.8f, YA + 1.7f}, {12.35f, YA + 1.75f}, {12.35f, YA + 2.4f}, {11.95f, YA + 2.45f}, {11.95f, YD}, {11.5f, YD + .03f}}
                   : std::vector<vec2>{{12.4f, YA - .4f}, {13.4f, YA + .3f}, {13.4f, YA + .85f}, {12.6f, YA + 1.0f}, {12.4f, YA + 2.0f}, {11.6f, YD}}, N);
  auto B = bowl(11.6f, 13.1f, nr ? 14 : 7, 2.7f, .94f);
  for (vec2 &q : B) q.y += YD;
  m.st = skin, lathe(D, B, N);
  m.st = lead(0x8f979c), ribs(D, nr ? B : std::vector<vec2>{B[0], B[3], B[6]}, 16, nr ? .55f : .7f, nr ? .16f : .25f, PI / 16);
  // the lantern
  const float YL = YD + 13.1f;
  m.st = trim;
  lathe(D, {{2.6f, YL - .3f}, {3.3f, YL + .1f}, {3.3f, YL + .5f}, {2.4f, YL + .55f}, {2.4f, YL + 1.0f}}, nr ? 24 : 10);
  m.st = pane, lathe(D, {{1.45f, YL + .9f}, {1.45f, YL + 5.0f}}, nr ? 16 : 8);
  m.st = trim;
  for (int i = 0; i < 8; i++) {
    const float a = TAU * (i + .5f) / 8;
    const vec3 p{cosf(a) * 1.85f, YL + .9f, CZ + sinf(a) * 1.85f};
    if (nr) lathe(p, {{.36f, 0}, {.34f, .2f}, {.26f, .3f}, {.23f, 3.6f}, {.40f, 4.1f}}, 8); else if (i & 1) m.cyl(p, p + vec3{0, 4.1f, 0}, .45f, .45f, 4, false);
  }
  lathe(D, {{2.4f, YL + .9f}, {1.2f, YL + 1.0f}}, 8), lathe(D, {{1.4f, YL + 5.0f}, {2.3f, YL + 5.0f}, {2.3f, YL + 5.4f}, {2.6f, YL + 5.6f}, {2.6f, YL + 5.8f}, {2.0f, YL + 5.9f}}, nr ? 20 : 10);
  m.st = skin, lathe(D, {{2.05f, YL + 5.85f}, {1.95f, YL + 6.5f}, {1.45f, YL + 7.2f}, {.6f, YL + 7.65f}, {.3f, YL + 7.8f}, {.2f, YL + 8.2f}}, nr ? 16 : 8);
  m.st = gold(.01f);
  if (nr) m.ball({0, YL + 8.4f, CZ}, {.28f, .28f, .28f}, 10, 7), box({-.07f, YL + 8.6f, CZ - .07f}, {.07f, YL + 10.1f, CZ + .07f}), box({-.48f, YL + 9.35f, CZ - .07f}, {.48f, YL + 9.5f, CZ + .07f});
  else m.cyl({0, YL + 8.1f, CZ}, {0, YL + 9.8f, CZ}, .26f, .12f, 4, false);

  // ---- round it: railings that close the four corners, two great men on their pedestals ----
  auto rail = [&](vec2 a, vec2 b) {
    const vec2 d = b - a;
    const int n = std::max(1, (int)roundf(len(d) / 7));
    for (int i = 0; i < n; i++) {
      const vec2 p = a + d * ((float)i / n), q = a + d * ((i + 1.f) / n), u = norm(d);
      const float L = len(q - p), ya = ground(p.x, p.y), yb = ground(q.x, q.y), y = std::max(ya, yb) + .55f, lo = std::min(ya, yb) - .4f;
      m.st = trim;
      {
        Turned t(*this, {p.x, 0, p.y}, atan2f(u.y, u.x));
        box({0, lo, -.2f}, {L, y, .2f}, 4);
        if (nr) box({-.32f, lo, -.32f}, {.32f, y + .25f, .32f}, 4);
        m.st = S(0x1f2622, M_METAL, .5f, 0, .4f);
        if (nr) box({-.07f, y, -.07f}, {.07f, y + 2.45f, .07f}, 4), m.ball({0, y + 2.55f, 0}, {.12f, .16f, .12f}, 6, 5), box({0, y + 1.95f, -.025f}, {L, y + 2.02f, .025f});
        m.st = S(0x1f2622, M_FENCE, .5f, 0, 1);
        m.quadUV({0, y, 0}, {L, y, 0}, {L, y + 2.2f, 0}, {0, y + 2.2f, 0}, {0, 0, L * .8f, .84f});
        m.quadUV({L, y, -.01f}, {0, y, -.01f}, {0, y + 2.2f, -.01f}, {L, y + 2.2f, -.01f}, {L * .8f, 0, 0, .84f});
      }
      const vec2 c = (p + q) * .5f;
      solidTurned({c.x, 0, c.y}, L * .5f, .2f, atan2f(u.y, u.x), lo, y + 2.2f, SF_METAL, true);
    }
  };
  if (nr)
    for (float s_ : {-1.f, 1.f}) {
      const float w = s_ * 41.7f;
      rail({s_ * 27.2f, 50.5f}, {w, 50.5f}), rail({w, 50.5f}, {w, CZ + HW + .5f});
      rail({w, CZ - HW - .5f}, {w, -58}), rail({w, -58}, {s_ * 13.5f, -58}), rail({s_ * 13.5f, -58}, {s_ * 13.5f, -53.0f});
      const float x = s_ * 34, y = ground(x, 58);
      m.st = trim;
      block({x - 1.5f, y - .8f, 56.5f}, {x + 1.5f, y + .35f, 59.5f}), box({x - 1.0f, y + .35f, 57}, {x + 1.0f, y + 2.9f, 59}, 4 | 8), box({x - 1.2f, y + 2.9f, 56.8f}, {x + 1.2f, y + 3.2f, 59.2f});
      m.st = bronze(0x3f4a40), figure({x, y + 3.2f, 58}, 3.0f, 0);
      solid({x - 1.0f, y + .35f, 57}, {x + 1.0f, y + 6, 59});
    }
  lamp({-11.2f, 9, 46}, vec3{1, .80f, .52f} * 7, 22), lamp({11.2f, 9, 46}, vec3{1, .80f, .52f} * 7, 22), lamp({0, 9, 51}, vec3{1, .80f, .52f} * 6, 20);
}
