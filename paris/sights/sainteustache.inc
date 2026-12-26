// The church Saint-Eustache, begun in 1532: the body of a Gothic cathedral in the dress of the Renaissance, all its arches round. x = 0 is the axis of the nave; the front of 1754, with one
// tower built and one left off, looks at the narrow Rue du Jour (z = 51), the chapel behind the round choir ends at z = -50; the famous side with the rose looks south over the garden of the Halles (+x).
//   part 0 the front and the nave; 1 the transept, the choir and its chapels.
static constexpr float SE_C = 18.0f, SE_A = 13.0f, SE_N = 7.6f;                      // the walls of the chapels, of the aisles, of the nave: how far from the axis
static constexpr float SE_Y1 = 11.0f, SE_Y2 = 21.0f, SE_Y3 = 34.6f, SE_R = 46.0f;    // their cornices, and the ridge of the roof
static constexpr float SE_Z1 = 10.0f, SE_Z0 = -4.0f, SE_AZ = -23.8f, SE_ZB = 42.0f;  // the transept lies between these two; the middle of the round choir; the back of the front
Finish sainteustache_wall() const { return stone(0xc6bba6, .42f, .015f); }
Finish sainteustache_trim() const { return carved(0xd5cbb7, .017f); }
Finish sainteustache_deep() const { return carved(0x8f8470, .012f); }
Finish sainteustache_glass() const { return S(nr ? 0x2b2f36 : 0x3d4044, M_METAL, .32f, 0, .55f); }
// A flat bar of stone w wide along a line in the wall (x, y), its face at z, d thick (0: only its face)
void sainteustache_bar(const std::vector<vec2> &p, float w, float z, float d, bool ring = false) {
  const int n = (int)p.size(), N = ring ? n : n - 1;
  auto off = [&](int i) {
    const vec2 a = ring || i > 0 ? norm(p[i % n] - p[(i + n - 1) % n]) : norm(p[1] - p[0]), b = ring || i + 1 < n ? norm(p[(i + 1) % n] - p[i % n]) : a, na{-a.y, a.x}, nb{-b.y, b.x}, q = na + nb;
    return q * (w * .5f / std::max(.4f, dot(q, na)));
  };
  for (int i = 0; i < N; i++) {
    const vec2 a = p[i], b = p[(i + 1) % n], oa = off(i), ob = off(ring ? (i + 1) % n : i + 1), A = a - oa, B = b - ob, C = b + ob, D = a + oa;
    m.quad({A.x, A.y, z}, {B.x, B.y, z}, {C.x, C.y, z}, {D.x, D.y, z});
    if (d > 0) m.quad({D.x, D.y, z}, {C.x, C.y, z}, {C.x, C.y, z - d}, {D.x, D.y, z - d}), m.quad({A.x, A.y, z - d}, {B.x, B.y, z - d}, {B.x, B.y, z}, {A.x, A.y, z});
  }
}
static std::vector<vec2> sainteustache_circle(vec2 c, float r, int n, float a0 = 0) {
  std::vector<vec2> p;
  for (int i = 0; i < n; i++) p.push_back(c + vec2{cosf(a0 + TAU * i / n), sinf(a0 + TAU * i / n)} * r);
  return p;
}
static std::vector<vec2> sainteustache_bow(float c, float w, float sill, float sp, int n) {  // the line round an arched opening, from its right foot over the top to its left one
  std::vector<vec2> p;
  if (sill < sp - .05f) p.push_back({c + w * .5f, sill});
  for (int j = 0; j <= n; j++) p.push_back({c + cosf(PI * j / n) * w * .5f, sp + sinf(PI * j / n) * w * .5f});
  if (sill < sp - .05f) p.push_back({c - w * .5f, sill});
  return p;
}
void sainteustache_disc(vec2 c, float r, float z, int n) {
  std::vector<vec3> p;
  for (vec2 q : sainteustache_circle(c, r, n)) p.push_back({q.x, q.y, z});
  sheet(p);
}
// One bay of wall in the present frame, its face at z = 0, with a tall round-headed window in which slim bars part the glass into `lights` lancets under a circle
void sainteustache_window(float P, float y0, float y1, float w, float sill, float top, int lights, float deep = .7f, bool frame = true, bool rich = true) {
  const float sp = top - w * .5f, q = P * .5f;
  m.st = sainteustache_wall();
  if (!nr || !rich) {  // from afar, and on the north side, which nobody sees for the houses
    m.quad({-q, y0, 0}, {q, y0, 0}, {q, y1, 0}, {-q, y1, 0}), saintsulpice_pane(0, w, sill, sp, nr ? .05f : .16f, sainteustache_glass());
    if (nr) { m.st = sainteustache_trim(), sainteustache_bar(sainteustache_bow(0, w + .3f, sill, sp, 6), .34f, .12f, .12f); for (int i = 1; i < lights; i++) { const float x = -w * .5f + w * i / lights; m.quad({x - .08f, sill, .09f}, {x + .08f, sill, .09f}, {x + .08f, sp + w * .3f, .09f}, {x - .08f, sp + w * .3f, .09f}); } }
    return;
  }
  const int seg = 8;
  auto face = [&](float ax, float ay, float bx, float by, float cx, float cy, float dx, float dy) { m.quad({ax, ay, 0}, {bx, by, 0}, {cx, cy, 0}, {dx, dy, 0}); };
  const float l = -w * .5f, r = w * .5f;
  face(-q, y0, l, y0, l, y1, -q, y1), face(r, y0, q, y0, q, y1, r, y1), face(l, y0, r, y0, r, sill, l, sill);
  m.quad({l, sill, 0}, {l, sill, -deep}, {l, sp, -deep}, {l, sp, 0}), m.quad({r, sill, -deep}, {r, sill, 0}, {r, sp, 0}, {r, sp, -deep}), m.quad({l, sill, 0}, {r, sill, 0}, {r, sill, -deep}, {l, sill, -deep});
  for (int j = 0; j < seg; j++) {
    const vec2 a = arch((float)j / seg, w, false), b = arch((j + 1.f) / seg, w, false);
    face(a.x, sp + a.y, b.x, sp + b.y, b.x, y1, a.x, y1), m.quad({a.x, sp + a.y, -deep}, {b.x, sp + b.y, -deep}, {b.x, sp + b.y, 0}, {a.x, sp + a.y, 0});
  }
  saintsulpice_pane(0, w, sill, sp, -deep, sainteustache_glass());
  m.st = sainteustache_trim();
  const float z = -deep + .16f, k_ = w / lights, sl = sp - k_ * .35f;  // where the lancets spring
  for (int i = 1; i < lights; i++) { const float x = l + k_ * i; m.quad({x - .08f, sill, z}, {x + .08f, sill, z}, {x + .08f, sl, z}, {x - .08f, sl, z}), m.quad({x - .08f, sill, z - .16f}, {x - .08f, sill, z}, {x - .08f, sl, z}, {x - .08f, sl, z - .16f}), m.quad({x + .08f, sill, z}, {x + .08f, sill, z - .16f}, {x + .08f, sl, z - .16f}, {x + .08f, sl, z}); }
  for (int i = 0; i < lights; i++) sainteustache_bar(sainteustache_bow(l + k_ * (i + .5f), k_, sl, sl, 4), .15f, z, 0);
  if (lights > 2) {
    const float R = w * .16f;
    sainteustache_bar(sainteustache_circle({0, sp + w * .30f}, R, 8), .15f, z, 0, true);
    for (float e : {-1.f, 1.f}) sainteustache_bar(sainteustache_circle({e * w * .26f, sp + w * .09f}, R * .72f, 6), .13f, z, 0, true);
  } else sainteustache_bar(sainteustache_circle({0, sp + w * .20f}, w * .17f, 8), .14f, z, 0, true);
  if (!frame) return;
  sainteustache_bar(sainteustache_bow(0, w + .5f, sill, sp, 8), .30f, .12f, .12f);
  box({-.22f, top + .1f, 0}, {.22f, top + .8f, .26f}, 16 | 4), box({l - .5f, sill - .3f, 0}, {r + .5f, sill, .22f}, 16);
}
// The open parapet over a cornice: P long, its foot at y
void sainteustache_rail(float P, float y, float z, float h = 1.15f, bool rich = true) {
  m.st = sainteustache_trim();
  const float q = P * .5f;
  if (!nr || !rich) { m.quad({-q, y, z}, {q, y, z}, {q, y + h, z}, {-q, y + h, z}); return; }
  box({-q, y, z - .2f}, {q, y + .16f, z}, 1 | 2 | 4 | 16), box({-q, y + h - .2f, z - .24f}, {q, y + h, z + .06f}, 1 | 2 | 16);
  const int n = std::max(2, (int)roundf(P / .66f));
  for (int i = 0; i < n; i++) { const float x = -q + P * (i + .5f) / n; m.quad({x - .14f, y + .16f, z - .06f}, {x + .14f, y + .16f, z - .06f}, {x + .14f, y + h - .2f, z - .06f}, {x - .14f, y + h - .2f, z - .06f}); }
}
void sainteustache_pinnacle(vec3 p, float w, float h, bool rich = true) {  // a square stone lantern with a pointed cap and a knob
  const float a = w * .5f, b = h * .52f;
  m.st = sainteustache_trim();
  if (!nr || !rich) { const vec3 T = p + vec3{0, h, 0}; for (int i = 0; i < 4; i++) { const float u = PI / 4 + i * PI / 2, v = u + PI / 2, r = a * 1.6f; sheet({p + vec3{cosf(v) * r, 0, sinf(v) * r}, p + vec3{cosf(u) * r, 0, sinf(u) * r}, T}); } return; }
  box(p + vec3{-a, 0, -a}, p + vec3{a, b, a}, 4 | 8);
  box(p + vec3{-a - .14f, b, -a - .14f}, p + vec3{a + .14f, b + .22f, a + .14f});
  m.cyl(p + vec3{0, b + .22f, 0}, p + vec3{0, b + .22f + (h - b) * .30f, 0}, a * .95f, a * .55f, 6, false), m.cyl(p + vec3{0, b + .22f + (h - b) * .30f, 0}, p + vec3{0, h - .2f, 0}, a * .55f, .06f, 6, false), m.ball(p + vec3{0, h - .1f, 0}, {.17f, .2f, .17f}, 6, 4);
}
// A flying buttress in the present frame, along z: its back runs straight from the pier at z1, height y1, up to the wall at z0, height y0; its underside is hollow
void sainteustache_flyer(float z1, float y1, float z0, float y0, float t) {
  const int n = nr ? 6 : z1 > 15 ? 1 : 2;
  const float a = t * .5f, foot = y1 - 2.6f, head = y0 - 1.0f;
  auto up = [&](float u) { return vec2{lerp(z1, z0, u), lerp(y1, y0, u)}; };
  auto lo = [&](float u) { return vec2{lerp(z1, z0, u), foot + (head - foot) * sinf(u * PI * .5f)}; };
  m.st = sainteustache_wall();
  for (int i = 0; i < n; i++) {
    const vec2 A = up((float)i / n), B = up((i + 1.f) / n), c = lo((float)i / n), d = lo((i + 1.f) / n);
    m.quad({a, c.y, c.x}, {a, d.y, d.x}, {a, B.y, B.x}, {a, A.y, A.x}), m.quad({-a, d.y, d.x}, {-a, c.y, c.x}, {-a, A.y, A.x}, {-a, B.y, B.x});
    if (nr) m.quad({-a, c.y, c.x}, {-a, d.y, d.x}, {a, d.y, d.x}, {a, c.y, c.x});
  }
  m.st = sainteustache_trim();
  const vec2 A = up(0), B = up(1);
  const float k_ = nr ? a + .12f : a, e = nr ? .24f : 0;
  m.quad({-k_, A.y + e, A.x}, {k_, A.y + e, A.x}, {k_, B.y + e, B.x}, {-k_, B.y + e, B.x});
  if (nr) m.quad({k_, A.y, A.x}, {k_, B.y, B.x}, {k_, B.y + e, B.x}, {k_, A.y + e, A.x}), m.quad({-k_, B.y, B.x}, {-k_, A.y, A.x}, {-k_, A.y + e, A.x}, {-k_, B.y + e, B.x});
}
// What stands between two bays, in a frame at the axis whose z is the way out: a pier before the chapels, over it the lower arch, a second pier on the aisles, the upper arch
void sainteustache_buttress(float low, float rc, float ra, float rn, bool rich = true) {
  m.st = sainteustache_wall();
  box({-.62f, low, rc - .3f}, {.62f, SE_Y1 - .7f, rc + .95f}, 4 | 8 | 16);
  box({-.6f, SE_Y1 - .2f, rc - 2.6f}, {.6f, 18.95f, rc + .55f}, 4);
  m.st = sainteustache_trim();
  if (nr && rich) {
    box({-.80f, low, rc - .2f}, {.80f, 1.5f, rc + 1.2f}, 4 | 16), box({-.74f, 9.9f, rc - .2f}, {.74f, SE_Y1 + .1f, rc + 1.15f}, 16);
    for (int j = 0; j < 2; j++) {  // a flat pilaster on its brow, a niche with a small roof
      const float y = j ? 12.2f : 1.5f, z = j ? rc + .55f : rc + .95f, Y = j ? 18.0f : 9.9f;
      box({-.36f, y, z}, {.36f, Y, z + .12f}, 16 | 4), box({-.46f, Y - .5f, z}, {.46f, Y, z + .22f}, 16);
    }
    box({-.75f, 18.6f, rc - 2.75f}, {.75f, 19.0f, rc + .72f});
  }
  if (nr || rich) sainteustache_pinnacle({0, 18.95f, rc - .4f}, 1.1f, 4.0f, rich), sainteustache_flyer(rc - 2.6f, 17.6f, ra - .05f, 19.6f, .9f);
  m.st = sainteustache_wall(), box({-.55f, SE_Y2 - .4f, ra - 1.3f}, {.55f, 26.4f, ra + .35f}, 4);
  if (nr && rich) m.st = sainteustache_trim(), box({-.68f, 26.2f, ra - 1.45f}, {.68f, 26.55f, ra + .5f}), box({-.34f, 22.6f, ra + .35f}, {.34f, 25.8f, ra + .46f}, 16);
  sainteustache_pinnacle({0, 26.4f, ra - .2f}, 1.0f, 3.6f, rich);
  sainteustache_flyer(ra - 1.3f, 26.0f, rn - .05f, 31.4f, .85f);
}
// One bay from the ground to the eaves in the same frame: chapel, aisle and nave each with its window, its cornice and parapet. p*: how wide each is, r*: how far from the axis, w*: its window
void sainteustache_bay(float low, float pc, float rc, float wc, float pa, float ra, float wa, float pn, float rn, float wn, bool rich = true) {
  const Finish flat_ = lead(0x7a8288);
  struct Row { float p, r, w, y0, y1, sill, top; int n; float in; } R[3] = {{pc, rc, wc, low, SE_Y1, 2.9f, 9.0f, wc > 3 ? 3 : 2, 0}, {pa, ra, wa, SE_Y1 - .3f, SE_Y2, 12.9f, 19.0f, wa > 2.6f ? 3 : 2, 0}, {pn, rn, wn, SE_Y2 - .3f, SE_Y3, 23.1f, 32.4f, wn > 3.4f ? 4 : 2, 0}};
  for (int i = 0; i < 3; i++) {
    const Row &q = R[i];
    { Turned t(*this, {0, 0, q.r});
      if (q.w > 0) sainteustache_window(q.p, q.y0, q.y1 - .3f, q.w, q.sill, q.top, q.n, .7f, true, rich);
      else m.st = sainteustache_wall(), m.quad({-q.p * .5f, q.y0, 0}, {q.p * .5f, q.y0, 0}, {q.p * .5f, q.y1 - .3f, 0}, {-q.p * .5f, q.y1 - .3f, 0});
      m.st = sainteustache_trim();
      const std::vector<vec2> line{{-q.p * .5f, 0}, {q.p * .5f, 0}};
      if (nr && rich) mould(line, {{0, q.y1 - 1.0f}, {.12f, q.y1 - .95f}, {.14f, q.y1 - .7f}, {.5f, q.y1 - .4f}, {.6f, q.y1 - .1f}, {.6f, q.y1}, {-.3f, q.y1 + .02f}}, false);
      else mould(line, {{0, q.y1 - .9f}, {.5f, q.y1 - .3f}, {.5f, q.y1}}, false);
      if (nr && rich && i == 0) mould(line, {{.18f, low}, {.18f, 1.3f}, {0, 1.45f}}, false);
      sainteustache_rail(q.p, q.y1, .3f, 1.15f, rich); }
    if (i < 2) { const Row &n = R[i + 1]; m.st = flat_, m.quad({-q.p * .5f, q.y1 + .1f, q.r + .2f}, {q.p * .5f, q.y1 + .1f, q.r + .2f}, {n.p * .5f, q.y1 + 1.3f, n.r}, {-n.p * .5f, q.y1 + 1.3f, n.r}); }
  }
}
// A round window of radius R in the present frame: rings of petals round an eye, the glass `deep` behind the wall
void sainteustache_rose(vec2 c, float R, float deep, bool rich = true) {
  m.st = sainteustache_glass();
  if (!nr || !rich) {
    sainteustache_disc(c, R, nr ? .06f : .16f, 10);
    m.st = sainteustache_trim(), sainteustache_bar(sainteustache_circle(c, R, 10), .6f, .30f, 0, true), sainteustache_bar(sainteustache_circle(c, R * .5f, 6), .4f, .28f, 0, true);
    return;
  }
  sainteustache_disc(c, R, -deep, 28);
  m.st = sainteustache_trim();
  const auto p = sainteustache_circle(c, R, 28);
  for (int i = 0; i < 28; i++) { const vec2 a = p[i], b = p[(i + 1) % 28]; m.quad({a.x, a.y, -deep}, {a.x, a.y, 0}, {b.x, b.y, 0}, {b.x, b.y, -deep}); }
  const float f = -deep + .24f;
  sainteustache_bar(sainteustache_circle(c, R + .2f, 28), .46f, .20f, .2f, true), sainteustache_bar(sainteustache_circle(c, R - .14f, 28), .28f, f, 0, true);
  sainteustache_bar(sainteustache_circle(c, R * .16f, 10), .15f, f, 0, true), sainteustache_bar(sainteustache_circle(c, R * .56f, 24), .17f, f + .04f, 0, true);
  for (int k_ = 0; k_ < 2; k_++) {
    const int n = k_ ? 16 : 8;
    const float r0 = k_ ? R * .58f : R * .18f, r1 = k_ ? R * .95f : R * .55f, h = std::min((r1 - r0) * .5f, PI * r1 / n);
    for (int i = 0; i < n; i++) {
      auto P = [&](float t, float r) { return c + vec2{cosf(TAU * (i + t) / n), sinf(TAU * (i + t) / n)} * r; };
      sainteustache_bar({P(0, r0), P(0, r1 - h)}, .13f, f, 0), sainteustache_bar({P(1, r1 - h), P(.8f, r1 - h * .35f), P(.5f, r1), P(.2f, r1 - h * .35f), P(0, r1 - h)}, .13f, f, 0);
      if (k_) sainteustache_bar(sainteustache_circle(P(0, r1 - h * .18f), h * .20f, 5), .08f, f, 0, true);
    }
  }
}
// One end of the transept, in a frame at the axis whose z is the way out: a portal under rings of figures, a row of windows, the rose under a great arch, a gable; a stair turret on either side
void sainteustache_transept(float low, bool south) {
  const bool rich = nr && south;  // the northern one stands in a blind alley behind houses
  const float R = 20.0f, H = 6.2f, TW = 7.35f;  // its face; half its width; the middle of the turrets
  const Finish wall = sainteustache_wall(), trim = sainteustache_trim(), deep = sainteustache_deep(), door = wood(0x54301f), statue = carved(0xb9ae98, .017f);
  Turned at_(*this, {0, 0, R});
  // ---- the portal ----
  const float w = 6.4f, sp = 5.7f, D = 2.2f, y1 = 10.4f;
  m.st = wall;
  if (rich) {
    const int seg = 12;
    m.quad({-H, low, 0}, {-w * .5f, low, 0}, {-w * .5f, y1, 0}, {-H, y1, 0}), m.quad({w * .5f, low, 0}, {H, low, 0}, {H, y1, 0}, {w * .5f, y1, 0});
    for (int j = 0; j < seg; j++) { const vec2 a = arch((float)j / seg, w, false), b = arch((j + 1.f) / seg, w, false); m.quad({a.x, sp + a.y, 0}, {b.x, sp + b.y, 0}, {b.x, y1, 0}, {a.x, y1, 0}); }
    for (int i = 0; i < 4; i++) {  // four rings, each a little smaller and further back
      const float a = w - i * .62f, b = a - .62f, z = -D * i / 4, Z = -D * (i + 1) / 4;
      m.st = i & 1 ? wall : trim;
      reveal(0, a, low, sp, Z, z, false, true, false);
      for (float e : {-1.f, 1.f}) { const float l = e < 0 ? -a * .5f : b * .5f, r = e < 0 ? -b * .5f : a * .5f; m.quad({l, low, Z}, {r, low, Z}, {r, sp, Z}, {l, sp, Z}); }
      for (int j = 0; j < seg; j++) { const vec2 u = arch((float)j / seg, 1, false), v = arch((j + 1.f) / seg, 1, false); m.quad({u.x * b, sp + u.y * b, Z}, {v.x * b, sp + v.y * b, Z}, {v.x * a, sp + v.y * a, Z}, {u.x * a, sp + u.y * a, Z}); }
      if (i & 1) { m.st = statue; for (int j = 1; j < 9; j++) { const float t = PI * j / 9; const vec3 p{cosf(t) * (a * .5f - .16f), sp + sinf(t) * (a * .5f - .16f), z - .12f}; m.ball(p, {.13f, .2f, .13f}, 5, 4); } }
      if (i == 1 || i == 2) for (float e : {-1.f, 1.f}) m.st = trim, box({e * (a * .5f - .15f) - .2f, 1.1f, Z}, {e * (a * .5f - .15f) + .2f, 1.7f, Z + .5f}), m.st = statue, louvre_man({e * (a * .5f - .16f), 1.7f, Z + .28f}, 2.1f, -e * .5f, i + (e > 0)), m.st = trim, box({e * (a * .5f - .15f) - .22f, 4.1f, Z}, {e * (a * .5f - .15f) + .22f, 4.7f, Z + .5f});
    }
    const float b = w - 2.48f;
    m.st = deep, saintsulpice_pane(0, b, low, sp, -D, deep);
    for (float e : {-1.f, 1.f}) {
      m.st = door, m.quad({e > 0 ? .2f : -b * .5f, low, -D + .04f}, {e > 0 ? b * .5f : -.2f, low, -D + .04f}, {e > 0 ? b * .5f : -.2f, 4.6f, -D + .04f}, {e > 0 ? .2f : -b * .5f, 4.6f, -D + .04f});
      m.st = wood(0x40241a); for (int i = 0; i < 3; i++) box({e * 1.07f - .55f, .5f + i * 1.35f, -D + .04f}, {e * 1.07f + .55f, 1.55f + i * 1.35f, -D + .10f}, 16);
    }
    m.st = trim, box({-.2f, low, -D}, {.2f, 4.6f, -D + .4f}, 16 | 4), box({-b * .5f, 4.6f, -D}, {b * .5f, 5.0f, -D + .3f}, 16);
    m.st = statue, figure({0, 2.2f, -D + .55f}, 2.1f, 0), m.st = trim, box({-.3f, 1.9f, -D + .3f}, {.3f, 2.2f, -D + .85f});
    m.st = sainteustache_glass(), saintsulpice_pane(0, b - .5f, 5.0f, sp, -D + .05f, sainteustache_glass());
    m.st = trim, sainteustache_bar({{0, 5.0f}, {0, sp + b * .4f}}, .14f, -D + .14f, 0);
    for (float e : {-.25f, .25f}) sainteustache_bar(sainteustache_circle({e * b * .85f, sp + .35f}, .42f, 8), .12f, -D + .14f, 0, true);
    sainteustache_bar(sainteustache_bow(0, w + .5f, sp, sp, 14), .42f, .22f, .22f);
    for (float e : {-1.f, 1.f}) {  // a pilaster and a niche on either side
      m.st = trim, box({e * 4.05f - .32f, low, 0}, {e * 4.05f + .32f, 9.2f, .3f}, 16 | 4), box({e * 4.05f - .42f, 8.6f, 0}, {e * 4.05f + .42f, 9.2f, .42f}, 16);
      box({e * 5.1f - .5f, 3.0f, 0}, {e * 5.1f + .5f, 3.5f, .55f}, 16), box({e * 5.1f - .5f, 6.3f, 0}, {e * 5.1f + .5f, 7.2f, .55f}, 16);
      m.st = statue, louvre_man({e * 5.1f, 3.5f, .28f}, 2.5f, 0, e > 0);
    }
  } else {
    m.quad({-H, low, 0}, {H, low, 0}, {H, y1, 0}, {-H, y1, 0});
    saintsulpice_pane(0, w, low, sp, nr ? .06f : .16f, deep), saintsulpice_pane(0, w - 2.6f, low, 3.2f, nr ? .12f : .32f, door);
    if (nr) m.st = trim, sainteustache_bar(sainteustache_bow(0, w + .5f, low, sp, 10), .5f, .22f, .22f);
  }
  m.st = trim;
  const std::vector<vec2> line{{-H, 0}, {H, 0}};
  auto band = [&](float y, float out) { if (nr) mould(line, {{0, y - .9f}, {.12f, y - .85f}, {.15f, y - .6f}, {out * .85f, y - .35f}, {out, y - .1f}, {out, y}, {0, y + .02f}}, false); else mould(line, {{0, y - .8f}, {out, y - .2f}, {out, y}}, false); };
  band(y1 + .2f, .65f);
  // ---- the row of windows over it ----
  const float g0 = y1 + .2f, g1 = 16.8f, P = 2 * H / 3;
  for (int i = 0; i < 3; i++) { Turned t(*this, {-H + P * (i + .5f), 0, 0}); sainteustache_window(P, g0 - .2f, g1, 2.7f, 11.9f, 15.9f, 2, .6f, false, south); }
  sainteustache_rail(2 * H, g0, .5f, 1.0f, south);
  m.st = trim, band(g1 + .3f, .55f);
  if (rich) for (int i = 0; i <= 3; i++) pilaster({-H + P * i + (i == 0 ? .3f : i == 3 ? -.3f : 0), g0, 0}, .55f, g1 - g0 - .5f, .22f);
  // ---- the rose, deep under its arch ----
  const float h0 = g1 + .3f, h1 = 30.2f, W = 10.8f, SP = 23.6f, dz = rich ? 1.3f : 0;
  const vec2 c{0, 22.9f};
  const float RR = 4.5f;
  m.st = wall;
  if (rich) {
    pierced(-H, H, h0 - .3f, h1, 0, 1, W, h0, SP), reveal(0, W, h0, SP, -dz, 0, false, true, true);
    { Turned t(*this, {0, 0, -dz});
      m.st = wall;
      const int n = 28;  // the wall round the rose
      auto Q = [&](int i, bool out) { const float a = TAU * i / n, x = cosf(a), y = sinf(a); vec2 q = c + vec2{x, y} * RR; if (out) { const float k_ = std::min(W * .5f / std::max(.001f, fabsf(x)), (y > 0 ? 29.2f - c.y : c.y - h0) / std::max(.001f, fabsf(y))); q = c + vec2{x, y} * k_; } return vec3{q.x, q.y, 0}; };
      for (int i = 0; i < n; i++) m.quad(Q(i, false), Q(i, true), Q(i + 1, true), Q(i + 1, false));
      sainteustache_rose(c, RR, .55f); }
    m.st = trim, sainteustache_bar(sainteustache_bow(0, W + .3f, h0, SP, 14), .34f, .16f, .16f);
    for (float e : {-1.f, 1.f}) for (float y : {18.3f, 27.6f}) { m.st = trim, m.cyl({e * 4.25f, y, -dz}, {e * 4.25f, y, -dz + .12f}, .5f, .42f, 10); }
  } else {
    m.quad({-H, h0 - .3f, 0}, {H, h0 - .3f, 0}, {H, h1, 0}, {-H, h1, 0});
    sainteustache_rose(c, RR, 0, false);
  }
  m.st = trim, band(h1 + .6f, .7f);
  sainteustache_rail(2 * H, h1 + .6f, .55f, 1.3f, south);
  // ---- the gable, set a little back, with a small rose; on its point the stag with the cross between its antlers ----
  const float zg = -1.1f, y0 = h1 + .6f, GY = SE_R + .9f;
  m.st = wall, sheet({{-H - 1.4f, y0, zg}, {H + 1.4f, y0, zg}, {H + 1.4f, y0 + 2.8f, zg}, {0, GY, zg}, {-H - 1.4f, y0 + 2.8f, zg}});
  m.st = trim;
  for (float e : {-1.f, 1.f}) {  // its sloping edges
    const vec3 a{e * (H + 1.6f), y0 + 2.6f, 0}, b{0, GY, 0}, u{0, .5f, 0};
    auto Z = [](vec3 q, float z) { return vec3{q.x, q.y, z}; };
    const vec3 L = e < 0 ? a : b, Q = e < 0 ? b : a;
    m.quad(Z(L, zg + .3f), Z(Q, zg + .3f), Z(Q + u, zg + .3f), Z(L + u, zg + .3f)), m.quad(Z(L + u, zg + .3f), Z(Q + u, zg + .3f), Z(Q + u, zg - .7f), Z(L + u, zg - .7f)), m.quad(Z(Q, zg - .7f), Z(L, zg - .7f), Z(L + u, zg - .7f), Z(Q + u, zg - .7f));
    if (rich) for (int i = 0; i < 6; i++) { const vec3 q = lerp(a, b, (i + .5f) / 6); m.ball({q.x, q.y + .75f, zg - .1f}, {.24f, .34f, .24f}, 6, 4); }
  }
  { Turned t(*this, {0, 0, zg});
    if (rich) {
      m.st = sainteustache_glass(), sainteustache_disc({0, 36.6f}, 1.75f, .05f, 18), m.st = trim, sainteustache_bar(sainteustache_circle({0, 36.6f}, 1.9f, 18), .4f, .2f, .2f, true);
      sainteustache_bar(sainteustache_circle({0, 36.6f}, .5f, 8), .14f, .12f, 0, true);
      for (int i = 0; i < 8; i++) { const vec2 d{cosf(TAU * i / 8), sinf(TAU * i / 8)}; sainteustache_bar({vec2{0, 36.6f} + d * .5f, vec2{0, 36.6f} + d * 1.7f}, .13f, .12f, 0); }
      box({-4.8f, 33.6f, 0}, {4.8f, 33.95f, .25f}, 16);
      for (float x : {-3.2f, 3.2f}) m.st = trim, opening({x, 34.3f, 0}, .8f, 2.0f, true, sainteustache_glass(), .2f, .12f);
    } else m.st = sainteustache_glass(), sainteustache_disc({0, 36.6f}, 1.75f, nr ? .06f : .16f, 6); }
  if (rich) {
    m.st = statue;
    const vec3 p{0, GY + .5f, zg - .2f};
    m.cyl(p, p + vec3{0, .8f, 0}, .5f, .34f, 8), m.cyl(p + vec3{0, .7f, 0}, p + vec3{0, 1.6f, .15f}, .26f, .20f, 7), m.ball(p + vec3{0, 1.75f, .34f}, {.19f, .22f, .36f}, 7, 5);
    for (float e : {-1.f, 1.f}) m.cyl(p + vec3{e * .1f, 1.9f, .15f}, p + vec3{e * .5f, 2.5f, .05f}, .06f, .05f, 5), m.cyl(p + vec3{e * .5f, 2.5f, .05f}, p + vec3{e * .42f, 3.2f, .1f}, .05f, .02f, 5), m.cyl(p + vec3{e * .32f, 2.2f, .1f}, p + vec3{e * .20f, 2.75f, .3f}, .045f, .02f, 5);
    box(p + vec3{-.05f, 1.9f, .05f}, p + vec3{.05f, 3.3f, .15f}), box(p + vec3{-.28f, 2.75f, .05f}, p + vec3{.28f, 2.87f, .15f});
  }
  // ---- the turrets with their stairs ----
  for (float e : {-1.f, 1.f}) {
    const vec3 p{e * TW, 0, -.65f};
    const int n = nr ? 14 : 5;
    m.st = wall, lathe(p, {{1.72f, low}, {1.72f, 31.0f}, {1.55f, 31.05f}, {1.55f, 37.4f}}, n);
    m.st = trim;
    if (nr) {
      for (float y : {1.4f, y1, g1, 23.6f, h1 + .4f, 37.4f}) lathe({p.x, y, p.z}, {{1.6f, -.5f}, {1.86f, -.35f}, {2.02f, -.05f}, {2.02f, .1f}, {1.5f, .14f}}, n);
      if (rich) for (int i = 0; i < 7; i++) { const float a = PI * (i + .5f) / 7; box({p.x + cosf(a) * 1.70f - .10f, 1.6f, p.z + sinf(a) * 1.70f - .10f}, {p.x + cosf(a) * 1.70f + .10f, h1, p.z + sinf(a) * 1.70f + .10f}, 4 | 8 | 16); }
      m.st = sainteustache_glass();
      for (int i = 0; i < 8; i++) { const float y = 4.0f + i * 3.4f, a = PI * .5f - e * (.35f + .28f * (i % 3 - 1)); const vec3 q{p.x + cosf(a) * 1.75f, y, p.z + sinf(a) * 1.75f}, u{sinf(a) * .17f, 0, -cosf(a) * .17f}; m.quad(q - u, q + u, q + u + vec3{0, 1.3f, 0}, q - u + vec3{0, 1.3f, 0}); }  // slits
    }
    m.st = nr ? trim : wall;  // an open lantern with eight little columns under a dome of stone
    if (nr) for (int i = 0; i < 8; i++) { const float a = TAU * i / 8; m.cyl({p.x + cosf(a) * 1.2f, 37.5f, p.z + sinf(a) * 1.2f}, {p.x + cosf(a) * 1.2f, 40.0f, p.z + sinf(a) * 1.2f}, .16f, .14f, 6, false); }
    else m.cyl({p.x, 37.4f, p.z}, {p.x, 40, p.z}, .95f, .95f, 5, false);
    if (nr) m.st = deep, m.cyl({p.x, 37.5f, p.z}, {p.x, 40, p.z}, .6f, .6f, 8, false), m.st = trim;
    if (nr) lathe({p.x, 40.0f, p.z}, {{.9f, 0}, {1.5f, .05f}, {1.55f, .4f}, {1.3f, .5f}, {1.15f, 1.1f}, {.75f, 1.8f}, {.25f, 2.2f}, {.2f, 2.8f}, {.02f, 3.4f}}, 12);
    else m.cyl({p.x, 40.0f, p.z}, {p.x, 43.0f, p.z}, 1.5f, .1f, 5, false);
  }
  if (nr && south) { const float g_ = ground(R + 2, 3); saintsulpice_steps(-3.4f, 3.4f, 1.9f, .35f, g_, std::max(g_ + .3f, .62f), 0xc2b8a4, .010f); }
}
void sainteustache_nave() {
  const float low = -2.2f;
  const float P = (SE_ZB - SE_Z1) / 5;
  for (float s_ : {-1.f, 1.f}) {
    for (int i = 0; i < 5; i++) { Turned t = saintsulpice_out({0, 0, SE_Z1 + P * (i + .5f)}, {s_, 0}); sainteustache_bay(low, P, SE_C, 3.7f, P, SE_A, 3.4f, P, SE_N, 4.4f, s_ > 0); }
    for (int i = 1; i <= 5; i++) { Turned t = saintsulpice_out({0, 0, SE_Z1 + P * i - (i == 5 ? .5f : 0)}, {s_, 0}); sainteustache_buttress(low, SE_C, SE_A, SE_N, s_ > 0); }
    m.st = slate(0x59626d);
    if (s_ > 0) m.quad({SE_N + .5f, SE_Y3, SE_ZB}, {SE_N + .5f, SE_Y3, SE_Z1}, {0, SE_R, SE_Z1}, {0, SE_R, SE_ZB});
    else m.quad({-SE_N - .5f, SE_Y3, SE_Z1}, {-SE_N - .5f, SE_Y3, SE_ZB}, {0, SE_R, SE_ZB}, {0, SE_R, SE_Z1});
    if (nr && s_ > 0) {  // small windows in the slates
      for (int i = 0; i < 5; i++) {
        Turned t = saintsulpice_out({s_ * 6.0f, 38.0f, SE_Z1 + P * (i + .5f)}, {s_, 0});
        m.st = lead(0x6e767c), box({-.55f, 0, -.8f}, {.55f, 1.5f, .35f}, 4 | 16), m.quad({-.7f, 1.5f, .45f}, {0, 2.3f, .45f}, {0, 2.3f, -1.6f}, {-.7f, 1.5f, -1.0f}), m.quad({0, 2.3f, .45f}, {.7f, 1.5f, .45f}, {.7f, 1.5f, -1.0f}, {0, 2.3f, -1.6f}), sheet({{-.55f, 1.5f, .35f}, {.55f, 1.5f, .35f}, {0, 2.2f, .35f}});
        m.st = dark(), m.quad({-.35f, .25f, .38f}, {.35f, .25f, .38f}, {.35f, 1.35f, .38f}, {-.35f, 1.35f, .38f});
      }
    }
  }
  solid({-SE_C - .5f, low, SE_Z1}, {SE_C + .5f, 19, SE_ZB}), solid({-SE_A, 19, SE_Z1}, {SE_A, SE_Y3, SE_ZB});
  if (nr) m.st = lead(0x6b7379), box({-.18f, SE_R - .1f, SE_Z1}, {.18f, SE_R + .3f, SE_ZB}, 4);
  m.st = sainteustache_wall(), sheet({{-SE_N - .7f, SE_Y3 - 6.8f, SE_ZB + .1f}, {SE_N + .7f, SE_Y3 - 6.8f, SE_ZB + .1f}, {SE_N + .7f, SE_Y3, SE_ZB + .1f}, {0, SE_R + .4f, SE_ZB + .1f}, {-SE_N - .7f, SE_Y3, SE_ZB + .1f}});  // the gable behind the front
}
void sainteustache_choir() {
  const float low = -2.2f, P = (SE_Z0 - SE_AZ) / 3;
  const Finish roof = slate(0x59626d), flat_ = lead(0x7a8288), wall = sainteustache_wall(), trim = sainteustache_trim();
  const float zm = (SE_Z0 + SE_Z1) * .5f, H = (SE_Z1 - SE_Z0) * .5f;
  for (float s_ : {-1.f, 1.f}) {
    for (int i = 0; i < 3; i++) { Turned t = saintsulpice_out({0, 0, SE_AZ + P * (i + .5f)}, {s_, 0}); sainteustache_bay(low, P, SE_C, 3.7f, P, SE_A, 3.4f, P, SE_N, 4.4f, s_ > 0); }
    for (int i = 0; i < 3; i++) { Turned t = saintsulpice_out({0, 0, SE_AZ + P * i}, {s_, 0}); sainteustache_buttress(low, SE_C, SE_A, SE_N, s_ > 0); }
    { Turned t = saintsulpice_out({0, 0, zm}, {s_, 0}); sainteustache_transept(low, s_ > 0); }
    // the arm of the transept behind that end: its side walls over the aisles, its roof
    const float xe = 18.9f;
    for (float e : {-1.f, 1.f}) {
      const float z = e > 0 ? SE_Z1 : SE_Z0, x = s_ * (SE_N + xe) * .5f, L = xe - SE_N;
      { Turned t = saintsulpice_out({x, 0, z}, {0, e});
      sainteustache_window(L, SE_Y1, SE_Y3 - .3f, 4.0f, 23.4f, 32.0f, 4, .7f, true, s_ > 0);
      m.st = trim;
      const std::vector<vec2> line{{-L * .5f, 0}, {L * .5f, 0}};
      mould(line, {{0, SE_Y3 - .9f}, {.5f, SE_Y3 - .3f}, {.5f, SE_Y3}, {-.3f, SE_Y3 + .02f}}, false), sainteustache_rail(L, SE_Y3, .3f, 1.15f, s_ > 0); }
      m.st = roof;
      auto r_ = [&](float a, float y, float b) { return vec3{s_ * a, y, zm + e * b}; };
      if (s_ * e > 0) m.quad(r_(0, SE_Y3, H + .5f), r_(xe, SE_Y3, H + .5f), r_(xe, SE_R, 0), r_(0, SE_R, 0));
      else m.quad(r_(xe, SE_Y3, H + .5f), r_(0, SE_Y3, H + .5f), r_(0, SE_R, 0), r_(xe, SE_R, 0));
    }
    m.st = roof;
    if (s_ > 0) m.quad({SE_N + .5f, SE_Y3, SE_Z1}, {SE_N + .5f, SE_Y3, SE_AZ}, {0, SE_R, SE_AZ}, {0, SE_R, SE_Z1});
    else m.quad({-SE_N - .5f, SE_Y3, SE_AZ}, {-SE_N - .5f, SE_Y3, SE_Z1}, {0, SE_R, SE_Z1}, {0, SE_R, SE_AZ});
    // walls: the portal stays open as far as its doors
    for (float e : {-1.f, 1.f}) solid({s_ > 0 ? 17.8f : -20.0f, low, e > 0 ? zm + 3.2f : zm - 9.1f}, {s_ > 0 ? 20.0f : -17.8f, 40, e > 0 ? zm + 9.1f : zm - 3.2f}), solidRound({s_ * 19.35f, 0, zm + e * 7.35f}, 1.8f, low, 40);
  }
  if (nr) m.st = lead(0x6b7379), box({-.18f, SE_R - .1f, SE_AZ}, {.18f, SE_R + .3f, SE_Z1}, 4), box({-18.8f, SE_R - .1f, zm - .18f}, {18.8f, SE_R + .3f, zm + .18f}, 4);
  solid({-SE_C - .5f, low, SE_AZ}, {SE_C + .5f, 19, SE_Z1}), solid({-SE_A, 19, SE_AZ}, {SE_A, SE_Y3, SE_Z1});
  // ---- the round choir: seven chapels, over them the aisle and the high windows ----
  const vec2 o{0, SE_AZ};
  const int N = 7;
  const float al = PI / N, k_ = 2 * sinf(al * .5f), ap = cosf(al * .5f);
  auto dir = [](float a) { return vec2{cosf(a), -sinf(a)}; };
  std::vector<vec2> hull;
  for (int i = 0; i <= N; i++) {
    const vec2 v = dir(al * i);
    if (i == 0 || i == 2 || i == 5 || i == N) hull.push_back(o + v * (SE_C + .4f));
    if (i > 0 && i < N) { Turned t = saintsulpice_out({o.x, 0, o.y}, v); sainteustache_buttress(low, SE_C, SE_A, SE_N); }
    if (i == N) break;
    const vec2 d = dir(al * (i + .5f));
    { Turned t = saintsulpice_out({o.x, 0, o.y}, d); sainteustache_bay(low, SE_C * k_, SE_C * ap, i == 3 ? 0 : 3.6f, SE_A * k_, SE_A * ap, 3.0f, SE_N * k_, SE_N * ap, 2.3f); }
    const vec2 a = o + v * (SE_N + .5f), b = o + dir(al * (i + 1)) * (SE_N + .5f);
    m.st = roof, sheet({{a.x, SE_Y3, a.y}, {b.x, SE_Y3, b.y}, {0, SE_R, SE_AZ}});
  }
  solidPrism(hull, low, 19);
  // ---- the chapel of the Virgin, half round, with a small bell turret on its roof ----
  const vec2 c{0, -43.6f};
  const float r = 5.7f;
  for (float s_ : {-1.f, 1.f}) { Turned t = saintsulpice_out({s_ * r, 0, c.y + 1.6f}, {s_, 0}); m.st = wall, m.quad({-1.7f, low, 0}, {1.7f, low, 0}, {1.7f, 13.6f, 0}, {-1.7f, 13.6f, 0}); m.st = trim; cornice({{-1.7f, 0}, {1.7f, 0}}, 14.0f, .6f, .9f, false); }
  for (int i = 0; i < 5; i++) {
    const float a = PI * (i + .5f) / 5, q = r * 2 * sinf(PI / 10), e = r * cosf(PI / 10);
    const vec2 d = dir(a), p = c + d * e;
    { Turned t = saintsulpice_out({p.x, 0, p.y}, d); sainteustache_window(q, low, 13.6f, 2.2f, 3.6f, 11.6f, 2); m.st = trim, cornice({{-q * .5f, 0}, {q * .5f, 0}}, 14.0f, .6f, .9f, false); if (nr) mould({{-q * .5f, 0}, {q * .5f, 0}}, {{.18f, low}, {.18f, 1.8f}, {0, 1.95f}}, false); }
    if (i) { const vec2 v = dir(PI * i / 5); Turned t = saintsulpice_out({c.x + v.x * r, 0, c.y + v.y * r}, v); m.st = wall, box({-.5f, low, -.3f}, {.5f, 12.0f, .8f}, 4 | 16), m.st = trim, box({-.6f, 12.0f, -.3f}, {.6f, 12.4f, .95f}, 16 | 4); if (nr) sainteustache_pinnacle({0, 12.4f, .35f}, .8f, 2.8f); }
    const vec2 A = c + dir(PI * i / 5) * (r + .5f), B = c + dir(PI * (i + 1) / 5) * (r + .5f), A2 = c + dir(PI * i / 5) * (r * .72f), B2 = c + dir(PI * (i + 1) / 5) * (r * .72f);
    m.st = roof, m.quad({A.x, 14.0f, A.y}, {B.x, 14.0f, B.y}, {B2.x, 17.4f, B2.y}, {A2.x, 17.4f, A2.y}), sheet({{A2.x, 17.4f, A2.y}, {B2.x, 17.4f, B2.y}, {0, 19.6f, c.y}});
  }
  m.st = roof;
  for (float s_ : {-1.f, 1.f}) {
    const float z0 = c.y, z1 = -36.5f;
    const vec3 a{s_ * (r + .5f), 14.0f, z0}, b{s_ * (r + .5f), 14.0f, z1}, A{s_ * r * .72f, 17.4f, z0}, B{s_ * r * .72f, 17.4f, z1}, T{0, 19.6f, z0}, U{0, 19.6f, z1};
    if (s_ > 0) m.quad(b, a, A, B), m.quad(B, A, T, U); else m.quad(a, b, B, A), m.quad(A, B, U, T);
  }
  solidPrism({{-r, -38}, {-r, c.y - 1.0f}, {-r * .6f, c.y - r}, {r * .6f, c.y - r}, {r, c.y - 1.0f}, {r, -38}}, low, 14);
  auto turret = [&](vec3 p, float R, float h) {  // eight open sides under a pointed cap of lead, a ball and a cross
    const int n = nr ? 8 : 4;
    m.st = lead(0x6f787e), m.cyl(p, p + vec3{0, h * .18f, 0}, R * 1.15f, R, n, false);
    if (nr) for (int i = 0; i < 8; i++) { const float a = TAU * i / 8; m.cyl(p + vec3{cosf(a) * R * .86f, h * .18f, sinf(a) * R * .86f}, p + vec3{cosf(a) * R * .86f, h * .52f, sinf(a) * R * .86f}, R * .13f, R * .13f, 5, false); }
    m.st = dark(0x24282c), m.cyl(p + vec3{0, h * .18f, 0}, p + vec3{0, h * .52f, 0}, R * .62f, R * .62f, n, false);
    m.st = lead(0x6f787e), lathe(p + vec3{0, h * .52f, 0}, {{R * .7f, 0}, {R * 1.2f, .02f}, {R * 1.2f, h * .05f}, {R * .95f, h * .08f}, {R * .75f, h * .20f}, {R * .25f, h * .30f}, {.04f, h * .48f}}, n);
    if (nr) m.st = gold(), m.ball(p + vec3{0, h, 0}, {.16f, .16f, .16f}, 6, 4), box(p + vec3{-.04f, h, -.04f}, p + vec3{.04f, h + 1.3f, .04f}), box(p + vec3{-.3f, h + .8f, -.04f}, p + vec3{.3f, h + .9f, .04f});
  };
  turret({0, 19.2f, c.y}, 1.2f, 6.6f), turret({0, SE_R - .8f, zm}, 2.2f, 10.5f);
  lamp({23.5f, 4.2f, zm}, vec3{1.f, .78f, .5f} * 7.f, 15), lamp({24, 5.0f, -18}, vec3{1.f, .78f, .5f} * 6.f, 15), lamp({2, 5, -54}, vec3{1.f, .78f, .5f} * 6.f, 14);
}
// The front of 1754 by Mansart de Jouy and Moreau: two storeys of paired columns, a gable, the northern tower with one storey of its own, of the southern one only the stump
void sainteustache_front() {
  const float low = -2.4f, FL = .55f, ZF = 50.6f, ZW = 47.0f, W = 18.0f, IN = 8.7f, E1 = 11.4f, Y1 = 14.2f, PD = 15.6f, E2 = 25.2f, Y2 = 28.0f;
  const Finish wall = stone(0xcbc0ab, .5f, .020f), trim = carved(0xd8cfbc, .022f), shade = stone(0x9b907b, .5f, .016f), door = wood(0x54301f), hole = dark(0x24282c);
  // the porch between the towers, three doors behind it
  m.st = stone(0xbdb39f, .9f, .012f), box({-IN, low, ZW}, {IN, FL, ZF + .9f}, 1 | 2 | 4 | 16);
  solid({-W, low, SE_ZB - 1}, {W, FL, ZF + .9f});
  if (nr) { const float g_ = ground(0, ZF + 1.6f); if (FL - g_ > .1f) saintsulpice_steps(-IN, IN, ZF + .9f + (FL - g_) * 2.1f, ZF + .9f, g_, FL, 0xc2b8a4, .012f); }
  m.st = shade, m.quad({-IN, FL, ZW}, {IN, FL, ZW}, {IN, E1 + .3f, ZW}, {-IN, E1 + .3f, ZW}), m.quad({-IN, E1 + .05f, ZF}, {-IN, E1 + .05f, ZW}, {IN, E1 + .05f, ZW}, {IN, E1 + .05f, ZF});
  solid({-W, FL, SE_ZB}, {W, Y2, ZW});
  for (int i = -1; i <= 1; i++) {
    Turned t(*this, {i * 5.7f, FL, ZW});
    m.st = trim, opening({0, 0, 0}, i ? 2.4f : 3.2f, i ? 5.6f : 7.6f, i == 0, door, .42f, nr ? .22f : .28f);
    if (nr) m.st = wood(0x40241a), box({-.05f, 0, 0}, {.05f, i ? 5.6f : 6.0f, .09f}, 16 | 4), box({i ? -1.2f : -1.6f, i ? 3.6f : 5.8f, 0}, {i ? 1.2f : 1.6f, i ? 3.75f : 6.0f, .1f}, 16);
    if (nr && i) m.st = trim, box({-1.7f, 6.5f, 0}, {1.7f, 6.9f, .5f}, 16), box({-1.3f, 7.6f, 0}, {1.3f, 9.8f, .14f}, 16);
  }
  // over it a gallery with three arches
  m.st = wall;
  const float Zu = ZF - .8f, sp = 21.6f, w = 3.7f;
  if (nr) {
    pierced(-8.55f, 8.55f, Y1, E2 + .2f, Zu, 3, w, PD, sp);
    for (int i = -1; i <= 1; i++) reveal(i * 5.7f, w, PD, sp, Zu - 1.2f, Zu, false, true, true);
    m.st = shade, m.quad({-IN, Y1, ZW}, {IN, Y1, ZW}, {IN, E2 + .2f, ZW}, {-IN, E2 + .2f, ZW}), m.quad({-IN, PD, Zu - 1.2f}, {IN, PD, Zu - 1.2f}, {IN, PD, ZW}, {-IN, PD, ZW}), m.quad({-IN, E2, Zu}, {-IN, E2, ZW}, {IN, E2, ZW}, {IN, E2, Zu});
    { Turned t(*this, {0, PD, ZW}); for (int i = -1; i <= 1; i++) m.st = trim, opening({i * 5.7f, .5f, 0}, 2.5f, 7.0f, true, sainteustache_glass(), .3f, .14f); }
    m.st = trim;
    for (int i = -1; i <= 1; i++) invalides_ring({i * 5.7f, sp, Zu}, w * .5f, .38f, .15f, 10), box({i * 5.7f - .3f, sp + w * .5f - .1f, Zu}, {i * 5.7f + .3f, E2, Zu + .35f}, 16), louvre_rail({i * 5.7f - w * .5f, Zu - .35f}, {i * 5.7f + w * .5f, Zu - .35f}, PD, 1.1f), m.st = trim;
  } else { m.quad({-IN, Y1, Zu}, {IN, Y1, Zu}, {IN, E2 + .2f, Zu}, {-IN, E2 + .2f, Zu}); for (int i = -1; i <= 1; i++) saintsulpice_pane(i * 5.7f, w, PD, sp, Zu + .16f, hole); }
  // the feet of both towers
  for (float s_ : {-1.f, 1.f}) {
    const float c = s_ * (IN + W) * .5f, h = (W - IN) * .5f;
    solid({c - h, low, SE_ZB}, {c + h, Y2, ZF + .6f});
    Turned at_(*this, {c, 0, 0});
    m.st = wall, box({-h, low, SE_ZB}, {h, Y2, ZF - .3f}, 4 | 8 | 32);
    for (int j = 0; j < 2; j++) {
      Turned t(*this, {0, 0, ZF - .3f});
      const float y0 = j ? Y1 : low, y1 = (j ? E2 : E1) + .2f, sill = j ? PD : 3.6f, top = j ? 23.2f : 9.4f;
      saintsulpice_bay(h * 2, y0, y1, 2.9f, sill, top, 1.0f);
      m.st = trim;
      if (!j) box({-h, low, 0}, {h, FL + .35f, .95f}, 16 | 4);
      Turned u = saintsulpice_out({s_ * h, 0, -(ZF - .3f - SE_ZB) * .5f}, {s_, 0});
      m.st = trim, opening({0, sill, 0}, 2.2f, top - sill, true, sainteustache_glass(), .32f, .15f);
      for (float x : {-3.3f, 3.3f}) pilaster({x, j ? PD : FL, 0}, 1.1f, (j ? E2 - PD : E1 - FL), .26f);
    }
  }
  m.st = trim;
  auto pair = [&](float x, float y0, float y1, float r, int kind, float z) { for (float e : {-1.f, 1.f}) saintsulpice_column({x + e * r * 1.42f, y0, z}, r, y1 - y0, kind); };
  for (float s_ : {-1.f, 1.f}) for (float x : {2.95f, 10.4f, 16.35f}) {
    pair(s_ * x, FL + (x > 5 ? .35f : 0), E1, .62f, 0, ZF);
    if (x < 5) for (float e : {-1.f, 1.f}) solidRound({s_ * x + e * .9f, FL, ZF}, .75f, FL, E1);
    box({s_ * x - 1.75f, Y1, Zu}, {s_ * x + 1.75f, PD, ZF + .75f}, 16 | 4), pair(s_ * x, PD, E2, .55f, 1, ZF);
  }
  const float Zt = ZF + .7f;
  const std::vector<vec2> line{{-W - .25f, SE_ZB}, {-W - .25f, Zt}, {W + .25f, Zt}, {W + .25f, SE_ZB}};
  saintsulpice_entab(line, E1, Y1, .9f, false, 1.5f), saintsulpice_entab(line, E2, Y2, .9f, false, 1.5f);
  if (nr) {
    const float y = E1 + 2.8f * .38f, Y = E1 + 2.8f * .66f;
    for (int i = 0; i <= 28; i++) { const float x = lerp(-W + .2f, W - .2f, i / 28.f); for (int j = -1; j <= 1; j++) box({x + j * .19f - .07f, y, Zt + .02f}, {x + j * .19f + .07f, Y, Zt + .11f}, 16 | 4 | 8); }
  }
  m.st = lead(0x8a9094), m.quad({-W, Y2 + .03f, Zt}, {W, Y2 + .03f, Zt}, {W, Y2 + .03f, SE_ZB}, {-W, Y2 + .03f, SE_ZB});
  m.st = trim;
  { Turned t(*this, {0, Y2 + .05f, 0}); pediment(-IN, IN, 0, 3.9f, Zt - 2.6f, Zt + .7f, nr ? .5f : .6f); if (nr) { m.st = carved(0xc2b8a3, .02f); m.cyl({0, 1.6f, Zt + .1f}, {0, 1.6f, Zt + .5f}, 1.05f, .9f, 14); for (float e : {-1.f, 1.f}) figure({e * 2.6f, .2f, Zt + .3f}, 1.9f, e * -.6f, SEATED); } }
  // the northern tower, its one storey with pairs of columns, and the stump of the other
  { Turned at_(*this, {-(IN + W) * .5f, 0, 46.2f});
    const float h = 3.9f, A = Y2, B = A + 1.9f, C = 38.4f, D = 40.8f;
    m.st = wall, prism(Site::box(-4.6f, -4.6f, 4.6f, 4.6f), A, B);
    for (int e = 0; e < 4; e++) {
      Turned t(*this, {0, 0, 0}, e * PI / 2);
      m.st = wall;
      if (nr) pierced(-h, h, B, C, h, 1, 2.5f, B + 1.1f, 35.6f), reveal(0, 2.5f, B + 1.1f, 35.6f, h - 1.1f, h, false, true, true), m.st = trim, invalides_ring({0, 35.6f, h}, 1.25f, .3f, .13f, 9);
      else m.quad({-h, B, h}, {h, B, h}, {h, C, h}, {-h, C, h});
      saintsulpice_pane(0, 2.5f, B + 1.1f, 35.6f, nr ? h - 1.1f : h + .16f, hole);
      if (nr) { m.st = wood(0x5c5248); for (int i = 0; i < 6; i++) { const float y = B + 1.5f + i * .8f; m.quad({-1.25f, y, h - .6f}, {1.25f, y, h - .6f}, {1.25f, y + .42f, h - 1.0f}, {-1.25f, y + .42f, h - 1.0f}); } }
      m.st = trim;
      for (float x : {-2.75f, 2.75f}) pair(x, B, C, .42f, 2, h + .25f);
      if (nr) louvre_rail({-4.7f, 4.75f}, {4.7f, 4.75f}, D, 1.4f); else m.quad({-4.7f, D, 4.75f}, {4.7f, D, 4.75f}, {4.7f, D + 1.3f, 4.75f}, {-4.7f, D + 1.3f, 4.75f});
    }
    m.st = trim, saintsulpice_entab(Site::box(-4.7f, -4.7f, 4.7f, 4.7f), C, D, .7f, true, .9f);
    m.st = lead(0x8a9094), m.quad({-4.7f, D + .06f, 4.7f}, {4.7f, D + .06f, 4.7f}, {4.7f, D + .06f, -4.7f}, {-4.7f, D + .06f, -4.7f}); }
  { Turned at_(*this, {(IN + W) * .5f, 0, 46.2f});
    m.st = wall, prism(Site::box(-4.6f, -4.6f, 4.6f, 4.6f), Y2, Y2 + 1.9f), prism(Site::box(-3.6f, -3.6f, 3.6f, 3.6f), Y2 + 1.9f, Y2 + 3.4f);
    if (nr) m.st = trim, cornice(Site::box(-4.6f, -4.6f, 4.6f, 4.6f), Y2 + 2.1f, .3f, .5f); }
  lamp({0, 7.5f, 49}, vec3{1.f, .76f, .46f} * 8.f, 13);
}
void sainteustache() {
  if (part) sainteustache_choir();
  else sainteustache_nave(), sainteustache_front();
}
