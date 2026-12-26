// The Jardin des Tuileries, from the Louvre (z = -345) to the Place de la Concorde (z = 345), with the great avenue along x = 0; the river is on the right, Rue de Rivoli on the
// left. Lawns, gravel, water and most trees are part of the map. Here are the raised walks along both streets, the high terraces at the Concorde with their two curved ramps, the
// Orangerie and the Jeu de Paume upon them, the gates, the rims and jets of the basins, statues, vases, chairs and two cafes. s_ is the side of the avenue: -1 Rivoli, 1 the river;
// u the distance from the avenue.
static constexpr float TU_H = 3.6f, TU_END = 201;  // the high terraces: their level, and where they begin
static Finish tuileries_wall(float fl = .010f) { return stone(0xc6bba6, .45f, fl); }
static Finish tuileries_trim(float fl = .012f) { return carved(0xd2c8b5, fl); }
static Finish tuileries_marble(float fl = .018f) { return carved(0xdcd6c9, fl); }
static Finish tuileries_sand() { return S(0xa59882, M_SIDEWALK, .95f, 0, 1); }
static Finish tuileries_grass() { return S(0x5c6f35, M_GRASS, .95f); }
static Finish tuileries_iron(unsigned c = 0x1f2925) { return S(c, M_METAL, .5f, 0, .25f); }
static Finish tuileries_gilt() { return S(vec3{.80f, .60f, .24f}, M_METAL, .35f, .004f, .7f); }
static Finish tuileries_water() { return S(0xdfeaf0, M_PLAIN, .30f, .008f); }
vec2 tuileries_span(vec2 a, vec2 b) const {  // the lowest and the highest pavement between two places
  vec2 r{99, -99};
  for (int i = 0; i <= 8; i++) { const vec2 p = a + (b - a) * (i / 8.f); const float y = ground(p.x, p.y); r = {std::min(r.x, y), std::max(r.y, y)}; }
  return r;
}
// Upright iron bars with gilded points from x0 to x1 in the present frame, at depth z
void tuileries_bars(float x0, float x1, float y0, float y1, float z = 0) {
  const float n = (x1 - x0) / .30f;
  m.st = lattice(0x1f2925, .055f);
  panel({x0, y0, z}, {x1, y0, z}, {x1, y1 - .2f, z}, {x0, y1 - .2f, z}, 0, .5f, n, .5f);
  if (!nr) return;
  m.st = lattice(0xb8923c, .06f), panel({x0, y1 - .2f, z}, {x1, y1 - .2f, z}, {x1, y1, z}, {x0, y1, z}, 0, .5f, n, .5f);
  m.st = tuileries_iron(), box({x0, y0 + .10f, z - .025f}, {x1, y0 + .16f, z + .025f}), box({x0, y1 - .42f, z - .025f}, {x1, y1 - .36f, z + .025f});
  const int q = std::max(1, (int)roundf((x1 - x0) / 4));
  for (int i = 0; i <= q; i++) { const float x = lerp(x0, x1, (float)i / q); m.st = tuileries_iron(), box({x - .05f, y0, z - .05f}, {x + .05f, y1, z + .05f}, 4 | 8), m.st = tuileries_gilt(), m.cyl({x, y1, z}, {x, y1 + .26f, z}, .07f, .005f, 4, false); }
}
// A retaining wall from a to b, left to right for somebody who looks at it, up to `top`; on it stand 1 balusters, 2 a plain parapet, 3 an iron fence. gaps: left open, in metres from a
void tuileries_face(vec2 a, vec2 b, float top, int on, std::vector<vec2> gaps = {}) {
  const vec2 d = b - a;
  const float L = len(d), an = atan2f(d.y, d.x);
  if (L < .1f) return;
  const vec2 u = d * (1 / L), n{-u.y, u.x}, g = tuileries_span(a, b);
  Turned t(*this, {a.x, 0, a.y}, an);
  m.st = tuileries_wall(), m.quad({0, g.x - .8f, 0}, {L, g.x - .8f, 0}, {L, top - .2f, 0}, {0, top - .2f, 0});
  if (nr && top > g.y + .7f) box({0, g.x - .8f, 0}, {L, g.y + .26f, .09f}, 16 | 4);
  m.st = tuileries_trim();
  if (nr) box({0, top - .24f, -.52f}, {L, top + .05f, .15f}, 4);
  else m.quad({0, top - .24f, .15f}, {L, top - .24f, .15f}, {L, top + .05f, .15f}, {0, top + .05f, .15f}), m.quad({0, top + .05f, .15f}, {L, top + .05f, .15f}, {L, top + .05f, -.5f}, {0, top + .05f, -.5f});
  gaps.push_back({L, L});
  float x = 0;
  for (vec2 q : gaps) {
    if (q.x > x + .3f) {
      const float y = top + .05f;
      if (on < 3 && !nr) m.st = on == 1 ? carved(0xb5ab98, .010f) : tuileries_wall(), box({x, y, -.36f}, {q.x, y + .92f, -.04f}, 1 | 2 | 4);
      else if (on == 1) m.st = tuileries_trim(), balustrade({x, y, -.2f}, {q.x, y, -.2f}, .92f, .58f);
      else if (on == 2) m.st = tuileries_wall(), box({x, y, -.40f}, {q.x, y + .74f, -.02f}, 4 | 8), m.st = tuileries_trim(), box({x, y + .74f, -.46f}, {q.x, y + .92f, .06f});
      if (on == 3) tuileries_bars(x, q.x, y, y + 1.85f, -.16f);
      const vec2 c = a + u * ((x + q.x) * .5f) - n * .2f;
      solidTurned({c.x, 0, c.y}, (q.x - x) * .5f, .18f, an, top - .3f, y + (on == 3 ? 1.85f : .92f), on == 3 ? SF_METAL : SF_CONCRETE, true);
    }
    x = q.y;
  }
}
void tuileries_vase(vec3 p, float h = 1.35f) {
  m.st = tuileries_marble();
  const float q = h / 1.48f;
  std::vector<vec2> r;
  if (nr) r = {{.32f, 0}, {.32f, .10f}, {.13f, .20f}, {.15f, .36f}, {.42f, .58f}, {.50f, .78f}, {.41f, .86f}, {.43f, 1.22f}, {.63f, 1.40f}, {.60f, 1.48f}, {.40f, 1.42f}};
  else r = {{.20f, 0}, {.44f, .72f}, {.60f, 1.48f}};
  for (vec2 &v : r) v = v * q;
  lathe(p, r, nr ? 10 : 4);
}
// A block with a vase, where a wall or a flight of stairs ends; y0 below the ground, y1 its top
void tuileries_pillar(float x, float z, float y0, float y1, float w = .55f, bool vase = true) {
  m.st = tuileries_wall();
  if (!nr) { box({x - w, y0, z - w}, {x + w, y1, z + w}, 4); if (vase && w > .6f) tuileries_vase({x, y1, z}, w * 2.3f); return; }
  box({x - w, y0, z - w}, {x + w, y1 - .22f, z + w}, 4 | 8);
  m.st = tuileries_trim(), box({x - w - .1f, y1 - .22f, z - w - .1f}, {x + w + .1f, y1, z + w + .1f});
  solid({x - w, y0, z - w}, {x + w, y1 + (vase ? 1.3f : 0), z + w});
  if (vase) tuileries_vase({x, y1, z}, w * 2.3f);
}
// A statue of marble on its block, p on the ground. kind: 0 standing, 1 an arm raised, 2 seated, 3 two in a fight, 4 a vase
void tuileries_statue(float x, float z, float turn, int kind) {
  const float g = ground(x, z), h = kind == 4 ? .95f : 1.45f;
  m.st = tuileries_trim();
  if (nr) box({x - .80f, g - .5f, z - .80f}, {x + .80f, g + .20f, z + .80f}, 4), box({x - .60f, g + .20f, z - .60f}, {x + .60f, g + h - .14f, z + .60f}, 4 | 8), box({x - .72f, g + h - .14f, z - .72f}, {x + .72f, g + h, z + .72f});
  else box({x - .66f, g - .5f, z - .66f}, {x + .66f, g + h, z + .66f}, 4);
  solid({x - .72f, g - .5f, z - .72f}, {x + .72f, g + h + (kind == 4 ? 1.4f : 2.2f), z + .72f});
  const vec3 p{x, g + h, z};
  if (kind == 4) return tuileries_vase(p, 1.55f);
  m.st = tuileries_marble();
  if (!nr) { m.cyl(p, p + vec3{0, 1.75f, 0}, .34f, .27f, 5, false), m.cyl(p + vec3{0, 1.7f, 0}, p + vec3{0, 2.25f, 0}, .14f, .10f, 4, false); return; }
  if (kind == 3) {
    const vec3 q{sinf(turn), 0, cosf(turn)}, r{q.z, 0, -q.x};
    figure(p - r * .20f, 2.45f, turn + .3f, RAISE), figure(p + r * .34f + q * .10f, 1.75f, turn - 1.9f, SEATED);
    return;
  }
  figure(p, kind == 2 ? 2.7f : 2.4f, turn, kind == 1 ? RAISE : kind == 2 ? SEATED : STAND);
  if (kind != 2) m.cyl(p + vec3{-.30f, 0, -.22f}, p + vec3{-.26f, .95f, -.18f}, .20f, .15f, 7);  // the tree stump that every marble leans on
}
// One of the four river groups: a bearded god lying on his urn, with children, on a long block
void tuileries_river(float x, float z, float turn, int seed) {
  const float g = ground(x, z), h = 1.15f;
  Turned t(*this, {x, g, z}, turn);
  m.st = tuileries_trim();
  if (nr) box({-2.15f, -.6f, -1.15f}, {2.15f, .25f, 1.15f}, 4), box({-1.95f, .25f, -.95f}, {1.95f, h - .15f, .95f}, 4 | 8);
  box({-2.1f, nr ? h - .15f : -.6f, -1.1f}, {2.1f, h, 1.1f}, nr ? 0 : 4);
  solidTurned({x, 0, z}, 2.1f, 1.1f, turn, g - .6f, g + h + 1.7f);
  m.st = tuileries_marble();
  const int n = nr ? 9 : 5;
  auto limb = [&](vec3 a, vec3 b, float r0, float r1) { m.cyl(vec3{0, h, 0} + a, vec3{0, h, 0} + b, r0, r1, nr ? 8 : 5, false); };
  auto lump = [&](vec3 c, vec3 q, int a = 9, int b = 6) { m.ball(vec3{0, h, 0} + c, q, a, b); };
  if (!nr) {
    limb({.1f, .34f, 0}, {-.72f, 1.02f, 0}, .36f, .42f), m.ball({-.95f, h + 1.50f, .05f}, {.21f, .25f, .22f}, n, 4);
    limb({.1f, .3f, 0}, {1.6f, .25f, 0}, .36f, .2f), limb({.4f, 0, -.5f}, {.5f, 1.3f, -.5f}, .3f, .15f);
    return;
  }
  limb({.05f, .36f, 0}, {-.40f, .72f, 0}, .33f, .31f), limb({-.40f, .72f, 0}, {-.78f, 1.10f, .02f}, .31f, .36f), lump({.10f, .36f, 0}, {.42f, .34f, .40f}, 10, 7), lump({-.72f, 1.10f, .02f}, {.34f, .30f, .47f}, 10, 7);  // the trunk of his body
  limb({-.80f, 1.25f, .03f}, {-.90f, 1.50f, .05f}, .13f, .11f), lump({-.92f, 1.62f, .06f}, {.17f, .22f, .18f}, 10, 7), lump({-.99f, 1.68f, .02f}, {.18f, .21f, .22f}, 8, 6), lump({-.80f, 1.45f, .12f}, {.13f, .20f, .13f}, 8, 6);  // hair and beard
  limb({.10f, .38f, .20f}, {.85f, .84f, .27f}, .25f, .16f), lump({.85f, .84f, .27f}, {.17f, .17f, .16f}, 8, 6), limb({.85f, .84f, .27f}, {1.25f, .14f, .30f}, .17f, .10f), lump({1.38f, .09f, .30f}, {.21f, .09f, .10f}, 7, 5);  // one knee up
  limb({.10f, .30f, -.20f}, {1.00f, .30f, -.26f}, .26f, .17f), limb({1.00f, .30f, -.26f}, {1.72f, .14f, -.22f}, .17f, .10f), lump({1.82f, .16f, -.22f}, {.11f, .17f, .10f}, 7, 5);
  lump({.30f, .40f, .02f}, {.62f, .30f, .50f}, 10, 6), limb({.55f, .52f, .0f}, {1.15f, .06f, .62f}, .24f, .32f);  // the cloth over his lap
  lump({-.80f, 1.20f, .44f}, {.17f, .17f, .16f}, 8, 6), limb({-.80f, 1.18f, .46f}, {-1.12f, .74f, .62f}, .14f, .11f), limb({-1.12f, .74f, .62f}, {-.72f, .62f, .78f}, .11f, .07f);
  lump({-.72f, 1.22f, -.42f}, {.17f, .17f, .16f}, 8, 6), limb({-.72f, 1.20f, -.44f}, {-.25f, 1.02f, -.60f}, .14f, .10f), limb({-.25f, 1.02f, -.60f}, {.12f, 1.30f, -.55f}, .10f, .07f);
  limb({.22f, .78f, -.55f}, {.12f, 1.35f, -.55f}, .05f, .12f), limb({.12f, 1.35f, -.55f}, {-.06f, 1.72f, -.52f}, .12f, .20f), lump({-.10f, 1.80f, -.52f}, {.24f, .15f, .22f}, 8, 5);  // the horn of plenty
  lump({-1.22f, .32f, .30f}, {.44f, .31f, .33f}), limb({-1.55f, .34f, .42f}, {-1.80f, .30f, .52f}, .15f, .21f);  // the urn
  figure({.55f, h, -.62f}, 1.05f, .5f, seed & 1 ? RAISE : STAND), figure({1.30f, h, -.62f}, .95f, seed & 2 ? -.8f : 1.2f, SEATED);
}
// What a jet throws up, h high, from p on the water
void tuileries_jet(vec3 p, float h, float r = 1) {
  m.st = tuileries_water();
  if (!nr) { m.cyl(p, p + vec3{0, h, 0}, .22f * r, .07f * r, 4, false); return; }
  m.cyl(p, p + vec3{0, h * .75f, 0}, .11f * r, .07f * r, 6, false), m.cyl(p + vec3{0, h * .75f, 0}, p + vec3{0, h, 0}, .07f * r, .02f * r, 5, false);
  m.ball(p + vec3{0, .02f, 0}, {1.1f * r, .06f, 1.1f * r}, 11, 3);
  for (int j = 0; j < 14; j++) {
    const float a = TAU * j / 14 + (j % 3) * .2f, R = (.45f + .16f * (j * 5 % 4)) * r, top = 1 - .07f * (j * 3 % 5), q[5] = {0, .30f, .62f, .86f, 1}, v[5] = {1, .96f, .74f, .36f, 0};
    const vec3 e{cosf(a) * R, 0, sinf(a) * R};
    for (int l = 0; l < 4; l++) m.cyl(p + e * q[l] + vec3{0, h * top * v[l], 0}, p + e * q[l + 1] + vec3{0, h * top * v[l + 1], 0}, (.02f + l * .008f) * r, (.028f + l * .008f) * r, 3, false);
  }
}
// The basins lie in the map; each gets a broad rim of stone, on which half of Paris sits, and its jet
void tuileries_basins(float za, float zb) {
  const auto &lake = paris().lake;
  for (int i = 0; i < (int)lake.size(); i++) {
    const vec2 c = s.local((lake[i].lo + lake[i].hi) * .5f);
    if (fabsf(c.x) > 100 || c.y < za || c.y >= zb) continue;
    std::vector<vec2> p;
    float low = 99;
    for (vec2 q : lake[i].p) p.push_back(s.local(q)), low = std::min(low, ground(p.back().x, p.back().y));
    if (Paris::size(p) > 0) std::reverse(p.begin(), p.end());
    const float w = city().lakeY[i] - base, y = std::max(w + .24f, low + .42f);
    m.st = tuileries_trim(.006f);
    if (nr) mould(p, {{.70f, low - .5f}, {.70f, y - .16f}, {.78f, y - .13f}, {.78f, y - .02f}, {.75f, y}, {-.05f, y}, {-.05f, w - .3f}});
    else mould(p, {{.74f, low - .5f}, {.74f, y}, {-.05f, y}, {-.05f, w - .1f}});
    const int n = (int)p.size();
    std::vector<vec3> edge;
    for (int j = 0; j < n; j++) {
      const vec2 a = p[j], b = p[(j + 1) % n], d = b - a, o = norm(vec2{-d.y, d.x}), z = norm(a - p[(j + n - 1) % n]), v = norm(vec2{-z.y, z.x} + o), q = (a + b) * .5f + o * .36f;
      solidTurned({q.x, 0, q.y}, len(d) * .5f + .2f, .40f, atan2f(d.y, d.x), low - .5f, y, SF_CONCRETE, true);
      edge.push_back(at({a.x + v.x * .78f, y, a.y + v.y * .78f}));
    }
    if (nr) k.rail(edge, SF_CONCRETE, "Basin Rim", true);
    const bool big = lake[i].hi.x - lake[i].lo.x > 35;
    tuileries_jet({c.x, w, c.y}, big ? (c.y > 0 ? 9.5f : 8.0f) : 3.2f, big ? 1.6f : .7f);
    if (big)  // a ring of small ones
      for (int j = 0; j < 8; j++) { const float a = TAU * (j + .5f) / 8; const vec3 o{c.x + cosf(a) * 3.4f, w, c.y + sinf(a) * 3.4f}; m.st = tuileries_water(), m.cyl(o, o + vec3{-cosf(a) * .8f, 2.6f, -sinf(a) * .8f}, .10f, .03f, nr ? 5 : 3, false); }
  }
}
void tuileries_chair(float x, float z, float turn, bool arms) {  // the green iron ones, that everybody carries where he likes
  const float y = ground(x, z);
  Turned t(*this, {x, y, z}, turn);
  m.st = S(0x3a6650, M_METAL, .5f, 0, .15f);
  box({-.21f, .40f, -.21f}, {.21f, .43f, .21f});
  for (float h : {.60f, .76f}) box({-.21f, h, -.29f}, {.21f, h + .09f, -.26f}, 1 | 2);
  for (float e : {-1.f, 1.f}) {
    m.cyl({e * .20f, 0, .19f}, {e * .20f, arms ? .62f : .41f, .19f}, .016f, .016f, 3, false), m.cyl({e * .20f, 0, -.16f}, {e * .20f, .87f, -.29f}, .016f, .016f, 3, false);
    if (arms) box({e * .20f - .03f, .61f, -.24f}, {e * .20f + .03f, .635f, .23f}, 16 | 32);
  }
  solidRound({x, 0, z}, .24f, y, y + .44f, SF_METAL, true);
}
// Chairs in loose groups round a basin: c its middle, r0 its rim, sides 8 or a circle; skip: where something else stands. The avenue stays open
void tuileries_chairs(vec2 c, float r0, bool eight, int groups, int seed, const std::vector<vec2> &skip = {}) {
  if (!nr) return;
  Rng r(seed);
  for (int g_ = 0; g_ < groups; g_++) {
    const float a = TAU * (g_ + r.r(.1f, .9f)) / groups, f = fmodf(a + PI / 8, PI / 4) - PI / 8, R = (eight ? r0 / cosf(f) : r0) + r.r(1.9f, 3.6f);
    const vec2 q = c + vec2{cosf(a), sinf(a)} * R;
    bool ok = fabsf(q.x - c.x) > 7.5f;
    for (vec2 o : skip) ok &= len(o - q) > 3.2f;
    if (!ok) continue;
    const int n = 2 + r.i(4);
    const bool talk = r.chance(.4f);
    for (int i = 0; i < n; i++) {
      const float b = talk ? TAU * i / n + r.r(-.3f, .3f) : a + PI / 2, d = talk ? .95f : (i - (n - 1) * .5f) * r.r(.75f, .95f);
      const vec2 p = q + vec2{cosf(b), sinf(b)} * d, look = talk ? q - p : c - p;
      tuileries_chair(p.x, p.y, atan2f(-look.x, look.y) + r.r(-.35f, .35f), r.chance(.4f));
    }
  }
}
void tuileries_leaf(vec3 p, vec3 q, float h, vec3 col, float lean = 0) {  // an upright card of twigs from p to q
  const vec3 u = norm(q - p), n{-u.z, .5f, u.x}, o{-u.z * lean, h, u.x * lean};
  m.st = S(col, M_LEAF, .9f, 0, .5f);
  const uint32_t v = m.vert(p, norm(n), {0, 0});
  m.vert(q, norm(n), {1, 0}), m.vert(q + o, norm(n + vec3{0, 1, 0}), {1, 1}), m.vert(p + o, norm(n + vec3{0, 1, 0}), {0, 1});
  m.tri(v, v + 1, v + 2), m.tri(v, v + 2, v + 3);
}
// A border of autumn flowers along the edge of a lawn, a and b in the plan
void tuileries_bed(vec2 a, vec2 b, int seed) {
  static const unsigned C[] = {0xb83a28, 0xd8792c, 0xe0b040, 0xb45a86, 0xd8d0bc, 0x8a3148, 0x6b7a3c, 0x7a5a90};
  const vec2 d = b - a, u = norm(d), n{-u.y, u.x};
  const float L = len(d), step = nr ? 4 : 16;
  const int N = std::max(1, (int)roundf(L / step));
  Rng r(seed);
  auto P = [&](float t, float o, float y) { const vec2 q = a + u * t + n * o; return vec3{q.x, ground(q.x, q.y) + y, q.y}; };
  for (int i = 0; i < N; i++) {
    const float s0 = L * i / N, s1 = L * (i + 1) / N;
    m.st = S(nr ? 0x3c4a28 : 0x6a5c38, M_GRASS, .95f);  // clipped box round it
    for (float o : {-.95f, .75f}) {
      if (!nr && o > 0) break;
      const float w = nr ? .2f : 1.9f, h = nr ? .28f : .42f;
      const vec3 A = P(s0, o, h), B = P(s1, o, h), C_ = P(s1, o + w, h), D = P(s0, o + w, h), dn{0, -h - .2f, 0};
      m.quad(D, C_, B, A), m.quad(D + dn, C_ + dn, C_, D), m.quad(B + dn, A + dn, A, B);
      if (i == 0) m.quad(A + dn, D + dn, D, A);
      if (i == N - 1) m.quad(C_ + dn, B + dn, B, C_);
    }
    if (!nr) continue;
    m.st = S(0x4a3b2c, M_ROOF, .95f), m.quad(P(s0, .8f, .12f), P(s1, .8f, .12f), P(s1, -.8f, .12f), P(s0, -.8f, .12f));
    for (int j = 0; j < 9; j++) {
      const float t = lerp(s0, s1, (j + r.r(0, 1)) / 9), o = r.r(-.55f, .55f), e = r.r(0, PI);
      const vec3 q = P(t, o, .10f), w = vec3{cosf(e), 0, sinf(e)} * r.r(.30f, .45f);
      tuileries_leaf(q - w, q + w, r.r(.45f, .8f), rgb(C[(r.i(3) + i / 3 + seed) % 8]), r.r(-.15f, .15f));
    }
  }
}
// A lawn over an outline (x, z), laid on the land in strips: the two beds in the south that the map leaves out
void tuileries_lawn(const std::vector<vec2> &p) {
  float z0 = 1e9f, z1 = -1e9f;
  for (vec2 q : p) z0 = std::min(z0, q.y), z1 = std::max(z1, q.y);
  auto cut = [&](float z) {
    vec2 r{1e9f, -1e9f};
    for (size_t i = 0; i < p.size(); i++) { const vec2 a = p[i], b = p[(i + 1) % p.size()]; if ((a.y > z) != (b.y > z)) { const float x = a.x + (b.x - a.x) * (z - a.y) / (b.y - a.y); r = {std::min(r.x, x), std::max(r.y, x)}; } }
    return r;
  };
  m.st = tuileries_grass();
  const int nz = std::max(1, (int)roundf((z1 - z0) / (nr ? 4 : 10))), nx = nr ? 9 : 3;
  const float up = nr ? .09f : .14f;
  for (int j = 0; j < nz; j++) {
    const float a = lerp(z0, z1, (float)j / nz), b = lerp(z0, z1, (j + 1.f) / nz);
    const vec2 A = cut(j ? a : a + .05f), B = cut(j + 1 < nz ? b : b - .05f);
    for (int i = 0; i < nx; i++) {
      auto q = [&](vec2 e, float t, float z) { const float x = lerp(e.x, e.y, t); return vec3{x, ground(x, z) + up, z}; };
      const float t0 = (float)i / nx, t1 = (i + 1.f) / nx;
      m.quad(q(B, t0, b), q(B, t1, b), q(A, t1, a), q(A, t0, a));
    }
  }
}
void tuileries_tree(float x, float y, float z, int i, vec2 seen) {  // a chestnut on the high terraces, where those of the map would stand too low. seen: the side from which its trunk shows from afar
  const float h = 10.0f + (i * 37 % 10) * .3f, w = h * .33f, turn = i * 2.4f;
  if (nr) return k.treeAt(1, at({x, y, z}), turn, w, h);
  const Kit::TreeLook &l = Kit::treeLook(1);
  const float foot = l.foot * h * .1f;
  const vec3 p{x, y, z}, c = p + vec3{0, (foot + h) * .5f, 0}, o{0, (h - foot) * .58f, 0};
  if (len(seen) > 0) { const vec3 u{seen.y * .2f, 0, -seen.x * .2f}, up_{0, foot + h * .15f, 0}; m.st = S(l.bark, M_WOOD, .95f, 0, 1), m.quad(p - u, p + u, p + u + up_, p - u + up_); }
  m.st = S((rgb(l.leaf[0]) + rgb(l.leaf[1]) + rgb(l.leaf[2])) * (1 / 3.f), M_LEAF, .9f, 0, .5f);
  for (int j = 0; j < 2; j++) {
    const vec3 u = vec3{cosf(turn + j * PI * .5f), 0, sinf(turn + j * PI * .5f)} * (w * 1.12f), a = norm(u) * .75f, up_{0, .45f, 0};
    const uint32_t v = m.vert(c - u - o, norm(up_ - a), {(float)j, 0});
    m.vert(c + u - o, norm(up_ + a), {j + 1.f, 0}), m.vert(c + u + o, norm(up_ * 2.4f + a), {j + 1.f, 1}), m.vert(c - u + o, norm(up_ * 2.4f - a), {(float)j, 1});
    m.tri(v, v + 1, v + 2), m.tri(v, v + 2, v + 3);
  }
}

// ---- the raised walks along the two streets ----
// One stretch from za to zb, its top at y: the garden face at u0, the street face at u1. e0, e1: an open end, with stairs down into the gateway. Only what lies between p0 and p1 is drawn
void tuileries_walk(float s_, float u0, float u1, float za, float zb, float y, bool e0, bool e1, float p0, float p1, const std::vector<float> &stairs) {
  if (za < p0) za = p0, e0 = false;
  if (zb > p1) zb = p1, e1 = false;
  if (zb - za < .5f) return;
  const float x0 = std::min(s_ * u0, s_ * u1), x1 = std::max(s_ * u0, s_ * u1), xm = (x0 + x1) * .5f, G = s_ * u0, R = s_ * u1;
  const int n = nr ? std::max(1, (int)((zb - za) / 30)) : 1;
  m.st = tuileries_sand();
  for (int i = 0; i < n; i++) { const float a = lerp(za, zb, (float)i / n), b = lerp(za, zb, (i + 1.f) / n); m.quad({x0, y, b}, {x1, y, b}, {x1, y, a}, {x0, y, a}); }
  solid({x0, -1.5f, za}, {x1, y, zb});
  std::vector<vec2> gap;
  for (float z : stairs) {
    if (!nr || z < za + 3 || z > zb - 3) continue;
    gap.push_back(s_ > 0 ? vec2{z - 2.4f - za, z + 2.4f - za} : vec2{zb - z - 2.4f, zb - z + 2.4f});
    const float g = tuileries_span({G - s_ * 2.5f, z - 2.4f}, {G - s_ * 2.5f, z + 2.4f}).x - .02f, run = std::max(1.f, roundf((y - g) / .16f)) * .32f;
    steps(std::min(G, G - s_ * run), std::max(G, G - s_ * run), z - 2.4f, z + 2.4f, g, y, s_ > 0 ? 1 : 2, tuileries_trim(.004f));
    for (float e : {-1.f, 1.f}) tuileries_pillar(G - s_ * .1f, z + e * 2.95f, g - .5f, y + .98f);
  }
  if (s_ < 0) std::reverse(gap.begin(), gap.end());
  if (s_ > 0) tuileries_face({G, za}, {G, zb}, y, 1, gap), tuileries_face({R, zb}, {R, za}, y, 2);
  else tuileries_face({G, zb}, {G, za}, y, 1, gap), tuileries_face({R, za}, {R, zb}, y, 3);
  for (int e = 0; e < 2; e++) {
    if (!(e ? e1 : e0)) continue;
    const float z = e ? zb : za, o = e ? 1.f : -1.f, w = (x1 - x0) * .5f;
    const vec2 q{w - 2.6f, w + 2.6f};
    if (e) tuileries_face({x0, z}, {x1, z}, y, 1, {q});
    else tuileries_face({x1, z}, {x0, z}, y, 1, {q});
    const float g = tuileries_span({xm - 2.6f, z + o * 2.5f}, {xm + 2.6f, z + o * 2.5f}).x - .02f, run = std::max(1.f, roundf((y - g) / .16f)) * .32f;
    if (e) steps(xm - 2.6f, xm + 2.6f, z, z + run, g, y, 0, tuileries_trim(.004f));
    else steps(xm - 2.6f, xm + 2.6f, z - run, z, g, y, 3, tuileries_trim(.004f));
    for (float x : {xm - 3.15f, xm + 3.15f, x0 + .3f, x1 - .3f}) tuileries_pillar(x, z - o * .05f, g - .8f, y + .98f, .55f, fabsf(x - xm) < 4);
  }
}
// A gateway to the street between two stretches of the walk, from za to zb: a low wall with a fence on either side, two piers, and the leaves of the gate standing open
void tuileries_street(float s_, float u, float za, float zb) {
  const float x = s_ * (u - .3f), c = (za + zb) * .5f, half = 3.6f;
  for (float e : {-1.f, 1.f}) {
    const float z0 = c + e * (half + 1.1f), z1 = e < 0 ? za : zb, g = tuileries_span({x, z0}, {x, z1}).x, p = c + e * (half + .55f), a = std::min(z0, z1), b = std::max(z0, z1);
    m.st = tuileries_wall(), box({x - .22f, g - .6f, a}, {x + .22f, g + .62f, b}, 4 | 8 | 16 | 32), m.st = tuileries_trim(), box({x - .3f, g + .62f, a}, {x + .3f, g + .76f, b}, 16 | 32);
    solid({x - .25f, g - .6f, a}, {x + .25f, g + 3.0f, b}, SF_CONCRETE, true);
    { Turned t(*this, {x, 0, a}, PI / 2); tuileries_bars(0, b - a, g + .76f, g + 3.1f); }
    m.st = tuileries_wall(), box({x - .55f, g - .6f, p - .55f}, {x + .55f, g + 3.7f, p + .55f}, 4 | 8);
    m.st = tuileries_trim(), box({x - .72f, g + 3.4f, p - .72f}, {x + .72f, g + 3.75f, p + .72f}, nr ? 0 : 4);
    if (nr) box({x - .66f, g - .6f, p - .66f}, {x + .66f, g + .5f, p + .66f}, 4);
    solid({x - .6f, g - .6f, p - .6f}, {x + .6f, g + 5, p + .6f});
    tuileries_vase({x, g + 3.75f, p}, 1.25f);
    if (!nr) continue;
    const float q = c + e * (half - .1f), l0 = std::min(x - s_ * .6f, x - s_ * 4.0f), l1 = std::max(x - s_ * .6f, x - s_ * 4.0f);
    { Turned t(*this, {l0, 0, q}); tuileries_bars(0, l1 - l0, g + .08f, g + 3.0f); }
    solid({l0, g - .2f, q - .05f}, {l1, g + 3, q + .05f}, SF_METAL, true);
  }
}
void tuileries_walks(float p0, float p1, float only = 0) {
  struct W { float s_, u0, u1, za, zb, y; bool e0, e1; std::vector<float> st; };
  static const W w[] = {{-1, 156.5f, 168.5f, -333, -208, 1.35f, true, true, {-283}}, {-1, 156.5f, 168.5f, -192, -88, 1.35f, true, true, {-140}}, {-1, 156.5f, 168.5f, -72, 35, 1.35f, true, true, {-20}},
                        {-1, 156.5f, 168.5f, 51, TU_END, 1.35f, true, false, {105, 165}}, {1, 131, 156, -331, -217, 2.7f, true, true, {-283}}, {1, 131, 156, -203, 33, 2.25f, true, true, {-155, -60}},
                        {1, 131, 156, 49, TU_END, 1.7f, true, false, {92, 160}}};
  static const vec3 gate[] = {{-1, -208, -192}, {-1, -88, -72}, {-1, 35, 51}, {1, -217, -203}, {1, 33, 49}};
  for (auto &q : w)
    if (only == 0 || only == q.s_) tuileries_walk(q.s_, q.u0, q.u1, q.za, q.zb, q.y, q.e0, q.e1, p0, p1, q.st);
  for (vec3 q : gate)
    if (const float c = (q.y + q.z) * .5f; c >= p0 && c < p1 && (only == 0 || only == q.x)) tuileries_street(q.x, q.x < 0 ? 168.5f : 156, q.y, q.z);
}

// ---- the high terraces at the Place de la Concorde ----
// The Orangerie (by the river) and the Jeu de Paume: long halls for orange trees and for tennis, with fifteen tall windows a side and a temple front at either end
void tuileries_pavilion(float s_) {
  const float L = 40, D = 6.75f, cx = s_ * 124.5f, cz = 270, y = TU_H, top = 7.6f, fl = .020f;
  const Finish wall = stone(0xd2c7b1, .5f, fl), trim = carved(0xdcd2bf, fl), pane = S(0x232a30, M_METAL, .14f, 0, .85f), late = S(0x4a3b28, M_MONUMENT, .3f, .55f, 0);
  solid({cx - D, 0, cz - L}, {cx + D, y + 9.4f, cz + L});
  {
    Turned t(*this, {cx, y, cz}, PI / 2);
    const std::vector<vec2> ring = Site::box(-L, -D, L, D);
    m.st = trim;
    mould(ring, nr ? std::vector<vec2>{{.22f, -.5f}, {.22f, .55f}, {.08f, .68f}, {0, .70f}} : std::vector<vec2>{{.2f, -.5f}, {.2f, .6f}, {0, .62f}});
    if (nr) mould(ring, {{0, 6.05f}, {.14f, 6.10f}, {.14f, 6.32f}, {0, 6.36f}});
    cornice(ring, top, .62f, .95f);
    mould(ring, {{-.12f, top}, {-.12f, top + .55f}, {-.55f, top + .58f}, {-.55f, top + .05f}});
    m.st = zinc(0x9aa1a6), hip(-L + .5f, -D + .5f, L - .5f, D - .5f, top + .1f, 4.6f, 1.55f, zinc(0x9aa1a6));
    m.st = S(0x6f7e86, M_METAL, .2f, 0, .6f), gable(-L + 8, -1.6f, L - 8, 1.6f, top + 1.66f, .75f, true, trim);  // light from above for the pictures
    for (int e = 0; e < 2; e++) {
      Turned q(*this, {0, 0, 0}, e * PI);
      const int n = 15;
      const float P = 5, w = 2.7f, sill = .95f, sp = 4.25f;
      m.st = wall;
      for (float a : {-L, n * P * .5f}) m.quad({a, 0, D}, {a + L - n * P * .5f, 0, D}, {a + L - n * P * .5f, top - .9f, D}, {a, top - .9f, D});
      if (!nr) m.quad({-n * P * .5f, 0, D}, {n * P * .5f, 0, D}, {n * P * .5f, top - .9f, D}, {-n * P * .5f, top - .9f, D});
      else pierced(-n * P * .5f, n * P * .5f, 0, top - .9f, D, n, w, sill, sp);
      for (int i = 0; i < n; i++) {
        const float c = (i - (n - 1) * .5f) * P;
        const bool lit = s_ < 0 && (i * 7 + e * 3) % 5 < 2;
        if (!nr) {
          m.st = lit ? late : pane;
          sheet({{c - w * .5f, sill, D + .06f}, {c + w * .5f, sill, D + .06f}, {c + w * .5f, sp, D + .06f}, {c + w * .3f, sp + 1.08f, D + .06f}, {c - w * .3f, sp + 1.08f, D + .06f}, {c - w * .5f, sp, D + .06f}});
          continue;
        }
        m.st = trim, reveal(c, w, sill, sp, D - .5f, D, false, true, true);
        archPane(c, w, sill, sp, D - .5f, lit ? late : pane);
        m.st = S(0xb9b7ac, M_WOOD, .6f);
        for (float x : {-.45f, .45f}) box({c + x - .04f, sill, D - .5f}, {c + x + .04f, sp + 1.15f, D - .42f}, 16 | 4);
        for (float h : {2.0f, 3.1f, 4.2f}) box({c - w * .5f, h, D - .5f}, {c + w * .5f, h + .08f, D - .43f}, 16 | 1 | 2);
        m.st = trim, box({c - .22f, sp + 1.28f, D}, {c + .22f, sp + 1.80f, D + .2f}, 16);
      }
      m.st = trim;
      if (nr) for (int i = 0; i <= n; i++) pilaster({(i - n * .5f) * P, .7f, D}, .74f, 5.35f, .16f);
    }
  }
  for (int e = 0; e < 2; e++) {  // the two ends
    const float o = e ? -1.f : 1.f, z = cz + o * L;
    {
      Turned t(*this, {cx, y, z}, e * PI);
      m.st = wall;
      const float w = 3.0f, sp = 3.9f;
      pierced(-D, D, 0, top - .9f, 0, 1, w, .48f, sp), m.st = trim, reveal(0, w, .48f, sp, -.6f, 0), archPane(0, w, .48f, sp, -.6f, wood(0x3c4a40));
      m.st = trim;
      box({-5.9f, -.4f, 0}, {5.9f, .48f, 2.2f}, 16 | 4);
      for (float x : {-5.1f, -3.0f, 3.0f, 5.1f}) if (nr) column({x, .48f, 1.35f}, .38f, 5.9f, true); else box({x - .34f, .48f, 1.05f}, {x + .34f, 6.4f, 1.65f}, 4 | 8 | 16);
      box({-5.8f, 6.38f, 0}, {5.8f, 7.2f, 2.0f}, 16);
      box({-6.2f, 7.2f, 0}, {6.2f, top + .05f, 2.4f}, 16);
      pediment(-5.9f, 5.9f, top + .05f, 2.0f, -1.2f, 2.2f, .34f);
      if (nr) {
        box({-5.8f, 6.72f, 2.0f}, {5.8f, 6.80f, 2.08f}, 16);
        m.st = tuileries_marble();
        figure({0, top + .1f, 1.95f}, 1.75f, 0, SEATED);
        for (float x : {-1.f, 1.f}) m.cyl({x * .7f, top + .35f, 1.9f}, {x * 2.4f, top + .75f, 1.9f}, .30f, .16f, 7), m.ball({x * 2.9f, top + .42f, 1.9f}, {.42f, .30f, .25f}, 7, 5), m.ball({x * 3.7f, top + .30f, 1.9f}, {.34f, .22f, .2f}, 7, 4);
        for (float x : {-4.1f, 4.1f}) opening({x, 1.6f, 0}, 1.0f, 2.4f, false, pane, .16f, .10f);
      }
    }
    for (float x : {-5.1f, -3.0f, 3.0f, 5.1f}) solidRound({cx + x, 0, z + o * 1.35f}, .48f, y, y + 7);
    solid({cx - 5.9f, y - .4f, std::min(z, z + o * 2.2f)}, {cx + 5.9f, y + .48f, std::max(z, z + o * 2.2f)});
    if (e) steps(cx - 5.9f, cx + 5.9f, z - 3.16f, z - 2.2f, y, y + .48f, 3, trim);
    else steps(cx - 5.9f, cx + 5.9f, z + 2.2f, z + 3.16f, y, y + .48f, 0, trim);
  }
}
void tuileries_west(float s_) {
  auto P = [&](vec2 q) { return vec2{s_ * q.x, q.y}; };
  auto Q = [&](vec3 a, vec3 b, vec3 c, vec3 d) { for (vec3 *q : {&a, &b, &c, &d}) q->x *= s_; if (s_ > 0) m.quad(a, b, c, d); else m.quad(d, c, b, a); };
  // the middle line of the ramp: straight on beside the terrace, round a bend, and up to the front
  struct Station { vec2 c, n; float s, y; };  // n: to the outer side, away from the basin
  std::vector<Station> r;
  const float A = .607f, R = 30, W = 4.4f, U = s_ < 0 ? 101.9f : 102.5f;
  auto add = [&](vec2 c, float a) { r.push_back({c, {cosf(a), sinf(a)}, r.empty() ? 0 : r.back().s + len(c - r.back().c), 0}); };
  const int na = nr ? 6 : 3, ns = nr ? 6 : 2;
  add({U, 212}, 0);
  for (int i = 0; i <= na; i++) add(vec2{U - R + R * cosf(A * i / na), 243 + R * sinf(A * i / na)}, A * i / na);
  const vec2 b0 = r.back().c, dir{-sinf(A), cosf(A)};
  for (int i = 1; i <= ns; i++) add(b0 + dir * (72.f * i / ns), A);
  const int N = (int)r.size() - 1;
  const float rise = 14;
  for (auto &q : r) { const vec2 w = P(q.c); q.y = std::max(ground(w.x, w.y) + .04f, lerp(ground(s_ * U, 212 + rise), TU_H, std::max(0.f, (q.s - rise) / (r[N].s - rise)))); }
  auto off = [&](int i, float o) { return r[i].c + r[i].n * o; };
  auto V = [](vec2 p, float y) { return vec3{p.x, y, p.y}; };
  const float low = tuileries_span(P({101, 212}), P({50, 320})).x - .9f;
  for (int i = 0; i < N; i++) {
    const float y0 = r[i].y, y1 = r[i + 1].y, h = .88f;
    m.st = tuileries_sand(), Q(V(off(i + 1, -W), y1), V(off(i + 1, W), y1), V(off(i, W), y0), V(off(i, -W), y0));
    m.st = tuileries_wall();  // its parapet on the side of the basin
    Q(V(off(i, -W), low), V(off(i + 1, -W), low), V(off(i + 1, -W), y1 + h), V(off(i, -W), y0 + h));
    Q(V(off(i + 1, -W + .42f), y1), V(off(i, -W + .42f), y0), V(off(i, -W + .42f), y0 + h), V(off(i + 1, -W + .42f), y1 + h));
    m.st = tuileries_trim();
    Q(V(off(i + 1, -W - .08f), y1 + h + .12f), V(off(i + 1, -W + .5f), y1 + h + .12f), V(off(i, -W + .5f), y0 + h + .12f), V(off(i, -W - .08f), y0 + h + .12f));
    if (nr) Q(V(off(i, -W - .08f), y0 + h - .08f), V(off(i + 1, -W - .08f), y1 + h - .08f), V(off(i + 1, -W - .08f), y1 + h + .12f), V(off(i, -W - .08f), y0 + h + .12f)), Q(V(off(i + 1, -W + .5f), y1 + h - .08f), V(off(i, -W + .5f), y0 + h - .08f), V(off(i, -W + .5f), y0 + h + .12f), V(off(i + 1, -W + .5f), y1 + h + .12f));
    if (!nr) continue;
    const vec2 c = P((r[i].c + r[i + 1].c) * .5f), e = P(r[i + 1].c) - P(r[i].c), pc = P((off(i, -W + .21f) + off(i + 1, -W + .21f)) * .5f);
    const float L = len(e), an = atan2f(e.y, e.x), over = i + 1 < N ? .25f : 0, k_ = (y1 - y0) / L;
    const vec3 w = at({c.x, 0, c.y});
    k.solid(SOL_WEDGE, {w.x, 0, w.z}, {L * .5f + over, 0, W}, yaw + an, base + low, base + y0 - k_ * over, base + y1 + k_ * over, SF_CONCRETE);
    solidTurned({pc.x, 0, pc.y}, L * .5f + .1f, .24f, an, low, (y0 + y1) * .5f + 1.0f, SF_CONCRETE, true);
  }
  // the terrace itself: its outline runs from the head of the ramp along the front, the street and back, and down the outer side of the ramp
  const float uo = s_ < 0 ? 167.f : 156.f;
  std::vector<vec2> p{off(N, -W), {17, 326}, {17, 341.5f}, {142, 341.5f}, {150, 332}};
  if (s_ < 0) p.push_back({159, 322}), p.push_back({159, 300}), p.push_back({167, 290});
  else p.push_back({156, 320});
  p.push_back({uo, TU_END}), p.push_back({U + W, TU_END}), p.push_back({U + W, 212});
  const int side = (int)p.size() - 3;  // the stretch with the stairs begins here
  for (int i = 1; i <= N; i++) p.push_back(off(i, W));
  std::vector<vec2> o;
  for (vec2 q : p) o.push_back(P(q));
  m.st = tuileries_sand(), prism(o, 0, TU_H, true, false);
  // the stairs: from the garden, from the promenade on that side, from the raised walk along the street
  struct St { float a, b, z, y; };
  const float gs = tuileries_span(P({110, 195}), P({122, 195})).x - .02f, gm = tuileries_span(P({136, 194.5f}), P({146, 194.5f})).x - .02f;
  std::vector<St> st{{112, 120, 194.6f, gs}};
  if (s_ < 0) st.push_back({136, 146, 194.6f, gm}), st.push_back({159.5f, 165.5f, 196.6f, 1.35f});
  else st.push_back({138, 149, 197.4f, 1.7f});
  if (nr) for (auto &q : st) {
    steps(std::min(s_ * q.a, s_ * q.b), std::max(s_ * q.a, s_ * q.b), q.z, TU_END, q.y, TU_H, 3, tuileries_trim(.005f));
    for (float e : {q.a - .55f, q.b + .55f}) if (e < uo - .6f) tuileries_pillar(s_ * e, TU_END - .1f, q.y - 1, TU_H + .98f);
  }
  // walls and balustrades
  for (int i = 0; i + 1 < (int)p.size(); i++) {
    vec2 a = o[i], b = o[i + 1];
    std::vector<vec2> gap;
    if (i == side) for (int j = (int)st.size() - 1; j >= 0; j--) gap.push_back({uo - st[j].b, uo - st[j].a});
    if (s_ < 0) { std::swap(a, b); const float L = len(b - a); for (auto &q : gap) q = {L - q.y, L - q.x}; std::reverse(gap.begin(), gap.end()); }
    tuileries_face(a, b, TU_H, i > 3 && i < side ? 2 : 1, gap);
  }
  auto S_ = [&](std::vector<vec2> q) { for (vec2 &v : q) v = P(v); solidPrism(q, -1.5f, TU_H); };
  S_({{17, 326}, off(N, -W), off(N, W), {off(N, W).x, 341.5f}, {17, 341.5f}}), S_({off(N, W), {106, off(N, W).y}, {106, 341.5f}, {off(N, W).x, 341.5f}});
  if (s_ > 0) S_({{106, TU_END}, {156, TU_END}, {156, 320}, {150, 332}, {142, 341.5f}, {106, 341.5f}});
  else S_({{106, TU_END}, {159, TU_END}, {159, 322}, {150, 332}, {142, 341.5f}, {106, 341.5f}}), S_({{159, TU_END}, {167, TU_END}, {167, 290}, {159, 300}});
  for (int i = 1; i < N; i++) S_({off(i, W), off(i + 1, W), {U + W, off(i + 1, W).y}, {U + W, off(i, W).y}});
  if (nr)  // flat piers in the long wall along the street
    for (int i = 0; i < 9; i++) {
      const float z = 206 + i * (s_ < 0 ? 10.2f : 13.5f);
      m.st = tuileries_trim(), box({s_ * (uo + .06f) - .1f, -1, z - .55f}, {s_ * (uo + .06f) + .1f, TU_H + 1.02f, z + .55f}, 4 | (s_ > 0 ? 1 : 2));
    }
  // the front to the square: flat piers in the wall, vases over some of them
  for (int i = 0; i < 9; i++) {
    const float u = 24.5f + i * 13.6f;
    if (nr) m.st = tuileries_trim(), box({s_ * u - .6f, -1, 341.5f}, {s_ * u + .6f, TU_H - .22f, 341.66f}, 16 | 4 | 8);
    if (i % (nr ? 2 : 4) == 0) m.st = tuileries_trim(), box({s_ * u - .5f, TU_H, 340.8f}, {s_ * u + .5f, TU_H + 1.15f, 341.75f}, 4), tuileries_vase({s_ * u, TU_H + 1.15f, 341.28f}, 1.3f);
  }
  for (int i : {0, N}) { const vec2 a = P(off(i, -W + .2f)); tuileries_pillar(a.x, a.y, low, r[i].y + 1.35f, .7f); }
  { const vec2 a = P(off(N, W + .3f)), b = P({U + W + .2f, 211.6f}); tuileries_pillar(a.x, a.y, TU_H - 1, TU_H + 1.35f, .7f), tuileries_pillar(b.x, b.y, low, TU_H + 1.2f, .7f); }
  tuileries_pavilion(s_);
  // lawns up here, and rows of chestnuts
  auto lawn = [&](std::vector<vec2> q) { for (vec2 &v : q) v = P(v); m.st = tuileries_grass(), prism(q, 0, TU_H + .05f, true, false); };
  lawn({{103.4f, 265}, {103.4f, 317}, {67, 317}});
  int t = s_ < 0 ? 100 : 200;
  auto row = [&](vec2 a, vec2 b, float every, vec2 seen = {0, 0}) { const int n = (int)(len(b - a) / every); for (int i = 0; i <= n; i++) { const vec2 q = P(a + (b - a) * ((float)i / n)); tuileries_tree(q.x, TU_H, q.y, t++, seen); } };
  row({109, 206}, {109, 318}, 5.6f), row({141, 208}, {141, 320}, 5.4f), row({151.5f, 208}, {151.5f, 318}, 5.4f, {s_, 0});
  row({25, 331.5f}, {136, 331.5f}, 5.8f), row({24, 337}, {135, 337}, 5.8f, {0, 1});
  row(off(na + 1, W + 2.6f), off(N, W + 2.6f), 5.8f);
  // marbles on the terrace
  for (float z : {216.f, 324.f}) for (float u : {118.f, 131.f}) {
    if (!nr) break;
    const float x = s_ * u;
    m.st = tuileries_trim(), box({x - .62f, TU_H, z - .62f}, {x + .62f, TU_H + 1.2f, z + .62f}, 4), solid({x - .62f, TU_H, z - .62f}, {x + .62f, TU_H + 3.4f, z + .62f});
    tuileries_vase({x, TU_H + 1.2f, z}, 1.5f);
  }
  if (nr) lamp({s_ * 124.5f, TU_H + 6, 316}, vec3{1, .76f, .46f} * 8, 26);
}

// ---- the gate to the Place de la Concorde ----
// Fame with her trumpet (who = 0) or Mercury with his staff (1) on a winged horse that leaps over a heap of arms; p: the top of the pillar, looking along +z turned by turn
void tuileries_pegasus(vec3 p, float turn, int who) {
  Turned t(*this, p, turn);
  m.st = tuileries_marble(.030f);
  const int n = nr ? 10 : 5;
  auto limb = [&](vec3 a, vec3 b, float r0, float r1) { m.cyl(a, b, r0, r1, nr ? 8 : 4, false); };
  limb({0, 1.62f, -.85f}, {0, 1.98f, .70f}, .46f, .44f);
  m.ball({0, 2.0f, .72f}, {.45f, .52f, .50f}, n, nr ? 7 : 4), m.ball({0, 1.62f, -.85f}, {.48f, .54f, .52f}, n, nr ? 7 : 4);
  limb({0, 2.15f, .85f}, {0, 3.05f, 1.35f}, .36f, .20f), limb({0, 3.08f, 1.26f}, {0, 2.74f, 1.86f}, .20f, .10f);
  for (float x : {-1.f, 1.f}) {
    limb({x * .24f, 1.5f, -.95f}, {x * .30f, .80f, -1.18f}, .24f, .12f), limb({x * .30f, .80f, -1.18f}, {x * .28f, 0, -.92f}, .12f, .09f);
    limb({x * .24f, 1.85f, .95f}, {x * .30f, 1.72f + x * .15f, 1.62f}, .19f, .11f), limb({x * .30f, 1.72f + x * .15f, 1.62f}, {x * .28f, 1.05f + x * .15f, 1.50f}, .10f, .07f);
    const int F = nr ? 5 : 2;  // the wings, in feathers
    for (int i = 0; i < F; i++) {
      const float f = (float)i / F, g_ = (i + 1.2f) / F;
      const vec3 a{x * .42f, 2.35f - f * .35f, .35f - f * .7f}, b{x * .42f, 2.35f - g_ * .35f, .35f - g_ * .7f}, c{x * (1.05f + g_ * .15f), 3.55f - g_ * 1.5f, -1.15f - g_ * .65f}, d{x * (1.05f + f * .15f), 3.85f - f * 1.5f, -1.05f - f * .65f};
      m.quad(a, b, c, d), m.quad(d, c, b, a);
    }
  }
  // arms and flags under its belly, which carry the marble
  box({-.62f, 0, -.75f}, {.62f, .45f, 1.15f}, 4), limb({0, .3f, .15f}, {0, 1.75f, .10f}, .60f, .36f);
  // the rider
  limb({0, 2.0f, -.12f}, {0, 2.95f, -.06f}, .27f, .22f), m.ball({0, 3.26f, 0}, {.16f, .20f, .18f}, n, nr ? 6 : 4);
  if (!nr) { limb({.2f, 2.8f, 0}, {.35f, 3.45f, 1.0f}, .10f, .12f); return; }
  limb({0, 1.75f, -1.25f}, {0, 1.45f, -1.72f}, .13f, .17f), limb({0, 1.45f, -1.72f}, {0, .45f, -1.62f}, .17f, .05f);
  for (float x : {-.08f, .08f}) m.cyl({x, 3.12f, 1.24f}, {x * 1.3f, 3.34f, 1.24f}, .05f, .01f, 4, false);
  for (int i = 0; i < 5; i++) m.ball({0, 2.42f + i * .16f, .80f + i * .09f}, {.08f, .16f, .14f}, 6, 4);  // the mane
  for (float x : {-1.f, 1.f}) limb({x * .18f, 2.08f, 0}, {x * .52f, 1.86f, .42f}, .17f, .13f), limb({x * .52f, 1.86f, .42f}, {x * .54f, 1.22f, .25f}, .12f, .08f);
  limb({-.24f, 2.82f, 0}, {-.42f, 2.45f, .25f}, .10f, .08f), limb({-.42f, 2.45f, .25f}, {-.15f, 2.35f, .60f}, .08f, .06f);
  limb({.24f, 2.82f, 0}, {.52f, 3.12f, .25f}, .10f, .08f), limb({.52f, 3.12f, .25f}, {.30f, 3.36f, .52f}, .08f, .06f);
  m.quad({-.22f, 2.9f, -.2f}, {.22f, 2.9f, -.2f}, {.55f, 2.35f, -1.05f}, {-.35f, 2.2f, -1.1f}), m.quad({-.35f, 2.2f, -1.1f}, {.55f, 2.35f, -1.05f}, {.22f, 2.9f, -.2f}, {-.22f, 2.9f, -.2f});  // a cloak in the wind
  if (who) limb({.30f, 3.0f, .55f}, {.30f, 4.1f, .55f}, .035f, .035f), m.ball({.30f, 4.0f, .55f}, {.16f, .10f, .05f}, 7, 4), m.ball({.30f, 3.72f, .55f}, {.12f, .09f, .05f}, 7, 4), m.ball({0, 3.44f, 0}, {.24f, .05f, .24f}, 8, 4);
  else limb({.10f, 3.24f, .22f}, {.42f, 3.62f, 1.55f}, .03f, .05f), limb({.42f, 3.62f, 1.55f}, {.47f, 3.68f, 1.78f}, .05f, .16f);
  for (float x : {-1.f, 1.f}) m.ball({x * .60f, .42f, .55f}, {.12f, .40f, .40f}, 8, 6);
}
void tuileries_gate() {
  const float z = 341.0f;
  for (float s_ : {-1.f, 1.f}) {
    const float g = tuileries_span({s_ * 4, z}, {s_ * 18, z}).x, px = s_ * 16.6f, yt = 5.35f;
    // the pillar with the horse
    m.st = tuileries_wall(.016f), box({px - 1.35f, g - 1, 336.9f}, {px + 1.35f, yt - .5f, 342.7f}, 4 | 8);
    solid({px - 1.45f, g - 1, 336.8f}, {px + 1.45f, yt + 3.5f, 342.8f});
    m.st = tuileries_trim(.018f);
    { const std::vector<vec2> ring = Site::box(px - 1.35f, 336.9f, px + 1.35f, 342.7f); cornice(ring, yt, .34f, .55f), mould(ring, {{.18f, g - 1}, {.18f, g + .55f}, {0, g + .65f}}); }
    m.quad({px - 1.6f, yt, 342.95f}, {px + 1.6f, yt, 342.95f}, {px + 1.6f, yt, 336.65f}, {px - 1.6f, yt, 336.65f});
    if (nr) box({px - .95f, 1.35f, 342.7f}, {px + .95f, 4.3f, 342.78f}, 16);
    tuileries_pegasus({px, yt, 339.9f}, s_ * .10f, s_ > 0);
    // the inner pier with a vase, the leaf of the great gate, the fence beside it with its small door
    const float ix = s_ * 5.6f;
    m.st = tuileries_wall(.014f), box({ix - .65f, g - 1, z - .65f}, {ix + .65f, g + 4.1f, z + .65f}, 4 | 8);
    m.st = tuileries_trim(.016f), box({ix - .85f, g + 3.75f, z - .85f}, {ix + .85f, g + 4.15f, z + .85f}, nr ? 0 : 4);
    if (nr) box({ix - .78f, g - 1, z - .78f}, {ix + .78f, g + .5f, z + .78f}, 4);
    solid({ix - .7f, g - 1, z - .7f}, {ix + .7f, g + 5.8f, z + .7f});
    tuileries_vase({ix, g + 4.15f, z}, 1.6f);
    auto fence = [&](float u0, float u1) {
      const float x0 = std::min(s_ * u0, s_ * u1), x1 = std::max(s_ * u0, s_ * u1);
      m.st = tuileries_wall(), box({x0, g - .6f, z - .2f}, {x1, g + .55f, z + .2f}, 4 | 1 | 2);
      { Turned t(*this, {x0, 0, z}); tuileries_bars(0, x1 - x0, g + .55f, g + 3.6f); }
      solid({x0, g - .6f, z - .2f}, {x1, g + 3.6f, z + .2f}, SF_METAL, true);
    };
    fence(6.25f, 9.4f), fence(12.0f, 15.25f);
    if (!nr) continue;
    auto leaf = [&](float x, float L, float h, bool crown) {  // an open leaf, turned into the garden
      { Turned t(*this, {x, 0, z - .3f - L}, PI / 2); tuileries_bars(0, L, g + .08f, g + h); }
      m.st = tuileries_iron(), box({x - .03f, g + .1f, z - .3f - L}, {x + .03f, g + .75f, z - .3f}, 16 | 32);
      if (crown) for (int i = 0; i < 3; i++) m.st = tuileries_gilt(), m.ball({x, g + h * .62f, z - .3f - L * (.2f + .3f * i)}, {.035f, .22f, .22f}, 7, 5);
      solid({x - .06f, g - .2f, z - .3f - L}, {x + .06f, g + h, z - .3f}, SF_METAL, true);
    };
    leaf(s_ * 4.9f, 4.6f, 4.0f, true), leaf(s_ * 11.9f, 2.4f, 3.0f, false);
  }
  if (nr) lamp({0, 5.5f, 344}, vec3{1, .76f, .46f} * 9, 28);
}

// ---- in the wood ----
// A small cafe: a green hut with a counter and a zinc roof; its tables stand about under the trees
void tuileries_cafe(float x, float z, float turn, int seed) {
  const vec2 c_{cosf(turn), sinf(turn)};
  auto W = [&](float a, float b) { return vec2{x + c_.x * a - c_.y * b, z + c_.y * a + c_.x * b}; };
  const vec2 g = tuileries_span(W(-4, -3), W(4, 3));
  const Finish green = S(0x2c5140, M_WOOD, .55f), pale = S(0xd8d2be, M_WOOD, .6f);
  {
    Turned t(*this, {x, g.y, z}, turn);
    m.st = S(0x8d877c, M_PLAIN, .9f), box({-3.7f, -.8f, -2.3f}, {3.7f, .12f, 2.5f}, 4);
    m.st = green;
    box({-3.4f, .12f, -2.0f}, {3.4f, 2.9f, .9f}, 4 | 8), box({-3.4f, 2.35f, .9f}, {3.4f, 2.9f, 2.1f}, 4 | 16);
    m.st = zinc(0x8f979b), hip(-4.1f, -2.7f, 4.1f, 2.8f, 2.9f, 2.75f, 1.0f, zinc(0x8f979b));
    m.st = green, m.quad({-4.1f, 2.9f, -2.7f}, {4.1f, 2.9f, -2.7f}, {4.1f, 2.9f, 2.8f}, {-4.1f, 2.9f, 2.8f});
    m.st = S(0x4a3b28, M_MONUMENT, .35f, .55f, 0), box({-2.9f, 1.15f, .9f}, {2.9f, 2.3f, .96f}, 16);  // the open hatch, lit in the evening
    if (nr) {
      for (float e : {-3.25f, -1.1f, 1.1f, 3.25f}) m.st = green, box({e - .07f, .12f, 1.9f}, {e + .07f, 2.4f, 2.04f}, 4 | 8);
      m.st = S(0x9a9488, M_METAL, .35f, 0, .6f), box({-3.2f, 1.02f, .9f}, {3.2f, 1.10f, 1.5f}, 16);
      m.st = pale;
      for (int i = 0; i < 7; i++) box({-3.05f + i * .9f, .3f, .9f}, {-2.35f + i * .9f, .92f, .94f}, 16);
      for (int i = 0; i < 6; i++) for (float e : {-1.f, 1.f}) box({-3.0f + i * 1.05f, .5f, e < 0 ? -2.04f : .9f}, {-2.2f + i * 1.05f, 2.5f, e < 0 ? -2.0f : .9f}, e < 0 ? 32 : 63);
      Rng r(seed);
      static const unsigned C[] = {0xc83a2a, 0xe0b040, 0x3a7a50, 0xe8e0d0, 0x7a3020, 0x2f5a9a};
      for (int i = 0; i < 16; i++) { const float a = -2.6f + i * .35f; m.st = S(C[r.i(6)], M_PLAIN, .4f), m.cyl({a, 1.10f, 1.05f}, {a, 1.10f + r.r(.18f, .34f), 1.05f}, .05f, .03f, 5); }
    }
  }
  solidTurned({W(0, -.55f).x, 0, W(0, -.55f).y}, 3.4f, 1.45f, turn, g.x - .8f, g.y + 3.9f, SF_WOOD);
  if (!nr) return;
  static const vec2 T[] = {{-3.6f, 5.2f}, {-.6f, 6.0f}, {2.6f, 5.0f}, {-2.2f, 8.6f}, {1.4f, 9.0f}, {4.6f, 7.8f}};
  for (int i = 0; i < 6; i++) { const vec2 q = W(T[i].x, T[i].y); k.prop(i % 3 == 1 ? PR_PARASOL : PR_CAFESET, at({q.x, ground(q.x, q.y), q.y}), yaw + turn + i * 1.3f); }
  lamp({W(0, 3).x, g.y + 2.7f, W(0, 3).y}, vec3{1, .70f, .38f} * 5, 13);
}
// The oak of bronze that lies on the lawn as the great storm left it, torn out with its roots
void tuileries_oak(vec2 a, vec2 b) {
  const float g = ground(a.x, a.y);
  const vec3 p{a.x, g + 1.05f, a.y}, q{b.x, ground(b.x, b.y) + .5f, b.y}, u = norm(q - p), w = norm(cross(u, vec3{0, 1, 0}));
  m.st = bronze(0x4a4030);
  const int n = nr ? 9 : 5;
  const float L = len(q - p);
  m.cyl(p, p + u * (L * .55f), .55f, .36f, n), m.cyl(p + u * (L * .55f), q, .36f, .07f, n, false);
  solidTurned({(p.x * 3 + q.x) * .25f, 0, (p.z * 3 + q.z) * .25f}, L * .25f, .5f, atan2f(u.z, u.x), g - .3f, g + 1.5f, SF_METAL);
  Rng r(77);
  for (int i = 0; i < (nr ? 11 : 5); i++) {  // the roots stand up like a wheel
    const float t = TAU * i / (nr ? 11 : 5) + r.r(-.2f, .2f), R = r.r(1.0f, 1.7f);
    const vec3 e = w * cosf(t) + vec3{0, 1, 0} * sinf(t), m0 = p + e * .3f, m1 = m0 + e * (R * .5f) - u * .35f, m2 = m1 + e * (R * .5f) + w * r.r(-.4f, .4f);
    m.cyl(m0, m1, .26f, .15f, nr ? 6 : 4, false), m.cyl(m1, m2, .15f, .03f, nr ? 5 : 3, false);
  }
  if (!nr) return;
  for (int i = 0; i < 12; i++) {  // the branches
    const float t = .35f + i * .052f, l = r.r(1.4f, 3.2f), sd = i & 1 ? 1.f : -1.f;
    const vec3 o = p + u * (L * t), e = norm(u * .8f + w * sd * r.r(.5f, .9f) + vec3{0, r.r(-.02f, .5f), 0}), h = o + e * (l * .55f), f = h + norm(e + vec3{r.r(-.4f, .4f), r.r(0, .5f), r.r(-.4f, .4f)}) * (l * .5f);
    m.cyl(o, h, .15f, .08f, 5, false), m.cyl(h, f, .08f, .015f, 4, false);
  }
}
// By the two basins in the wood: a runner of marble where the water curves in, and round the far end a bench of the days of the Revolution
void tuileries_exedra(float s_) {
  const float x = s_ > 0 ? 36.8f : -37.9f, zc = -94.5f;
  tuileries_statue(x, -64.6f, s_ * .5f, 1);
  const int n = nr ? 12 : 5;
  for (int i = 0; i < n; i++) {
    auto V = [&](float t, float r_) { const float a = lerp(PI * 1.12f, PI * 1.88f, t); return vec2{x + cosf(a) * r_, zc + sinf(a) * r_}; };
    const float t0 = (float)i / n, t1 = (i + 1.f) / n;
    const vec2 a = V(t0, 9.6f), b = V(t1, 9.6f), c = V(t1, 10.2f), d = V(t0, 10.2f), e = V(t1, 10.4f), f = V(t0, 10.4f), h = (a + c) * .5f;
    const float g = ground(h.x, h.y);
    auto U = [&](vec2 q, float y) { return vec3{q.x, g + y, q.y}; };
    m.st = tuileries_marble(.004f);
    m.quad(U(b, -.4f), U(a, -.4f), U(a, .46f), U(b, .46f)), m.quad(U(a, .46f), U(d, .46f), U(c, .46f), U(b, .46f));
    m.quad(U(c, .46f), U(d, .46f), U(d, 1.12f), U(c, 1.12f)), m.quad(U(d, 1.12f), U(f, 1.12f), U(e, 1.12f), U(c, 1.12f)), m.quad(U(f, -.4f), U(e, -.4f), U(e, 1.12f), U(f, 1.12f));
    if (i == 0) m.quad(U(a, -.4f), U(d, -.4f), U(d, .46f), U(a, .46f)), m.quad(U(d, -.4f), U(f, -.4f), U(f, 1.12f), U(d, 1.12f));
    if (i == n - 1) m.quad(U(c, -.4f), U(b, -.4f), U(b, .46f), U(c, .46f)), m.quad(U(e, -.4f), U(c, -.4f), U(c, 1.12f), U(e, 1.12f));
    const vec2 k_ = b - a;
    solidTurned({h.x, 0, h.y}, len(k_) * .5f + .05f, .32f, atan2f(k_.y, k_.x), g - .4f, g + .46f, SF_CONCRETE, true);
  }
}
void tuileries() {
  static const float Z[] = {-345, -235, -120, 0, 120, 345};
  static const vec2 rivers[] = {{27, 176}, {-27, 176}, {34, 247}, {-34, 247}};
  if (part < 4) {
    const float z0 = Z[part], z1 = Z[part + 1];
    tuileries_walks(z0, z1), tuileries_basins(z0, z1);
    for (int i = 0; i < 10; i++) {  // marbles and vases by turns along the great avenue
      const float z = -110 + i * 28;
      if (z < z0 || z >= z1) continue;
      for (float s_ : {-1.f, 1.f}) tuileries_statue(s_ > 0 ? 11.4f : -12.8f, z, -s_ * PI / 2, i % 2 ? 4 : (i / 2 + (s_ > 0)) % 4 == 1 ? 1 : (i / 2 + (s_ > 0)) % 4 == 3 ? 2 : 0);
    }
  }
  if (part == 0) {
    // the end towards the Louvre: low balustrades with openings, so that one looks down the whole length
    for (float s_ : {-1.f, 1.f})
      for (int i = 0; i < 2; i++) {
        const float a = i ? 71.f : 17.f, b = i ? (s_ > 0 ? 124.f : 114.f) : 61.f;
        const int n = 3;
        for (int j = 0; j < n; j++) {
          const float u0 = lerp(a, b, (float)j / n), u1 = lerp(a, b, (j + 1.f) / n), x0 = std::min(s_ * u0, s_ * u1), x1 = std::max(s_ * u0, s_ * u1);
          const vec2 g = tuileries_span({x0, -336.5f}, {x1, -336.5f});
          m.st = tuileries_wall(), box({x0, g.x - .5f, -336.8f}, {x1, g.y + .32f, -336.2f}, 4);
          m.st = tuileries_trim(), balustrade({x0, g.y + .32f, -336.5f}, {x1, g.y + .32f, -336.5f}, .85f, .56f);
          solid({x0, g.x - .5f, -336.8f}, {x1, g.y + 1.17f, -336.2f}, SF_CONCRETE, true);
        }
        for (float u : {a, b}) tuileries_pillar(s_ * u, -336.5f, ground(s_ * u, -336.5f) - .6f, ground(s_ * u, -336.5f) + 1.5f);
      }
    tuileries_lawn({{69.5f, -235.1f}, {69.6f, -263.6f}, {72.2f, -264.3f}, {85.6f, -280.2f}, {116, -280.1f}, {116, -235.1f}});
    tuileries_lawn({{37, -235.1f}, {34.1f, -238.6f}, {25.5f, -245.9f}, {17, -250.3f}, {13, -257.8f}, {13.8f, -280.9f}, {46.6f, -280.1f}, {60, -264}, {61.9f, -263.6f}, {61.9f, -235.1f}});
    tuileries_bed({-15.6f, -321}, {-15.6f, -288}, 1), tuileries_bed({12.2f, -288}, {12.2f, -321}, 2), tuileries_bed({-17, -288}, {-48, -288}, 3), tuileries_bed({48, -288}, {14, -288}, 4);
    tuileries_bed({-15.6f, -279}, {-15.0f, -260}, 5), tuileries_bed({15.2f, -260}, {15.6f, -279}, 6), tuileries_bed({-113, -288}, {-84, -288}, 7), tuileries_bed({124, -288}, {84, -288}, 8);
    tuileries_chairs({-65.8f, -283}, 12, false, 10, 21), tuileries_chairs({66.4f, -283.4f}, 12, false, 10, 22);
    for (float s_ : {-1.f, 1.f}) tuileries_statue(s_ * 17.5f, -327, 0, 2), tuileries_statue(s_ > 0 ? 66.4f : -65.8f, -262, PI, 0);
  }
  if (part == 1) {
    std::vector<vec2> at_;
    for (int i = 0; i < 8; i++) {
      const float a = PI * (.14f + .24f * (i % 4 == 0 ? 0 : i % 4 == 1 ? 1 : i % 4 == 2 ? 2 : 3)) + (i > 3 ? PI : 0);
      const vec2 q{-1.2f + cosf(a) * 35.5f, -210.7f + sinf(a) * 35.5f};
      at_.push_back(q), tuileries_statue(q.x, q.y, atan2f(-1.2f - q.x, -210.7f - q.y), i % 4 == 0 || i % 4 == 3 ? (i > 3 ? 1 : 0) : 3);
    }
    tuileries_chairs({-1.2f, -210.7f}, 20.6f, false, 17, 23, at_);
    tuileries_lawn({{69.4f, -219.6f}, {69.5f, -234.9f}, {116, -234.9f}, {116, -219.6f}}), tuileries_lawn({{46.5f, -220.3f}, {42.6f, -224}, {39.4f, -231}, {37, -234.9f}, {61.9f, -234.9f}, {61.9f, -219.6f}});
    tuileries_bed({-14.6f, -161}, {-14.6f, -135}, 11), tuileries_bed({11.8f, -135}, {11.8f, -161}, 12), tuileries_bed({-60, -135}, {-16, -135}, 13), tuileries_bed({13, -135}, {62, -135}, 14);
    tuileries_bed({-113, -135}, {-71, -135}, 15), tuileries_bed({73, -135}, {118, -135}, 16), tuileries_bed({-71, -199}, {-113, -199}, 17), tuileries_bed({118, -199}, {73, -199}, 18);
    for (float s_ : {-1.f, 1.f}) tuileries_statue(s_ > 0 ? 67 : -65.8f, -168, -s_ * PI / 2, s_ > 0 ? 0 : 1), tuileries_statue(s_ > 0 ? 67 : -65.8f, -128, PI, 4);
  }
  if (part == 2) {
    for (float s_ : {-1.f, 1.f}) tuileries_exedra(s_);
    tuileries_cafe(-90, -2, 0, 5), tuileries_oak({90, 9}, {95, -13});
  }
  if (part == 3) tuileries_cafe(95, 68, PI / 2 * 0 + PI, 6);
  if (part == 4) {
    tuileries_basins(150, 345), tuileries_gate();
    std::vector<vec2> skip;
    for (int i = 0; i < 4; i++) tuileries_river(rivers[i].x, rivers[i].y, (i < 2 ? 0 : PI) + (i % 2 ? .6f : -.6f), i), skip.push_back(rivers[i]);
    for (int i = 0; i < 4; i++) for (float s_ : {-1.f, 1.f}) {  // busts of the seasons and heroes along the way to the gate
      const vec2 q{s_ * (14.5f + (i == 3 ? 6 : 0)), 258 + i * 18.f};
      tuileries_statue(q.x, q.y, -s_ * PI / 2, i == 3 ? 4 : (i + (s_ > 0)) % 3 == 0 ? 1 : (i + (s_ > 0)) % 3 == 1 ? 0 : 2);
      if (i == 0) skip.push_back(q);
    }
    tuileries_chairs({0, 209.9f}, 31.5f, true, 28, 24, skip);
  }
  if (part > 4) {
    const float s_ = part == 5 ? -1 : 1;
    tuileries_walks(120, TU_END, s_), tuileries_west(s_);
  }
}
