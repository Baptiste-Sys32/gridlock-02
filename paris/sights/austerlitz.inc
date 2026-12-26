// The Gare d'Austerlitz of Pierre-Louis Renaud, 1869: a hall of iron and glass 51 m wide, 280 m long and 28 m high, closed at both ends with glass; on its left the building for departures,
// which looks over its court to the Seine, on its right the one for arrivals, each with a tall pavilion in the middle through which line 5 of the metro will run; and in front, on Place Valhubert,
// a building with a clock and three open arches, behind which lies a court. Part 0: the front and the court; part 1: the first half of the hall and the buildings along it; part 2: the rest of the hall.
static constexpr float AU_B = -3, AU_W = 25.6f, AU_E = 14.5f, AU_R = 13.5f, AU_H = 12.4f, AU_P = 13.4f, AU_M = -60.7f;  // foot of the walls; the hall: half its width, eaves, rise of its roof; cornice of the ranges, of the pavilions; where the metro crosses
static Finish austerlitz_wall(float flood = .017f) { return stone(0xcfc5b0, .48f, flood); }
static Finish austerlitz_trim(float flood = .019f) { return carved(0xdcd3c0, flood); }
static Finish austerlitz_iron() { return S(0x7f8d8c, M_METAL, .6f, 0, .4f); }
static Finish austerlitz_zinc() { return zinc(0x9aa2a7); }
// One face of two storeys from x0 to x1 at depth z: n round arches below, n windows with round heads above, H the top of its cornice (drawn by austerlitz_band). low: with the ground floor. plain: for the sides to the courts, with less on it.
void austerlitz_face(float x0, float x1, int n, float z, float H, int seed, bool low = true, bool plain = false) {
  const float P = (x1 - x0) / n, w = std::min(3.0f, P * .66f), v = std::min(1.9f, P * .46f);
  const Finish wall = austerlitz_wall(), trim = austerlitz_trim();
  if (low) m.st = wall, saintlazare_row(x0, x1, AU_B, 6.3f, z, n, w, AU_B, 3.7f, true, .6f, seed, .6f, w > 2.4f ? 2 : 1);
  m.st = wall, saintlazare_row(x0, x1, 6.3f, H - 1.3f, z, n, v, 7.6f, 10.0f, true, .4f, seed + 1, .45f, 1);
  m.st = trim, box({x0, H - 1.3f, z - .4f}, {x1, H, z}, 16 | 4 | 8);
  if (!nr) return;
  for (int i = 0; i < n; i++) {
    const float c = x0 + P * (i + .5f), r = w * .5f, q = v * .5f;
    if (low) garenord_ring(c, 3.7f, r, r + .36f, z, z + .14f, 8);
    if (plain) { box({c - q - .3f, 7.36f, z}, {c + q + .3f, 7.6f, z + .2f}, 16); continue; }
    if (low) box({c - .22f, 3.7f + r - .05f, z}, {c + .22f, 6.1f, z + .3f}, 16);
    garenord_ring(c, 10.0f, q, q + .26f, z, z + .12f, 6);
    for (float o : {-1.f, 1.f}) box({c + o * (q + .13f) - .13f, 7.6f, z}, {c + o * (q + .13f) + .13f, 10.0f, z + .12f}, 16 | 4 | 8);
    box({c - q - .4f, 7.36f, z}, {c + q + .4f, 7.6f, z + .26f}, 16);
  }
  for (int i = 0; i <= n && !plain; i++) {  // flat piers between the bays
    const float x = clampf(x0 + P * i, x0 + .42f, x1 - .42f);
    if (low) box({x - .42f, AU_B, z}, {x + .42f, 6.2f, z + .16f}, 16 | 4);
    box({x - .36f, 6.95f, z}, {x + .36f, H - 1.3f, z + .12f}, 16 | 4 | 8);
  }
}
void austerlitz_rail(float x0, float x1, float z, bool open = true) {  // what runs along the edge of a roof; open: with balusters
  m.st = austerlitz_trim();
  if (nr && open) balustrade({x0, AU_H, z}, {x1, AU_H, z}, 1.0f, .78f); else box({x0, AU_H, z - .16f}, {x1, AU_H + 1.0f, z + .16f}, 4 | 1 | 2);
}
void austerlitz_band(const std::vector<vec2> &way, float H) {  // the string course over the arches, and the cornice
  m.st = austerlitz_trim(), cornice(way, 6.95f, .34f, .55f, false), saintlazare_band(way, H - 1.3f, H, .7f);
}
// A pavilion in the present frame: its front looks to +z. bays: windows in its front, its left, its right and its back; 0: a bare wall, -1: hidden. rise: of its steep roof. low: the front has a ground floor.
void austerlitz_pavilion(float x0, float x1, float zb, float zf, std::array<int, 4> bays, float H, float rise, int seed, bool dormer = true, bool low = true) {
  const Finish wall = austerlitz_wall(), roof = slate(0x59626d), zinc_ = austerlitz_zinc();
  const float B = AU_B, y = H + .55f;
  for (int f = 0; f < 4; f++) {
    if (bays[f] < 0) continue;
    Turned t(*this, {0, 0, 0}, f == 0 ? 0 : f == 1 ? PI / 2 : f == 2 ? -PI / 2 : PI);
    const float a = f == 0 ? x0 : f == 1 ? zb : f == 2 ? -zf : -x1, b = f == 0 ? x1 : f == 1 ? zf : f == 2 ? -zb : -x0, z = f == 0 ? zf : f == 1 ? -x0 : f == 2 ? x1 : -zb;
    if (bays[f]) austerlitz_face(a, b, bays[f], z, H, seed + f * 3, low || f == 1 || f == 2, f == 3);
    else m.st = wall, m.quad({a, B, z}, {b, B, z}, {b, H, z}, {a, H, z});
  }
  const std::vector<vec2> r{{x0, zf}, {x1, zf}, {x1, zb}, {x0, zb}};
  m.st = austerlitz_trim();
  if (nr) mould(r, {{0, 6.4f}, {.12f, 6.45f}, {.16f, 6.65f}, {.34f, 6.75f}, {.34f, 6.95f}, {0, 6.96f}}); else mould(r, {{0, 6.4f}, {.34f, 6.6f}, {.34f, 6.95f}});
  if (nr) mould(r, {{0, H - 1.3f}, {.12f, H - 1.28f}, {.12f, H - 1.0f}, {.04f, H - .95f}, {.04f, H - .62f}, {.28f, H - .5f}, {.72f, H - .3f}, {.8f, H - .08f}, {.8f, H}, {-.4f, H + .03f}}); else mould(r, {{.04f, H - .7f}, {.8f, H - .3f}, {.8f, H}, {-.4f, H + .03f}});
  box({x0 + .1f, H, zb + .1f}, {x1 - .1f, y, zf - .1f}, 4);
  const float run = std::min(2.8f, (x1 - x0) * .3f);
  m.st = roof, hip(x0 + .3f, zb + .3f, x1 - .3f, zf - .3f, y, run, rise, zinc_);
  m.st = zinc_, box({x0 + .1f + run, y + rise - .15f, zb + .1f + run}, {x1 - .1f - run, y + rise + .3f, zf - .1f - run}, 4);
  if (nr) {
    m.st = S(0x3b4347, M_METAL, .5f, 0, .3f);
    for (float x : {x0 + run + .3f, x1 - run - .3f}) for (float z : {zb + run + .3f, zf - run - .3f}) m.cyl({x, y + rise, z}, {x, y + rise + 1.9f, z}, .07f, .02f, 5, false), m.ball({x, y + rise + 1.0f, z}, {.15f, .15f, .15f}, 6, 4);
  }
  if (dormer) saintlazare_dormer((x0 + x1) * .5f, y, zf - .35f, 2.7f, 3.4f, 2.2f, true, .4f);
}
// A clock between pilasters under a small gable, its foot at y on a wall whose face is at z.
void austerlitz_clock(float c, float y, float z, float time) {
  const Finish trim = austerlitz_trim(.022f);
  m.st = trim, box({c - 2.5f, y, z - 1.8f}, {c + 2.5f, y + 4.6f, z}, 4), box({c - 2.8f, y + 4.3f, z - 2}, {c + 2.8f, y + 4.65f, z + .4f}), pediment(c - 2.75f, c + 2.75f, y + 4.65f, 1.4f, z - 2, z + .5f, .3f);
  if (nr) for (float o : {-1.f, 1.f}) pilaster({c + o * 2.05f, y + .4f, z}, .6f, 3.9f, .2f);
  m.st = S(0x2b3134, M_METAL, .5f, 0, .4f), m.cyl({c, y + 2.35f, z - .2f}, {c, y + 2.35f, z + .14f}, 1.32f, 1.32f, nr ? 24 : 8);
  garenord_clock(c, y + 2.35f, z + .17f + (nr ? 0 : .06f), 1.15f, time);
  if (nr) m.st = trim, garenord_ring(c, y + 2.35f, 1.3f, 1.55f, z, z + .24f, 20, 0, TAU);
}
// Lamps on iron posts in the courts.
void austerlitz_posts(const std::vector<vec2> &p) {
  if (!nr) return;
  for (vec2 q : p) {
    const float y = ground(q.x, q.y);
    m.st = saintlazare_iron(), lathe({q.x, y - .2f, q.y}, {{.32f, 0}, {.30f, .5f}, {.14f, .8f}, {.09f, 1.2f}, {.07f, 4.2f}, {.14f, 4.3f}, {.05f, 4.5f}}, 8);
    m.st = S(0xffe2b0, M_GLOW, .4f, .25f), m.ball({q.x, y + 4.75f, q.y}, {.3f, .34f, .3f}, 10, 7);
    solidRound({q.x, 0, q.y}, .2f, y - 1, y + 4.5f, SF_METAL, true);
  }
}
// The building along one side of the hall. e -1: departures, towards the Seine; 1: arrivals. In its own frame its front looks to +z and runs from 0 to 122.
void austerlitz_side(float e) {
  const float L = 122, C = e > 0 ? -AU_M : L + AU_M, D = e > 0 ? 14.4f : 14, X = e > 0 ? 40.f : -65.f, H = 16.6f, B = AU_B;
  const Finish wall = austerlitz_wall(), trim = austerlitz_trim();
  const int s = e > 0 ? 210 : 240;
  {
    Turned t(*this, {X, 0, e > 0 ? 0 : -L}, e > 0 ? -PI / 2 : PI / 2);
    // its two ends and the ranges between
    austerlitz_pavilion(0, 12, -D, 1.5f, {2, 3, 0, -1}, AU_P, 6.2f, s), austerlitz_pavilion(L - 12, L, -D, 1.5f, {2, 0, e > 0 ? 3 : 0, -1}, AU_P, 6.2f, s + 20);
    for (int i = 0; i < 2; i++) {
      const float a = i ? C + 12 : 12, b = i ? L - 12 : C - 12;
      austerlitz_face(a, b, 8, 0, AU_H, s + 40 + i * 5), austerlitz_band({{a, 0}, {b, 0}}, AU_H);
      austerlitz_rail(a, b, -.2f);
      m.st = austerlitz_zinc();
      m.quad({a, AU_H, 0}, {b, AU_H, 0}, {b, AU_H + .1f, -.7f}, {a, AU_H + .1f, -.7f}), m.quad({a, AU_H, -.6f}, {b, AU_H, -.6f}, {b, AU_H + 3.0f, -D * .5f}, {a, AU_H + 3.0f, -D * .5f}), m.quad({b, AU_H, -D}, {a, AU_H, -D}, {a, AU_H + 3.0f, -D * .5f}, {b, AU_H + 3.0f, -D * .5f});
      if (e < 0) { Turned q(*this, {0, 0, 0}, PI); m.st = wall, m.quad({-b, 7, D}, {-a, 7, D}, {-a, AU_H, D}, {-b, AU_H, D}); }
      if (nr) { m.st = wall; for (float x : {.25f, .75f}) { const float q = lerp(a, b, x); box({q - 1.1f, AU_H + 2, -D * .5f - .5f}, {q + 1.1f, AU_H + 5.2f, -D * .5f + .5f}, 4); m.st = tiles(0xa0614a); for (int j = 0; j < 4; j++) m.cyl({q - .75f + j * .5f, AU_H + 5.2f, -D * .5f}, {q - .75f + j * .5f, AU_H + 5.8f, -D * .5f}, .14f, .12f, 6, false); m.st = wall; } }
    }
    // the pavilion in the middle: three doors, and over them the great arch for the metro, closed with dark glass until its trains run
    const float zf = 2.2f, w = 9.2f, sill = 5.9f, sp = 9.4f;
    const int A = nr ? 14 : 7;
    m.st = wall, saintlazare_row(C - 12, C + 12, B, 5.3f, zf, 3, 3.6f, B, 2.9f, true, .8f, s + 60, .6f, 2);
    m.st = wall;
    if (nr) garenord_wall(C - 12, C + 12, 5.3f, [&](float) { return H; }, zf, C, w, sill, sp, 1.6f, A); else m.quad({C - 12, 5.3f, zf}, {C + 12, 5.3f, zf}, {C + 12, H, zf}, {C - 12, H, zf});
    m.st = S(0x20272b, M_METAL, .14f, 0, .85f), sheet(garenord_shape(C, w, sill, sp, zf + (nr ? -1.6f : .15f), A));
    m.st = austerlitz_iron();
    for (float x : {-3.0f, 0.f, 3.0f}) garenord_bar({C + x, sill}, {C + x, sp + sqrtf(w * w * .25f - x * x)}, nr ? .2f : .5f, zf + (nr ? -1.6f : .15f), zf + (nr ? -1.4f : .25f));
    if (nr) garenord_bar({C - w * .5f, sp}, {C + w * .5f, sp}, .24f, zf - 1.6f, zf - 1.36f), garenord_ring(C, sp, 2.2f, 2.4f, zf - 1.6f, zf - 1.4f, 12);
    m.st = trim, garenord_ring(C, sp, w * .5f, w * .5f + .7f, zf, zf + .26f, A), box({C - .5f, sp + w * .5f - .1f, zf}, {C + .5f, H - 1.3f, zf + .6f}, 16), box({C - w * .5f - .6f, sill - .5f, zf}, {C + w * .5f + .6f, sill, zf + .5f}, 16);
    if (nr) for (float o : {-1.f, 1.f}) for (float x : {6.6f, 10.6f}) pilaster({C + o * x, 5.9f, zf}, 1.2f, H - 7.3f, .32f);
    const std::vector<vec2> way{{C - 12, 0}, {C - 12, zf}, {C + 12, zf}, {C + 12, 0}};
    m.st = trim, cornice(way, 5.75f, .4f, .5f, false);
    const std::vector<vec2> r{{C - 12, zf}, {C + 12, zf}, {C + 12, -D}, {C - 12, -D}};
    if (nr) mould(r, {{0, H - 1.5f}, {.14f, H - 1.48f}, {.14f, H - 1.1f}, {.05f, H - 1.05f}, {.05f, H - .7f}, {.3f, H - .55f}, {.85f, H - .32f}, {.95f, H - .08f}, {.95f, H}, {-.4f, H + .03f}}); else mould(r, {{.05f, H - .8f}, {.95f, H - .3f}, {.95f, H}, {-.4f, H + .03f}});
    m.st = wall, garenord_return(C - 12, -D, zf, B, H, -1), garenord_return(C + 12, -D, zf, B, H, 1);
    { Turned q(*this, {0, 0, 0}, PI); m.quad({-C - 12, 7, D}, {-C + 12, 7, D}, {-C + 12, H, D}, {-C - 12, H, D}); }
    m.st = trim, box({C - 11.9f, H, -D + .1f}, {C + 11.9f, H + .6f, zf - .1f}, 4);
    m.st = slate(0x59626d), hip(C - 11.6f, -D + .4f, C + 11.6f, zf - .4f, H + .6f, 4.2f, 6.2f, austerlitz_zinc());
    m.st = austerlitz_zinc(), box({C - 7.6f, H + 6.7f, -D + 4.4f}, {C + 7.6f, H + 7.1f, zf - 4.4f}, 4);
    austerlitz_clock(C, H + .5f, zf + .1f, 10.13f);
  }
  const float a = e > 0 ? AU_W : X - .1f, b = e > 0 ? X + .1f : -AU_W;
  solid({a, B, -L}, {b, AU_H, 0}), solid({e > 0 ? 38.f : -66.6f, B, -12}, {e > 0 ? 41.6f : -63.f, 20, 0}), solid({e > 0 ? 38.f : -66.6f, B, -L}, {e > 0 ? 41.6f : -63.f, 20, -L + 12}), solid({e > 0 ? 38.f : -67.3f, B, AU_M - 12}, {e > 0 ? 42.3f : -63.f, 22, AU_M + 12});
  const float w = e > 0 ? 50.f : -78.f;
  austerlitz_posts({{w, -20}, {w, -46}, {w, -76}, {w, -104}});
  lamp({w, 4.8f, -46}, vec3{1, .74f, .42f} * 5, 20);
}
// Glass between iron, from the ground to the ridge: one end of the hall, looking along +z of the present frame.
void austerlitz_end(float z, float y0, bool front) {
  const Finish iron_ = front ? S(0x8a9896, M_MONUMENT, .86f, .035f, 0) : austerlitz_iron();  // that of the front is lit up at night
  auto top = [](float x) { return AU_E + AU_R * (1 - fabsf(x) / AU_W); };
  garenord_pane({{-AU_W, y0, z}, {AU_W, y0, z}, {AU_W, AU_E, z}, {0, AU_E + AU_R, z}, {-AU_W, AU_E, z}}, 0, true);
  m.st = iron_;
  const float o = nr ? .16f : .2f;
  const int n = nr ? 32 : 8;
  for (int i = 1; i < n; i++) { const float x = -AU_W + 2 * AU_W * i / n; const bool main_ = i % (nr ? 4 : 2) == 0; garenord_bar({x, y0}, {x, top(x)}, nr ? main_ ? .42f : .12f : main_ ? .6f : .4f, z, z + (main_ ? o * 2 : o)); }
  for (float y : {AU_E, 19.0f, 23.5f}) { const float x = y > AU_E + .1f ? AU_W * (1 - (y - AU_E) / AU_R) : AU_W; garenord_bar({-x, y}, {x, y}, y > AU_E + .1f ? nr ? .22f : .5f : 1.0f, z, z + o * 2 + .04f); }
  if (nr) for (float y = y0 + 2.6f; y < AU_E - 1; y += 2.6f) garenord_bar({-AU_W, y}, {AU_W, y}, .14f, z, z + o + .03f);
  if (nr && front) {  // a great arch of iron drawn over the panes, with a rose in its crown
    garenord_ring(0, AU_E, 10.6f, 11.0f, z + .3f, z + .5f, 28), garenord_ring(0, AU_E, 9.4f, 9.55f, z + .3f, z + .44f, 24), garenord_ring(0, 20.6f, 1.9f, 2.15f, z + .3f, z + .5f, 18, 0, TAU);
    for (int i = 1; i < 14; i++) { const float a = PI * i / 14; garenord_bar({cosf(a) * 9.55f, AU_E + sinf(a) * 9.55f}, {cosf(a) * 10.6f, AU_E + sinf(a) * 10.6f}, .10f, z + .3f, z + .42f); }
  }
  garenord_beam({-AU_W - .6f, AU_E - .5f}, {0, AU_E + AU_R + .1f}, z - .5f, z + .75f, .85f), garenord_beam({0, AU_E + AU_R + .1f}, {AU_W + .6f, AU_E - .5f}, z - .5f, z + .75f, .85f);
  if (nr && front) {  // iron points hang from the rim, and a flower stands on the ridge
    for (float e : {-1.f, 1.f}) for (int i = 1; i < 36; i++) { const float x = e * AU_W * i / 36, y = top(x) - .35f; sheet({{x - .3f, y - (e > 0 ? -.16f : .16f), z + .72f}, {x, y - .85f, z + .72f}, {x + .3f, y - (e > 0 ? .16f : -.16f), z + .72f}}); }
    m.cyl({0, AU_E + AU_R + .8f, z + .3f}, {0, AU_E + AU_R + 3.4f, z + .3f}, .12f, .03f, 6, false), m.ball({0, AU_E + AU_R + 1.7f, z + .3f}, {.35f, .35f, .35f}, 9, 6);
    for (float e : {-1.f, 1.f}) garenord_ring(e * .55f, AU_E + AU_R + 1.3f, .32f, .46f, z + .2f, z + .4f, 10, 0, TAU);
  }
}
// The hall from z0 to z1 (z1 the end towards the front).
void austerlitz_hall(float z0, float z1) {
  const Finish low = austerlitz_zinc(), iron_ = austerlitz_iron();
  garenord_roof(-AU_W, AU_W, z0, z1, AU_E, AU_R, 7, low);
  for (float e : {-1.f, 1.f}) {
    Turned t(*this, {0, 0, 0}, e > 0 ? -PI / 2 : PI / 2);
    const float a = e > 0 ? -z1 : z0, b = e > 0 ? -z0 : z1;
    m.st = iron_, garenord_bar({a, AU_E + .05f}, {b, AU_E + .05f}, .5f, AU_W - .3f, AU_W + .35f), m.quad({a, AU_E + .3f, AU_W + .35f}, {b, AU_E + .3f, AU_W + .35f}, {b, AU_E + .35f, AU_W - .5f}, {a, AU_E + .35f, AU_W - .5f});
    if (z1 > -100) {  // over the buildings at its sides only a strip of glass shows
      garenord_pane({{a, 8, AU_W}, {b, 8, AU_W}, {b, AU_E, AU_W}, {a, AU_E, AU_W}}, .25f);
      continue;
    }
    const int n = 22;
    m.st = austerlitz_wall(.008f), saintlazare_row(a, b, AU_B, 10.6f, AU_W, n, 4.2f, 2.2f, 6.6f, true, .5f, 270 + (int)e, .4f, 2);
    m.st = austerlitz_trim(.008f), cornice({{a, AU_W}, {b, AU_W}}, 10.7f, .4f, .6f, false);
    garenord_pane({{a, 10.7f, AU_W}, {b, 10.7f, AU_W}, {b, AU_E, AU_W}, {a, AU_E, AU_W}}, .25f);
    m.st = iron_;
    for (int i = 0; i <= n * (nr ? 3 : 1); i++) { const float x = clampf(lerp(a, b, (float)i / (n * (nr ? 3 : 1))), a + .2f, b - .2f); garenord_bar({x, 10.7f}, {x, AU_E}, nr ? i % 3 ? .1f : .3f : .5f, AU_W, AU_W + .16f); }
    if (nr) for (int i = 0; i <= n; i++) { const float x = clampf(lerp(a, b, (float)i / n), a + .5f, b - .5f); m.st = austerlitz_trim(.008f), box({x - .5f, AU_B, AU_W}, {x + .5f, 10.0f, AU_W + .3f}, 16 | 4 | 8); }
  }
}
// What stands before the hall: a low row of doors at its foot, the building on the square with its clock, the wing between the two.
void austerlitz_front() {
  const float B = AU_B;
  const Finish wall = austerlitz_wall(), trim = austerlitz_trim(), zinc_ = austerlitz_zinc();
  austerlitz_end(.1f, 6.8f, true);
  m.st = wall, saintlazare_row(-AU_W, AU_W, B, 6.2f, 4.6f, 9, 4.0f, B, 3.5f, true, .8f, 200, .8f, 3);
  m.st = trim, box({-AU_W, 6.2f, 0}, {AU_W, 7.0f, 4.6f}, 16 | 4), cornice({{-AU_W, 0}, {-AU_W, 4.6f}, {AU_W, 4.6f}, {AU_W, 0}}, 7.05f, .5f, .8f, false);
  m.st = wall, garenord_return(-AU_W, 0, 4.6f, B, 6.3f, -1), garenord_return(AU_W, 0, 4.6f, B, 6.3f, 1);
  m.st = trim;
  for (float o : {-1.f, 1.f}) if (const float a = o > 0 ? 3 : -AU_W, b = o > 0 ? AU_W : -3; nr) balustrade({a, 7.05f, 4.4f}, {b, 7.05f, 4.4f}, 1.0f, .75f); else box({a, 7.05f, 4.2f}, {b, 8.05f, 4.5f}, 4 | 1 | 2);
  if (nr) for (int i = 0; i < 9; i++) { const float P = 2 * AU_W / 9, c = -AU_W + P * (i + .5f); garenord_ring(c, 3.5f, 2.0f, 2.45f, 4.6f, 4.8f, 10), box({c - .25f, 5.4f, 4.6f}, {c + .25f, 6.2f, 4.95f}, 16); if (i) box({c - P * .5f - .5f, B, 4.6f}, {c - P * .5f + .5f, 6.1f, 4.8f}, 16 | 4); }
  austerlitz_clock(0, 7.0f, 4.7f, 10.13f);
  // the pavilion on its left, like the one that ends the arrivals on its right; between it and the departures a lower wall
  austerlitz_pavilion(-41.5f, -AU_W, -12, 0, {3, 2, -1, -1}, AU_P, 6.2f, 205);
  m.st = wall, saintlazare_row(-51, -41.5f, B, 6.3f, -2, 2, 3.0f, B, 3.7f, true, .6f, 208, .5f, 2);
  m.st = trim, box({-51, 6.3f, -3}, {-41.5f, 8.2f, -2}, 4), cornice({{-51, -2}, {-41.5f, -2}}, 8.25f, .5f, .8f, false);
  // ---- the building on the square
  const float C = -41, F = 54, K = 40;
  for (float o : {-1.f, 1.f}) {
    austerlitz_pavilion(C + (o > 0 ? 24.f : -36.f), C + (o > 0 ? 36.f : -24.f), K - (o > 0 ? 1.f : 0.f), F + 1, {2, 3, 3, o > 0 ? 2 : -1}, AU_P, 6.2f, o > 0 ? 180 : 160);
    const float a = C + (o > 0 ? 10.5f : -24.f), b = C + (o > 0 ? 24.f : -10.5f);
    austerlitz_face(a, b, 3, F, AU_H, 170 + (int)o * 4), austerlitz_band({{a, F}, {b, F}}, AU_H);
    austerlitz_rail(a, b, F - .2f);
    m.st = zinc_, m.quad({a, AU_H, F}, {b, AU_H, F}, {b, AU_H + .1f, F - .7f}, {a, AU_H + .1f, F - .7f}), gable(a, K, b, F - .6f, AU_H + .02f, 3.2f, true, zinc_);
    Turned t(*this, {0, 0, 0}, PI);
    austerlitz_face(-b, -a, 3, -K, AU_H, 176 + (int)o * 4, true, true), austerlitz_band({{-b, -K}, {-a, -K}}, AU_H);
  }
  {  // its middle: one walks through the three arches into the court
    const float x0 = C - 10.5f, x1 = C + 10.5f, z0 = K - 1, z1 = F + 1.6f;
    m.st = wall;
    if (nr) arcade(x0, x1, B, 6.3f, z0, z1, 3, 4.6f, B, 3.3f, true, wall);
    else {
      for (int s_ = 0; s_ < 2; s_++) {
        Turned t(*this, {0, 0, 0}, s_ ? PI : 0);
        const float a = s_ ? -x1 : x0, b = s_ ? -x0 : x1, z = s_ ? -z0 : z1;
        m.st = wall, m.quad({a, B, z}, {b, B, z}, {b, 6.3f, z}, {a, 6.3f, z});
        m.st = stone(0x6f675a, 0, .045f);
        for (int i = 0; i < 3; i++) sheet(garenord_shape(a + 7 * (i + .5f), 4.6f, B, 3.3f, z + .15f, 6));
      }
    }
    austerlitz_pavilion(x0, x1, z0, z1, {3, 0, 0, 3}, AU_P + .6f, 7.6f, 186, false, false);
    austerlitz_clock(C, AU_P + .9f, z1 + .1f, 10.13f);
    if (nr) {
      m.st = trim;
      for (int s_ = 0; s_ < 2; s_++) { Turned t(*this, {0, 0, 0}, s_ ? PI : 0); for (int i = 0; i < 3; i++) { const float c = (s_ ? -x1 : x0) + 7 * (i + .5f), z = s_ ? -z0 : z1; garenord_ring(c, 3.3f, 2.3f, 2.8f, z, z + .2f, 12), box({c - .28f, 5.5f, z}, {c + .28f, 6.3f, z + .4f}, 16); } }
      m.st = S(0xefe8d6, M_MONUMENT, .86f, .35f, 0);
      for (int i = 0; i < 3; i++) for (float z : {44.f, 50.f}) m.ball({x0 + 7 * (i + .5f), 4.9f, z}, {.24f, .3f, .24f}, 8, 5);
      for (float o : {-1.f, 1.f}) m.st = trim, saintlazare_dormer(C + o * 6.2f, AU_P + 1.15f, z1 - .35f, 2.0f, 2.8f, 2.0f, true, .4f);
    }
    solid({x0, 5.8f, z0}, {x1, 18, z1});
  }
  // the wing on the left of the court
  for (int s_ = 0; s_ < 2; s_++) {
    Turned t(*this, {0, 0, 0}, s_ ? -PI / 2 : PI / 2);
    const float a = s_ ? -K : 0, b = s_ ? 0.f : K, z = s_ ? -64.f : 77.f;
    austerlitz_face(a, b, 9, z, AU_H, 150 + s_ * 5, true, s_ == 1), austerlitz_band({{a, z}, {b, z}}, AU_H);
    austerlitz_rail(a, b, z - .2f, s_ == 0);
  }
  m.st = zinc_, m.quad({-77, AU_H + .02f, 0}, {-77, AU_H + .02f, K}, {-76.3f, AU_H + .1f, K}, {-76.3f, AU_H + .1f, 0}), m.quad({-64, AU_H + .02f, K}, {-64, AU_H + .02f, 0}, {-64.7f, AU_H + .1f, 0}, {-64.7f, AU_H + .1f, K});
  gable(-76.4f, 0, -64.6f, K, AU_H + .02f, 3.0f, false, zinc_);
  { Turned t(*this, {0, 0, 0}, PI); m.st = wall, m.quad({64, B, 0}, {77, B, 0}, {77, AU_H, 0}, {64, AU_H, 0}); m.st = trim, cornice({{64, 0}, {77, 0}}, AU_H, .6f, 1.1f, false); }
  // ---- solids
  solid({-AU_W, B, -2}, {AU_W, 22, 4.7f}), solid({-51, B, -12}, {-41.5f, 8, -2}), solid({-41.5f, B, -12}, {-AU_W, 20, 0}), solid({-77, B, 0}, {-64, 13, K}), solid({C - 36, B, K}, {C - 24, 20, F + 1}), solid({C + 24, B, K - 1}, {C + 36, 20, F + 1});
  solid({C - 24, B, K}, {C - 10.5f, 13, F}), solid({C + 10.5f, B, K}, {C + 24, 13, F});
  austerlitz_posts({{-52, 14}, {-20, 28}, {-62, 60}, {-22, 64}});
  lamp({C, 4.4f, 47}, vec3{1, .78f, .48f} * 5, 18), lamp({0, 4.6f, 9}, vec3{1, .80f, .52f} * 6, 26), lamp({-52, 4.9f, 14}, vec3{1, .74f, .42f} * 4, 16), lamp({-22, 5.2f, 64}, vec3{1, .74f, .42f} * 5, 18);
}
void austerlitz() {
  if (part == 0) { austerlitz_front(); return; }
  if (part == 1) {
    austerlitz_side(-1), austerlitz_side(1), austerlitz_hall(-124, 0);
    // the glass roof between the departures and the hall
    garenord_roof(-51, -AU_W, -122, -3, 8.6f, 3.4f, 6, austerlitz_zinc(), false);
    Turned t(*this, {0, 0, 0}, PI);
    garenord_end(AU_W, 51, AU_B, 8.6f, 3.4f, 122, 2.4f, austerlitz_iron());
    solid({-AU_W, AU_B, -124}, {AU_W, 22, 0});
    return;
  }
  austerlitz_hall(-280, -124), solid({-AU_W - .2f, AU_B, -280}, {AU_W + .2f, 22, -124});
  Turned t(*this, {0, 0, 0}, PI);
  austerlitz_end(280, AU_B, false);
}
