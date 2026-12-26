// The Tour Saint-Jacques, 1509 to 1522, all that is left of the church of the butchers: 54 m of late Gothic stone, with Saint James on the corner turret 62 m. It stands on a terrace of the 1850s, its foot
// open on all four sides, and Blaise Pascal inside. x runs to the east, z to the south. In 2002 it was partly in scaffolding, which is left off here.
static Finish saintjacques_wall() { return stone(0xc2b7a1, .42f, .020f); }
static Finish saintjacques_trim() { return carved(0xcfc4ae, .022f); }
static Finish saintjacques_shade() { return carved(0x9f947f, .016f); }
static Finish saintjacques_statue() { return carved(0xc9bea9, .023f); }
static constexpr float SJ_P = 2.2f, SJ_B = 5.1f, SJ_Y1 = 15.5f, SJ_Y2 = 30, SJ_Y3 = 52, SJ_T = 9.85f;  // the terrace, half the tower, the tops of its three floors, half the terrace

// A band round a pointed opening on a wall whose face is at z: `t` wide, `out` thick, with its two sides from `sill` on.
void saintjacques_rib(float c, float w, float sill, float spring, float z, float t, float out) {
  const int n = nr ? 8 : 4;
  std::vector<vec2> p, q;
  p.push_back({c - w * .5f, sill}), q.push_back({c - w * .5f - t, sill});
  for (int j = 0; j <= n; j++) { const vec2 a = arch((float)j / n, w, true), b = arch((float)j / n, w + t * 2, true); p.push_back({c + a.x, spring + a.y}), q.push_back({c + b.x, spring + b.y}); }
  p.push_back({c + w * .5f, sill}), q.push_back({c + w * .5f + t, sill});
  for (size_t i = 0; i + 1 < p.size(); i++) {
    const vec2 a = p[i], b = p[i + 1], A = q[i], B = q[i + 1];
    m.quad({a.x, a.y, z + out}, {b.x, b.y, z + out}, {B.x, B.y, z + out}, {A.x, A.y, z + out});
    if (nr) m.quad({A.x, A.y, z + out}, {B.x, B.y, z + out}, {B.x, B.y, z}, {A.x, A.y, z}), m.quad({b.x, b.y, z + out}, {a.x, a.y, z + out}, {a.x, a.y, z}, {b.x, b.y, z});
  }
}
void saintjacques_finial(vec3 p, float h) { lathe(p, {{h * .10f, 0}, {h * .12f, h * .30f}, {h * .30f, h * .45f}, {h * .10f, h * .58f}, {h * .22f, h * .72f}, {0, h}}, 5); }
// A steep gable of two bars over such an opening, leaves of stone creeping up on it; from half its width a at height y0 to its top at y1.
void saintjacques_gable(float c, float a, float y0, float y1, float z, float t, float out) {
  for (float s_ : {-1.f, 1.f}) {
    const vec2 l{c + s_ * a, y0}, r{c, y1};
    garenord_bar(s_ < 0 ? l : r, s_ < 0 ? r : l, t, z, z + out);
    if (!nr) continue;
    for (int i = 1; i < 6; i++) { const vec2 q = l + (r - l) * (i / 6.f) + norm(vec2{s_ * (y1 - y0), a}) * (t * .5f); m.cyl({q.x, q.y - .05f, z + out * .5f}, {q.x + s_ * .20f, q.y + .22f, z + out * .5f + .06f}, .13f, .05f, 4, false); }
  }
  if (nr) saintjacques_finial({c, y1 + t * .3f, z + out * .5f}, 1.25f);
}
// A needle of stone: a square shaft r half wide up to `shaft` of its height, a small gable on each side of it, a spire with leaves.
void saintjacques_needle(vec3 p, float r, float h, float shaft = .4f, bool leaves = true) {
  const float y = h * shaft, g_ = r * 1.9f;
  box({p.x - r, p.y, p.z - r}, {p.x + r, p.y + y, p.z + r}, 4 | 8);
  const vec3 T{p.x, p.y + h, p.z};
  for (int e = 0; e < 4; e++) {
    Turned t(*this, {p.x, p.y + y, p.z}, e * PI / 2);
    sheet({{-r * .92f, 0, r * .92f}, {r * .92f, 0, r * .92f}, {0, h - y, 0}});
    if (!nr) continue;
    sheet({{-r * 1.12f, -.1f, r * 1.15f}, {r * 1.12f, -.1f, r * 1.15f}, {0, g_, r * 1.15f}});
    m.quad({r * 1.12f, -.1f, r * 1.15f}, {r * 1.12f, -.1f, r * .4f}, {0, g_, r * .4f}, {0, g_, r * 1.15f}), m.quad({-r * 1.12f, -.1f, r * .4f}, {-r * 1.12f, -.1f, r * 1.15f}, {0, g_, r * 1.15f}, {0, g_, r * .4f});
    if (leaves) for (int i = 1; i < 5; i++) { const float v = i / 5.f, q = r * .92f * (1 - v), Y = (h - y) * v; m.cyl({q, Y, q}, {q + r * .34f, Y + r * .30f, q + r * .34f}, r * .22f, r * .10f, 3, false); }
  }
  if (nr) saintjacques_finial(T - vec3{0, r * .8f, 0}, r * 2.6f);
}
void saintjacques_saint(vec3 p, float h, int id) {  // on a bracket before a wall, under a canopy
  m.st = saintjacques_trim(), lathe({p.x, p.y - .9f, p.z}, {{.10f, 0}, {.22f, .35f}, {.50f, .75f}, {.52f, .9f}, {0, .92f}}, 6);
  m.st = saintjacques_statue(), louvre_man({p.x, p.y + h * .1f, p.z + .05f}, h, (id % 5 - 2) * .12f, id);
  m.st = saintjacques_trim(), box({p.x - .55f, p.y + h * 1.18f, p.z - .6f}, {p.x + .55f, p.y + h * 1.18f + .5f, p.z + .5f}, 16);
  saintjacques_needle({p.x, p.y + h * 1.18f + .5f, p.z - .05f}, .34f, 2.5f, .25f, false);
}
// A tall opening with a post in its middle, two pointed heads and an eye over them; behind it slats of wood against the weather, or stone (blind).
void saintjacques_window(float c, float w, float sill, float spring, float z, float deep, bool blind) {
  const Finish trim = saintjacques_trim(), wall = m.st;
  const float d = nr ? z - deep : z + .16f, H = spring + w * .866f;
  if (nr) reveal(c, w, sill, spring, d, z, true, true, true);
  archPane(c, w, sill, spring, d, blind ? saintjacques_shade() : S(nr ? 0x2a2826 : 0x57504a, M_PLAIN, .9f), true);
  if (nr && !blind) {
    m.st = S(0x6f675c, M_WOOD, .8f);
    for (float y = sill + .5f; y < H - .5f; y += .95f) {
      const float q = y < spring ? w * .5f : std::max(.12f, w * .5f - (y - spring) * .62f);
      m.quad({c - q, y, d + .42f}, {c + q, y, d + .42f}, {c + q, y + .17f, d + .42f}, {c - q, y + .17f, d + .42f}), m.quad({c - q, y + .17f, d + .42f}, {c + q, y + .17f, d + .42f}, {c + q, y + .60f, d + .04f}, {c - q, y + .60f, d + .04f});
      m.quad({c - q, y + .45f, d + .02f}, {c + q, y + .45f, d + .02f}, {c + q, y, d + .41f}, {c - q, y, d + .41f});
    }
  }
  m.st = trim;
  const float f = nr ? z - .22f : z + .22f, b = nr ? .24f : .42f;
  garenord_bar({c, sill}, {c, spring + w * .32f}, b, f - .22f, f);
  if (nr) {
    for (float s_ : {-1.f, 1.f}) saintjacques_rib(c + s_ * w * .25f, w * .5f - b * .75f, sill, spring - .1f, f - .2f, b * .45f, .2f);
    garenord_ring(c, spring + w * .43f, w * .13f, w * .22f, f - .2f, f, 8, 0, TAU, true);
    garenord_bar({c - w * .5f, lerp(sill, spring, .5f)}, {c + w * .5f, lerp(sill, spring, .5f)}, .2f, f - .2f, f + .02f);
    saintjacques_rib(c, w, sill, spring, z, .22f, .20f);
  }
  m.st = wall;
}
// The four creatures of the Evangelists: 0 the lion, 1 the ox, 2 the eagle, 3 the angel.
void saintjacques_creature(vec3 p, float turn, int kind) {
  m.st = saintjacques_statue();
  Turned t(*this, p, turn);
  if (!nr) { box({-.55f, 0, -.9f}, {.55f, 2.1f, .9f}, 4); return; }
  if (kind == 3) { figure({0, 0, 0}, 3.0f, 0, WINGS); return; }
  auto wings = [&](float y, float h, float back) {
    for (float x : {-1.f, 1.f}) {
      const vec3 a{x * .30f, y, .2f}, b{x * .75f, y + h, -.3f}, c{x * .85f, y + h * .55f, -back}, d{x * .34f, y - .25f, -back * .7f};
      m.quad(a, b, c, d), m.quad(d, c, b, a);
    }
  };
  if (kind == 2) {
    m.ball({0, 1.15f, 0}, {.42f, .75f, .42f}, 8, 6), m.ball({0, 2.05f, .18f}, {.24f, .28f, .28f}, 7, 5), m.cyl({0, 2.05f, .38f}, {0, 1.9f, .68f}, .10f, .02f, 4, false);
    wings(1.4f, 1.0f, .8f);
    for (float x : {-.2f, .2f}) m.cyl({x, 0, .1f}, {x, .6f, .05f}, .12f, .16f, 5, false);
    m.quad({-.35f, .7f, -.3f}, {.35f, .7f, -.3f}, {.45f, 0, -.9f}, {-.45f, 0, -.9f}), m.quad({.35f, .7f, -.3f}, {-.35f, .7f, -.3f}, {-.45f, 0, -.9f}, {.45f, 0, -.9f});
    return;
  }
  m.ball({0, 1.05f, -.1f}, {.46f, .52f, 1.0f}, 9, 6), m.ball({0, kind ? 1.55f : 1.75f, .95f}, {.30f, .34f, kind ? .48f : .38f}, 8, 5);
  if (!kind) m.ball({0, 1.6f, .70f}, {.52f, .62f, .36f}, 9, 6);  // the mane
  else for (float x : {-1.f, 1.f}) m.cyl({x * .2f, 1.8f, .85f}, {x * .5f, 2.15f, .95f}, .08f, .03f, 4, false);
  for (float x : {-.26f, .26f}) for (float z : {-.75f, .55f}) m.cyl({x, 0, z}, {x, .9f, z * .9f}, .13f, .2f, 5, false);
  m.cyl({0, 1.2f, -1.0f}, {.2f, .4f, -1.3f}, .07f, .05f, 4, false), wings(1.45f, 1.1f, 1.0f);
}
// One of the four sides, in a frame that looks straight out of it. left, right: whether a pair of buttresses stands at that corner.
void saintjacques_side(int e, bool left, bool right) {
  const Finish wall = saintjacques_wall(), trim = saintjacques_trim();
  const float B = SJ_B, P = SJ_P, Y1 = SJ_Y1, Y2 = SJ_Y2, Y3 = SJ_Y3, w1 = 4.6f, sp1 = 7.6f, I = 3.3f, C = 1.55f;
  // the open foot
  m.st = wall;
  pierced(-B, B, P - .4f, Y1, B, 1, w1, P - .4f, sp1, true);
  reveal(0, w1, P - .4f, sp1, I, B, true);
  { Turned t(*this, {0, 0, 0}, PI); m.st = saintjacques_shade(), pierced(-I, I, P - .4f, 12.6f, -I, 1, w1, P - .4f, sp1, true); }
  m.st = trim;
  saintjacques_rib(0, w1, P, sp1, B, .42f, nr ? .30f : .18f);
  if (nr) saintjacques_rib(0, w1 - .5f, P, sp1, B - .75f, .25f, .22f);
  saintjacques_gable(0, w1 * .5f + .7f, sp1 + 1.6f, 14.4f, B, nr ? .28f : .5f, nr ? .34f : .2f);
  // the middle floor: two blind windows; the belfry: two very tall openings
  for (int k_ = 0; k_ < 2; k_++) {
    const float y0 = k_ ? Y2 : Y1, y1 = k_ ? Y3 : Y2, w = k_ ? 2.25f : 1.9f, sill = k_ ? 32.6f : 18.4f, spring = k_ ? 45.2f : 25.0f;
    m.st = wall;
    if (nr) pierced(-C * 2, C * 2, y0, y1, B, 2, w, sill, spring, true), m.quad({-B, y0, B}, {-C * 2, y0, B}, {-C * 2, y1, B}, {-B, y1, B}), m.quad({C * 2, y0, B}, {B, y0, B}, {B, y1, B}, {C * 2, y1, B});
    else m.quad({-B, y0, B}, {B, y0, B}, {B, y1, B}, {-B, y1, B});
    for (float s_ : {-1.f, 1.f}) {
      m.st = wall, saintjacques_window(s_ * C, w, sill, spring, B, .85f, !k_);
      m.st = trim, saintjacques_gable(s_ * C, w * .5f + .25f, spring + w * .5f, spring + w * .866f + (k_ ? 2.6f : 1.6f), B, nr ? .22f : .4f, nr ? .30f : .2f);
      if (!nr) continue;
      box({s_ * C - w * .5f - .3f, sill - .35f, B}, {s_ * C + w * .5f + .3f, sill, B + .34f}, 16);
      for (int i = 0; i < 4; i++) { const float x = s_ * C + (i - 1.5f) * w * .3f; box({x - .07f, y0 + .5f, B}, {x + .07f, sill - .35f, B + .14f}, 16 | 4 | 8); }  // panels under it
    }
    if (nr) for (float s_ : {-1.f, 1.f}) for (int i = 0; i < 2; i++) { const float x = s_ * (C + w * .5f + .50f + i * .42f); m.st = trim, box({x - .06f, y0 + .5f, B}, {x + .06f, y1 - 1.3f, B + .13f}, 16 | 4 | 8); }
    if (nr) {  // a needle between the two, a saint at its foot
      m.st = trim, box({-.22f, y0 + .4f, B}, {.22f, y1 - 1.2f, B + .28f}, 16 | 4 | 8), saintjacques_needle({0, y1 - 4.6f, B + .30f}, .26f, 4.2f, .3f);
      saintjacques_saint({0, k_ ? 35.2f : 19.8f, B + .62f}, k_ ? 2.6f : 2.2f, e * 3 + k_);
    } else m.st = trim, box({-.3f, y0 + .4f, B}, {.3f, y1 - .6f, B + .4f}, 16 | 4 | 8);
  }
  // the buttresses, in three steps, a statue on each of the lower two
  static const vec4 STEP[] = {{SJ_P - .4f, 15.5f, 1.6f, 1.75f}, {15.5f, 30, 1.42f, 1.38f}, {30, 46.2f, 1.22f, 1.02f}};
  for (int s2 = 0; s2 < 2; s2++) {
    if (!(s2 ? right : left)) continue;
    const float s_ = s2 ? 1.f : -1.f, c = s_ * (B - .80f);
    for (int i = 0; i < 3; i++) {
      const vec4 q = STEP[i];
      const float h = q.z * .5f, z = B + q.w, over = i < 2 ? STEP[i + 1].w : .2f;
      m.st = wall, box({c - h, q.x, B}, {c + h, q.y - .9f, z}, 16 | 4 | 8);
      m.st = trim, m.quad({c - h, q.y - .9f, z}, {c + h, q.y - .9f, z}, {c + h, q.y + .4f, B + over}, {c - h, q.y + .4f, B + over});  // its sloping top
      sheet({{c + h, q.y - .9f, z}, {c + h, q.y - .9f, B}, {c + h, q.y + .4f, B}, {c + h, q.y + .4f, B + over}}), sheet({{c - h, q.y - .9f, B}, {c - h, q.y - .9f, z}, {c - h, q.y + .4f, B + over}, {c - h, q.y + .4f, B}});
      if (!nr) continue;
      box({c - h - .1f, q.y - 1.15f, B}, {c + h + .1f, q.y - .9f, z + .14f}, 16);
      sheet({{c - h, q.y - .9f, z + .06f}, {c + h, q.y - .9f, z + .06f}, {c, q.y + 1.2f, z + .06f}}), saintjacques_finial({c, q.y + 1.0f, z}, 1.0f);
      if (i == 0) box({c - h - .14f, q.x, B}, {c + h + .14f, q.x + 1.5f, z + .16f}, 16 | 4);
      for (float x : {-1.f, 1.f}) box({c + x * h * .62f - .07f, q.x + 1.6f, z}, {c + x * h * .62f + .07f, q.y - 1.6f, z + .10f}, 16 | 4 | 8);
      if (i < 2) m.st = saintjacques_shade(), m.quad({c - .5f, q.x + (i ? 5.6f : 5.2f), z + .03f}, {c + .5f, q.x + (i ? 5.6f : 5.2f), z + .03f}, {c + .5f, q.x + (i ? 8.3f : 7.9f), z + .03f}, {c - .5f, q.x + (i ? 8.3f : 7.9f), z + .03f}), saintjacques_saint({c, q.x + (i ? 5.6f : 5.2f), z + .52f}, 2.2f, e * 4 + i * 2 + s2);
      else saintjacques_needle({c, q.x + 4.2f, z - .1f}, .30f, 6.5f, .35f);
    }
    m.st = trim, saintjacques_needle({c, 45.6f, B + .42f}, .48f, 12.4f, .55f);
    if (nr) {  // a gargoyle
      m.st = saintjacques_shade(), m.cyl({c - s_ * 1.0f, 51.0f, B}, {c - s_ * 1.0f, 51.35f, B + 1.9f}, .26f, .15f, 5, false), m.ball({c - s_ * 1.0f, 51.45f, B + 2.0f}, {.2f, .2f, .32f}, 6, 4);
    }
  }
  // the parapet: rings of stone between posts
  const float y0 = Y3 + .1f, y1 = Y3 + 1.9f, z = B + .45f;
  m.st = trim;
  if (nr) {
    const int n = 9;
    const float x0 = -B - .4f, L = 2 * B + .8f;
    box({x0, y0, z - .3f}, {-x0, y0 + .25f, z}, 4), box({x0, y1 - .25f, z - .34f}, {-x0, y1, z + .05f});
    for (int i = 0; i <= n; i++) box({x0 + L * i / n - .10f, y0 + .25f, z - .25f}, {x0 + L * i / n + .10f, y1 - .25f, z}, 4 | 8);
    for (int i = 0; i < n; i++) for (int b = 0; b < 2; b++) { Turned t(*this, {x0 + L * (i + .5f) / n, (y0 + y1) * .5f, z - .12f}, b ? PI : 0); garenord_ring(0, 0, .28f, .50f, -.05f, .08f, 7, 0, TAU); }
    for (int i = 1; i < n; i += 2) saintjacques_finial({x0 + L * (i + .5f) / n, y1, z - .15f}, .8f);
  } else box({-B - .4f, y0, z - .4f}, {B + .4f, y1, z}, 4);
}
void saintjacques() {
  const float B = SJ_B, P = SJ_P, T = SJ_T, Y3 = SJ_Y3, RUN = 4.3f, SW = 2.6f;
  const Finish wall = saintjacques_wall(), trim = saintjacques_trim(), pave = S(0xb5aa94, M_PAVER, .85f, 0, 1);
  // the terrace, a stair on the east and on the west side
  floor(-16.5f, -12.2f, 16.5f, 12.6f, pave, .09f, nr ? 5.5f : 11);
  m.st = stone(0xbdb29d, .5f, .012f), prism(saintjacques_square(T), -1.5f, P - .02f);
  m.st = pave, m.quad({-T, P, T}, {T, P, T}, {T, P, -T}, {-T, P, -T});
  m.st = trim, mould(saintjacques_square(T), {{0, -1.5f}, {.28f, -1.5f}, {.28f, .30f}, {.05f, .5f}}), mould(saintjacques_square(T), {{0, P - .45f}, {.22f, P - .3f}, {.22f, P + .02f}, {0, P + .03f}});
  solid({-T, -1.5f, -T}, {T, P, T});
  for (float s_ : {-1.f, 1.f}) {
    steps(s_ > 0 ? T : -T - RUN, s_ > 0 ? T + RUN : -T, -SW, SW, ground(s_ * (T + RUN), 0), P, s_ > 0 ? 2 : 1, stone(0xb3a995, 0, .012f));
    for (float q : {-1.f, 1.f}) {
      const float za = q * SW, zb = q * (SW + .5f), z0 = std::min(za, zb), z1 = std::max(za, zb), x0 = s_ > 0 ? T : -T - RUN, x1 = s_ > 0 ? T + RUN : -T;
      m.st = trim;  // the cheek of the stair: it falls with it
      const float hi = P + .75f, lo = .55f, ya = s_ > 0 ? hi : lo, yb = s_ > 0 ? lo : hi;
      m.quad({x0, -1.5f, z1}, {x1, -1.5f, z1}, {x1, yb, z1}, {x0, ya, z1}), m.quad({x1, -1.5f, z0}, {x0, -1.5f, z0}, {x0, ya, z0}, {x1, yb, z0}), m.quad({x0, ya, z1}, {x1, yb, z1}, {x1, yb, z0}, {x0, ya, z0});
      if (s_ > 0) m.quad({x1, -1.5f, z1}, {x1, -1.5f, z0}, {x1, yb, z0}, {x1, yb, z1});
      else m.quad({x0, -1.5f, z0}, {x0, -1.5f, z1}, {x0, ya, z1}, {x0, ya, z0});
      for (int i = 0; i < 3; i++) solid({lerp(x0, x1, i / 3.f), -1.5f, z0}, {lerp(x0, x1, (i + 1) / 3.f), lerp(ya, yb, (i + .5f) / 3), z1});
    }
  }
  for (int e = 0; e < 4; e++) {  // the rail round it
    Turned t(*this, {0, 0, 0}, e * PI / 2);
    m.st = trim;
    const float z = T - .3f;
    for (float s_ : {-1.f, 1.f}) {
      const float a = e & 1 ? SW : 0, x0 = s_ > 0 ? a : -T + .1f, x1 = s_ > 0 ? T - .1f : -a;
      if (!nr) { box({x0, P, z - .2f}, {x1, P + 1.05f, z + .2f}, 4); continue; }
      box({x0, P, z - .18f}, {x1, P + .16f, z + .18f}, 4), box({x0, P + .88f, z - .2f}, {x1, P + 1.05f, z + .2f});
      const int n = (int)((x1 - x0) / .75f);
      for (int i = 0; i <= n; i++) { const float x = lerp(x0 + .1f, x1 - .1f, (float)i / n); if (i % 4 == 0) box({x - .16f, P, z - .24f}, {x + .16f, P + 1.18f, z + .24f}, 4); else m.cyl({x, P + .16f, z}, {x, P + .88f, z}, .09f, .09f, 4, false); }
    }
  }
  const float k = T - .3f;
  for (float s_ : {-1.f, 1.f}) {
    solid({-T, P - .1f, s_ * k - .2f}, {T, P + 1.05f, s_ * k + .2f});
    for (float q : {-1.f, 1.f}) solid({s_ * k - .2f, P - .1f, q > 0 ? SW : -T}, {s_ * k + .2f, P + 1.05f, q > 0 ? T : -SW});
  }
  // the tower
  for (int e = 0; e < 4; e++) { Turned t(*this, {0, 0, 0}, e * PI / 2); saintjacques_side(e, e != 1, e != 2); }
  m.st = trim;
  const std::vector<vec2> body = saintjacques_square(B);
  for (float y : {SJ_Y1, SJ_Y2}) nr ? cornice(body, y + .3f, .42f, .7f) : mould(body, {{0, y - .3f}, {.35f, y}, {.35f, y + .3f}, {0, y + .35f}});
  cornice(body, Y3 + .1f, .75f, 1.2f);
  m.st = lead(), m.quad({-B - .4f, Y3 + .11f, B + .4f}, {B + .4f, Y3 + .11f, B + .4f}, {B + .4f, Y3 + .11f, -B - .4f}, {-B - .4f, Y3 + .11f, -B - .4f});
  // the vault over the open foot, Pascal under it
  m.st = saintjacques_shade();
  const float V = 3.3f, y = 12.5f;
  m.quad({-V, y, -V}, {V, y, -V}, {V, y, V}, {-V, y, V});
  if (nr) {
    m.st = trim;
    for (int e = 0; e < 4; e++) { Turned t(*this, {0, 0, 0}, PI / 4 + e * PI / 2); vec3 a{V * 1.38f, 7.6f, 0}; for (int i = 1; i <= 4; i++) { const float v = i / 4.f; const vec3 b{V * 1.38f * (1 - v), 7.6f + 4.7f * sinf(v * PI / 2), 0}; m.cyl(a, b, .16f, .16f, 5, false), a = b; } }
    m.ball({0, 12.2f, 0}, {.5f, .3f, .5f}, 8, 4);
  }
  m.st = carved(0xd3ccbe, .018f), box({-.82f, P, -.82f}, {.82f, P + .35f, .82f}, 4), box({-.66f, P + .35f, -.66f}, {.66f, P + 1.9f, .66f}, 4), box({-.78f, P + 1.9f, -.78f}, {.78f, P + 2.1f, .78f});
  m.st = carved(0xe2ddd2, .022f);
  if (nr) figure({0, P + 2.1f, 0}, 2.7f, 0, STAND);
  else m.cyl({0, P + 2.1f, 0}, {0, P + 4.7f, 0}, .5f, .25f, 5, false);
  solid({-.82f, P, -.82f}, {.82f, P + 4.7f, .82f});
  // the corner turret with its winding stair in the north west, and Saint James the Great as a pilgrim on top
  const float X = -B - .1f, R = 2.05f;
  auto ring = [&](float r) { std::vector<vec2> p; for (int i = 0; i < 8; i++) p.push_back({X + cosf(TAU * (i + .5f) / 8) * r, X + sinf(TAU * (i + .5f) / 8) * r}); return p; };
  m.st = wall, prism(ring(R), P - .3f, 56.4f, true);
  m.st = trim;
  for (float h : {P + 1.2f, SJ_Y1 + .3f, SJ_Y2 + .3f, Y3 + .1f, 56.8f}) mould(ring(R), {{0, h - .5f}, {.26f, h - .15f}, {.26f, h}, {0, h + .06f}});
  if (nr) {
    mould(ring(R), {{0, P - .3f}, {.22f, P - .3f}, {.22f, P + 1.0f}, {0, P + 1.15f}});
    for (int i = 0; i < 8; i++) {  // ribs on its corners, needles where they end; slits for the stair between them
      const float a = TAU * (i + .5f) / 8;
      if (cosf(a) > .5f && sinf(a) > .5f) continue;
      m.st = trim, m.cyl({X + cosf(a) * R, P + 1, X + sinf(a) * R}, {X + cosf(a) * R, 54, X + sinf(a) * R}, .16f, .16f, 4, false);
      saintjacques_needle({X + cosf(a) * (R + .05f), 53.6f, X + sinf(a) * (R + .05f)}, .24f, 5.2f, .5f, false);
    }
    m.st = dark(0x1c1a18);
    for (int i = 0; i < 9; i++) { Turned t(*this, {X, 0, X}, PI * .5f + PI * .25f * (i % 5)); const float yy = 6 + i * 5.2f, zz = R * .924f + .02f; m.quad({-.16f, yy, zz}, {.16f, yy, zz}, {.16f, yy + 1.5f, zz}, {-.16f, yy + 1.5f, zz}); }
  }
  m.st = trim, lathe({X, 56.4f, X}, {{R * .9f, 0}, {R * .86f, .5f}, {1.15f, .8f}, {.95f, 2.0f}, {1.05f, 2.1f}, {0, 2.12f}}, 8);
  m.st = saintjacques_statue();
  if (nr) {
    figure({X, 58.5f, X}, 3.9f, -PI * .75f, RAISE), m.cyl({X - .8f, 58.5f, X - .2f}, {X - .9f, 62.4f, X - .3f}, .06f, .05f, 5, false);
    m.cyl({X, 62.05f, X}, {X, 62.12f, X}, .62f, .55f, 9);  // the pilgrim's hat
  } else m.cyl({X, 58.4f, X}, {X, 62.3f, X}, .72f, .34f, 5);
  const float q = B + .15f;
  saintjacques_creature({q, 53.9f, -q}, PI * 1.25f, 0), saintjacques_creature({q, 53.9f, q}, -PI * .25f, 1), saintjacques_creature({-q, 53.9f, q}, PI * .25f, 2);
  saintjacques_creature({X + 2.3f, 53.9f, -B - .2f}, PI, 3);
  // what one bumps into: four corners, the walls over the arches
  for (float sx : {-1.f, 1.f})
    for (float sz : {-1.f, 1.f}) {
      auto box2 = [&](float x0, float x1, float z0, float z1) { solid({sx > 0 ? x0 : -x1, 0, sz > 0 ? z0 : -z1}, {sx > 0 ? x1 : -x0, Y3, sz > 0 ? z1 : -z0}); };
      box2(2.3f, B + .1f, 3.3f, B + .1f), box2(3.3f, B + .1f, 2.3f, 3.3f);
      if (sx < 0 && sz < 0) { solidRound({X, 0, X}, R, 0, 57); continue; }
      solid({sx > 0 ? B : -B - 1.75f, 0, sz > 0 ? B - 1.6f : -B}, {sx > 0 ? B + 1.75f : -B, 46, sz > 0 ? B : -B + 1.6f});
      solid({sx > 0 ? B - 1.6f : -B, 0, sz > 0 ? B : -B - 1.75f}, {sx > 0 ? B : -B + 1.6f, 46, sz > 0 ? B + 1.75f : -B});
    }
  solid({-B, 11.6f, -B}, {B, Y3, B});
  lamp({0, P + 6, 0}, vec3{1, .74f, .44f} * 8, 20), lamp({0, P + 5, 9.2f}, vec3{1, .76f, .46f} * 6, 22), lamp({-9, P + 6, -4}, vec3{1, .76f, .46f} * 6, 22), lamp({9, P + 6, 4}, vec3{1, .76f, .46f} * 6, 22);
}
static std::vector<vec2> saintjacques_square(float r) { return Site::box(-r, -r, r, r); }
