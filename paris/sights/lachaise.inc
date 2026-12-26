// The cemetery Pere-Lachaise: the few big things in it. The rows of ordinary tombs, the lanes, the trees and the wall round it are made with the streets.
// All of it looks down one axis, from the chapel on the hill to the main gate on the boulevard. Parts: 0 gate, 1 avenue and Monument aux Morts, 2 chapel, 3 columbarium, 4 Wall of the Federates.
static constexpr float PL_AX = -156.7f, PL_GX = -154.7f;  // the axis; the middle of the gate, a little beside it
static Finish lachaise_grass() { return S(0x5c6f35, M_GRASS, .95f); }
static Finish lachaise_setts() { return S(0x8f897f, M_PAVER, .85f, 0, 1); }
// A block with leaning sides over a rectangle: half sizes h0 at y0, h1 at y1.
void lachaise_taper(vec2 c, vec2 h0, float y0, vec2 h1, float y1, bool top = true) {
  const vec3 a{c.x - h0.x, y0, c.y + h0.y}, b{c.x + h0.x, y0, c.y + h0.y}, d{c.x + h0.x, y0, c.y - h0.y}, e{c.x - h0.x, y0, c.y - h0.y};
  if (h1.x < .01f) {
    const vec3 t{c.x, y1, c.y};
    sheet({a, b, t}), sheet({b, d, t}), sheet({d, e, t}), sheet({e, a, t});
    return;
  }
  const vec3 A{c.x - h1.x, y1, c.y + h1.y}, B{c.x + h1.x, y1, c.y + h1.y}, D{c.x + h1.x, y1, c.y - h1.y}, E{c.x - h1.x, y1, c.y - h1.y};
  m.quad(a, b, B, A), m.quad(b, d, D, B), m.quad(d, e, E, D), m.quad(e, a, A, E);
  if (top) m.quad(A, B, D, E);
}
// The wedge stones of an arch in a wall whose face lies at z, every other one in the second finish.
void lachaise_ring(float c, float spring, float w, float width, float z, float out, int n, Finish a, Finish b, bool edge = true) {
  const Finish keep = m.st;
  const float r = w * .5f, R = r + width;
  for (int i = 0; i < n; i++) {
    const float t = PI * i / n, u = PI * (i + 1) / n;
    auto p = [&](float q, float s_, float d) { return vec3{c + cosf(q) * s_, spring + sinf(q) * s_, z + d}; };
    m.st = i & 1 ? b : a;
    m.quad(p(t, r, out), p(t, R, out), p(u, R, out), p(u, r, out));
    if (edge) m.quad(p(t, R, 0), p(u, R, 0), p(u, R, out), p(t, R, out)), m.quad(p(u, r, 0), p(t, r, 0), p(t, r, out), p(u, r, out));
  }
  m.st = keep;
}
// Far away an opening is a dark patch with a pointed head: c the middle of its sill, on the face of a wall that looks along +z.
void lachaise_slot(vec3 c, float w, float h, Finish st) {
  const Finish keep = m.st;
  m.st = st, sheet({{c.x - w * .5f, c.y, c.z}, {c.x + w * .5f, c.y, c.z}, {c.x + w * .5f, c.y + h - w * .42f, c.z}, {c.x, c.y + h, c.z}, {c.x - w * .5f, c.y + h - w * .42f, c.z}});
  m.st = keep;
}
void lachaise_person(vec3 p, float h, float turn, Pose pose) {  // a statue; far away only its outline
  if (nr) return figure(p, h, turn, pose);
  const float k = pose == SEATED ? .72f : 1;
  m.cyl(p, p + vec3{0, h * .84f * k, 0}, h * .17f, h * .10f, 4, false), m.cyl(p + vec3{0, h * .82f * k, 0}, p + vec3{0, h * k, 0}, h * .08f, h * .05f, 4);
}
void lachaise_urn(vec3 p, float h) {
  if (!nr) return lathe(p, {{h * .16f, 0}, {h * .30f, h * .6f}, {0, h}}, 5);
  lathe(p, {{h * .22f, 0}, {h * .22f, h * .08f}, {h * .08f, h * .16f}, {h * .10f, h * .24f}, {h * .30f, h * .52f}, {h * .31f, h * .66f}, {h * .20f, h * .78f}, {h * .24f, h * .82f}, {h * .10f, h * .92f}, {0, h}}, nr ? 10 : 6);
}
void lachaise_lying(vec3 p, float L, float turn) {  // somebody who lies on his back, his head towards +x
  const mat4 keep = m.X;
  m.X = m.X * mAt(p, turn) * mStretch({L, L, L});
  const int n = nr ? 8 : 5;
  for (float z : {-1.f, 1.f}) {
    m.cyl({.05f, .055f, z * .065f}, {.28f, .075f, z * .055f}, .032f, .042f, n, false), m.cyl({.28f, .075f, z * .055f}, {.52f, .075f, z * .05f}, .042f, .058f, n, false);
    m.ball({.03f, .075f, z * .08f}, {.028f, .06f, .03f}, n, 5);
    m.cyl({.79f, .085f, z * .115f}, {.62f, .055f, z * .165f}, .034f, .03f, n, false), m.cyl({.62f, .055f, z * .165f}, {.50f, .05f, z * .14f}, .03f, .022f, n, false);
  }
  m.ball({.67f, .08f, 0}, {.17f, .075f, .125f}, n + 2, 6);
  m.ball({.53f, .075f, 0}, {.10f, .062f, .105f}, n, 5);
  m.ball({.925f, .085f, 0}, {.068f, .062f, .052f}, n, 6);
  m.X = keep;
}

// ---- well known kinds of tombs; c: middle, turn: which way it looks (0: down the hill, towards +z). They carry no names ----
enum PL_Tomb { PL_OBELISK, PL_PYRAMID, PL_CANOPY, PL_GOTHIC, PL_CHEST, PL_BRONZE, PL_BUST, PL_TEMPLE, PL_COLUMN };
void lachaise_post(vec3 p, float r, float h, bool rich) { nr ? column(p, r, h, rich) : m.cyl(p, p + vec3{0, h, 0}, r * 1.2f, r * 1.2f, 4, false); }
void lachaise_tomb(PL_Tomb kind, vec2 c, float turn, unsigned tone = 0xb9ae99) {
  const float y = ground(c.x, c.y);
  float lo = y;
  for (float a : {-1.6f, 1.6f}) for (float b : {-2.f, 2.f}) lo = std::min(lo, ground(c.x + a, c.y + b));
  const float B = lo - y - .3f;  // down to here, so that no gap shows on the slope
  const Finish st = stone(tone, 0, .004f), trim = carved(tone, .004f), pale = carved(0xd9d3c6, .006f);
  auto shut = [&](float hx, float hz, float h) { solidTurned({c.x, 0, c.y}, hx, hz, turn, y - .5f, y + h); };
  Turned t(*this, {c.x, y, c.y}, turn);
  m.st = st;
  switch (kind) {
    case PL_OBELISK:
      box({-1.2f, B, -1.2f}, {1.2f, .45f, 1.2f}, 4), box({-.85f, .45f, -.85f}, {.85f, 1.5f, .85f}, 4);
      if (nr) mould(Site::box(-.85f, -.85f, .85f, .85f), {{0, 1.32f}, {.12f, 1.42f}, {.12f, 1.55f}, {0, 1.58f}});
      m.st = stone(tone, .9f, .004f);
      lachaise_taper({0, 0}, {.58f, .58f}, 1.5f, {.38f, .38f}, 6.6f, false), lachaise_taper({0, 0}, {.38f, .38f}, 6.6f, {0, 0}, 7.2f);
      if (nr) m.st = bronze(), box({-.4f, .62f, .85f}, {.4f, 1.2f, .88f}, 16);
      shut(1.2f, 1.2f, 7);
      break;
    case PL_PYRAMID: {
      m.st = stone(tone, .5f, .004f);
      lachaise_taper({0, 0}, {2.1f, 2.1f}, B, {2.05f, 2.05f}, .3f), lachaise_taper({0, 0}, {1.95f, 1.95f}, .3f, {0, 0}, 5.4f);
      m.st = trim;
      box({-.85f, .3f, .9f}, {-.5f, 2.2f, 2.0f}, 16 | 4), box({.5f, .3f, .9f}, {.85f, 2.2f, 2.0f}, 16 | 4), box({-1.0f, 2.2f, .7f}, {1.0f, 2.6f, 2.1f}, 0);
      m.st = nr ? bronze() : dark(0x22261f);
      m.quad({-.5f, .3f, 1.75f}, {.5f, .3f, 1.75f}, {.5f, 2.2f, 1.75f}, {-.5f, 2.2f, 1.75f});
      shut(2.0f, 2.0f, 4.6f);
      break;
    }
    case PL_CANOPY: {  // four columns, a roof, and an urn under it
      box({-1.7f, B, -1.7f}, {1.7f, .32f, 1.7f}, 4);
      m.st = trim;
      for (float x : {-1.2f, 1.2f}) for (float z : {-1.2f, 1.2f}) lachaise_post({x, .32f, z}, .19f, 2.9f, false);
      box({-1.5f, 3.22f, -1.5f}, {1.5f, 3.7f, 1.5f});
      if (nr) mould(Site::box(-1.5f, -1.5f, 1.5f, 1.5f), {{0, 3.55f}, {.2f, 3.65f}, {.2f, 3.8f}, {0, 3.82f}});
      for (int e = 0; e < (nr ? 4 : 2); e++) { Turned u(*this, {0, 0, 0}, e * PI / 2); sheet({{-1.5f, 3.8f, 1.52f}, {1.5f, 3.8f, 1.52f}, {0, 4.5f, 1.52f}}); }
      m.st = lead(0x8d918c);
      hip(-1.65f, -1.65f, 1.65f, 1.65f, 3.8f, 1.65f, 1.0f, lead(0x8d918c));
      m.st = st, box({-.5f, .32f, -.5f}, {.5f, 1.3f, .5f}, 4);
      m.st = pale;
      if (nr) lachaise_urn({0, 1.3f, 0}, 1.05f);
      shut(1.45f, 1.45f, 4.6f);
      break;
    }
    case PL_GOTHIC: {  // two who lie side by side under pointed arches
      box({-1.9f, B, -2.5f}, {1.9f, .35f, 2.5f}, 4);
      m.st = trim;
      for (int e = 0; e < 4; e++) {
        const bool side = e & 1;
        const float h = side ? 2.2f : 1.6f, d = side ? 1.6f : 2.2f;
        const int n = side ? 2 : 1;
        Turned u(*this, {0, 0, 0}, e * PI / 2);
        pierced(-h, h, 2.4f, 4.6f, d, n, 2 * h / n - .5f, 2.4f, 2.4f, true);
        if (nr) for (int i = 0; i < n; i++) reveal(-h + 2 * h / n * (i + .5f), 2 * h / n - .5f, 2.4f, 2.4f, d - .25f, d, true, false);
        for (int i = 0; i < n; i++) { const float q = -h + 2 * h / n * (i + .5f), g_ = h / n - .1f; sheet({{q - g_, 4.6f, d + .04f}, {q + g_, 4.6f, d + .04f}, {q, 4.6f + g_ * 1.25f, d + .04f}}), sheet({{q + g_, 4.6f, d - .2f}, {q - g_, 4.6f, d - .2f}, {q, 4.6f + g_ * 1.25f, d - .2f}}); }
      }
      for (float x : {-1.45f, 1.45f}) for (float z : {-2.05f, 0.f, 2.05f}) {
        m.cyl({x, .35f, z}, {x, 2.45f, z}, .15f, .14f, nr ? 9 : 5, false);
        if (nr) box({x - .22f, 2.2f, z - .22f}, {x + .22f, 2.45f, z + .22f}), box({x - .2f, .35f, z - .2f}, {x + .2f, .6f, z + .2f}, 4);
        if (nr) m.cyl({x * 1.06f, 4.5f, z * 1.03f}, {x * 1.06f, 6.0f, z * 1.03f}, .17f, .02f, 6, false);
      }
      m.st = slate(0x6d7378);
      gable(-1.5f, -2.1f, 1.5f, 2.1f, 4.55f, 1.5f, false, trim);
      m.st = trim;
      lachaise_taper({0, 0}, {.42f, .42f}, 5.4f, {.38f, .38f}, 6.9f), lachaise_taper({0, 0}, {.46f, .46f}, 6.9f, {0, 0}, 8.9f);
      m.st = st, box({-.95f, .35f, -1.35f}, {.95f, 1.15f, 1.35f}, 4);
      if (nr) m.st = pale, lachaise_lying({-.42f, 1.15f, 1.1f}, 2.0f, -PI / 2), lachaise_lying({.42f, 1.15f, 1.1f}, 1.95f, -PI / 2);
      shut(1.65f, 2.25f, 5.0f);
      break;
    }
    case PL_CHEST:  // a stone coffin on a base, and a woman who mourns on its steps
      box({-1.3f, B, -1.9f}, {1.3f, .4f, 1.9f}, 4), box({-.95f, .4f, -1.5f}, {.95f, 1.7f, .9f}, 4);
      m.st = trim;
      box({-1.08f, 1.7f, -1.63f}, {1.08f, 1.9f, 1.03f}), lachaise_taper({0, -.3f}, {.72f, 1.05f}, 1.9f, {.82f, 1.15f}, 2.75f, false);
      gable(-.95f, -1.55f, .95f, .95f, 2.75f, .42f, false, trim);
      if (nr) {
        for (float x : {-.95f, .95f}) for (float z : {-1.4f, .8f}) m.ball({x * .9f, 2.86f, z}, {.14f, .17f, .16f}, 6, 5);
        m.st = pale, figure({.25f, .4f, 1.28f}, 1.75f, -.5f, SEATED);
      }
      shut(1.25f, 1.75f, 2.9f);
      break;
    case PL_BRONZE:  // a young man lies where he fell, his hat beside him
      box({-1.0f, B, -1.55f}, {1.0f, .34f, 1.55f}, 4);
      m.st = trim, box({-.88f, .34f, -1.42f}, {.88f, .46f, 1.42f}, 4);
      if (nr) {
        m.st = S(0x46503e, M_METAL, .5f, 0, .5f);
        lachaise_lying({-.12f, .46f, .98f}, 1.86f, -PI / 2);
        m.cyl({.55f, .47f, .35f}, {.55f, .70f, .42f}, .115f, .125f, 10), m.cyl({.55f, .46f, .345f}, {.55f, .49f, .355f}, .20f, .20f, 10);
        m.st = S(0x8a3038, M_PLAIN, .8f);
        for (int i = 0; i < 4; i++) m.ball({-.62f + i * .06f, .50f + (i & 1) * .03f, .9f - i * .16f}, {.05f, .05f, .05f}, 5, 4);
      }
      shut(1.0f, 1.55f, .5f);
      break;
    case PL_BUST:  // a head on a tall stone, with a willow's shade it never got
      box({-1.0f, B, -1.0f}, {1.0f, .35f, 1.0f}, 4);
      lachaise_taper({0, 0}, {.52f, .42f}, .35f, {.40f, .32f}, 2.5f, false);
      m.st = trim, box({-.52f, 2.5f, -.44f}, {.52f, 2.68f, .44f});
      if (nr) {
        m.st = pale;
        lathe({0, 2.68f, 0}, {{.12f, 0}, {.13f, .10f}, {.27f, .22f}, {.26f, .34f}, {.10f, .43f}, {.085f, .52f}}, 10);
        m.ball({0, 3.32f, .02f}, {.125f, .165f, .145f}, 10, 8);
        m.st = trim, lachaise_wreath({0, 1.75f, .42f}, .26f);
      }
      shut(1.0f, 1.0f, 2.7f);
      break;
    case PL_TEMPLE: {  // a small temple with two columns before its door
      box({-1.9f, B, -2.4f}, {1.9f, .36f, 2.4f}, 4);
      m.st = stone(tone, .5f, .006f);
      box({-1.55f, .36f, -2.1f}, {1.55f, 3.9f, .9f}, 4 | 8);
      m.st = trim;
      for (float x : {-1.2f, 1.2f}) lachaise_post({x, .36f, 1.75f}, .24f, 3.1f, true);
      box({-1.65f, 3.46f, .9f}, {1.65f, 3.9f, 2.1f}, 16);
      cornice(Site::box(-1.65f, -2.15f, 1.65f, 2.1f), 4.12f, .26f, .34f);
      pediment(-1.65f, 1.65f, 4.12f, .95f, -2.15f, 2.3f, .16f);
      m.st = lead(0x84898a);
      gable(-1.75f, -2.2f, 1.75f, 2.1f, 4.24f, .98f, false, lead(0x84898a));
      m.st = nr ? bronze(0x3a4a3e) : dark(0x20261f);
      box({-.55f, .36f, .9f}, {.55f, 2.7f, .96f}, 16 | 4);
      if (nr) {
        m.st = trim, box({-.78f, .36f, .9f}, {-.55f, 2.95f, 1.0f}, 16 | 4), box({.55f, .36f, .9f}, {.78f, 2.95f, 1.0f}, 16 | 4), box({-.78f, 2.7f, .9f}, {.78f, 2.95f, 1.02f}, 16);
        box({-.05f, 5.1f, 2.0f}, {.05f, 6.0f, 2.1f}, 4), box({-.28f, 5.55f, 2.01f}, {.28f, 5.65f, 2.09f});
        m.st = bronze(0x2c382f);
        for (int i = 0; i < 4; i++) box({-.42f + (i & 1) * .47f, .6f + (i / 2) * 1.05f, .96f}, {-.05f + (i & 1) * .47f, 1.45f + (i / 2) * 1.05f, .99f}, 16);
      }
      shut(1.75f, 2.2f, 5.0f);
      break;
    }
    case PL_COLUMN:
      box({-1.0f, B, -1.0f}, {1.0f, .4f, 1.0f}, 4), box({-.6f, .4f, -.6f}, {.6f, 1.5f, .6f}, 4);
      m.st = trim, column({0, 1.5f, 0}, .30f, 3.6f, false);
      m.st = pale, lachaise_urn({0, 5.1f, 0}, 1.1f);
      shut(1.0f, 1.0f, 5.2f);
      break;
  }
}
void lachaise_wreath(vec3 c, float r) {  // flat against a wall that looks along +z
  const int n = 10;
  for (int i = 0; i < n; i++) { const float a = TAU * i / n, b = TAU * (i + 1) / n; m.cyl(c + vec3{cosf(a) * r, sinf(a) * r, .04f}, c + vec3{cosf(b) * r, sinf(b) * r, .04f}, r * .2f, r * .2f, 5, false); }
}

// ---- 0: the main gate, at the back of a half circle that is cut out of the boulevard's edge ----
void lachaise_gate() {
  const float X = PL_GX, CZ = 361.5f, R = 15, T = .9f, G = ground(X, 350), H = 4.3f, HP = 7.0f;
  const Finish wall = stone(0xc9bea8, .52f, .016f), trim = carved(0xd5cbb7, .018f), relief = carved(0xddd4c2, .024f);
  auto on = [&](float a, float r) { return vec2{X + cosf(a) * r, CZ + sinf(a) * r}; };
  const int n = nr ? 9 : 4;
  for (int e = 0; e < 2; e++) {  // the curved walls, 0 left, 1 right
    std::vector<vec2> f, b;
    for (int i = 0; i <= n; i++) {
      const float a = e ? lerp(-1.13f, -.263f, (float)i / n) : lerp(PI + .263f, PI + 1.13f, (float)i / n);
      f.push_back(on(a, R)), b.push_back(on(a, R + T));
    }
    if (e) f.push_back({-139.0f, 363.4f}), b.push_back({-138.1f, 363.4f});
    m.st = wall;
    const std::vector<vec2> foot{{.22f, G - 2.2f}, {.22f, G + .75f}, {.08f, G + .9f}, {0, G + .92f}, {0, G + H - .62f}}, top{{0, G + H - .62f}, {.10f, G + H - .55f}, {.14f, G + H - .3f}, {.36f, G + H - .2f}, {.36f, G + H}, {-T * .5f, G + H + .22f}};
    std::vector<vec2> B(b.rbegin(), b.rend());
    if (nr) {
      mould(f, foot, false), mould(B, {{.1f, G - 2.2f}, {.1f, G + .8f}, {0, G + .85f}, {0, G + H - .4f}}, false);
      m.st = trim;
      mould(f, top, false), mould(B, {{0, G + H - .4f}, {.2f, G + H - .2f}, {.2f, G + H}, {-T * .5f, G + H + .22f}}, false);
    } else {
      mould(f, {{.15f, G - 2.2f}, {.15f, G + .9f}, {0, G + .9f}, {0, G + H - .5f}, {.36f, G + H - .2f}, {.36f, G + H}, {-T * .5f, G + H + .22f}}, false);
      mould(B, {{0, G - 2.2f}, {0, G + H}, {-T * .5f, G + H + .22f}}, false);
    }
    for (int i = 0; i + 1 < (int)f.size(); i++) solidPrism({f[i], f[i + 1], b[i + 1], b[i]}, G - 2.2f, G + H);
    if (nr)
      for (int i = 0; i < 3; i++) {  // flat pilasters, and a sunk field with a wreath between them
        const float a = e ? lerp(-1.04f, -.36f, i / 2.f) : lerp(PI + .36f, PI + 1.04f, i / 2.f), c = e ? a + .17f : a + .17f;
        {
          Turned t(*this, {on(a, R).x, G, on(a, R).y}, atan2f(cosf(a), -sinf(a)));
          m.st = trim, box({-.38f, -1.2f, 0}, {.38f, H - .62f, .15f}, 16 | 4), box({-.46f, .0f, 0}, {.46f, 1.0f, .28f}, 16 | 4), box({-.46f, H - .95f, 0}, {.46f, H - .6f, .24f}, 16);
        }
        if (i == 2) continue;
        Turned t(*this, {on(c, R).x, G, on(c, R).y}, atan2f(cosf(c), -sinf(c)));
        m.st = relief, lachaise_wreath({0, 2.5f, -.02f}, .42f);
      }
    const vec2 q = e ? vec2{-138.5f, 364.0f} : vec2{-169.9f, 358.0f};  // the pier at the end, where the ordinary wall begins
    const float y = ground(q.x, q.y), top_ = G + H + .55f;
    m.st = wall, box({q.x - .8f, y - 1.5f, q.y - .8f}, {q.x + .8f, top_, q.y + .8f}, 4);
    m.st = trim;
    cornice(Site::box(q.x - .8f, q.y - .8f, q.x + .8f, q.y + .8f), top_ + .1f, .28f, .45f);
    m.quad({q.x - .85f, top_ + .11f, q.y + .85f}, {q.x + .85f, top_ + .11f, q.y + .85f}, {q.x + .85f, top_ + .11f, q.y - .85f}, {q.x - .85f, top_ + .11f, q.y - .85f});
    m.st = relief, lachaise_urn({q.x, top_ + .1f, q.y}, 1.35f);
    solid({q.x - .85f, y - 1.5f, q.y - .85f}, {q.x + .85f, top_ + 1, q.y + .85f});
  }
  for (float s_ : {-1.f, 1.f}) {  // the pylons
    const float W = 1.75f, z0 = 346.9f, z1 = 349.0f;
    {
      Turned t(*this, {X + s_ * 4.55f, G, z1}, 0);
      const float D = z0 - z1;
      m.st = wall;
      box({-W, -2, D}, {W, HP, 0}, 4 | 8);
      const std::vector<vec2> ring = Site::box(-W, D, W, 0);
      m.st = trim;
      mould(ring, {{.26f, -2}, {.26f, .95f}, {.1f, 1.15f}, {0, 1.18f}});
      cornice(ring, HP + .1f, .42f, .7f);
      box({-W + .1f, HP + .1f, D + .1f}, {W - .1f, HP + .5f, -.1f}, 4 | 8);
      const int k = nr ? 10 : 6;  // the round head
      std::vector<vec3> F, K;
      for (int i = 0; i <= k; i++) {
        const float a = PI * i / k;
        F.push_back({cosf(a) * (W - .1f), HP + .5f + sinf(a) * 1.0f, -.1f}), K.push_back({-cosf(a) * (W - .1f), HP + .5f + sinf(a) * 1.0f, D + .1f});
      }
      sheet(F), sheet(K);
      for (int i = 0; i < k; i++) { const vec3 a = F[i], b = F[i + 1]; m.quad({a.x, a.y, a.z}, {a.x, a.y, D + .1f}, {b.x, b.y, D + .1f}, {b.x, b.y, b.z}); }
      for (int f = 0; f < 2; f++) {  // the same on both sides
        Turned u(*this, {0, 0, f ? D : 0}, f * PI);
        m.st = trim;
        box({-.82f, 1.7f, 0}, {.82f, 3.9f, nr ? .07f : .15f}, 16);
        m.st = relief;
        if (!nr) {
          for (float x : {-1.3f, 1.3f}) box({x - .25f, 1.6f, 0}, {x + .25f, 5.4f, .18f}, 16);
          box({-.8f, 4.5f, 0}, {.8f, 6.1f, .18f}, 16);
          continue;
        }
        for (float x : {-1.3f, 1.3f}) {  // burning torches
          m.cyl({x, 1.6f, .10f}, {x, 4.35f, .14f}, .06f, .13f, 8), lathe({x, 4.3f, .14f}, {{.13f, 0}, {.24f, .12f}, {.25f, .24f}, {.17f, .28f}}, 9);
          for (float y : {1.75f, 2.8f, 3.8f}) m.cyl({x, y, .12f}, {x, y + .09f, .12f}, .15f, .15f, 8);
          m.ball({x, 4.86f, .14f}, {.17f, .34f, .14f}, 8, 6), m.ball({x + .07f, 5.16f, .14f}, {.09f, .26f, .09f}, 7, 5);
        }
        for (float y : {4.62f, 5.72f}) box({-.36f, y, 0}, {.36f, y + .1f, .32f}, 16);  // the hourglass, with wings: time flies
        m.cyl({0, 4.72f, .15f}, {0, 5.21f, .15f}, .27f, .05f, 10, false), m.cyl({0, 5.21f, .15f}, {0, 5.72f, .15f}, .05f, .27f, 10, false);
        for (float x : {-1.f, 1.f})
          for (int i = 0; i < 6; i++) {  // feathers
            const float a = .62f - i * .19f, l = 1.12f - i * .10f;
            const vec3 o{x * .16f, 5.2f, .05f}, d{x * cosf(a) * l, sinf(a) * l, 0};
            m.cyl(o + vec3{0, 0, .02f}, o + d, .13f, .075f, 5);
          }
        m.st = trim, lachaise_wreath({0, HP + .92f, -.12f}, .30f);
      }
    }
    solid({X + s_ * 4.55f - W - .15f, G - 2, z0 - .15f}, {X + s_ * 4.55f + W + .15f, G + HP + 1, z1 + .15f});
    // its half of the gate, swung open to the inside
    const float hx = X + s_ * 2.62f, a = PI / 2 - s_ * .10f, L = 2.5f, y0 = G + .42f;  // the way in climbs
    Turned t(*this, {hx, y0, 347.2f}, -a);
    const Finish green = S(0x2f5b45, M_METAL, .5f, 0, .3f);
    m.st = green;
    const float P = nr ? .05f : .10f;
    box({0, .10f, -P}, {.12f, 4.5f, P}), box({L - .12f, .10f, -P}, {L, 4.9f, P});
    for (float y : {.12f, 1.35f, 3.9f}) box({.12f, y, -P}, {L - .12f, y + .14f, P});
    if (nr) {
      box({.12f, .26f, -.025f}, {L - .12f, 1.35f, .025f}, 1 | 2 | 4 | 8);
      for (int i = 0; i < 2; i++) box({.3f + i * 1.1f, .45f, -.05f}, {1.2f + i * 1.0f, 1.2f, .05f});
      for (int i = 1; i < 12; i++) { const float x = .12f + i * (L - .24f) / 12; m.cyl({x, 1.49f, 0}, {x, 4.35f + .45f * i / 12, 0}, .022f, .022f, 4, false), m.cyl({x, 4.35f + .45f * i / 12, 0}, {x, 4.55f + .45f * i / 12, 0}, .045f, .0f, 4, false); }
      for (int i = 0; i < 6; i++) { const float x = .32f + i * .37f; m.cyl({x, 4.13f, -.02f}, {x, 4.13f, .02f}, .10f, .10f, 8); }
      solidTurned({hx + cosf(a) * L * .5f, 0, 347.2f - sinf(a) * L * .5f}, L * .5f, .06f, -a, G - .3f, y0 + 4.9f, SF_METAL, true);
    } else {
      m.st = lattice(0x2f5b45, .10f);
      for (int f = 0; f < 2; f++) f ? panel({L, .2f, 0}, {0, .2f, 0}, {0, 4.4f, 0}, {L, 4.4f, 0}, 0, 0, 6, 2) : panel({0, .2f, 0}, {L, .2f, 0}, {L, 4.4f, 0}, {0, 4.4f, 0}, 0, 0, 6, 2);
    }
  }
  lamp({X - 7, G + 3.6f, 354}, vec3{1, .78f, .48f} * 5, 15), lamp({X + 7, G + 3.6f, 354}, vec3{1, .78f, .48f} * 5, 15);
}

// ---- 1: the avenue up from the gate, tombs of note beside it, and the Monument aux Morts at its end ----
void lachaise_avenue() {
  const float X = PL_AX, Z = 157, Y = ground(X, Z);
  floor(X - 3.8f, 172, X + 5.8f, 347.2f, lachaise_setts(), nr ? .09f : .16f, nr ? 3.2f : 12), floor(X - 9, Z - .5f, X + 9, 172, lachaise_setts(), nr ? .09f : .16f, nr ? 3.6f : 9);
  if (nr) for (float x : {X - 4.05f, X + 5.8f}) floor(x, 172, x + .25f, 346.0f, S(0xa9a296, M_STONE, .8f, 0, .9f), .15f, 6);
  static const struct { PL_Tomb k; float x, z, t; unsigned c; } ROW[] = {
    {PL_CANOPY, -8.2f, 328, -PI / 2, 0xbdb29d}, {PL_OBELISK, 10.2f, 326, PI / 2, 0xa79f92}, {PL_TEMPLE, -8.6f, 306, -PI / 2, 0xb5aa95}, {PL_CHEST, 10.6f, 302, PI / 2, 0xaaa18f}, {PL_BUST, -7.6f, 285, -PI / 2, 0xc4baa7}, {PL_GOTHIC, 11.2f, 280, PI / 2, 0xbfb49f},
    {PL_COLUMN, -7.8f, 263, -PI / 2, 0xb3a995}, {PL_TEMPLE, 10.8f, 256, PI / 2, 0xa69c89}, {PL_CHEST, -8.6f, 240, -PI / 2, 0xb9ae99}, {PL_BRONZE, 9.8f, 236, PI / 2, 0x9c968c}, {PL_PYRAMID, -9.0f, 214, -PI / 2, 0xb0a48c}, {PL_BUST, 9.6f, 215, PI / 2, 0xb9ae99}, {PL_OBELISK, -8.2f, 190, -PI / 2, 0x8f8a84}, {PL_CANOPY, 10.2f, 192, PI / 2, 0xc0b6a3}};
  for (auto &q : ROW) lachaise_tomb(q.k, {X + q.x, q.z}, q.t, q.c);

  // the monument: a plain front with leaning sides. Below, a grave with a couple and their child; above, the door to the other side, and people who go to it
  const Finish wall = stone(0xd3c9b6, .85f, .026f), trim = carved(0xd9d0bf, .026f), folk = carved(0xe2dbcd, .034f), gloom = S(0x1b1a18, M_PLAIN, .95f);
  Turned t(*this, {X, Y, Z}, 0);
  const float W = 6.3f, LH = 2.75f, HH = 6.9f, U = -1.7f, DP = -8, w = 2.1f;  // half its width; the ledge; its top; the face of the upper wall; its back; half the width of the grave
  m.st = wall;
  m.quad({-W, -1.2f, 0}, {-w, -1.2f, 0}, {-w, LH, 0}, {-W, LH, 0}), m.quad({w, -1.2f, 0}, {W, -1.2f, 0}, {W, LH, 0}, {w, LH, 0}), m.quad({-w, 2.15f, 0}, {w, 2.15f, 0}, {w, LH, 0}, {-w, LH, 0}), m.quad({-w, -1.2f, 0}, {w, -1.2f, 0}, {w, .35f, 0}, {-w, .35f, 0});
  m.st = stone(0xaea492, .6f, .02f);  // inside the grave
  m.quad({-w, .35f, 0}, {-w, .35f, -1.5f}, {-w, 2.15f, -1.5f}, {-w, 2.15f, 0}), m.quad({w, .35f, -1.5f}, {w, .35f, 0}, {w, 2.15f, 0}, {w, 2.15f, -1.5f}), m.quad({-w, .35f, 0}, {w, .35f, 0}, {w, .35f, -1.5f}, {-w, .35f, -1.5f}), m.quad({-w, 2.15f, -1.5f}, {w, 2.15f, -1.5f}, {w, 2.15f, 0}, {-w, 2.15f, 0});
  m.quad({-w, .35f, -1.5f}, {w, .35f, -1.5f}, {w, 2.15f, -1.5f}, {-w, 2.15f, -1.5f});
  m.st = wall;
  m.quad({-W, LH, 0}, {W, LH, 0}, {W, LH, U}, {-W, LH, U});
  const float dw = .85f, dh = 5.75f, u1 = W - .35f;  // the door
  m.quad({-u1, LH, U}, {-dw, LH, U}, {-dw, HH, U}, {-u1 + .2f, HH, U}), m.quad({dw, LH, U}, {u1, LH, U}, {u1 - .2f, HH, U}, {dw, HH, U}), m.quad({-dw, dh, U}, {dw, dh, U}, {dw, HH, U}, {-dw, HH, U});
  m.quad({-dw, LH, U}, {-dw, LH, U - 1.2f}, {-dw, dh, U - 1.2f}, {-dw, dh, U}), m.quad({dw, LH, U - 1.2f}, {dw, LH, U}, {dw, dh, U}, {dw, dh, U - 1.2f}), m.quad({-dw, LH, U}, {dw, LH, U}, {dw, LH, U - 1.2f}, {-dw, LH, U - 1.2f}), m.quad({-dw, dh, U - 1.2f}, {dw, dh, U - 1.2f}, {dw, dh, U}, {-dw, dh, U});
  m.st = gloom, m.quad({-dw, LH, U - 1.2f}, {dw, LH, U - 1.2f}, {dw, dh, U - 1.2f}, {-dw, dh, U - 1.2f});
  m.st = wall;
  for (float s_ : {-1.f, 1.f}) {
    const vec3 a{s_ * W, -1.2f, 0}, b{s_ * W, -1.2f, DP}, c{s_ * W, LH, DP}, d{s_ * W, LH, 0}, e{s_ * u1, LH, U}, f{s_ * u1, LH, DP}, g_{s_ * (u1 - .2f), HH, DP}, h{s_ * (u1 - .2f), HH, U};
    if (s_ > 0) m.quad(a, b, c, d), m.quad(e, f, g_, h);
    else m.quad(b, a, d, c), m.quad(f, e, h, g_);
    if (s_ > 0) m.quad({u1, LH, U}, {W, LH, U}, {W, LH, DP}, {u1, LH, DP}); else m.quad({-W, LH, U}, {-u1, LH, U}, {-u1, LH, DP}, {-W, LH, DP});
  }
  m.quad({W, -1.2f, DP}, {-W, -1.2f, DP}, {-W, LH, DP}, {W, LH, DP}), m.quad({u1, LH, DP}, {-u1, LH, DP}, {-u1 + .2f, HH, DP}, {u1 - .2f, HH, DP});
  m.st = trim;
  mould(Site::box(-u1 + .2f, DP, u1 - .2f, U), {{0, HH - .1f}, {.08f, HH}, {.30f, HH + .32f}, {.32f, HH + .5f}, {0, HH + .52f}});  // a hollow cornice like that of an Egyptian tomb
  m.quad({-u1 + .15f, HH + .52f, U}, {u1 - .15f, HH + .52f, U}, {u1 - .15f, HH + .52f, DP}, {-u1 + .15f, HH + .52f, DP});
  mould({{-W, DP}, {-W, 0}, {W, 0}, {W, DP}}, {{0, LH - .28f}, {.12f, LH - .2f}, {.12f, LH + .03f}, {-.2f, LH + .04f}}, false);
  mould({{-W, DP}, {-W, 0}, {W, 0}, {W, DP}}, {{.28f, -1.2f}, {.28f, .3f}, {.05f, .42f}, {0, .42f}}, false);
  box({-dw - .32f, LH, U}, {-dw, dh + .35f, U + (nr ? .1f : .15f)}, 16 | 4), box({dw, LH, U}, {dw + .32f, dh + .35f, U + (nr ? .1f : .15f)}, 16 | 4), box({-dw, dh, U}, {dw, dh + .35f, U + (nr ? .1f : .15f)}, 16);
  m.st = folk;
  lachaise_person({-.34f, LH, U - .35f}, 1.86f, PI - .1f, STAND), lachaise_person({.30f, LH, U - .15f}, 1.74f, PI + .25f, RAISE);  // the couple on the threshold, seen from behind
  static const struct { float x, z, h, t; Pose p; } GO[] = {{1.55f, .55f, 1.70f, -1.9f, STAND}, {2.2f, 1.05f, 1.62f, -1.3f, STAND}, {2.85f, .55f, 1.85f, -1.6f, RAISE}, {3.45f, 1.05f, 1.55f, -1.2f, SEATED}, {4.15f, .55f, 1.76f, -1.5f, STAND}, {4.8f, 1.0f, 1.55f, -1.0f, SEATED}, {5.35f, .5f, 1.68f, -1.7f, STAND}};
  for (int s_ = -1; s_ < 2; s_ += 2)
    for (int i = 0; i < 7; i++) { const auto &q = GO[s_ > 0 ? i : (i * 3 + 1) % 7]; lachaise_person({s_ * GO[i].x, LH, U + GO[i].z}, q.h, s_ * GO[i].t, q.p); }
  if (nr) {
    lachaise_lying({-1.55f, .35f, -.62f}, 1.85f, 0), lachaise_lying({-1.5f, .35f, -1.12f}, 1.75f, 0), lachaise_lying({-.75f, .62f, -.86f}, .75f, PI / 2 + .3f);  // the couple and the child laid across them
    figure({.95f, .35f, -1.15f}, 1.55f, -.35f, SEATED);  // the spirit that kneels over them
    m.cyl({.83f, 1.34f, -1.08f}, {.1f, 1.62f, -.9f}, .05f, .03f, 7, false), m.cyl({1.1f, 1.34f, -1.08f}, {1.75f, 1.62f, -.95f}, .05f, .03f, 7, false);
  }
  // the hillside behind it, held up by low walls
  const float zb = -23, yb = ground(X, Z + zb) - Y, h1 = 5.4f, h0 = yb + 1.25f, x1 = 5.0f;
  m.st = stone(0xb3a893, .5f, .006f);
  m.quad({-x1, -1, DP}, {-x1, h1, DP}, {-x1, h0, zb}, {-x1, yb - 1, zb});
  m.quad({x1, -1, DP}, {x1, yb - 1, zb}, {x1, h0, zb}, {x1, h1, DP}), m.quad({x1, yb - 1, zb}, {-x1, yb - 1, zb}, {-x1, h0, zb}, {x1, h0, zb});
  m.st = lachaise_grass(), m.quad({-x1, h1, DP}, {x1, h1, DP}, {x1, h0, zb}, {-x1, h0, zb});
  Rng r(5);
  if (nr)
    for (int i = 0; i < 16; i++) { const float k = r.r(.05f, .95f), s_ = r.r(.5f, .95f); m.st = S(i % 3 ? 0x3f5a2c : 0x55692e, M_LEAF, .9f, 0, .5f); m.crown({r.r(-x1 + .8f, x1 - .8f), lerp(h1, h0, k) + s_ * .4f, lerp(DP, zb, k)}, {s_, s_ * .8f, s_}, rgb(i % 3 ? 0x3f5a2c : 0x55692e), r.r(0, 3)); }
  solid({X - W, Y - 1.2f, Z + DP}, {X + W, Y + HH + .5f, Z}), solid({X - x1, Y - 1, Z + zb}, {X + x1, Y + HH, Z + DP});
  lamp({X - 3.5f, Y + 1.2f, Z + 3.4f}, vec3{1, .8f, .55f} * 4, 10), lamp({X + 3.5f, Y + 1.2f, Z + 3.4f}, vec3{1, .8f, .55f} * 4, 10);
}

// ---- 2: the chapel on the hill ----
void lachaise_chapel() {
  const float X = PL_AX, Z0 = 32, Z1 = 54, HX = 6.4f, F = .3f, H = 8.4f;  // back, front, half its width, the sill of its door, its eaves
  const Finish wall = stone(0xcfc5b1, .5f, .02f), trim = carved(0xd8cfbd, .022f), roof = zinc(0x9aa1a6);
  const std::vector<vec2> ring = Site::box(-HX, Z0, HX, Z1);
  Turned t(*this, {X, F, 0}, 0);
  m.st = wall;
  box({-HX, -3.6f, Z0}, {HX, H, Z1}, 4 | 8);
  m.st = trim;
  mould(ring, {{.3f, -3.6f}, {.3f, -.14f}, {.1f, 0}, {0, .01f}});
  cornice(ring, H + .15f, .6f, .95f);
  if (nr) mould(ring, {{0, H - 1.5f}, {.1f, H - 1.42f}, {.1f, H - 1.25f}, {0, H - 1.2f}});
  pediment(-HX, HX, H + .15f, 2.0f, Z0 - .3f, Z1 + .55f, .34f);
  m.st = roof, gable(-HX - .5f, Z0 - .25f, HX + .5f, Z1 + .1f, H + .3f, 2.12f, false, trim);
  m.st = trim;
  for (float x : {-HX + .55f, HX - .55f}) for (float z : {Z1}) pilaster({x, .01f, z}, 1.0f, H - .86f, nr ? .14f : .18f);
  for (int e = 0; e < 2; e++) {  // the long sides: pilasters, and a half-round window high in every bay
    Turned u(*this, {0, 0, (Z0 + Z1) * .5f}, e ? PI / 2 : -PI / 2);
    const float L = (Z1 - Z0) * .5f;
    m.st = trim;
    for (int i = 0; i < 5; i++) pilaster({lerp(-L + .55f, L - .55f, i / 4.f), .01f, HX}, .85f, H - .86f, nr ? .14f : .18f);
    m.st = wall;
    for (int i = 0; i < 4; i++) opening({lerp(-L + .55f, L - .55f, (i + .5f) / 4), 4.7f, HX}, 2.4f, 1.25f, true, dark(), .24f, nr ? .09f : .15f);
  }
  {  // the front: a tall bronze door in a heavy frame, a tablet on either side of it
    Turned u(*this, {0, 0, Z1}, 0);
    m.st = trim;
    const float d = nr ? .22f : .3f;
    lachaise_frame(1.35f, 4.9f, .55f, d);
    box({-2.3f, 5.45f, 0}, {2.3f, 5.75f, d + .12f}, 16), box({-2.45f, 5.75f, 0}, {2.45f, 6.0f, d + .42f}, 16);
    if (nr) {
      for (float x : {-2.05f, 2.05f}) box({x - .16f, 4.7f, 0}, {x + .16f, 5.75f, d + .3f}, 16);
      for (float x : {-4.0f, 4.0f}) {
        m.st = carved(0xe0d9ca, .024f), box({x - .75f, 2.5f, 0}, {x + .75f, 4.7f, .07f}, 16);
        m.st = trim, box({x - .9f, 4.7f, 0}, {x + .9f, 4.86f, .16f}, 16), box({x - .9f, 2.34f, 0}, {x + .9f, 2.5f, .16f}, 16);
        lachaise_wreath({x, 5.5f, 0}, .34f);
      }
    }
    const Finish door = bronze(0x4a4636);
    m.st = nr ? door : dark(0x2a2a22);
    box({-1.35f, 0, 0}, {1.35f, 4.9f, .06f}, 16 | 4);
    if (nr) {
      m.st = bronze(0x5e5a44);
      for (int i = 0; i < 2; i++) for (int j = 0; j < 4; j++) { const float x = i ? .68f : -.68f, y = .35f + j * 1.12f; box({x - .5f, y, .06f}, {x + .5f, y + .94f, .10f}, 16), m.cyl({x, y + .47f, .10f}, {x, y + .47f, .15f}, .2f, .14f, 8); }
      m.st = dark(0x15140f), box({-.02f, 0, .06f}, {.02f, 4.9f, .075f}, 16 | 4);
    }
    m.st = trim, box({-1.6f, H + .95f, .02f}, {1.6f, H + 1.15f, .3f}, 16);
  }
  if (nr) m.st = trim, box({-.09f, H + 2.55f, Z1 + .2f}, {.09f, H + 4.4f, Z1 + .38f}, 4), box({-.6f, H + 3.5f, Z1 + .22f}, {.6f, H + 3.68f, Z1 + .36f});
  else m.st = trim, box({-.25f, H + 2.55f, Z1}, {.25f, H + 4.2f, Z1 + .4f}, 4);
  m.st = dark(0x5a6a72);  // the skylight over its nave
  const float zc = 41;
  gable(-1.5f, zc - 3.5f, 1.5f, zc + 3.5f, H + 2.35f, .8f, false, roof);
  m.st = roof, box({-1.5f, H + 1.2f, zc - 3.5f}, {1.5f, H + 2.35f, zc + 3.5f}, 4 | 8);
  const mat4 in = m.X;
  m.X = this->X;  // out of the turn again
  const float yf = ground(X, 58);
  steps(X - 3.2f, X + 3.2f, Z1 + .25f, Z1 + 3.4f, yf - .05f, F, 0, trim);
  m.st = wall;
  for (float s_ : {-1.f, 1.f}) block({X + s_ * 3.6f - .4f, yf - 1, Z1 + .2f}, {X + s_ * 3.6f + .4f, F + .35f, Z1 + 3.5f}, 4);
  if (nr) floor(X - 9, Z1 + .3f, X + 9, 70, lachaise_setts(), .09f, 3.2f);
  m.X = in;
  solid({X - HX - .1f, F - 4, Z0 - .1f}, {X + HX + .1f, F + H + 1, Z1 + .1f});
  lamp({X, F + 3.4f, Z1 + 3.6f}, vec3{1, .8f, .55f} * 5, 13);
}
void lachaise_frame(float w, float h, float t, float out) {  // posts and lintel round a door, half w wide
  box({-w - t, 0, 0}, {-w, h, out}, 16 | 4), box({w, 0, 0}, {w + t, h, out}, 16 | 4), box({-w - t, h, 0}, {w + t, h + t, out}, 16);
}

// ---- 3: the columbarium: two storeys of arches round a court, open to the front, and the crematorium in the middle of it ----
void lachaise_columbarium() {
  const float CX = -193.4f, Z0 = -238, Z1 = -296, HW = 37.5f, D = 4.2f, F = 9.2f, UP = F + 5.0f, TOP = F + 9.3f;
  const Finish wall = stone(0xd2c8b4, .45f, .016f), trim = carved(0xd9d0be, .018f), dusk = stone(0xb3a993, .42f, .012f), black = carved(0x5a4f47, .012f), roof = zinc(0x8f969b);
  floor(CX - 6.4f, Z0 - 8.5f, CX + 6.4f, -181, lachaise_setts(), nr ? .09f : .16f, nr ? 3.2f : 12);
  if (nr)
    for (float s_ : {-1.f, 1.f}) {  // lawns, and paving under the arches
      const float a = CX + s_ * 9.5f, b = CX + s_ * (HW - 3.2f);
      floor(std::min(a, b), -246, std::max(a, b), -241, lachaise_grass(), .06f, 5);
      const float c = CX + s_ * 19;
      floor(std::min(c, b), Z1 + 4, std::max(c, b), -248.5f, lachaise_grass(), .06f, 6);
      floor(CX + s_ * (HW + D * .5f) - D * .5f, Z1 - D, CX + s_ * (HW + D * .5f) + D * .5f, Z0, lachaise_setts(), .09f, 4.2f);
    }
  if (nr) floor(CX - HW, Z1 - D, CX + HW, Z1, lachaise_setts(), .09f, 4.2f);
  Rng r(21);
  for (int e = 0; e < 3; e++) {  // left wing, back wing, right wing; in each x runs along the arches and z out of them into the court
    const float L = e == 1 ? 2 * HW : Z0 - Z1;
    const vec2 o = e == 0 ? vec2{CX - HW, Z0} : e == 1 ? vec2{CX - HW, Z1} : vec2{CX + HW, Z1}, u = e == 0 ? vec2{0, -1} : e == 1 ? vec2{1, 0} : vec2{0, 1}, v = e == 0 ? vec2{1, 0} : e == 1 ? vec2{0, 1} : vec2{-1, 0};
    Turned t(*this, {o.x, 0, o.y}, e == 0 ? -PI / 2 : e == 1 ? 0 : PI / 2);
    const int n = e == 1 ? 21 : 16;
    const float P = L / n, w = 2.5f, w2 = 2.2f, s1 = F + 2.9f, s2 = F + 7.35f, T = .55f;
    auto sol = [&](float x0, float x1, float z0, float z1, float y0, float y1) { const vec2 a = o + u * x0 + v * z0, b = o + u * x1 + v * z1; solid({std::min(a.x, b.x), y0, std::min(a.y, b.y)}, {std::max(a.x, b.x), y1, std::max(a.y, b.y)}); };
    m.st = wall;
    if (nr) {
      pierced(0, L, F - 3.2f, UP, 0, n, w, F - 3.2f, s1), pierced(0, L, UP, TOP, 0, n, w2, UP + 1.0f, s2);
      {
        Turned b(*this, {0, 0, 0}, PI);
        pierced(-L, 0, F - 3.2f, UP, T, n, w, F - 3.2f, s1);
      }
      for (int i = 0; i < n; i++) {
        const float c = P * (i + .5f);
        m.st = wall, reveal(c, w, F - 3.2f, s1, -T, 0), reveal(c, w2, UP + 1.0f, s2, -T, 0, false, true, true);
        lachaise_ring(c, s1, w, .36f, 0, .05f, 9, trim, black, false), lachaise_ring(c, s2, w2, .3f, 0, .05f, 9, trim, black, false);
      }
      m.st = trim;
      for (int i = 0; i <= n; i++) {  // imposts, and a slim shaft between the upper arches
        const float c = clampf(P * i, .3f, L - .3f), q = (P - w) * .5f;
        box({c - q - .04f, s1 - .24f, -.02f}, {c + q + .04f, s1, .09f}, 16), box({c - .17f, UP + .2f, 0}, {c + .17f, TOP - .5f, .12f}, 16 | 4);
      }
      for (int i = 0; i < n; i++)  // the slabs before the niches, some of them dark marble
        for (int j = 0; j < 3; j++) {
          const float x = P * (i + r.f()), y = F + .4f + .42f * r.i(9);
          m.st = S(j ? 0x3a3936 : 0x6e6a62, M_STONE, .35f, 0, .3f), box({x, y + .03f, -D + .3f}, {std::min(L, x + .8f), y + .4f, -D + .34f}, 16);
        }
      m.st = dusk;
      m.quad({0, F - 3.2f, -D + .3f}, {L, F - 3.2f, -D + .3f}, {L, UP - .15f, -D + .3f}, {0, UP - .15f, -D + .3f}), m.quad({0, UP, -D + .3f}, {L, UP, -D + .3f}, {L, TOP, -D + .3f}, {0, TOP, -D + .3f});
      for (float y : {UP - .15f, TOP - .02f}) { const float a = e == 1 ? -D : 0, b = e == 1 ? L + D : L; m.quad({a, y, -D}, {b, y, -D}, {b, y, 0}, {a, y, 0}); }
    } else {
      m.quad({0, F - 3.2f, 0}, {L, F - 3.2f, 0}, {L, TOP, 0}, {0, TOP, 0});
      m.st = S(0x5d564b, M_MONUMENT, .9f, .006f, 0);
      for (int i = 0; i < n; i++) {
        const float c = P * (i + .5f);
        lachaise_slot({c, F - 1.6f, .15f}, w, s1 - F + 1.6f + w * .5f, m.st), m.quad({c - w2 * .5f, UP + 1, .15f}, {c + w2 * .5f, UP + 1, .15f}, {c + w2 * .5f, s2 + w2 * .3f, .15f}, {c - w2 * .5f, s2 + w2 * .3f, .15f});
      }
    }
    m.st = trim;
    std::vector<vec2> face{{0, 0}, {L, 0}};
    if (nr) mould(face, {{0, UP - .28f}, {.16f, UP - .16f}, {.16f, UP + .04f}, {0, UP + .06f}}, false);
    cornice(face, TOP + .18f, .42f, .55f, false);
    // outside: plain walls with flat pilasters
    const float a = e == 1 ? -D : 0, b = e == 1 ? L + D : L + D * 0;
    {
      Turned back(*this, {0, 0, -D}, PI);
      m.st = wall, m.quad({-b, F - 5, 0}, {-a, F - 5, 0}, {-a, TOP, 0}, {-b, TOP, 0});
      m.st = trim;
      const int k = e == 1 ? 12 : 9;
      if (nr) for (int i = 0; i <= k; i++) { const float x = lerp(-b + .5f, -a - .5f, (float)i / k); box({x - .4f, F - 5, 0}, {x + .4f, TOP - .3f, .16f}, 16 | 4); }
      if (nr) mould({{-b, 0}, {-a, 0}}, {{.22f, F - 5}, {.22f, F + .7f}, {0, F + .85f}}, false);
      cornice({{-b, 0}, {-a, 0}}, TOP + .18f, .42f, .55f, false);
    }
    m.st = roof;
    gable(e == 1 ? -D - .1f : -.1f, -D - .35f, e == 1 ? L + D + .1f : e == 0 ? L + D : L + .1f, .35f, TOP + .18f, 1.25f, true, trim);
    // solids: the piers, the back wall, everything over head height
    for (int i = 0; i <= n; i++) sol(std::max(0.f, P * i - (P - w) * .5f), std::min(L, P * i + (P - w) * .5f), -T, 0, F - 4, UP);
    sol(e == 1 ? -D : 0, e == 1 ? L + D : L, -D, -D + .35f, F - 5, UP), sol(e == 1 ? -D : 0, e == 1 ? L + D : L, -D, 0, UP - .15f, TOP + 1);
  }
  for (float s_ : {-1.f, 1.f}) {  // the ends of the wings: an arch one can go in by, under a gable
    Turned t(*this, {CX + s_ * (HW + D * .5f), 0, Z0}, 0);
    const float h = D * .5f, w = 2.3f, s1 = F + 2.9f;
    m.st = wall;
    pierced(-h, h, F - 3.2f, UP, 0, 1, w, F - 3.2f, s1), m.quad({-h, UP, 0}, {h, UP, 0}, {h, TOP, 0}, {-h, TOP, 0});
    if (nr) {
      reveal(0, w, F - 3.2f, s1, -.55f, 0);
      lachaise_ring(0, s1, w, .4f, 0, .06f, 9, trim, black);
      Turned b(*this, {0, 0, 0}, PI);
      pierced(-h, h, F - 3.2f, UP, .55f, 1, w, F - 3.2f, s1);
    } else archPane(0, w, F - 1.6f, s1, -.3f, S(0x5d564b, M_MONUMENT, .9f, .006f, 0));
    m.st = wall;
    if (nr) opening({0, UP + 1.1f, 0}, 1.5f, 2.4f, true, dark(), .25f, .08f); else lachaise_slot({0, UP + 1.1f, .15f}, 1.5f, 2.4f, dark());
    m.st = trim;
    std::vector<vec2> face{{-h, 0}, {h, 0}};
    mould(face, {{0, UP - .28f}, {.16f, UP - .16f}, {.16f, UP + .04f}, {0, UP + .06f}}, false), cornice(face, TOP + .18f, .42f, .55f, false);
    for (float q : {-1.f, 1.f}) { const float a = CX + s_ * (HW + h) + q * w * .5f, b = CX + s_ * (HW + h) + q * h; solid({std::min(a, b), F - 4, Z0 - .55f}, {std::max(a, b), UP, Z0}); }
  }
  lachaise_crematorium(CX, -267, 10.1f);
  lamp({CX, F + 5.5f, -244}, vec3{1, .8f, .55f} * 6, 18), lamp({CX - HW + 4, F + 3.6f, -262}, vec3{1, .78f, .5f} * 4, 14), lamp({CX + HW - 4, F + 3.6f, -262}, vec3{1, .78f, .5f} * 4, 14);
}
void lachaise_banded(vec2 a, vec2 b, float y0, float y1) {  // a wall in courses of two colours, from a to b (left to right as seen from outside)
  const Finish pale = stone(0xd6ccb8, .45f, .02f), dark_ = stone(0x8a7564, .45f, .016f);
  float y = y1;
  for (int i = 0; y > y0; i++) {
    const float h = (i & 1 ? .42f : .95f) * (nr ? 1 : 2.4f), l = y - h < y0 + .2f ? y0 : y - h;
    m.st = i & 1 ? dark_ : pale;
    m.quad({a.x, l, a.y}, {b.x, l, b.y}, {b.x, y, b.y}, {a.x, y, a.y});
    y = l;
  }
}
void lachaise_bars(vec3 c, float w, float h) {  // stone tracery in a round-headed window: c as in opening()
  if (!nr) return;
  const Finish keep = m.st;
  m.st = carved(0xc6bba6, .012f);
  box({c.x - .045f, c.y, c.z + .03f}, {c.x + .045f, c.y + h, c.z + .09f}, 16 | 4), box({c.x - w * .5f, c.y + h - w * .5f - .04f, c.z + .03f}, {c.x + w * .5f, c.y + h - w * .5f + .04f, c.z + .08f}, 1 | 2 | 16);
  m.st = keep;
}
void lachaise_crematorium(float cx, float cz, float F) {  // a church of Byzantium for those without one: a dome over a cross, arches in stripes, two chimneys behind
  const Finish pale = stone(0xd6ccb8, .45f, .02f), trim = carved(0xddd4c2, .022f), band = carved(0x8a7564, .018f), black = carved(0x4c443e, .014f), tin = S(0x7f8a86, M_METAL, .6f, 0, .2f), hole = dark(0x4a545c);
  const float B = 9, H = 10.4f, AZ = 16.5f, AX_ = 7.2f, AH = 8.2f, DY = 13.2f, DR = 7.6f;  // the block, its height; the front arm: how far it comes out, half width, height; the foot of the dome, its radius
  Turned t(*this, {cx, F, cz}, 0);
  const std::vector<vec2> sq = Site::box(-B, -B, B, B);
  lachaise_banded({-B, B}, {B, B}, -2.5f, H), lachaise_banded({B, B}, {B, -B}, -2.5f, H), lachaise_banded({B, -B}, {-B, -B}, -2.5f, H), lachaise_banded({-B, -B}, {-B, B}, -2.5f, H);
  m.st = trim, cornice(sq, H + .2f, .5f, .7f);
  m.st = pale, m.quad({-B, H + .2f, B}, {B, H + .2f, B}, {B, H + .2f, -B}, {-B, H + .2f, -B});
  // the front arm with the portal
  lachaise_banded({-AX_, B}, {-AX_, AZ}, -2.5f, AH), lachaise_banded({AX_, AZ}, {AX_, B}, -2.5f, AH);
  {
    Turned f(*this, {0, 0, AZ}, 0);
    const float w = 4.6f, sp = 3.7f, w2 = 1.7f, sp2 = 3.0f, c2 = 4.75f;
    m.st = pale;
    pierced(-3.0f, 3.0f, -2.5f, AH, 0, 1, w, 0, sp);
    for (float s_ : {-1.f, 1.f}) {
      const float a = s_ > 0 ? 3.0f : -AX_, b = s_ > 0 ? AX_ : -3.0f, c = s_ * c2;
      m.quad({a, -2.5f, 0}, {b, -2.5f, 0}, {b, AH, 0}, {a, AH, 0});
      if (nr) m.st = pale, opening({c, .9f, 0}, w2, sp2 + .85f - .9f, true, hole, 0, 0), lachaise_bars({c, .9f, 0}, w2, sp2 + .85f - .9f);
      else lachaise_slot({c, .9f, .15f}, w2, sp2 - .05f, hole);
      lachaise_ring(c, sp2, w2, .55f, 0, nr ? .10f : .15f, nr ? 11 : 5, trim, black, nr);
      m.st = trim;
      if (nr) box({c - w2 * .5f - .3f, .5f, 0}, {c + w2 * .5f + .3f, .9f, .22f}, 16);
      if (nr) for (float q : {-1.f, 1.f}) m.cyl({c + q * (w2 * .5f + .22f), .9f, .16f}, {c + q * (w2 * .5f + .22f), sp2, .16f}, .12f, .12f, 8, false), box({c + q * (w2 * .5f + .22f) - .2f, sp2 - .3f, 0}, {c + q * (w2 * .5f + .22f) + .2f, sp2, .36f}, 16);
      m.st = pale;
    }
    m.st = trim, reveal(0, w, 0, sp, -1.5f, 0);
    archPane(0, w, 0, sp, -1.5f, stone(0xb9ae99, .45f, .02f));
    lachaise_ring(0, sp, w, .9f, 0, nr ? .14f : .2f, nr ? 17 : 9, trim, black, nr);
    if (nr) lachaise_ring(0, sp, w - 1.1f, .55f, -1.5f, .12f, 13, black, trim, true);
    m.st = nr ? wood(0x3c2a1e) : dark(0x2a221b), box({-1.3f, 0, -1.5f}, {1.3f, 3.5f, -1.42f}, 16 | 4);
    if (nr) {
      m.st = bronze(0x6a5a38);
      for (float x : {-.66f, .66f}) for (float y : {.5f, 1.75f, 2.75f}) box({x - .5f, y, -1.42f}, {x + .5f, y + .12f, -1.38f}, 16);
      m.st = trim, box({-1.65f, 3.5f, -1.5f}, {1.65f, 3.8f, -1.2f}, 16);
      for (float x : {-2.55f, 2.55f}) column({x, 0, .32f}, .2f, sp, true);
    }
    m.st = band, box({-AX_, 6.75f, 0}, {AX_, 7.15f, nr ? .06f : .15f}, 16);
    m.st = pale, sheet({{-AX_, AH, 0}, {AX_, AH, 0}, {0, AH + 3.0f, 0}});
    m.st = trim;
    if (nr) for (int i = -2; i < 3; i++) { m.st = pale, opening({i * 1.15f, AH + .35f, 0}, .62f, 1.75f - abs(i) * .42f, true, hole, .14f, .08f); }
    m.st = trim;
    pediment(-AX_, AX_, AH, 3.0f, -AZ + B, .35f, .36f);
  }
  m.st = tin, gable(-AX_ - .3f, B, AX_ + .3f, AZ + .1f, AH + .28f, 3.12f, false, trim);
  // round arms on either side, a low one behind with the two chimneys
  const int seg = nr ? 14 : 6;
  for (float s_ : {-1.f, 1.f}) {
    const float a0 = s_ > 0 ? -PI / 2 : PI / 2, R = 5.4f, h = 6.2f;
    const vec3 c{s_ * B, 0, 0};
    float y = h;
    for (int i = 0; y > -2.5f; i++) { const float q = (i & 1 ? .42f : .95f) * (nr ? 1 : 2.4f), l = std::max(-2.5f, y - q); m.st = i & 1 ? band : pale, lathe(c, {{R, l}, {R, y}}, seg, a0, a0 + PI); y = l; }
    m.st = trim;
    if (nr) lathe(c, {{R, h - .1f}, {R + .35f, h + .15f}, {R + .35f, h + .4f}, {R - .1f, h + .42f}}, seg, a0, a0 + PI); else lathe(c, {{R, h - .3f}, {R + .35f, h + .4f}}, seg, a0, a0 + PI);
    m.st = tin;
    std::vector<vec2> q = bowl(R, 4.0f, nr ? 6 : 3);
    for (vec2 &k : q) k.y += h + .4f;
    lathe(c, q, seg, a0, a0 + PI);
    for (int i = -1; i < 2; i++) {
      const float a = a0 + PI / 2 + i * .8f;
      Turned u(*this, {c.x + cosf(a) * R * .99f, 0, sinf(a) * R * .99f}, a - PI / 2);
      if (nr) m.st = trim, opening({0, 1.9f, .09f}, 1.15f, 3.0f, true, hole, .26f, .10f), lachaise_bars({0, 1.9f, .09f}, 1.15f, 3.0f);
      else lachaise_slot({0, 1.9f, .2f}, 1.3f, 3.1f, hole);
    }
  }
  const float R0 = -17.5f;
  lachaise_banded({8, -B}, {8, R0}, -3, 7), lachaise_banded({8, R0}, {-8, R0}, -3, 7), lachaise_banded({-8, R0}, {-8, -B}, -3, 7);
  m.st = trim, cornice({{8, -B}, {8, R0}, {-8, R0}, {-8, -B}}, 7.2f, .4f, .55f, false);
  m.st = tin, m.quad({-8, 7.2f, -B}, {8, 7.2f, -B}, {8, 7.2f, R0}, {-8, 7.2f, R0});
  if (nr) { Turned u(*this, {0, 0, R0}, PI); for (int i = 0; i < 4; i++) m.st = trim, opening({-5.4f + i * 3.6f, 2.0f, 0}, 1.2f, 2.8f, true, hole, .24f, .09f); }
  for (float s_ : {-1.f, 1.f}) {
    const vec3 c{s_ * 5.6f, 0, -13.2f};
    m.st = pale, box({c.x - 1.35f, 7.2f, c.z - 1.35f}, {c.x + 1.35f, 10.4f, c.z + 1.35f}, 4);
    m.st = trim, cornice(Site::box(c.x - 1.35f, c.z - 1.35f, c.x + 1.35f, c.z + 1.35f), 10.5f, .25f, .45f);
    m.quad({c.x - 1.35f, 10.5f, c.z + 1.35f}, {c.x + 1.35f, 10.5f, c.z + 1.35f}, {c.x + 1.35f, 10.5f, c.z - 1.35f}, {c.x - 1.35f, 10.5f, c.z - 1.35f});
    const int k = nr ? 12 : 6, b = nr ? 11 : 2;
    const float y0 = 10.5f, y1 = 27.5f;
    for (int i = 0; i < b; i++) {  // the shaft, slimmer towards the top, in rings of two colours
      const float a = lerp(y0, y1, (float)i / b), d = lerp(y0, y1, (i + 1.f) / b), r0 = lerp(1.10f, .80f, (float)i / b), r1 = lerp(1.10f, .80f, (i + 1.f) / b), q = nr ? .3f : .7f;
      m.st = pale, m.cyl({c.x, a, c.z}, {c.x, d - q, c.z}, r0, r1, k, false);
      m.st = band, m.cyl({c.x, d - q, c.z}, {c.x, d, c.z}, r1 + .03f, r1 + .03f, k, false);
    }
    m.st = trim;
    if (nr) lathe({c.x, y1, c.z}, {{.82f, 0}, {1.12f, .35f}, {1.14f, .75f}, {.94f, .85f}, {.92f, 1.6f}, {1.07f, 1.75f}, {1.07f, 1.95f}, {.72f, 2.0f}}, k);
    else lathe({c.x, y1, c.z}, {{.85f, 0}, {1.12f, .8f}, {.75f, 2.1f}}, k);
    if (nr) m.st = S(0x161412, M_PLAIN, .95f), m.cyl({c.x, y1 + 1.9f, c.z}, {c.x, y1 + 1.96f, c.z}, .74f, .74f, k);
  }
  // the drum with its ring of windows, the dome, four little towers at its feet
  const int ds = nr ? 24 : 12;
  m.st = pale, lathe({0, 0, 0}, {{DR, H + .2f}, {DR, DY}}, ds);
  m.st = trim;
  if (nr) lathe({0, 0, 0}, {{DR, DY - .5f}, {DR + .12f, DY - .42f}, {DR + .45f, DY - .1f}, {DR + .45f, DY + .15f}, {DR - .1f, DY + .2f}}, ds); else lathe({0, 0, 0}, {{DR, DY - .5f}, {DR + .45f, DY + .15f}}, ds);
  for (int i = 0; i < 16; i++) {
    const float a = TAU * (i + .5f) / 16;
    Turned u(*this, {cosf(a) * DR * .99f, 0, sinf(a) * DR * .99f}, a - PI / 2);
    if (nr) m.st = trim, opening({0, H + .75f, .03f}, .95f, 1.6f, true, hole, .2f, .10f);
    else m.st = hole, m.quad({-.5f, H + .7f, .2f}, {.5f, H + .7f, .2f}, {.5f, H + 2.1f, .2f}, {-.5f, H + 2.1f, .2f});
  }
  std::vector<vec2> d = bowl(DR + .1f, 7.2f, nr ? 9 : 4, nr ? 1.0f : .9f);
  m.st = tin, lathe({0, DY + .15f, 0}, d, ds);
  if (nr) m.st = S(0x6b7672, M_METAL, .55f, 0, .3f), ribs({0, DY + .15f, 0}, d, 16, .34f, .10f);
  if (nr) {
    m.st = trim, lathe({0, DY + 7.3f, 0}, {{1.15f, 0}, {1.15f, .25f}, {.85f, .35f}, {.85f, 1.6f}, {1.1f, 1.75f}, {1.1f, 1.95f}}, 10);
    m.st = tin, lathe({0, DY + 9.25f, 0}, {{1.1f, 0}, {.8f, .5f}, {.3f, .95f}, {.06f, 1.3f}, {.05f, 2.2f}}, 10);
  } else m.st = trim, m.cyl({0, DY + 7.2f, 0}, {0, DY + 9.25f, 0}, 1.0f, 1.0f, 6, false), m.st = tin, m.cyl({0, DY + 9.25f, 0}, {0, DY + 10.8f, 0}, 1.1f, .05f, 6, false);
  for (float x : {-1.f, 1.f}) for (float z : {-1.f, 1.f}) {
    const vec3 c{x * (B - 1.15f), H + .2f, z * (B - 1.15f)};
    m.st = pale, m.cyl(c, c + vec3{0, 1.9f, 0}, .95f, .95f, nr ? 10 : 5, false);
    if (nr) m.st = trim, m.cyl(c + vec3{0, 1.75f, 0}, c + vec3{0, 2.0f, 0}, 1.1f, 1.15f, 10);
    m.st = tin;
    if (nr) lathe(c + vec3{0, 2.0f, 0}, {{1.0f, 0}, {.9f, .5f}, {.55f, 1.0f}, {.1f, 1.3f}, {.04f, 1.8f}}, 10); else lathe(c + vec3{0, 1.9f, 0}, {{1.05f, 0}, {.05f, 1.5f}}, 5);
  }
  const mat4 in = m.X;
  m.X = X;
  const float y = ground(cx, cz + AZ + 4);
  steps(cx - 4.2f, cx + 4.2f, cz + AZ, cz + AZ + 2.4f, y - .05f, F, 0, trim);
  m.st = pale;
  if (nr) for (float s_ : {-1.f, 1.f}) block({cx + s_ * 4.6f - .4f, y - 1.5f, cz + AZ - .1f}, {cx + s_ * 4.6f + .4f, F + .3f, cz + AZ + 2.5f});
  m.X = in;
  solid({cx - B, F - 3, cz - B}, {cx + B, F + H, cz + B}), solid({cx - AX_, F - 3, cz + B}, {cx + AX_, F + AH, cz + AZ - 1.5f}), solid({cx - 8, F - 3, cz + R0}, {cx + 8, F + 7, cz - B});
  for (float s_ : {-1.f, 1.f}) solidRound({cx + s_ * B, 0, cz}, 5.4f, F - 3, F + 6.4f), solid({std::min(cx + s_ * 2.3f, cx + s_ * AX_), F - 3, cz + AZ - 1.5f}, {std::max(cx + s_ * 2.3f, cx + s_ * AX_), F + AH, cz + AZ});
  solid({cx - 2.3f, F + 5, cz + AZ - 1.5f}, {cx + 2.3f, F + AH, cz + AZ});
}

// ---- 4: the wall in the east corner where the last of the Commune were shot in 1871 ----
void lachaise_wall() {
  const vec2 a{240.9f, -317}, b{244.6f, -296.6f}, u = norm(b - a), in{-u.y, u.x};  // along the wall; into the cemetery
  const float L = len(b - a), T = .32f, H = 3.3f;
  const vec2 c = (a + b) * .5f;
  const float y = ground(c.x, c.y), turn = atan2f(u.y, u.x);  // x runs along the wall
  Turned t(*this, {c.x, y, c.y}, turn);  // its z looks into the cemetery: in == (-u.y, u.x)
  Rng r(9);
  m.st = stone(0xa89c86, .28f, .012f);
  box({-L * .5f, -2, -T}, {L * .5f, H, T}, 4 | 8);
  m.st = carved(0xb5aa95, .01f);
  mould({{-L * .5f, T}, {L * .5f, T}}, {{0, H - .02f}, {.14f, H}, {.14f, H + .14f}, {-T, H + .34f}}, false), mould({{L * .5f, -T}, {-L * .5f, -T}}, {{0, H - .02f}, {.14f, H}, {.14f, H + .14f}, {-T, H + .34f}}, false);
  for (float x : {-L * .5f, L * .5f}) {
    m.st = stone(0xb0a58f, .4f, .01f), box({x - .45f, -2, -.5f}, {x + .45f, H + .5f, .5f}, 4);
    m.st = carved(0xbab09b, .01f), lachaise_taper({x, 0}, {.58f, .62f}, H + .5f, {.12f, .12f}, H + .85f);
  }
  m.st = carved(0xdcd8cd, .03f), box({-1.6f, 1.15f, T}, {1.6f, 2.35f, T + (nr ? .07f : .15f)}, 16);  // the plaque
  if (nr) m.st = S(0x4a4438, M_PLAIN, .7f), pantheon_words("AUX MORTS", 0, 1.86f, T + .085f, .26f, .235f), pantheon_words("DE LA COMMUNE", 0, 1.36f, T + .085f, .24f, .215f);
  if (nr) {
    m.st = carved(0xc4bba9, .02f);
    box({-1.75f, 1.0f, T}, {-1.6f, 2.5f, T + .11f}, 16), box({1.6f, 1.0f, T}, {1.75f, 2.5f, T + .11f}, 16), box({-1.6f, 2.35f, T}, {1.6f, 2.5f, T + .11f}, 16), box({-1.6f, 1.0f, T}, {1.6f, 1.15f, T + .11f}, 16);
    for (int i = 0; i < 44; i++) {  // ivy, thick towards the ends
      const float s_ = i & 1 ? 1.f : -1.f, x = s_ * (2.6f + (L * .5f - 3.2f) * sqrtf(r.f())), k = r.r(.35f, .8f), h = H - .1f - 2.2f * r.f() * r.f();
      m.st = S(0x35502a, M_LEAF, .9f, 0, .5f);
      m.crown({x, h, T + .10f}, {k, k * .8f, .16f}, rgb(i % 3 ? 0x35502a : 0x4a6330), 0);
    }
    m.st = S(0x4a3b2c, M_PLAIN, .95f), box({-4.2f, -.4f, T}, {4.2f, .16f, T + 1.1f}, 16 | 4);  // a bed of red flowers
    m.st = S(0xa9a092, M_STONE, .8f), box({-4.35f, -.4f, T + 1.1f}, {4.35f, .22f, T + 1.24f}, 4);
    for (int i = 0; i < 46; i++) { m.st = S(i % 4 ? 0xb8202a : 0xd84a3a, M_PLAIN, .8f); const float x = r.r(-4.0f, 4.0f), k = r.r(.05f, .08f); m.ball({x, .30f + r.r(0, .1f), T + r.r(.2f, .95f)}, {k, k, k}, 5, 3); }
    for (int i = 0; i < 18; i++) m.crown({r.r(-4.0f, 4.0f), .24f, T + r.r(.25f, .9f)}, {.22f, .14f, .2f}, rgb(0x4d6a30), r.r(0, 3));
  } else {
    m.st = S(0x35502a, M_PLAIN, .95f);
    for (float s_ : {-1.f, 1.f}) box({s_ * 6.6f - 2.8f, H - 1.6f, T}, {s_ * 6.6f + 2.8f, H + .1f, T + .2f}, 16);
  }
  solidTurned({c.x, 0, c.y}, L * .5f + .4f, T, turn, y - 2, y + H + .3f);
  const vec2 q = c + in * 2.6f;
  lamp({q.x, y + 2.6f, q.y}, vec3{1, .8f, .55f} * 3, 8);
}
void lachaise() {
  switch (part) {
    case 0: lachaise_gate(); break;
    case 1: lachaise_avenue(); break;
    case 2: lachaise_chapel(); break;
    case 3: lachaise_columbarium(); break;
    case 4: lachaise_wall(); break;
  }
}
