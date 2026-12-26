// The Sacre-Coeur on its hill: a cross of white stone under one tall dome and four small ones, the bell tower behind the choir, a porch with two bronze riders,
// and before it the stairs down to a terrace over the street. The floor of the church lies 2 m above the pavement in its middle; the hill falls 6 m from left to right.
static Finish sacrecoeur_wall() { return stone(0xe3dfd5, .5f, .032f); }
static Finish sacrecoeur_trim() { return carved(0xeae7de, .034f); }
static Finish sacrecoeur_roof() { return stone(0xd6d2c9, .42f, .032f); }
static Finish sacrecoeur_shade() { return carved(0x8c877d, .006f); }
static int sacrecoeur_parts(float w) { return w > 3 ? 12 : w > 2.2f ? 8 : 6; }  // of an arch
// A raised band round the head of an arch.
void sacrecoeur_band(float c, float w, float spring, float z, float wide, float out) {
  const int n = sacrecoeur_parts(w);
  for (int j = 0; j < n; j++) {
    const vec2 a = arch((float)j / n, w, false), b = arch((j + 1.f) / n, w, false), A = a * (1 + 2 * wide / w), B = b * (1 + 2 * wide / w);
    const float f = z + out;
    m.quad({c + a.x, spring + a.y, f}, {c + b.x, spring + b.y, f}, {c + B.x, spring + B.y, f}, {c + A.x, spring + A.y, f}), m.quad({c + A.x, spring + A.y, f}, {c + B.x, spring + B.y, f}, {c + B.x, spring + B.y, z}, {c + A.x, spring + A.y, z});
  }
}
// A piece of wall with n arched openings, closed in its depth. rich: 1 with small columns at their sides and a band round their heads.
void sacrecoeur_row(float x0, float x1, float y0, float y1, float z, int n, float w, float sill, float spring, float deep, Finish fill, int rich = 0) {  // rich 2: the band only
  const Finish wall = m.st;
  const float P = (x1 - x0) / n;
  if (!nr) {
    m.quad({x0, y0, z}, {x1, y0, z}, {x1, y1, z}, {x0, y1, z});
    m.st = fill;
    for (int i = 0; i < n; i++) {
      const float c = x0 + P * (i + .5f), h = w * .5f, f = z + .15f;
      sheet({{c - h, sill, f}, {c + h, sill, f}, {c + h, spring, f}, {c + h * .6f, spring + h * .8f, f}, {c - h * .6f, spring + h * .8f, f}, {c - h, spring, f}});
    }
    m.st = wall;
    return;
  }
  const int seg = sacrecoeur_parts(w);
  for (int i = 0; i < n; i++) {
    const float c = x0 + P * (i + .5f), a = c - P * .5f, b = c + P * .5f, l = c - w * .5f, r = c + w * .5f, d = z - deep;
    m.quad({a, y0, z}, {l, y0, z}, {l, y1, z}, {a, y1, z}), m.quad({r, y0, z}, {b, y0, z}, {b, y1, z}, {r, y1, z});
    if (sill > y0 + .01f) m.quad({l, y0, z}, {r, y0, z}, {r, sill, z}, {l, sill, z}), m.quad({l, sill, z}, {r, sill, z}, {r, sill, d}, {l, sill, d});
    m.quad({l, sill, z}, {l, sill, d}, {l, spring, d}, {l, spring, z}), m.quad({r, sill, d}, {r, sill, z}, {r, spring, z}, {r, spring, d});
    std::vector<vec3> pane{{l, sill, d}, {r, sill, d}};
    for (int j = 0; j < seg; j++) {
      const vec2 u = arch((float)j / seg, w, false), v = arch((j + 1.f) / seg, w, false);
      m.quad({c + u.x, spring + u.y, z}, {c + v.x, spring + v.y, z}, {c + v.x, y1, z}, {c + u.x, y1, z}), m.quad({c + u.x, spring + u.y, d}, {c + v.x, spring + v.y, d}, {c + v.x, spring + v.y, z}, {c + u.x, spring + u.y, z});
    }
    for (int j = seg; j >= 0; j--) { const vec2 u = arch((float)j / seg, w, false); pane.push_back({c + u.x, spring + u.y, d}); }
    m.st = fill, sheet(pane), m.st = wall;
    if (!rich) continue;
    m.st = sacrecoeur_trim();
    sacrecoeur_band(c, w + .10f, spring, z, .34f, .18f);
    if (rich < 2) for (float s_ : {-1.f, 1.f}) {
      const float x = c + s_ * (w * .5f + .22f);
      m.cyl({x, sill + .25f, z + .12f}, {x, spring - .3f, z + .12f}, .15f, .14f, 5, false);
      box({x - .22f, spring - .34f, z}, {x + .22f, spring, z + .34f}, 16), box({x - .22f, sill, z}, {x + .22f, sill + .26f, z + .32f}, 16 | 4);
    }
    box({c - w * .5f - .5f, sill - .28f, z}, {c + w * .5f + .5f, sill, z + .36f}, 16);
    m.st = wall;
  }
}
// A dome like an egg, laid in courses that overlap like scales. y: its foot, h: its height where the lantern of radius r1 stands on it.
void sacrecoeur_egg(vec3 c, float r, float h, float r1, int rows, int seg) {
  if (!nr) rows = std::max(4, rows / 3), seg = std::max(8, seg / 2);
  const std::vector<vec2> b = bowl(r, h, rows, r1, .94f);
  std::vector<vec2> p;
  const float lip = r * .014f + .03f;
  for (int i = 0; i < rows; i++) {
    if (nr) p.push_back({b[i].x + lip, b[i].y});
    else p.push_back(b[i]);
    if (nr || i + 1 == rows) p.push_back(b[i + 1]);
  }
  lathe(c, p, seg);
}
// The lantern on a dome, with its own small dome and a cross: 13.3 m high if s is 1.
void sacrecoeur_lantern(vec3 c, float s, int cols) {
  auto P = [&](std::vector<vec2> p) { for (auto &q : p) q = q * s; return p; };
  const int seg = s > .8f ? 16 : s > .5f ? 12 : 8;
  if (!nr) {
    m.st = stone(0xcfcbc1, 0, .018f);
    lathe(c, P({{2.6f, -.4f}, {2.5f, 1.0f}, {1.75f, 1.05f}, {1.75f, 4.6f}, {2.5f, 5.0f}, {2.0f, 6.4f}, {1.2f, 8.7f}, {0, 10.2f}}), s > .5f ? 8 : 6);
    if (s < .5f) return;
  }
  if (nr) {
    m.st = sacrecoeur_trim();
    lathe(c, P({{2.75f, -.4f}, {2.75f, .7f}, {2.45f, .9f}, {2.3f, 1.0f}, {1.2f, 1.0f}}), seg);
    lathe(c, P({{1.75f, 4.55f}, {2.35f, 4.7f}, {2.5f, 4.95f}, {2.5f, 5.3f}, {2.1f, 5.4f}}), seg);
    lathe(c, P({{2.05f, 5.4f}, {2.0f, 6.4f}, {1.72f, 7.6f}, {1.15f, 8.7f}, {.5f, 9.3f}, {.22f, 9.6f}, {.2f, 10.0f}}), seg);
    m.st = sacrecoeur_shade();
    lathe(c, P({{1.25f, 1.0f}, {1.25f, 4.6f}}), seg);
    m.st = sacrecoeur_trim();
    for (int i = 0; i < cols; i++) {
      const float a = TAU * (i + .5f) / cols, x = c.x + cosf(a) * 1.95f * s, z = c.z + sinf(a) * 1.95f * s;
      m.cyl({x, c.y + s, z}, {x, c.y + 4.6f * s, z}, .24f * s, .21f * s, 5, false);
    }
    m.ball(c + vec3{0, 10.2f * s, 0}, {.42f * s, .42f * s, .42f * s}, s > .8f ? 10 : 7, s > .8f ? 7 : 4);
  }
  const float w = nr ? .15f * s : .24f, y = c.y;
  m.st = copper(0x8a9a8c);
  box({c.x - w, y + 10.0f * s, c.z - w}, {c.x + w, y + 13.3f * s, c.z + w}, 4), box({c.x - .95f * s, y + 11.9f * s, c.z - w * .9f}, {c.x + .95f * s, y + 11.9f * s + w * 2, c.z + w * .9f});
}
void sacrecoeur_pillar(vec3 p, float r, float h) {  // a round column with a spreading capital under a square slab
  box({p.x - r * 1.4f, p.y, p.z - r * 1.4f}, {p.x + r * 1.4f, p.y + r * .5f, p.z + r * 1.4f}, 4), box({p.x - r * 1.6f, p.y + h - r * .45f, p.z - r * 1.6f}, {p.x + r * 1.6f, p.y + h, p.z + r * 1.6f});
  lathe(p, {{r * 1.35f, r * .5f}, {r * 1.3f, r * .8f}, {r, r * 1.1f}, {r * .92f, h - r * 2.3f}, {r * 1.1f, h - r * 2.2f}, {r * .98f, h - r * 2.0f}, {r * 1.15f, h - r * 1.2f}, {r * 1.5f, h - r * .45f}}, 9);
}
// A round storey of n flat sides at distance d from the middle, each with k arched openings, and columns at its corners.
void sacrecoeur_drum(vec3 c, int n, float d, float y0, float y1, int k_, float w, float sill, float spring, float deep, Finish fill, float col, int rich = 0) {
  const float h = d * tanf(PI / n);
  for (int i = 0; i < n; i++) {
    Turned t(*this, c, TAU * i / n);
    m.st = sacrecoeur_wall();
    sacrecoeur_row(-h, h, y0, y1, d, k_, w, sill, spring, deep, fill, rich);
    if (!nr || col <= 0) continue;
    m.st = sacrecoeur_trim();
    m.cyl({h, y0, d}, {h, y1 - col * 1.6f, d}, col, col * .92f, 6, false);
    lathe({h, y1 - col * 2.2f, d}, {{col * .95f, 0}, {col * 1.5f, col * 1.6f}, {col * 1.5f, col * 2.2f}}, 6);
  }
}
void sacrecoeur_domes() {
  const Finish wall = sacrecoeur_wall(), trim = sacrecoeur_trim(), roof = sacrecoeur_roof(), glass = dark(0x47525e), shade = sacrecoeur_shade();
  const float B = -9;  // how deep the walls go into the hill
  auto B4 = Site::box;
  // ---- the block of the crossing, with an arm to each side ----
  m.st = wall;
  box({-17.5f, B, -13.5f}, {17.5f, 22, 21.5f}, 1 | 2 | 4 | 16);
  for (int e = 0; e < 2; e++) {
    Turned t(*this, {0, 0, 4}, e ? PI / 2 : -PI / 2);
    for (float s_ : {-1.f, 1.f}) {
      const float a = s_ < 0 ? -17.5f : 7.5f, b = a + 10;
      m.st = wall;
      sacrecoeur_row(a, b, B, 12.5f, 17.5f, 2, 1.8f, 5.4f, 9.4f, .7f, glass, 1);
      sacrecoeur_row(a, b, 12.5f, 22, 17.5f, 3, 1.4f, 14.6f, 18.2f, .7f, glass);
      m.st = trim;
      for (int i = 0; i < 3; i++) pilaster({a + (s_ < 0 ? .7f : 9.3f) - s_ * i * 4.65f + (i == 2 ? s_ * .4f : 0), B, 17.5f}, 1.1f, 30.2f, .4f);
      // a small tower with a pyramid at each side of the arm
      m.st = wall;
      box({s_ * 8.5f - 1.3f, B, 17}, {s_ * 8.5f + 1.3f, 25, 22.3f}, 4 | 16);
      cornice(B4(s_ * 8.5f - 1.3f, 17, s_ * 8.5f + 1.3f, 22.3f), 25.4f, .35f, .8f);
      m.st = roof;
      hip(s_ * 8.5f - 1.6f, 19.2f, s_ * 8.5f + 1.6f, 22.6f, 25.4f, 1.6f, 4.2f, roof);
      box({s_ * 8.5f - 1.3f, 25.2f, 17}, {s_ * 8.5f + 1.3f, 25.44f, 19.4f}, 4);
    }
    m.st = wall;
    sacrecoeur_row(-7.5f, 7.5f, B, 12.5f, 21.5f, 3, 1.9f, 5.4f, 9.2f, .7f, glass, 1);
    sacrecoeur_row(-7.5f, 7.5f, 12.5f, 23.5f, 21.5f, 3, 2.4f, 14.6f, 19.6f, .8f, glass, 1);
    pediment(-7.4f, 7.4f, 23.5f, 6.2f, 20.4f, 21.8f, .5f);
    m.st = roof;
    gable(-7.5f, 0, 7.5f, 20.6f, 23.5f, 6.1f, false, wall);
    m.st = trim;
    box({-7.5f, 12.2f, 21.5f}, {7.5f, 12.8f, 21.9f}, 16), box({-7.5f, 23.1f, 21.5f}, {7.5f, 23.7f, 21.95f}, 16);
    if (nr) {
      m.cyl({0, 26.2f, 21.2f}, {0, 26.2f, 21.5f}, 1.35f, 1.35f, 16), m.st = glass, m.cyl({0, 26.2f, 21.3f}, {0, 26.2f, 21.56f}, .95f, .95f, 16);
      m.st = trim;
      m.ball({0, 30.7f, 21.1f}, {.35f, .5f, .35f}, 8, 6);
      m.st = wall;
      for (int i = 0; i < 9; i++) {  // the windows of the crypt, where the hill leaves room for them
        const float x = -16 + i * 4.f, z = fabsf(x) < 7.5f ? 21.5f : 17.5f;
        if (fabsf(fabsf(x) - 8) < 1 || ground(e ? -z : z, e ? 4 + x : 4 - x) > -1.5f) continue;
        opening({x, -1.9f, z}, 1.3f, 2.4f, true, glass, .25f, .12f);
      }
    }
  }
  m.st = trim;
  const std::vector<vec2> body = B4(-17.5f, -13.5f, 17.5f, 21.5f);
  cornice(body, 22.4f, .7f, 1.3f);
  if (nr) mould(body, {{0, 12.2f}, {.3f, 12.3f}, {.3f, 12.7f}, {0, 12.8f}}), mould(body, {{0, 2.0f}, {.35f, 2.0f}, {.35f, 2.5f}, {0, 2.7f}});
  m.st = roof;
  m.quad({-17.6f, 22.38f, 21.6f}, {17.6f, 22.38f, 21.6f}, {17.6f, 22.38f, -13.6f}, {-17.6f, 22.38f, -13.6f});
  // ---- the four small domes ----
  for (float x : {-12.3f, 12.3f})
    for (float z : {-8.3f, 16.3f}) {
      m.st = wall;
      box({x - 4.8f, 22, z - 4.8f}, {x + 4.8f, 28, z + 4.8f}, 4 | (x < 0 ? 1 : 2) | (z < 4 ? 16 : 32));
      for (int q = 0; q < 2; q++) {
        Turned t(*this, {x, 0, z}, q ? (x < 0 ? PI / 2 : -PI / 2) : z < 4 ? PI : 0);
        m.st = wall;
        sacrecoeur_row(-4.8f, 4.8f, 22, 28, 4.8f, 4, 1.15f, 23.8f, 25.9f, .5f, shade);
      }
      m.st = trim;
      cornice(B4(x - 4.8f, z - 4.8f, x + 4.8f, z + 4.8f), 28.4f, .55f, 1.0f);
      m.st = roof;
      m.quad({x - 4.9f, 28.38f, z + 4.9f}, {x + 4.9f, 28.38f, z + 4.9f}, {x + 4.9f, 28.38f, z - 4.9f}, {x - 4.9f, 28.38f, z - 4.9f});
      sacrecoeur_drum({x, 0, z}, 8, 4.0f, 28.3f, 34.6f, 1, 1.75f, 30.0f, 32.6f, .6f, shade, .34f, 2);
      m.st = trim;
      if (!nr) lathe({x, 34.6f, z}, {{4.2f, -.3f}, {4.9f, .4f}, {4.2f, 1.0f}}, 8);
      else lathe({x, 34.6f, z}, {{4.0f, 0}, {4.5f, 0}, {4.6f, .4f}, {4.9f, .4f}, {4.9f, .85f}, {4.2f, 1.0f}}, nr ? 16 : 10);
      m.st = roof;
      sacrecoeur_egg({x, 35.6f, z}, 4.2f, 8.3f, 1.05f, 8, 16);
      sacrecoeur_lantern({x, 43.9f, z}, .40f, 6);
    }
  // ---- the great dome ----
  m.st = wall;
  box({-11.4f, 22, -7.4f}, {11.4f, 31.5f, 15.4f}, 4);
  m.st = trim;
  cornice(B4(-11.4f, -7.4f, 11.4f, 15.4f), 31.9f, .6f, 1.1f);
  const vec3 mid{0, 0, 4};
  sacrecoeur_drum(mid, 16, 10.0f, 31.7f, 40.9f, 1, 2.0f, 33.6f, 38.1f, .8f, glass, .46f, 2);
  m.st = trim;
  lathe({0, 40.9f, 4}, {{10.0f, 0}, {10.7f, 0}, {10.75f, .45f}, {11.15f, .45f}, {11.15f, .95f}, {9.4f, 1.0f}}, nr ? 32 : 16);
  sacrecoeur_drum(mid, 16, 9.5f, 41.8f, 47.6f, 2, 1.25f, 43.0f, 45.6f, 1.0f, shade, .28f);
  m.st = trim;
  if (nr) lathe({0, 41.8f, 4}, {{10.75f, 0}, {10.75f, 1.1f}, {10.5f, 1.15f}, {10.4f, 1.15f}, {10.4f, 0}}, 32);
  lathe({0, 47.6f, 4}, {{9.5f, 0}, {10.05f, 0}, {10.1f, .5f}, {10.5f, .5f}, {10.5f, 1.0f}, {9.3f, 1.15f}}, nr ? 32 : 16);
  m.st = roof;
  sacrecoeur_egg({0, 48.7f, 4}, 9.25f, 23.3f, 2.5f, 20, 32);
  sacrecoeur_lantern({0, 72.0f, 4}, 1, 10);
  solid({-17.5f, B, -13.5f}, {17.5f, 31, 21.5f}), solid({-21.5f, B, -3.5f}, {21.5f, 28, 11.5f});
  for (float s_ : {-1.f, 1.f})
    for (float z : {-4.5f, 12.5f}) solid({std::min(s_ * 17.f, s_ * 22.3f), B, z - 1.3f}, {std::max(s_ * 17.f, s_ * 22.3f), 25, z + 1.3f});
}
void sacrecoeur_front() {  // the nave with the front that shows over the porch, and the porch
  const Finish wall = sacrecoeur_wall(), trim = sacrecoeur_trim(), roof = sacrecoeur_roof(), glass = dark(0x47525e), shade = sacrecoeur_shade();
  const float F = 2, B = -9;
  auto B4 = Site::box;
  m.st = wall;
  m.quad({-11.6f, B, 35}, {11.6f, B, 35}, {11.6f, 17.5f, 35}, {-11.6f, 17.5f, 35});
  for (float s_ : {-1.f, 1.f}) {
    m.st = wall;
    m.quad({s_ * 7.5f, 17, s_ > 0 ? 35.f : 21.f}, {s_ * 7.5f, 17, s_ > 0 ? 21.f : 35.f}, {s_ * 7.5f, 25.5f, s_ > 0 ? 21.f : 35.f}, {s_ * 7.5f, 25.5f, s_ > 0 ? 35.f : 21.f});
    const float a = s_ < 0 ? -16.f : 7.5f, b = a + 8.5f, t0 = s_ * 13.6f;
    m.st = roof;  // the roof of the side chapels leans against the nave
    const float lo = s_ < 0 ? 17.6f : 21.6f, hi = s_ < 0 ? 21.6f : 17.6f;
    m.quad({a, lo, 34.6f}, {b, hi, 34.6f}, {b, hi, 21}, {a, lo, 21});
    m.st = wall;
    if (s_ < 0) sheet({{a, 17.5f, 34.6f}, {b, 17.5f, 34.6f}, {b, 21.6f, 34.6f}});
    else sheet({{a, 17.5f, 34.6f}, {b, 17.5f, 34.6f}, {a, 21.6f, 34.6f}});
    // a square turret with a pyramid over each end of the front
    box({t0 - 2.3f, 17, 30.8f}, {t0 + 2.3f, 22.6f, 35.3f}, 4 | 32);
    sacrecoeur_row(t0 - 2.3f, t0 + 2.3f, 17, 22.6f, 35.3f, 2, 1.15f, 18.6f, 20.6f, .5f, shade);
    m.st = trim;
    cornice(B4(t0 - 2.3f, 30.8f, t0 + 2.3f, 35.3f), 23.0f, .4f, .8f);
    m.st = roof;
    hip(t0 - 2.5f, 30.6f, t0 + 2.5f, 35.5f, 23.0f, 2.45f, 5.6f, roof);
    m.st = wall;
    sacrecoeur_row(s_ > 0 ? 11.6f : -16.f, s_ > 0 ? 16.f : -11.6f, B, 17.5f, 35, 1, 1.7f, 5.6f, 9.8f, .7f, glass, 1);
    {
      Turned t(*this, {0, 0, 28}, s_ < 0 ? PI / 2 : -PI / 2);  // the sides
      sacrecoeur_row(-7, 7, B, 12.5f, 16, 2, 1.8f, 5.4f, 9.4f, .7f, glass, 1), sacrecoeur_row(-7, 7, 12.5f, 17.5f, 16, 3, 1.1f, 13.7f, 15.7f, .5f, glass, 2);
      if (nr && s_ > 0)
        for (float x : {-3.5f, 3.5f}) opening({x, -2.4f, 16}, 1.3f, 2.4f, true, glass, .25f, .12f);
    }
    if (nr) {
      m.st = trim;
      m.ball({t0, 28.7f, 33.05f}, {.3f, .55f, .3f}, 8, 6);
    }
  }
  m.st = trim;
  cornice(B4(-16, 21, 16, 35), 17.9f, .55f, 1.0f);
  if (nr) mould(B4(-16, 21, 16, 35), {{0, 12.2f}, {.3f, 12.3f}, {.3f, 12.7f}, {0, 12.8f}});
  m.st = roof;
  gable(-7.5f, 14, 7.5f, 34.8f, 25.5f, 6.0f, false, wall);
  m.st = wall;
  sacrecoeur_row(-7.5f, 7.5f, 13, 25.5f, 35.2f, 3, 2.7f, 16.2f, 20.4f, .9f, glass, 1);
  m.quad({7.5f, 17, 35.2f}, {7.5f, 17, 34.6f}, {7.5f, 25.5f, 34.6f}, {7.5f, 25.5f, 35.2f}), m.quad({-7.5f, 17, 34.6f}, {-7.5f, 17, 35.2f}, {-7.5f, 25.5f, 35.2f}, {-7.5f, 25.5f, 34.6f});
  pediment(-7.4f, 7.4f, 25.5f, 6.1f, 34.2f, 35.6f, .5f);
  // the niche with the Christ who blesses, over the middle of the front
  m.st = wall;
  box({-3.2f, 22.7f, 34.2f}, {3.2f, 31.2f, 36.6f}, 32);
  sacrecoeur_row(-3.2f, 3.2f, 22.7f, 31.2f, 36.6f, 1, 3.3f, 23.6f, 28.2f, 1.5f, shade, 1);
  pediment(-3.2f, 3.2f, 31.2f, 2.9f, 34.2f, 36.9f, .4f);
  m.st = trim;
  figure({0, 23.6f, 35.95f}, 5.0f, 0, RAISE);
  if (nr) {
    box({-.12f, 34.3f, 35.5f}, {.12f, 36.0f, 35.7f}), box({-.5f, 35.2f, 35.52f}, {.5f, 35.42f, 35.68f});
    for (float x : {-2.9f, 2.9f}) box({x - .35f, 22.0f, 35.2f}, {x + .35f, 22.75f, 36.3f}, 16);
  }
  // ---- the porch: three arches one walks through, on a platform at the head of the stairs ----
  const float pw = 11.6f, z0 = 35, z1 = 43.5f, sp = 7.7f, aw = 4.8f, top = 13.6f;
  m.st = wall;
  box({-17.5f, B, 34}, {17.5f, F - .02f, z1}, 4 | 8 | 16);
  m.st = S(0xc9c4b8, M_PAVER, .8f);
  m.quad({-17.5f, F, z1}, {17.5f, F, z1}, {17.5f, F, 35}, {-17.5f, F, 35});
  solid({-17.5f, B, 34}, {17.5f, F, z1});
  m.st = wall;
  if (nr) arcade(-pw, pw, F, top, z1 - 1.7f, z1, 3, aw, F, sp, true, glass);
  else sacrecoeur_row(-pw, pw, F, top, z1, 3, aw, F, sp, 1, S(0x7b7264, M_PLAIN, .9f));
  for (int e = 0; e < 2; e++) {
    Turned t(*this, {0, 0, 0}, e ? PI / 2 : -PI / 2);
    const float a = e ? z0 : -z1, b = e ? z1 : -z0;
    m.st = wall;
    if (!nr) { sacrecoeur_row(a, b, F, top, pw, 1, 4.0f, F + 1, sp, 1, S(0x7b7264, M_PLAIN, .9f)); continue; }
    const float cut = 1.7f, a_ = e ? a : a + cut, b_ = e ? b - cut : b;  // the front wall fills the corner
    pierced(a_, b_, F, top, pw, 1, 3.8f, F + 1, sp), reveal((a_ + b_) * .5f, 3.8f, F + 1, sp, pw - 1.3f, pw, false, true, true);
    {
      Turned u(*this, {0, 0, 0}, PI);
      pierced(-b_, -a_, F, top, -(pw - 1.3f), 1, 3.8f, F + 1, sp);
    }
    m.quad({a, F, pw}, {a_, F, pw}, {a_, top, pw}, {a, top, pw});
    m.st = trim;
    sacrecoeur_band((a_ + b_) * .5f, 3.8f, sp, pw, .5f, .22f);
  }
  if (nr) {
    for (float s_ : {-1.f, 1.f}) {
      const float x = s_ * pw, xi = s_ * (pw - 1.3f);
      solid({std::min(x, xi), F, z0}, {std::max(x, xi), F + 1, z1 - 1.7f}), solid({std::min(x, xi), F, z0}, {std::max(x, xi), top, 36.5f}), solid({std::min(x, xi), F, 40.3f}, {std::max(x, xi), top, z1 - 1.7f});
      m.st = trim;
      balustrade({s_ * 13.1f, F, z1 - .3f}, {s_ * 17.2f, F, z1 - .3f}, 1.0f), balustrade({s_ * 17.2f, F, z1 - .3f}, {s_ * 17.2f, F, 35.2f}, 1.0f);
      solid({std::min(s_ * 13.0f, s_ * 17.4f), F, z1 - .5f}, {std::max(s_ * 13.0f, s_ * 17.4f), F + 1, z1 - .1f}, SF_CONCRETE, true), solid({std::min(s_ * 17.0f, s_ * 17.4f), F, 35}, {std::max(s_ * 17.0f, s_ * 17.4f), F + 1, z1}, SF_CONCRETE, true);
    }
    m.st = stone(0xcfcabf, .5f, .010f);
    m.quad({-pw + 1.3f, 11.4f, 35}, {pw - 1.3f, 11.4f, 35}, {pw - 1.3f, 11.4f, z1 - 1.7f}, {-pw + 1.3f, 11.4f, z1 - 1.7f});  // its ceiling, on two bands
    for (float x : {-3.87f, 3.87f}) box({x - .5f, 10.6f, 35}, {x + .5f, 11.42f, z1 - 1.6f}, 8);
    for (int i = -1; i <= 1; i++) {  // the doors of bronze, with a picture in stone over each
      const float x = i * 7.6f, w = i ? 2.8f : 3.4f;
      m.st = trim;
      sacrecoeur_band(x, w, F + 5.4f, 35.0f, .55f, .30f);
      for (float s_ : {-1.f, 1.f}) m.cyl({x + s_ * (w * .5f + .32f), F, 35.3f}, {x + s_ * (w * .5f + .32f), F + 5.1f, 35.3f}, .22f, .2f, 8, false), box({x + s_ * (w * .5f + .32f) - .3f, F + 5.05f, 35}, {x + s_ * (w * .5f + .32f) + .3f, F + 5.4f, 35.62f}, 16);
      archPane(x, w, F, F + 5.4f, 35.06f, carved(0xbfae86, .012f));
      box({x - w * .5f, F + 4.9f, 35}, {x + w * .5f, F + 5.4f, 35.22f}, 16);
      m.st = S(0x7a6240, M_METAL, .5f, 0, .15f);
      box({x - w * .5f, F, 35}, {x + w * .5f, F + 4.9f, 35.14f}, 16 | 4);
      for (int q = 0; q < 8; q++) box({x + (q & 1 ? .12f : -w * .5f + .14f), F + .3f + (q / 2) * 1.14f, 35.1f}, {x + (q & 1 ? w * .5f - .14f : -.12f), F + 1.2f + (q / 2) * 1.14f, 35.2f}, 16);
      if (i) continue;
      m.st = trim;
      figure({x, F + 5.45f, 35.12f}, 1.65f, 0, SEATED);
    }
    // columns before the piers of the arches
    m.st = trim;
    const float P = 2 * pw / 3;
    for (int i = 0; i < 4; i++)
      for (float s_ : {-1.f, 1.f}) {
        if ((i == 0 && s_ < 0) || (i == 3 && s_ > 0)) continue;
        const float x = -pw + i * P + s_ * ((P - aw) * .5f - .42f);
        sacrecoeur_pillar({x, F, z1 + .22f}, .33f, sp - F), solidRound({x, 0, z1 + .22f}, .4f, F, sp);
      }
    for (int i = 0; i < 3; i++) sacrecoeur_band(-pw + P * (i + .5f), aw, sp, z1, .72f, .3f);
    for (int i = 0; i < 4; i++) {
      const float x = -pw + i * P, x_ = i == 0 ? x + .5f : i == 3 ? x - .5f : x;
      m.st = trim;
      m.cyl({x_ , 11.0f, z1}, {x_, 11.0f, z1 + .25f}, .62f, .55f, 14);
    }
    for (int i = 0; i < 27; i++) box({-11.4f + i * .877f - .17f, 12.5f, z1}, {-11.4f + i * .877f + .17f, 13.1f, z1 + .5f}, 16);  // the brackets of its cornice
  }
  m.st = trim;
  const std::vector<vec2> porch = {{-pw, z0}, {-pw, z1}, {pw, z1}, {pw, z0}};
  mould(porch, {{0, 13.1f}, {.55f, 13.2f}, {.7f, 13.5f}, {.8f, 14.0f}, {.8f, 14.25f}, {0, 14.3f}}, false);
  mould(porch, {{-.1f, 14.2f}, {-.1f, 15.2f}, {.1f, 15.25f}, {.1f, 15.5f}, {-.5f, 15.5f}, {-.5f, 14.2f}}, false);
  m.st = roof;
  m.quad({-pw, 14.28f, z1}, {pw, 14.28f, z1}, {pw, 14.28f, 35}, {-pw, 14.28f, 35});
  for (float s_ : {-1.f, 1.f}) {  // Saint Louis and Joan of Arc on their horses
    m.st = trim;
    const float x = s_ * 9.0f;
    box({x - 1.5f, 14.2f, 39.2f}, {x + 1.5f, 16.0f, 44.0f}, 4), box({x - 1.7f, 16.0f, 39.0f}, {x + 1.7f, 16.35f, 44.2f});
    m.st = S(0x739a88, M_METAL, .75f, .010f, .05f);
    figure({x, 16.35f, 41.4f}, 5.5f, 0, RIDER);
    if (!nr) continue;
    const vec3 h{x + .5f, 20.8f, 41.5f}, a = h + vec3{.55f, 1.0f, .35f};
    if (s_ > 0) m.cyl(h, a, .2f, .14f, 7, false), m.cyl(a - vec3{.05f, .3f, 0}, a + vec3{.35f, 2.0f, .25f}, .09f, .03f, 5, false), m.ball(a, {.17f, .17f, .17f}, 7, 5);
    else m.cyl({x + .75f, 19.9f, 42.6f}, {x + .75f, 22.3f, 42.6f}, .07f, .07f, 5), m.cyl({x + .35f, 21.6f, 42.6f}, {x + 1.15f, 21.6f, 42.6f}, .07f, .07f, 5), m.cyl({x + .5f, 20.6f, 41.4f}, {x + .75f, 20.6f, 42.6f}, .17f, .12f, 6, false);
  }
  lamp({0, 9.6f, 39.4f}, vec3{1, .76f, .46f} * 6, 16);
  // ---- what one bumps into ----
  solid({-16, B, 21}, {16, 22, 35}), solid({-pw, 11.4f, 35}, {pw, 15.5f, z1});
}
void sacrecoeur_back() {  // the choir with its chapels, and the bell tower
  const Finish wall = sacrecoeur_wall(), trim = sacrecoeur_trim(), roof = sacrecoeur_roof(), glass = dark(0x47525e), shade = sacrecoeur_shade();
  const float B = -5, cz = -13.5f;
  const int seg = nr ? 32 : 12;
  auto half = [&](std::vector<vec2> p) { lathe({0, 0, cz}, p, seg, PI, TAU); };
  m.st = wall;
  half({{14.5f, B}, {14.5f, 14.0f}}), half({{9.6f, 17.5f}, {9.6f, 25.0f}});
  m.quad({17.5f, B, cz}, {-17.5f, B, cz}, {-17.5f, 22, cz}, {17.5f, 22, cz});
  m.st = trim;
  half({{14.5f, 13.4f}, {14.85f, 13.4f}, {14.9f, 13.9f}, {15.25f, 13.9f}, {15.25f, 14.4f}, {14.6f, 14.5f}}), half({{9.6f, 24.4f}, {10.0f, 24.4f}, {10.05f, 25.0f}, {10.45f, 25.0f}, {10.45f, 25.5f}, {9.8f, 25.6f}});
  if (nr) half({{14.5f, 2.0f}, {14.85f, 2.0f}, {14.85f, 2.5f}, {14.5f, 2.7f}});
  m.st = roof;
  half({{15.0f, 14.45f}, {12.2f, 16.6f}, {9.5f, 18.6f}}), half({{10.2f, 25.55f}, {8.6f, 28.0f}, {5.6f, 30.2f}, {0, 31.6f}});
  m.st = wall;
  for (int i = 0; i < 9; i++) {
    if (i == 4) continue;
    const float a = -PI / 2 + PI * (i + .5f) / 9;  // from the axis
    Turned t(*this, {0, 0, cz}, PI + a);
    m.st = trim;
    opening({0, 19.9f, 9.6f}, 1.5f, 3.9f, true, glass, .34f, .24f);
    if (nr) m.cyl({1.66f, 18.6f, 9.45f}, {1.66f, 24.4f, 9.45f}, .22f, .2f, 7, false), m.cyl({-1.66f, 18.6f, 9.45f}, {-1.66f, 24.4f, 9.45f}, .22f, .2f, 7, false), m.st = wall;
  }
  for (float a : {-1.22f, -.72f, .72f, 1.22f}) {  // round chapels
    Turned t(*this, {0, 0, cz}, PI + a);
    m.st = wall;
    lathe({0, 0, 14.6f}, {{3.5f, B}, {3.5f, 9.8f}}, nr ? 20 : 8);
    m.st = trim;
    if (nr) lathe({0, 0, 14.6f}, {{3.5f, 9.2f}, {3.75f, 9.2f}, {3.8f, 9.7f}, {4.05f, 9.7f}, {4.05f, 10.15f}, {3.6f, 10.3f}}, nr ? 20 : 8);
    m.st = roof;
    lathe({0, 0, 14.6f}, {{3.8f, 10.2f}, {3.45f, 11.8f}, {2.4f, 13.2f}, {1.2f, 14.0f}, {0, 14.3f}}, nr ? 20 : 8);
    if (nr)
      for (float b : {-.8f, 0.f, .8f}) {
        m.st = trim;
        Turned u(*this, {0, 0, 14.6f}, b);
        opening({0, 4.0f, 3.47f}, 1.0f, 3.9f, true, glass, .26f, .22f);
      }
  }
  for (float a : {-1.22f, -.72f, .72f, 1.22f}) { const float q = PI + a; solidRound({-sinf(q) * 14.6f, 0, cz + cosf(q) * 14.6f}, 3.6f, B, 13); }
  solidRound({0, 0, cz}, 14.6f, B, 18);
  // ---- the bell tower ----
  const float tz = -38.6f;
  auto ring = [&](float h) { return Site::box(-h, tz - h, h, tz + h); };
  auto lid = [&](float h, float y) { m.st = roof, m.quad({-h, y, tz + h}, {h, y, tz + h}, {h, y, tz - h}, {-h, y, tz - h}); };
  m.st = wall;
  box({-4.6f, B, tz + 5}, {4.6f, 19, cz - 12}, 4 | 16 | 32), lid(1, 5);  // what ties it to the choir
  m.st = roof;
  hip(-4.9f, tz + 5, 4.9f, cz - 9, 19, 4.9f, 3.4f, roof);
  for (int q = 0; q < 4; q++) {
    Turned t(*this, {0, 0, tz}, q * PI / 2);
    m.st = wall;
    sacrecoeur_row(-6.3f, 6.3f, B, 22, 6.3f, 1, 2.2f, 7, 13.5f, .8f, glass, 1);
    sacrecoeur_row(-5.6f, 5.6f, 22, 47, 5.6f, 1, 1.5f, 35, 42.0f, .8f, glass, 1);
    sacrecoeur_row(-5.6f, 5.6f, 47, 61.6f, 5.6f, 3, 2.15f, 49.6f, 57.6f, 1.3f, shade, 1);
    sacrecoeur_row(-5.0f, 5.0f, 61.6f, 67.2f, 5.0f, nr ? 6 : 3, nr ? 1.0f : 1.9f, 63.0f, 65.3f, .7f, shade);
    m.st = trim;
    for (float x : {-5.05f, 5.05f}) pilaster({x, 22, 5.6f}, 1.15f, 39.4f, .4f);
    if (!nr) continue;
    m.st = wall;
    opening({0, 26, 5.6f}, 1.1f, 4.6f, true, glass, .3f, .16f);
    m.st = trim;
    for (float x : {-5.6f, 5.6f}) pilaster({x, B, 6.3f}, 1.3f, 26.8f, .4f);
    balustrade({-3.9f, 48.4f, 5.75f}, {3.9f, 48.4f, 5.75f}, 1.1f);
    for (int i = 0; i < 12; i++) box({-5.3f + i * .963f - .16f, 60.6f, 5.6f}, {-5.3f + i * .963f + .16f, 61.2f, 6.1f}, 16);
  }
  m.st = trim;
  cornice(ring(6.3f), 22.4f, .6f, 1.2f), lid(6.4f, 22.38f);
  m.st = trim;
  cornice(ring(5.6f), 47.4f, .55f, 1.0f), cornice(ring(5.6f), 62.0f, .9f, 1.2f), lid(5.8f, 61.98f);
  m.st = trim;
  cornice(ring(5.0f), 67.6f, .7f, 1.0f), lid(5.2f, 67.58f);
  if (nr) mould(ring(6.3f), {{0, 2.0f}, {.35f, 2.0f}, {.35f, 2.5f}, {0, 2.7f}}), mould(ring(5.6f), {{0, 33.4f}, {.3f, 33.5f}, {.3f, 33.9f}, {0, 34.0f}});
  for (float x : {-5.1f, 5.1f})  // four small spires at its corners
    for (float z : {-5.1f, 5.1f}) {
      m.st = roof;
      lathe({x, 62, tz + z}, {{.85f, 0}, {.85f, 2.2f}, {1.0f, 2.4f}, {.5f, 4.2f}, {0, 5.4f}}, nr ? 10 : 5);
    }
  m.st = roof;
  sacrecoeur_egg({0, 67.6f, tz}, 4.9f, 11.0f, 1.55f, 13, 20);
  sacrecoeur_lantern({0, 78.6f, tz}, .60f, 8);
  solid({-6.7f, B, tz - 6.7f}, {6.7f, 62, tz + 6.7f}), solid({-4.6f, B, tz + 5}, {4.6f, 19, cz - 10});
}
void sacrecoeur_steps() {  // the stairs from the porch to the terrace, and from there to the street
  const Finish wall = sacrecoeur_wall(), trim = sacrecoeur_trim(), tread = S(0xb7b1a5, M_STONE, .82f, .004f, .9f), pave = S(0xb3ada1, M_PAVER, .85f);
  const float F = 2, T = -5.2f, z1 = 43.5f, x0 = -27, x1 = 30, zs = 72.5f, B = -15;
  steps(-13, 13, z1, 50.8f, -1.52f, F, 0, tread), steps(-13, 13, 53.2f, 60.8f, T, -1.52f, 0, tread);
  m.st = tread;
  box({-13, B, 50.7f}, {13, -1.52f, 53.2f}, 4 | 16), solid({-13, B, 50.7f}, {13, -1.52f, 53.2f});
  // a low wall down each side of them, thicker at its ends
  auto cheek = [&](float x, float w, const std::vector<vec2> &p, float up) {  // p: (z, y) of the edge of the steps, going down
    const float a = x - w * .5f, b = x + w * .5f;
    for (size_t i = 0; i + 1 < p.size(); i++) {
      const float za = p[i].x, zb = p[i + 1].x, ya = p[i].y + up, yb = p[i + 1].y + up;
      m.st = wall;
      m.quad({b, B, zb}, {b, B, za}, {b, ya, za}, {b, yb, zb}), m.quad({a, B, za}, {a, B, zb}, {a, yb, zb}, {a, ya, za});
      if (i + 2 == p.size()) m.quad({a, B, zb}, {b, B, zb}, {b, yb, zb}, {a, yb, zb});
      m.st = trim;
      m.quad({a - .12f, yb + .14f, zb}, {b + .12f, yb + .14f, zb}, {b + .12f, ya + .14f, za}, {a - .12f, ya + .14f, za});
      m.quad({b + .12f, yb - .06f, zb}, {b + .12f, ya - .06f, za}, {b + .12f, ya + .14f, za}, {b + .12f, yb + .14f, zb}), m.quad({a - .12f, ya - .06f, za}, {a - .12f, yb - .06f, zb}, {a - .12f, yb + .14f, zb}, {a - .12f, ya + .14f, za});
      const int n = ya - yb > .2f ? 6 : 1;
      for (int j = 0; j < n; j++) solid({a, B, lerp(za, zb, (float)j / n)}, {b, lerp(ya, yb, (j + .5f) / n), lerp(za, zb, (j + 1.f) / n)}, SF_CONCRETE, true);
    }
  };
  auto post = [&](float x, float z, float y, bool lit) {  // a pedestal, some with a lamp of three globes
    m.st = trim;
    box({x - .75f, B, z - .75f}, {x + .75f, y + 1.1f, z + .75f}, 4), box({x - .9f, y + 1.1f, z - .9f}, {x + .9f, y + 1.35f, z + .9f});
    solid({x - .8f, B, z - .8f}, {x + .8f, y + 1.35f, z + .8f});
    if (!lit || !nr) return;
    m.st = iron(0x26302a);
    lathe({x, y + 1.35f, z}, {{.34f, 0}, {.3f, .25f}, {.12f, .5f}, {.09f, 1.6f}, {.14f, 1.7f}, {.08f, 1.85f}, {.07f, 3.4f}}, 8);
    for (float s_ : {-1.f, 1.f}) m.cyl({x, y + 4.0f, z}, {x + s_ * .7f, y + 4.25f, z}, .05f, .04f, 5, false);
    solidRound({x, 0, z}, .2f, y + 1.35f, y + 5);
    m.st = S(0xfff0d0, M_GLOW, .4f, .03f);
    for (int i = -1; i <= 1; i++) m.ball({x + i * .7f, y + (i ? 4.5f : 5.0f), z}, {.22f, .26f, .22f}, 10, 7);
  };
  for (float s_ : {-1.f, 1.f}) {
    cheek(s_ * 13.5f, 1.0f, {{z1, F}, {50.8f, -1.52f}, {53.2f, -1.52f}, {60.8f, T}}, .75f);
    post(s_ * 13.6f, 61.3f, std::max(T, ground(s_ * 13.6f, 61.3f)), true), post(s_ * 13.6f, 44.2f, F, false);
  }
  // ---- the terrace: level, so that it comes out of the hill on the left and stands high over the street on the right ----
  m.st = pave;
  m.quad({14, T, 60.8f}, {x1, T, 60.8f}, {x1, T, 31}, {14, T, 31}), m.quad({x0, T, zs}, {x1, T, zs}, {x1, T, 60.8f}, {x0, T, 60.8f});
  solid({x0, B, 60.8f}, {x1, T, zs}), solid({14, B, 31}, {x1, T, 60.8f});
  m.st = stone(0xd6d1c6, .55f, .010f);
  m.quad({x0, B, zs}, {x1, B, zs}, {x1, T, zs}, {x0, T, zs}), m.quad({x1, B, zs}, {x1, B, 31}, {x1, T, 31}, {x1, T, zs}), m.quad({x0, B, 60}, {x0, B, zs}, {x0, T, zs}, {x0, T, 60});
  m.st = trim;
  for (float x : {-20.f, -14.f, 12.5f, 18.f, 23.5f, 29.3f}) pilaster({x, B, zs}, 1.0f, T - B - .3f, .3f);
  mould({{x0, zs}, {-7, zs}}, {{0, T - .5f}, {.3f, T - .4f}, {.3f, T}, {0, T + .02f}}, false), mould({{7, zs}, {x1, zs}, {x1, 31}}, {{0, T - .5f}, {.3f, T - .4f}, {.3f, T}, {0, T + .02f}}, false);
  {
    Turned t(*this, {x1, 0, 0}, -PI / 2);
    for (float z : {42.f, 47.f, 52.f, 57.f, 62.f, 67.f}) pilaster({-z, B, 0}, 1.0f, T - B - .3f, .3f);
  }
  balustrade({x0 + 1, T, zs - .25f}, {-8.1f, T, zs - .25f}, 1.05f), balustrade({8.1f, T, zs - .25f}, {x1 - .25f, T, zs - .25f}, 1.05f), balustrade({x1 - .25f, T, zs - .25f}, {x1 - .25f, T, 34}, 1.05f);
  solid({x0 + 1, T, zs - .45f}, {-7, T + 1.05f, zs - .05f}, SF_CONCRETE, true), solid({7, T, zs - .45f}, {x1, T + 1.05f, zs - .05f}, SF_CONCRETE, true), solid({x1 - .45f, T, 34}, {x1 - .05f, T + 1.05f, zs}, SF_CONCRETE, true);
  // ---- down to the street; the pavement there falls from left to right and takes in the lowest steps on the left ----
  const float hw = 6.5f, y1 = -7.6f;
  steps(-hw, hw, zs, 79.5f, y1, T, 0, tread), steps(-hw, hw, 81, 88.4f, -12.24f, y1, 0, tread);
  m.st = tread;
  box({-hw, B, 79.4f}, {hw, y1, 81}, 4 | 16), solid({-hw, B, 79.4f}, {hw, y1, 81});
  floor(-hw - 1, 81.5f, hw + 1.6f, 90.6f, S(0xa39d92, M_SIDEWALK, .88f), .08f, 1.8f);
  for (float s_ : {-1.f, 1.f}) {
    cheek(s_ * (hw + .5f), 1.0f, {{zs, T}, {79.5f, y1}, {81, y1}, {87.4f, -11.6f}}, .8f);
    post(s_ * (hw + .8f), zs - .3f, T, true), post(s_ * (hw + .6f), 87.7f, std::max(-12.2f, ground(s_ * (hw + .6f), 87.7f) - .2f), true);
    lamp({s_ * (hw + .8f), T + 4.6f, zs - .3f}, vec3{1, .72f, .40f} * 6, 20), lamp({s_ * 13.6f, T + 5.2f, 61.3f}, vec3{1, .72f, .40f} * 5, 18);
  }
}
void sacrecoeur() {
  if (part == 0) sacrecoeur_domes();
  if (part == 1) sacrecoeur_back();
  if (part == 2) sacrecoeur_steps();
  if (part == 3) sacrecoeur_front();
}
