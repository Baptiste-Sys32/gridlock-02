// The Palais de Chaillot of 1937 on its hill: two square pavilions with the parvis between them, two curved wings ending in a block each, terraces and stairs down to the
// gardens, the water cannons of the great basin. Part 0 is the parvis with terraces and stairs, 1 and 2 the pavilions right and left, 3 and 4 the wings, 5 the fountains.
// The levels: A the parvis, B six steps lower, C the terrace over the gardens, D the lower terrace. Everything of the palace stands on a plinth up to BASE.
static constexpr float TR_A = 5.4f, TR_B = 4.4f, TR_C = 3.4f, TR_D = -2.0f, TR_BASE = 7.4f, TR_TOP = 24.6f, TR_HIGH = 27.4f;
static constexpr float TR_X = 74, TR_Z = 141, TR_R0 = 161, TR_R1 = 190, TR_T0 = -.0506f, TR_DT = .0341f;  // the wings: middle of their curve, inner and outer radius, first angle, angle of a bay
static constexpr int TR_N = 25;
static Finish trocadero_wall(float flood = .017f) { return stone(0xd6c8ac, .8f, flood); }
static Finish trocadero_trim(float flood = .018f) { return carved(0xdfd3ba, flood); }
static Finish trocadero_pane(bool lit) { return lit ? S(0x453d32, M_MONUMENT, .86f, .55f, 0) : S(0x2c3134, M_METAL, .16f, 0, .85f); }
static Finish trocadero_gold() { return S(0xd9a843, M_METAL, .36f, .02f, .45f); }  // gilded bronze in the open air
static Finish trocadero_water() { return S(0xdfeaf0, M_PLAIN, .30f, .012f); }
void trocadero_statue(vec3 p, float h, float turn, Pose pose) {  // from afar a post with a head will do
  if (nr) { figure(p, h, turn, pose); return; }
  m.cyl(p, p + vec3{0, h * .8f, 0}, h * .16f, h * .11f, 5, false), m.cyl(p + vec3{0, h * .78f, 0}, p + vec3{0, h, 0}, h * .08f, h * .03f, 4, false);
}
static Finish trocadero_step() { return S(0xcfc4ae, M_STONE, .82f, .004f, .9f); }
static Finish trocadero_floor(bool dark_ = false) { return S(dark_ ? 0xa89d8a : 0xcfc5b1, M_SIDEWALK, .7f); }
// A wall at z = 0 of the present frame, L wide about x = 0, with n tall windows between flat piers; `corner` stays blank at either end. It starts on the plinth.
void trocadero_face(float L, int n, float corner, float top, int seed, float deep = .9f, bool relief = false) {
  const Finish wall = trocadero_wall(), trim = trocadero_trim(), bar = S(0x5a5348, M_METAL, .5f, 0, .4f);
  const float h = L * .5f, P = (L - 2 * corner) / n, w = P * .60f, sill = TR_BASE + 1.0f, head = top - 4.4f, x0 = -h + corner, pw = P * .24f, out = .5f;
  Rng r(seed);
  m.st = wall;
  if (!nr) m.quad({-h, TR_BASE, 0}, {h, TR_BASE, 0}, {h, top, 0}, {-h, top, 0});
  else {
    m.quad({-h, TR_BASE, 0}, {h, TR_BASE, 0}, {h, sill, 0}, {-h, sill, 0}), m.quad({-h, head, 0}, {h, head, 0}, {h, top, 0}, {-h, top, 0});
    for (int i = 0; i <= n; i++) {
      const float a = i ? x0 + P * (i - .5f) + w * .5f : -h, b = i < n ? x0 + P * (i + .5f) - w * .5f : h;
      m.quad({a, sill, 0}, {b, sill, 0}, {b, head, 0}, {a, head, 0});
    }
  }
  for (int i = 0; i < n; i++) {
    const float c = x0 + P * (i + .5f), a = c - w * .5f, b = c + w * .5f, z = nr ? -deep : .16f;
    m.st = trocadero_pane(r.chance(.3f));
    m.quad({a, sill, z}, {b, sill, z}, {b, head, z}, {a, head, z});
    if (!nr) continue;
    m.st = wall;
    m.quad({a, sill, 0}, {a, sill, z}, {a, head, z}, {a, head, 0}), m.quad({b, sill, z}, {b, sill, 0}, {b, head, 0}, {b, head, z});
    m.quad({a, head, z}, {b, head, z}, {b, head, 0}, {a, head, 0}), m.quad({a, sill, 0}, {b, sill, 0}, {b, sill, z}, {a, sill, z});
    m.st = trim;
    const float mid = lerp(sill, head, .60f);
    box({a, mid, z}, {b, mid + 1.0f, z + .22f}, 1 | 2 | 16);                                          // the floor between the two storeys
    box({a - .12f, sill - .22f, 0}, {b + .12f, sill, .16f}, 16);
    m.st = bar;
    for (float t : {.33f, .67f}) { const float x = lerp(a, b, t); box({x - .07f, sill, z}, {x + .07f, head, z + .14f}, 16 | 4 | 8); }
    for (int j = 1; j < 7; j++) { const float y = j < 5 ? lerp(sill, mid, j / 5.f) : lerp(mid + 1, head, (j - 4) / 3.f); m.quad({a, y - .05f, z + .09f}, {b, y - .05f, z + .09f}, {b, y + .05f, z + .09f}, {a, y + .05f, z + .09f}); }
    m.st = trim;
    box({c - .75f, head + 1.5f, 0}, {c + .75f, head + 2.6f, .10f}, 16);
  }
  m.st = trim;
  for (int i = 0; i <= n; i++) {
    const float x = x0 + P * i;
    if (corner <= 0 && i == n) break;  // the next wall has it
    box({x - pw * .5f, TR_BASE, 0}, {x + pw * .5f, head + .7f, out}, 16 | 4);
    if (nr) box({x - pw * .62f, head + .1f, 0}, {x + pw * .62f, head + .7f, out + .14f}, 16), box({x - pw * .62f, TR_BASE, 0}, {x + pw * .62f, TR_BASE + .7f, out + .14f}, 16 | 4);
  }
  if (relief && corner > 3)  // carved figures on the blank ends
    for (float s_ : {-1.f, 1.f}) {
      const float c = s_ * (h - corner * .5f - .1f), q = corner * .34f;
      m.st = trim;
      box({c - q, 10.6f, 0}, {c + q, 18.4f, nr ? .14f : .3f}, 16);
      if (!nr) continue;
      const mat4 keep = m.X;
      for (int i = 0; i < 2; i++) {
        m.X = keep * mAt({c + (i - .5f) * q * .95f, 11.0f + i * .9f, .12f}, 0) * mStretch({1, 1, .5f});
        figure({0, 0, 0}, 5.4f, (i - .5f) * -.7f, i ? RAISE : STAND);
      }
      m.X = keep;
    }
}
// Golden letters in lines on the wall over the windows; too small to be read
void trocadero_words(float L, float y, int lines, int seed) {
  if (!nr) return;
  m.st = gold(.012f);
  Rng r(seed);
  for (int j = 0; j < lines; j++) {
    const float yy = y - j * .72f, e = L * (.5f - (j % 2) * .04f);
    for (float x = -e; x < e; x += .52f) {
      if (r.chance(.16f)) continue;
      const int k_ = r.i(4);
      auto bar = [&](float a, float b, float c, float d) { m.quad({x + a, yy + b, .05f}, {x + c, yy + b, .05f}, {x + c, yy + d, .05f}, {x + a, yy + d, .05f}); };
      bar(0, 0, .07f, .44f);
      if (k_ != 3) bar(.26f, k_ == 1 ? .2f : 0, .33f, .44f);
      if (k_ != 2) bar(.07f, .37f, .26f, .44f);
      if (k_ == 0 || k_ == 3) bar(.07f, 0, .26f, .07f);
    }
  }
}
// The mouldings round a building or along a wall: plinth, cornice, the wall over it
void trocadero_bands(const std::vector<vec2> &p, float low, float top, bool ring) {
  m.st = trocadero_wall(.012f), mould(p, {{.42f, low}, {.42f, TR_BASE - .3f}, {0, TR_BASE}}, ring);
  m.st = trocadero_trim();
  if (nr) mould(p, {{0, top - 2.0f}, {.25f, top - 1.9f}, {.25f, top - 1.6f}, {.75f, top - 1.35f}, {.8f, top - .95f}, {.1f, top - .85f}, {.1f, top - .12f}, {.2f, top - .1f}, {.2f, top}, {0, top + .02f}}, ring);
  else mould(p, {{0, top - 1.9f}, {.8f, top - 1.3f}, {.8f, top - .9f}, {0, top}}, ring);
}
void trocadero_low(float x, float y, bool lit) {  // a window of the lower storey, in the plinth
  const float h = TR_BASE - 1.2f - y;
  if (nr) m.st = trocadero_trim(), opening({x, y, .42f}, 2.2f, h, false, trocadero_pane(lit), .22f, .12f), m.st = S(0x5a5348, M_METAL, .5f, 0, .4f), box({x - .05f, y, .46f}, {x + .05f, y + h, .52f}, 16 | 4);
  else m.st = trocadero_pane(lit), m.quad({x - 1.1f, y, .58f}, {x + 1.1f, y, .58f}, {x + 1.1f, y + h, .58f}, {x - 1.1f, y + h, .58f});
}
// A square building. e = 0 the face towards the tower, 1 that towards -x, 2 that towards the street, 3 that towards +x; the bits of `closed` leave one out.
void trocadero_block(vec2 a, vec2 b, float low, float top, int nx, int nz, float corner, int seed, int closed, float lower = 99) {
  const std::vector<vec2> ring = Site::box(a.x, a.y, b.x, b.y);
  trocadero_bands(ring, low, top, true);
  const vec2 c = (a + b) * .5f;
  for (int e = 0; e < 4; e++) {
    if (closed >> e & 1) continue;
    Turned t(*this, {e == 1 ? a.x : e == 3 ? b.x : c.x, 0, e == 0 ? b.y : e == 2 ? a.y : c.y}, e * PI / 2);
    trocadero_face(e & 1 ? b.y - a.y : b.x - a.x, e & 1 ? nz : nx, corner, top - .9f, seed + e, 1.2f, !(e & 1));
    const int n = e & 1 ? nz : nx;
    const float P = ((e & 1 ? b.y - a.y : b.x - a.x) - 2 * corner) / n;
    if (lower < 90) for (int i = 0; i < n; i++) trocadero_low((i - (n - 1) * .5f) * P, lower, (i * 5 + e) % 4 == 0);
  }
  m.st = stone(0xa9a08f, 1.2f, 0), m.quad({a.x, top, b.y}, {b.x, top, b.y}, {b.x, top, a.y}, {a.x, top, a.y});
}
// Doors in the plinth, each in a portal of its own that stands 60 cm out from the wall at z = 0 of the present frame: n of them P apart, their sill at y
void trocadero_doors(int n, float P, float y) {
  for (int i = 0; i < n; i++) {
    const float x = (i - (n - 1) * .5f) * P, h = 3.1f, w = 2.3f;
    m.st = trocadero_wall(.012f), box({x - 1.85f, y - 2, 0}, {x + 1.85f, y + h + .5f, .72f}, 16 | 4);
    if (!nr) { m.st = dark(), m.quad({x - w * .5f, y, .87f}, {x + w * .5f, y, .87f}, {x + w * .5f, y + h, .87f}, {x - w * .5f, y + h, .87f}); continue; }
    m.st = trocadero_trim(), box({x - 2.0f, y + h + .45f, 0}, {x + 2.0f, y + h + .72f, .92f}, 16);
    opening({x, y, .72f}, w, h, false, S(0x3a3228, M_METAL, .35f, 0, .6f), .22f, .10f);
    m.st = S(0x8a7442, M_METAL, .4f, 0, .7f);
    for (float q : {-.06f, -1.1f, .98f}) box({x + q, y, .74f}, {x + q + .12f, y + h, .81f}, 16 | 4);
    for (float q : {.55f, .8f}) box({x - 1.1f, y + h * q, .74f}, {x + 1.1f, y + h * q + .1f, .81f}, 16);
  }
}
// A flat part of a terrace, top at y, with its solid; hidden: the sides that do not show (bits as for box())
void trocadero_deck(float x0, float z0, float x1, float z1, float y, float low, int hidden) {
  m.st = trocadero_wall(.012f), m.bbox({x0, low, z0}, {x1, y, z1}, hidden | 4 | 8);
  m.st = trocadero_floor(), m.quad({x0, y, z1}, {x1, y, z1}, {x1, y, z0}, {x0, y, z0});
  solid({x0, low, z0}, {x1, y, z1});
}
// The parapet along a terrace: from a to b, h high, plain slabs with a coping
void trocadero_parapet(vec3 a, vec3 b, float h = 1.0f) {
  const vec3 d = b - a, u = norm(flat(d));
  const float L = len(flat(d));
  Turned t(*this, a, atan2f(u.z, u.x));
  m.st = trocadero_wall(.014f), box({0, 0, -.24f}, {L, h - .16f, .24f}, 8);
  m.st = trocadero_trim(.014f), box({-.06f, h - .16f, -.32f}, {L + .06f, h, .32f});
  solidTurned((a + b) * .5f, L * .5f, .26f, atan2f(u.z, u.x), a.y - .5f, a.y + h, SF_CONCRETE, true);
}
// The sloping wall beside a flight of stairs, from (x, y0, z0) up there to (x, y1, z1) down here
void trocadero_cheek(float x, float z0, float y0, float z1, float y1, float w = .5f, float h = .75f) {
  const float a = x - w * .5f, b = x + w * .5f, low = y1 - 1.5f;
  m.st = trocadero_wall(.012f);
  m.quad({a, low, z0}, {a, low, z1}, {a, y1 + h, z1}, {a, y0 + h, z0}), m.quad({b, low, z1}, {b, low, z0}, {b, y0 + h, z0}, {b, y1 + h, z1}), m.quad({a, low, z1}, {b, low, z1}, {b, y1 + h, z1}, {a, y1 + h, z1});
  m.quad({b, low, z0}, {a, low, z0}, {a, y0 + h, z0}, {b, y0 + h, z0});
  m.st = trocadero_trim(.014f), m.quad({a - .06f, y1 + h + .02f, z1 + .06f}, {b + .06f, y1 + h + .02f, z1 + .06f}, {b + .06f, y0 + h + .02f, z0}, {a - .06f, y0 + h + .02f, z0});
  const int n = std::max(1, (int)roundf(fabsf(z1 - z0) / 2));
  for (int i = 0; i < n; i++) { const float t0 = (float)i / n, t1 = (i + 1.f) / n; solid({a, low, std::min(lerp(z0, z1, t0), lerp(z0, z1, t1))}, {b, lerp(y0, y1, (t0 + t1) * .5f) + h, std::max(lerp(z0, z1, t0), lerp(z0, z1, t1))}, SF_CONCRETE, true); }
}
void trocadero_ledge(vec3 lo, vec3 hi) {  // a low block of marble along the parvis: a bench for most, something better on a board
  m.st = trocadero_trim(.006f), box(lo, hi, 4), solid(lo - vec3{0, .3f, 0}, hi, SF_CONCRETE, true);
  if (!nr) return;
  const bool z = hi.z - lo.z > hi.x - lo.x;
  for (int e = 0; e < 2; e++) {
    const vec3 a = z ? vec3{e ? hi.x : lo.x, hi.y, lo.z} : vec3{lo.x, hi.y, e ? hi.z : lo.z}, b = z ? vec3{a.x, hi.y, hi.z} : vec3{hi.x, hi.y, a.z};
    k.rail({at(a), at(b)}, SF_CONCRETE, "Trocadero Ledge");
  }
}
void trocadero_parvis() {
  const Finish wall = trocadero_wall(.014f), trim = trocadero_trim(.016f);
  // ---- the levels ----
  trocadero_deck(-28, -76, 28, -18.4f, TR_A, 1.0f, 1 | 2 | 16 | 32);
  steps(-28, 28, -79.6f, -76, 3.6f, TR_A, 3, trocadero_step());
  steps(-28, 28, -18.4f, -15.9f, TR_B, TR_A, 0, trocadero_step());
  trocadero_deck(-28, -15.9f, 28, -6, TR_B, -2, 1 | 2 | 16 | 32);
  steps(-28, 28, -6, -3.5f, TR_C, TR_B, 0, trocadero_step());
  trocadero_deck(-66, -6, -28, 13, TR_C, -4, 2 | 16 | 32), trocadero_deck(28, -6, 66, 13, TR_C, -4, 1 | 16 | 32), trocadero_deck(-28, -3.5f, 28, 13, TR_C, -4, 63 & ~8);
  trocadero_deck(-42, 13, 42, 28, TR_C, -5, 16 | 32);
  trocadero_deck(-56, 28, 56, 44, TR_D, -8.6f, 16 | 32);
  if (nr) {  // darker bands in the paving
    m.st = trocadero_floor(true);
    auto band = [&](float x0, float z0, float x1, float z1, float y) { m.quad({x0, y + .02f, z1}, {x1, y + .02f, z1}, {x1, y + .02f, z0}, {x0, y + .02f, z0}); };
    for (int i = 0; i < 8; i++) band(-19, -73 + i * 7.6f, 19, -72.3f + i * 7.6f, TR_A);
    for (float x : {-19.7f, 19.f}) band(x, -76, x + .7f, -18.4f, TR_A);
    for (int i = -3; i <= 3; i++) band(i * 13 - .35f, -3.5f, i * 13 + .35f, 27, TR_C);
    band(-65, 4.4f, 65, 5.1f, TR_C);
    for (int i = -4; i <= 4; i++) band(i * 12 - .35f, 28, i * 12 + .35f, 43, TR_D);
  }
  // ---- the walls under the terraces, with the tall doors of the theatre between piers ----
  for (int tier = 0; tier < 2; tier++) {
    const float z = tier ? 44 : 28, hw = tier ? 56 : 42, y0 = tier ? -8.6f : -5, y1 = tier ? TR_D : TR_C, w = 2.6f, P = tier ? 4.6f : 6.0f, sill = tier ? -7.4f : TR_D + .05f, head = y1 - 1.3f;
    const int n = tier ? 9 : 13;
    Rng r(40 + tier);
    m.st = wall;
    const float e = n * P * .5f;
    if (!nr) m.quad({-hw, y0, z}, {hw, y0, z}, {hw, y1, z}, {-hw, y1, z});
    else {
      m.quad({-hw, y0, z}, {-e, y0, z}, {-e, y1, z}, {-hw, y1, z}), m.quad({e, y0, z}, {hw, y0, z}, {hw, y1, z}, {e, y1, z});
      m.quad({-e, head, z}, {e, head, z}, {e, y1, z}, {-e, y1, z}), m.quad({-e, y0, z}, {e, y0, z}, {e, sill, z}, {-e, sill, z});
    }
    for (int i = 0; i < n; i++) {
      const float c = (i - (n - 1) * .5f) * P, a = c - w * .5f, b = c + w * .5f, d = nr ? z - .8f : z + .16f;
      if (nr) {
        m.st = wall, m.quad({c - P * .5f, sill, z}, {a, sill, z}, {a, head, z}, {c - P * .5f, head, z}), m.quad({b, sill, z}, {c + P * .5f, sill, z}, {c + P * .5f, head, z}, {b, head, z});
        m.quad({a, sill, z}, {a, sill, d}, {a, head, d}, {a, head, z}), m.quad({b, sill, d}, {b, sill, z}, {b, head, z}, {b, head, d}), m.quad({a, head, d}, {b, head, d}, {b, head, z}, {a, head, z});
        m.st = S(0x5a5348, M_METAL, .5f, 0, .4f), box({c - .06f, sill, d}, {c + .06f, head, d + .12f}, 16 | 4 | 8), box({a, sill + 2.3f, d}, {b, sill + 2.42f, d + .12f}, 16 | 1 | 2);
      }
      m.st = trocadero_pane(r.chance(.75f)), m.quad({a, sill, d}, {b, sill, d}, {b, head, d}, {a, head, d});
      m.st = trim, box({c - P * .5f - .45f, sill, z}, {c - P * .5f + .45f, head + .3f, z + .3f}, 16 | 4);
      if (i == n - 1) box({c + P * .5f - .45f, sill, z}, {c + P * .5f + .45f, head + .3f, z + .3f}, 16 | 4);
    }
    m.st = trim, box({-hw - .3f, y1 - .55f, z - .1f}, {hw + .3f, y1 - .05f, z + .35f}, 16);
  }
  // ---- stairs: at the ends of the terrace, down its sides, and from the lower terrace into the gardens ----
  for (float s_ : {-1.f, 1.f}) {
    auto X = [&](float a, float b) { return vec2{std::min(s_ * a, s_ * b), std::max(s_ * a, s_ * b)}; };
    const vec2 e = X(66, 73), f = X(42.5f, 55.5f), g_ = X(25, 38);
    steps(e.x, e.y, -2, 8, std::min(ground(s_ * 73, -2), ground(s_ * 73, 8)) - .1f, TR_C, s_ > 0 ? 2 : 1, trocadero_step());
    steps(f.x, f.y, 13, 28, TR_D, TR_C, 0, trocadero_step());
    const float zl = 60.5f, yl = std::min(ground(s_ * 25, zl), ground(s_ * 38, zl));
    steps(g_.x, g_.y, 44, zl, yl, TR_D, 0, trocadero_step());
    trocadero_cheek(s_ * 55.75f, 13, TR_C, 28, TR_D);
    for (float x : {24.75f, 38.25f}) trocadero_cheek(s_ * x, 44, TR_D, zl, yl);
    m.st = wall, m.quad({s_ > 0 ? 42.f : -42.f, -5, s_ > 0 ? 28.f : 13.f}, {s_ > 0 ? 42.f : -42.f, -5, s_ > 0 ? 13.f : 28.f}, {s_ > 0 ? 42.f : -42.f, TR_C, s_ > 0 ? 13.f : 28.f}, {s_ > 0 ? 42.f : -42.f, TR_C, s_ > 0 ? 28.f : 13.f});
    // parapets
    auto P = [&](float x0, float z0, float x1, float z1, float y) { trocadero_parapet({s_ * x0, y, z0}, {s_ * x1, y, z1}); };
    P(42, 13, 42, 27.7f, TR_C), P(55.75f, 12.75f, 65.75f, 12.75f, TR_C), P(65.75f, 8.3f, 65.75f, 12.5f, TR_C), P(65.75f, -5.5f, 65.75f, -2.3f, TR_C);
    P(55.75f, 28, 55.75f, 43.5f, TR_D), P(38.3f, 43.75f, 55.75f, 43.75f, TR_D);
    // Apollo and Hercules, dark bronze on tall blocks before the lower terrace
    const float px = s_ * 47, pz = 47.6f, py = ground(px, pz);
    m.st = trocadero_trim(.016f), box({px - 2.1f, py - 1, pz - 1.7f}, {px + 2.1f, TR_D + .6f, pz + 1.7f}, 4 | 8), box({px - 2.4f, TR_D + .6f, pz - 2.0f}, {px + 2.4f, TR_D + 1.0f, pz + 2.0f});
    solid({px - 2.4f, py - 1, pz - 2.0f}, {px + 2.4f, TR_D + 6, pz + 2.0f});
    m.st = bronze(0x46564a);
    trocadero_statue({px, TR_D + 1.0f, pz}, 6.0f, s_ * -.3f, RAISE);
    if (nr) figure({px + s_ * 1.2f, TR_D + 1.0f, pz + .5f}, 3.0f, s_ * -.8f, SEATED), m.cyl({px - 1.1f, TR_D + 1.0f, pz - .3f}, {px - .5f, TR_D + 3.4f, pz + .1f}, .7f, .5f, 9);
  }
  trocadero_parapet({-41.75f, TR_C, 27.75f}, {41.75f, TR_C, 27.75f}), trocadero_parapet({-24.8f, TR_D, 43.75f}, {24.8f, TR_D, 43.75f});
  // ---- the parvis: gilded statues on low blocks, ledges of marble between them ----
  static const float Z[4] = {-64, -51, -38, -25};
  for (float s_ : {-1.f, 1.f})
    for (int i = 0; i < 4; i++) {
      const float x = s_ * 21.2f, z = Z[i];
      m.st = trim, box({x - .9f, TR_A, z - .9f}, {x + .9f, TR_A + .3f, z + .9f}, 4), box({x - .62f, TR_A + .3f, z - .62f}, {x + .62f, TR_A + 1.5f, z + .62f}, 4), solid({x - .8f, TR_A, z - .8f}, {x + .8f, TR_A + 4.2f, z + .8f});
      m.st = trocadero_gold();
      trocadero_statue({x, TR_A + 1.5f, z}, 2.7f, -s_ * PI / 2, (i + (s_ > 0)) % 3 == 1 ? RAISE : STAND);
      if (nr) m.cyl({x + .3f, TR_A + 1.5f, z + .28f}, {x + .22f, TR_A + 2.6f, z + .2f}, .22f, .14f, 7);
      if (i < 3 && nr) trocadero_ledge({x - .55f, TR_A, z + 2.6f}, {x + .55f, TR_A + .46f, z + 10.4f});
    }
  if (!nr) return;
  for (float s_ : {-1.f, 1.f}) trocadero_ledge({s_ * 14 - 5, TR_C, 19.4f}, {s_ * 14 + 5, TR_C + .46f, 20.6f});
  lamp({0, TR_A + 7, -44}, vec3{1, .78f, .5f} * 9, 34);
  for (float s_ : {-1.f, 1.f}) lamp({s_ * 34, TR_C + 6, 6}, vec3{1, .78f, .5f} * 8, 30);
}
void trocadero_pavilion(float s_) {
  const float a = s_ > 0 ? 28.f : -66.f, b = a + 38, z0 = -72, z1 = -6;
  trocadero_block({a, z0}, {b, z1}, -2, TR_HIGH, 5, 9, 6.2f, s_ > 0 ? 60 : 70, 0);
  // the storey set back over the cornice
  m.st = trocadero_wall(), m.bbox({a + 4, TR_HIGH, z0 + 4}, {b - 4, TR_HIGH + 1.9f, z1 - 4}, 4 | 8);
  m.st = trocadero_trim(), mould(Site::box(a + 4, z0 + 4, b - 4, z1 - 4), {{0, TR_HIGH + 1.5f}, {.35f, TR_HIGH + 1.6f}, {.35f, TR_HIGH + 2.0f}, {0, TR_HIGH + 2.02f}});
  m.st = stone(0xa9a08f, 1.2f, 0), m.quad({a + 4, TR_HIGH + 2, z1 - 4}, {b - 4, TR_HIGH + 2, z1 - 4}, {b - 4, TR_HIGH + 2, z0 + 4}, {a + 4, TR_HIGH + 2, z0 + 4});
  solid({a - .4f, -2, z0 - .4f}, {b + .4f, TR_HIGH, z1 + .4f});
  const vec2 c{(a + b) * .5f, (z0 + z1) * .5f};
  { Turned t(*this, {c.x, 0, z1}); trocadero_doors(3, 5.1f, TR_C + .15f), trocadero_words(22, TR_HIGH - 3.0f, 3, 5); }
  { Turned t(*this, {s_ > 0 ? a : b, 0, c.y}, s_ > 0 ? PI / 2 : -PI / 2); trocadero_doors(5, 6.0f, TR_A + .03f); }
  const float gl = ground(a, z0 - 2), gr = ground(b, z0 - 2), sill = std::max(gl, gr) + .3f;  // the doors to the street, up a few steps
  { Turned t(*this, {c.x, 0, z0}, PI); trocadero_doors(3, 5.1f, sill), trocadero_words(22, TR_HIGH - 3.0f, 3, 9); }
  steps(c.x - 9, c.x + 9, z0 - 4.6f, z0 - .4f, std::min(gl, gr) - .3f, sill, 3, trocadero_step());
  if (nr) lamp({c.x, 11, z1 + 7}, vec3{1, .78f, .48f} * 9, 26);
}
void trocadero_wing(float s_) {
  auto P = [&](float r, float t) { return vec2{s_ * (TR_X + r * sinf(t)), TR_Z - r * cosf(t)}; };
  auto T = [&](int i) { return TR_T0 + TR_DT * i; };
  std::vector<vec2> in, out;
  for (int i = 0; i <= TR_N; i++) in.push_back(P(TR_R0, T(i))), out.push_back(P(TR_R1, T(i)));
  float low = 9;
  for (int i = 0; i <= TR_N; i += 3) low = std::min(low, std::min(ground(in[i].x, in[i].y), ground(out[i].x, out[i].y)));
  low -= 1.6f;
  std::vector<vec2> f = in, q = out;  // from left to right for somebody who looks at them
  if (s_ < 0) std::reverse(f.begin(), f.end());
  else std::reverse(q.begin(), q.end());
  trocadero_bands(f, low, TR_TOP, false), trocadero_bands(q, low, TR_TOP, false);
  for (int e = 0; e < 2; e++) {
    const std::vector<vec2> &p = e ? q : f;
    for (int i = 0; i < TR_N; i++) {
      const vec2 a = p[i], b = p[i + 1], c = (a + b) * .5f, d = b - a;
      if (!e && fabsf(c.x) > 180) continue;  // inside the block at the end
      Turned t(*this, {c.x, 0, c.y}, atan2f(d.y, d.x));
      trocadero_face(len(d), 1, 0, TR_TOP - .9f, 100 + e * 40 + i + (s_ > 0 ? 200 : 0));
      const vec2 n = norm(vec2{-d.y, d.x});
      const float g_ = ground(c.x + n.x * 1.5f, c.y + n.y * 1.5f);  // windows of the lower storey, as far as they are clear of the ground
      if (g_ < 3.6f) trocadero_low(0, g_ < 2.1f ? 3.3f : 4.9f, (i * 7 + e) % 5 == 0);
    }
  }
  m.st = stone(0xa9a08f, 1.2f, 0);
  for (int i = 0; i < TR_N; i++) {
    const vec2 a = in[i], b = in[i + 1], c = out[i + 1], d = out[i];
    if (s_ > 0) m.quad({a.x, TR_TOP, a.y}, {b.x, TR_TOP, b.y}, {c.x, TR_TOP, c.y}, {d.x, TR_TOP, d.y});
    else m.quad({b.x, TR_TOP, b.y}, {a.x, TR_TOP, a.y}, {d.x, TR_TOP, d.y}, {c.x, TR_TOP, c.y});
    if (i % 2 == 0) {
      const float t = T(i + 1), r = (TR_R0 + TR_R1) * .5f;
      const vec2 o = P(r, t);
      solidTurned({o.x, 0, o.y}, TR_R1 * TR_DT + .1f, (TR_R1 - TR_R0) * .5f + .4f, s_ * t, low, TR_TOP);
    }
  }
  // the block at the end of the wing, with its doors to the garden
  const float a = s_ > 0 ? 178.f : -212.f, b = a + 34, g0 = std::min(ground(a, 58), ground(b, 58)), g1 = std::max(ground(a, 60), ground(b, 60)), sill = std::max(g1 + .5f, -2.6f);
  trocadero_block({a, 8}, {b, 58}, std::min(low, g0 - 1.6f), TR_TOP + 1.4f, 5, 7, 5.6f, s_ > 0 ? 80 : 90, 4, s_ > 0 ? 3.0f : 4.4f);
  solid({a - .4f, g0 - 1.6f, 7.6f}, {b + .4f, TR_TOP, 58.4f});
  { Turned t(*this, {(a + b) * .5f, 0, 58}); trocadero_doors(3, 4.6f, sill); }
  steps((a + b) * .5f - 8, (a + b) * .5f + 8, 58.4f, 59.4f + (sill - g0) * 2.0f, g0 - .2f, sill, 0, trocadero_step());
}
// A gilded animal L long, standing at p and looking along +x turned by `turn`; horns: a bull, else a horse
void trocadero_beast(vec3 p, float L, float turn, bool horns) {
  Turned t(*this, p, turn);
  auto limb = [&](vec3 a, vec3 b, float r0, float r1) { m.cyl(a * L, b * L, r0 * L, r1 * L, 7, false); };
  const float h = horns ? .40f : .48f;
  m.ball(vec3{0, h, 0} * L, vec3{.36f, horns ? .17f : .145f, .13f} * L, 12, 8);
  for (float x : {-.24f, .22f}) for (float z : {-.08f, .08f}) limb({x, h, z}, {x + (z > 0 ? .05f : -.03f), h * .45f, z}, .055f, .032f), limb({x + (z > 0 ? .05f : -.03f), h * .45f, z}, {x, 0, z}, .032f, .03f);
  const vec3 nk = horns ? vec3{.44f, h + .10f, 0} : vec3{.46f, h + .28f, 0};
  limb({.24f, h + .03f, 0}, nk, .13f, .075f), limb(nk, nk + vec3{.17f, horns ? -.10f : -.08f, 0}, .078f, .042f);
  if (horns) for (float z : {-1.f, 1.f}) limb(nk + vec3{.03f, .06f, z * .04f}, nk + vec3{.05f, .11f, z * .15f}, .02f, .014f), limb(nk + vec3{.05f, .11f, z * .15f}, nk + vec3{.10f, .19f, z * .15f}, .014f, .004f);
  else for (float z : {-1.f, 1.f}) limb(nk + vec3{0, .05f, z * .03f}, nk + vec3{0, .13f, z * .04f}, .02f, .004f);
  limb({-.34f, h + .05f, 0}, {-.44f, h * .5f, 0}, .03f, .015f);
}
// The great basin below is part of the map; here are its rim of stone, the bank of water cannons at its head, what they throw, and the statues beside it
void trocadero_fountain() {
  const float y = ground(0, 100), cx = -.6f;
  const Finish rim = trocadero_trim(.010f);
  auto wall = [&](float x0, float z0, float x1, float z1) {  // a low wall along the water
    const vec3 lo{std::min(x0, x1) - .28f, y - .8f, std::min(z0, z1) - .28f}, hi{std::max(x0, x1) + .28f, y + .42f, std::max(z0, z1) + .28f};
    m.st = rim, box(lo, hi, 4), solid(lo, hi, SF_CONCRETE, true);
  };
  for (float s_ : {-1.f, 1.f}) {
    wall(cx + s_ * 12.8f, 109.6f, cx + s_ * 12.8f, 198), wall(cx + s_ * 13.4f, 109.6f, cx + s_ * 29.8f, 109.6f), wall(cx + s_ * 29.8f, 99.4f, cx + s_ * 29.8f, 109), wall(cx + s_ * 15.4f, 99.4f, cx + s_ * 29.2f, 99.4f);
    // the jets along the sides of the water
    m.st = trocadero_water();
    for (int i = 0; i < 14; i++) {
      const float z = 116 + i * 5.8f, h = 3.4f + .5f * sinf(i * 1.7f);
      const vec3 o{cx + s_ * 9.6f, y, z};
      if (!nr) { m.cyl(o, o + vec3{0, h, 0}, .15f, .05f, 3, false); continue; }
      m.cyl(o, o + vec3{0, h, 0}, .065f, .03f, 5, false), m.ball(o + vec3{0, .03f, 0}, {.5f, .05f, .5f}, 9, 3);
      for (int j = 0; j < 5; j++) {  // it falls back in strands close to it
        const float a = TAU * (j + i * .3f) / 5, r_ = .22f + .05f * ((j * 2 + i) % 3), q[4] = {0, .45f, .8f, 1}, v[4] = {1, .93f, .55f, 0};
        const vec3 e{cosf(a) * r_, 0, sinf(a) * r_};
        for (int l = 0; l < 3; l++) m.cyl(o + e * q[l] + vec3{0, h * v[l], 0}, o + e * q[l + 1] + vec3{0, h * v[l + 1], 0}, .012f + l * .005f, .017f + l * .005f, 3, false);
      }
    }
    // the animals in gilded bronze by the two small basins, a man and a woman of stone higher up
    const float ax = cx + s_ * 17.9f, az = 87, ay = ground(ax, az);
    m.st = rim, box({ax - 2.3f, ay - .8f, az - 1.2f}, {ax + 2.3f, ay + 1.3f, az + 1.2f}, 4), solid({ax - 2.3f, ay - .8f, az - 1.2f}, {ax + 2.3f, ay + 4, az + 1.2f});
    m.st = trocadero_gold(), trocadero_beast({ax, ay + 1.3f, az}, 3.4f, s_ > 0 ? PI : 0, s_ > 0);
    if (nr) trocadero_beast({ax - s_ * .5f, ay + 1.3f, az + .75f}, 1.7f, s_ > 0 ? PI : 0, false);
    const float hx = s_ * 31, hz = 71, hy = ground(hx, hz);
    m.st = rim, box({hx - 1.3f, hy - 1, hz - 1.3f}, {hx + 1.3f, hy + 1.5f, hz + 1.3f}, 4), solid({hx - 1.3f, hy - 1, hz - 1.3f}, {hx + 1.3f, hy + 5.6f, hz + 1.3f});
    m.st = trocadero_trim(.016f), trocadero_statue({hx, hy + 1.5f, hz}, 4.3f, s_ * -.25f, s_ > 0 ? RAISE : STAND);
  }
  // twenty cannons in two banks, aimed at the Seine
  for (int i = 0; i < 20; i++) {
    const float x = cx + (i - 9.5f) * 1.0f, z = i % 2 ? 105.2f : 103.6f, up = .72f - (i % 2) * .08f;
    const vec3 d{0, sinf(up), cosf(up)}, a{x, y + .5f, z}, b = a + d * 1.7f;
    if (nr) m.st = bronze(0x4a5a50), m.cyl({x, y - .6f, z}, {x, y + .6f, z}, .22f, .2f, 7), m.cyl(a, b, .17f, .11f, 8, false);
    if (!nr && i % 2) continue;
    m.st = trocadero_water();
    const int n = nr ? 12 : 6;
    for (int q = 0; q < (nr ? 3 : 1); q++) {  // near by, each jet frays into three strands
      const float R = 44 + 3 * sinf(i * 2.1f) - q * 2.4f, H = R * tanf(up) * .25f, w0 = nr ? .035f : .09f, w1 = nr ? .03f : .08f;
      vec3 u = b;
      for (int j = 1; j <= n; j++) {
        const float t = (float)j / n;
        const vec3 w{x + (nr ? (q - 1) * .24f * t : 0), lerp(b.y, y, t) + 4 * H * t * (1 - t), b.z + R * t};
        m.cyl(u, w, w0 + w1 * (t - 1.f / n), w0 + w1 * t, 3, false), u = w;
      }
      if (nr) m.ball({u.x, y + .03f, u.z}, {.35f, .05f, .8f}, 7, 3);
    }
  }
  if (nr) m.st = rim, box({cx - 11, y - .8f, 101.9f}, {cx + 11, y + .30f, 102.6f}, 4);
  lamp({cx, y + 3, 130}, vec3{.85f, .92f, 1} * 10, 34);
}
void trocadero() {
  if (part == 0) trocadero_parvis();
  else if (part < 3) trocadero_pavilion(part == 1 ? 1.f : -1.f);
  else if (part < 5) trocadero_wing(part == 3 ? 1.f : -1.f);
  else trocadero_fountain();
}
