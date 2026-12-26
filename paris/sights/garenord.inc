// The Gare du Nord of Hittorff, 1864: a front of stone 160 m wide like a triumphal arch with a wing and a pavilion on either side, Paris and eight foreign cities along its top,
// fourteen towns of the north lower down; behind it the hall of 1865 with its glass roofs, and beside that the glass hall of 2001. Part 0: the front; part 1: the halls.
// The first functions here are tools that all three great stations use.
static Finish garenord_glazing() { return S(0x71808a, M_MONUMENT, .86f, .10f, 0); }  // a glass roof, pale against the sky
static Finish garenord_lit(float e = .5f) { return S(e > .1f ? 0x43464a : 0x2d3338, M_MONUMENT, .86f, std::min(1.f, e * 1.6f), 0); }  // glass, dark by day, with light behind it at night
// A pane of any convex shape, seen from +z of the present frame or wherever its corners turn it; near, a real reflection lies over it. hall: the
// great glass wall of a hall, which throws back the sky and has a little light behind it at any hour.
void garenord_pane(const std::vector<vec3> &p, float e = .5f, bool hall = false) {
  const Finish keep = m.st;
  m.st = hall ? S(0x626a6d, M_METAL, .12f, .045f, .85f) : garenord_lit(e), sheet(p), m.st = keep;
  if (!nr || hall) return;
  const vec3 n = norm(cross(p[1] - p[0], p[2] - p[0]));
  uint32_t first = 0;
  g.X = m.X, g.st = S(0xa8bac4, M_PANE, .08f, 0, .10f);
  for (size_t j = 0; j < p.size(); j++) { const uint32_t v = g.vert(p[j] + n * .05f, n, {0, 0}); if (!j) first = v; }
  for (uint32_t j = 1; j + 1 < p.size(); j++) g.tri(first, first + j, first + j + 1);
}
// The outline of an opening: from its left foot along the sill and back over its head. seg 0: a flat head at `spring`.
std::vector<vec3> garenord_shape(float c, float w, float sill, float spring, float z, int seg) {
  std::vector<vec3> p{{c - w * .5f, sill, z}, {c + w * .5f, sill, z}};
  for (int j = seg; j > 0 || j == seg; j--) { const vec2 u = seg ? arch((float)j / seg, w, false) : vec2{w * .5f, 0}; p.push_back({c + u.x, spring + u.y, z}); }
  p.push_back({c - w * .5f, spring, z});
  return p;
}
// A piece of wall with one opening, its face at z, its upper edge along top(x); the inside of the opening is `deep` deep (0: left out).
template <class F> void garenord_wall(float x0, float x1, float y0, F top, float z, float c, float w, float sill, float spring, float deep, int seg) {
  const float l = c - w * .5f, r = c + w * .5f, d = z - deep;
  if (l > x0 + .01f) m.quad({x0, y0, z}, {l, y0, z}, {l, top(l), z}, {x0, top(x0), z});
  if (r < x1 - .01f) m.quad({r, y0, z}, {x1, y0, z}, {x1, top(x1), z}, {r, top(r), z});
  if (sill > y0 + .01f) m.quad({l, y0, z}, {r, y0, z}, {r, sill, z}, {l, sill, z}), m.quad({l, sill, z}, {r, sill, z}, {r, sill, d}, {l, sill, d});
  if (spring > sill + .01f && deep > 0) m.quad({l, sill, z}, {l, sill, d}, {l, spring, d}, {l, spring, z}), m.quad({r, sill, d}, {r, sill, z}, {r, spring, z}, {r, spring, d});
  if (!seg) m.quad({l, spring, z}, {r, spring, z}, {r, top(r), z}, {l, top(l), z}), m.quad({l, spring, d}, {r, spring, d}, {r, spring, z}, {l, spring, z});
  for (int j = 0; j < seg; j++) {
    const vec2 u = arch((float)j / seg, w, false), v = arch((j + 1.f) / seg, w, false);
    const float a = c + u.x, b = c + v.x;
    m.quad({a, spring + u.y, z}, {b, spring + v.y, z}, {b, top(b), z}, {a, top(a), z});
    if (deep > 0) m.quad({a, spring + u.y, d}, {b, spring + v.y, d}, {b, spring + v.y, z}, {a, spring + u.y, z});
  }
}
// A flat bar w wide in the plane of a wall from a to b, its face at z1, its sides back to z0 (near only; the same: only its face).
void garenord_bar(vec2 a, vec2 b, float w, float z0, float z1) {
  const vec2 u = norm(b - a), n = vec2{-u.y, u.x} * (w * .5f), A = a - n, B = b - n, C = b + n, D = a + n;
  m.quad({A.x, A.y, z1}, {B.x, B.y, z1}, {C.x, C.y, z1}, {D.x, D.y, z1});
  if (z1 > z0 && nr) m.quad({D.x, D.y, z1}, {C.x, C.y, z1}, {C.x, C.y, z0}, {D.x, D.y, z0}), m.quad({A.x, A.y, z0}, {B.x, B.y, z0}, {B.x, B.y, z1}, {A.x, A.y, z1});
}
// A band round an arch: from radius r0 to r1 about (cx, cy), its face at z1, its outer edge back to z0 (near only); inner: its inner edge too.
void garenord_ring(float cx, float cy, float r0, float r1, float z0, float z1, int n, float a0 = 0, float a1 = PI, bool inner = false) {
  auto p = [&](float t, float r, float z) { return vec3{cx + cosf(t) * r, cy + sinf(t) * r, z}; };
  for (int i = 0; i < n; i++) {
    const float a = lerp(a0, a1, (float)i / n), b = lerp(a0, a1, (i + 1.f) / n);
    m.quad(p(a, r0, z1), p(a, r1, z1), p(b, r1, z1), p(b, r0, z1));
    if (z1 > z0 && nr) m.quad(p(a, r1, z0), p(b, r1, z0), p(b, r1, z1), p(a, r1, z1));
    if (z1 > z0 && nr && inner) m.quad(p(b, r0, z0), p(a, r0, z0), p(a, r0, z1), p(b, r0, z1));
  }
}
// A sloping beam, h high: its lower edge runs from a to b (left to right), from depth z0 to z1.
void garenord_beam(vec2 a, vec2 b, float z0, float z1, float h, bool back = false) {
  auto A = [&](float z, float u) { return vec3{a.x, a.y + u, z}; };
  auto B = [&](float z, float u) { return vec3{b.x, b.y + u, z}; };
  m.quad(A(z1, 0), B(z1, 0), B(z1, h), A(z1, h)), m.quad(A(z1, h), B(z1, h), B(z0, h), A(z0, h)), m.quad(A(z0, 0), B(z0, 0), B(z1, 0), A(z1, 0));
  m.quad(B(z1, 0), B(z0, 0), B(z0, h), B(z1, h)), m.quad(A(z0, 0), A(z1, 0), A(z1, h), A(z0, h));
  if (back) m.quad(B(z0, 0), A(z0, 0), A(z0, h), B(z0, h));
}
void garenord_return(float x, float z0, float z1, float y0, float y1, float side) {  // the narrow face where one wall steps out before another; side: 1 it looks to +x, -1 to -x
  if (side > 0) m.quad({x, y0, z1}, {x, y0, z0}, {x, y1, z0}, {x, y1, z1});
  else m.quad({x, y0, z0}, {x, y0, z1}, {x, y1, z1}, {x, y1, z0});
}
float garenord_land(vec3 p) const { const vec3 w = xform(m.X, p); return paris().land(w.x, w.z) + CURB - base; }  // the pavement under a point of the present frame
// n openings side by side in the wall from x0 to x1. arched: their heads begin at `top`. Some have light behind them at night, up to e. bars: how many upright ones in each.
void garenord_row(float x0, float x1, float y0, float y1, float z, int n, float w, float sill, float top, bool arched, float deep, int seed, float e = .5f, int bars = 1) {
  const float P = (x1 - x0) / n;
  const int seg = !arched ? 0 : nr ? (w > 2.9f ? 10 : 5) : 3;
  const Finish wall = m.st, bar = S(0x3a4044, M_METAL, .5f, 0, .75f);
  Rng r(seed);
  if (!nr) m.quad({x0, y0, z}, {x1, y0, z}, {x1, y1, z}, {x0, y1, z});
  for (int i = 0; i < n; i++) {
    const float c = x0 + P * (i + .5f), E = r.chance(.65f) ? e * r.r(.5f, 1.1f) : .02f, d = nr ? z - deep : z + .15f;
    if (nr) garenord_wall(c - P * .5f, c + P * .5f, y0, [&](float) { return y1; }, z, c, w, sill, top, deep, seg);
    garenord_pane(garenord_shape(c, w, sill, top, d, seg), E);
    if (!nr) continue;
    m.st = bar;
    if (sill < -2) {  // a door: a frame of bronze, a lintel under the fanlight, a plate at its foot
      const float y = garenord_land({c, 0, z}), t = std::min(top - .3f, y + 2.7f);
      for (float x : {-1.f, 1.f}) garenord_bar({c + x * (w * .5f - .07f), y - .4f}, {c + x * (w * .5f - .07f), t}, .14f, d, d + .16f);
      garenord_bar({c - w * .5f, y + .12f}, {c + w * .5f, y + .12f}, .34f, d, d + .10f), garenord_bar({c - w * .5f, t}, {c + w * .5f, t}, .24f, d, d + .18f);
      if (bars == 1 && w > 1.8f) for (float x : {-.25f, .25f}) garenord_bar({c + x * w, y}, {c + x * w, t}, .08f, d, d + .10f);
    }
    for (int j = 1; j <= bars; j++) { const float x = w * ((float)j / (bars + 1) - .5f); garenord_bar({c + x, std::max(sill, y0)}, {c + x, top + (arched ? sqrtf(std::max(0.f, w * w * .25f - x * x)) : 0)}, .09f, d, d + .12f); }
    garenord_bar({c - w * .5f, top - (arched ? 0 : (top - std::max(sill, 0.f)) * .3f)}, {c + w * .5f, top - (arched ? 0 : (top - std::max(sill, 0.f)) * .3f)}, .10f, d, d + .14f);
    m.st = wall;
  }
}
// A flat Ionic pilaster on a wall whose face is at z: middle x, w wide, from y0 to y1, its face `out` before the wall.
void garenord_pilaster(float x, float z, float w, float y0, float y1, float out) {
  const float h = w * .5f, c = w * .40f;
  if (!nr) { box({x - h, y0, z}, {x + h, y1, z + out}, 16 | 4 | 8); return; }
  box({x - h * 1.18f, y0, z}, {x + h * 1.18f, y0 + w * .70f, z + out * 1.25f}, 16 | 4), box({x - h * 1.08f, y0 + w * .70f, z}, {x + h * 1.08f, y0 + w * .90f, z + out * 1.12f}, 16 | 4);
  box({x - h, y0 + w * .90f, z}, {x + h, y1 - c * .5f, z + out}, 16 | 4 | 8);
  for (int i = 0; i < 5; i++) box({x - h * .86f + i * w * .19f, y0 + w * 1.1f, z + out}, {x - h * .86f + i * w * .19f + w * .10f, y1 - c * 1.25f, z + out + .05f}, 16);  // what stands between the flutes
  box({x - h * 1.04f, y1 - c * 1.1f, z}, {x + h * 1.04f, y1 - c * .92f, z + out + .08f}, 16);
  for (float e : {-1.f, 1.f}) m.cyl({x + e * h * .92f, y1 - c * .60f, z}, {x + e * h * .92f, y1 - c * .60f, z + out + .20f}, c * .46f, c * .46f, 9);  // the two scrolls
  box({x - h * .9f, y1 - c * .78f, z + out}, {x + h * .9f, y1 - c * .22f, z + out + .13f}, 16), box({x - h * 1.16f, y1 - c * .22f, z}, {x + h * 1.16f, y1, z + out + .22f}, 16);
}
void garenord_statue(vec3 p, float h, float turn, Pose pose = STAND) {  // a figure; far away only its outline
  if (nr) figure(p, h, turn, pose);
  else lathe(p, {{h * .17f, 0}, {h * .11f, h * .52f}, {h * .14f, h * .78f}, {h * .05f, h}}, 4);
}
// A clock with Roman numerals on a wall whose face is at z of the present frame, r its radius, `time` in hours.
void garenord_clock(float cx, float cy, float z, float r, float time) {
  static const char *N[12] = {"XII", "I", "II", "III", "IIII", "V", "VI", "VII", "VIII", "IX", "X", "XI"};
  const Finish keep = m.st, ink = S(0x15181c, M_PLAIN, .7f);
  const int n = nr ? 32 : 12;
  std::vector<vec3> p;
  for (int i = 0; i < n; i++) p.push_back({cx + cosf(TAU * i / n) * r, cy + sinf(TAU * i / n) * r, z});
  m.st = S(0xefebe0, M_MONUMENT, .86f, .075f, 0), sheet(p);
  auto at_ = [&](float a, float out, float side) { return vec2{cx + cosf(a) * out + sinf(a) * side, cy + sinf(a) * out - cosf(a) * side}; };  // out from the middle, and to the right as the numeral stands
  m.st = ink;
  const float f = z + (nr ? .03f : .12f), U = r * .080f, a0 = r * .66f, a1 = r * .87f;
  for (int h = 0; h < 12; h++) {
    const float a = PI / 2 - h * TAU / 12;
    if (!nr) { garenord_bar(at_(a, a0, 0), at_(a, a1, 0), r * (h % 3 ? .10f : .17f), f, f); continue; }
    float wide = 0;
    for (const char *c = N[h]; *c; c++) wide += *c == 'I' ? U : U * 1.9f;
    float x = -wide * .5f;
    for (const char *c = N[h]; *c; c++) {
      const float w = *c == 'I' ? U : U * 1.9f, l = x + w * .14f, q = x + w * .86f, o = x + w * .5f;
      if (*c == 'I') garenord_bar(at_(a, a0, o), at_(a, a1, o), r * .056f, f, f);
      if (*c == 'V') garenord_bar(at_(a, a0, o), at_(a, a1, l), r * .056f, f, f), garenord_bar(at_(a, a0, o), at_(a, a1, q), r * .032f, f + .005f, f + .005f);
      if (*c == 'X') garenord_bar(at_(a, a0, q), at_(a, a1, l), r * .056f, f, f), garenord_bar(at_(a, a0, l), at_(a, a1, q), r * .032f, f + .005f, f + .005f);
      x += w;
    }
  }
  if (nr) garenord_ring(cx, cy, r * .90f, r * .925f, f, f, 32, 0, TAU);
  const float big = PI / 2 - fmodf(time, 1) * TAU, small = PI / 2 - time * TAU / 12, d = nr ? .05f : .1f;
  garenord_bar(at_(small, -r * .12f, 0), at_(small, r * .52f, 0), r * .075f, f + d, f + d), garenord_bar(at_(big, -r * .16f, 0), at_(big, r * .82f, 0), r * .048f, f + d * 2, f + d * 2);
  m.st = keep;
}
// A long roof with its ridge along z: zinc at the eaves, glass above, a raised vent along the ridge, and near the bars between the panes. y: the eaves.
void garenord_roof(float x0, float x1, float z0, float z1, float y, float rise, float every, Finish low, bool vent = true) {
  const float c = (x0 + x1) * .5f, hw = (x1 - x0) * .5f;
  const Finish keep = m.st, glass = garenord_glazing(), bar = S(0x8b9499, M_METAL, .55f, 0, .3f);
  for (float e : {-1.f, 1.f}) {
    const vec3 n = norm(vec3{e * rise, hw, 0});
    auto P = [&](float t, float z, float up) { return vec3{c + e * hw * (1 - t), y + rise * t, z} + n * up; };
    auto face = [&](float t0, float t1, float a, float b, float up) { e > 0 ? m.quad(P(t0, b, up), P(t0, a, up), P(t1, a, up), P(t1, b, up)) : m.quad(P(t0, a, up), P(t0, b, up), P(t1, b, up), P(t1, a, up)); };
    m.st = low, face(0, .30f, z0, z1, 0);
    m.st = glass, face(.30f, 1, z0, z1, 0);
    if (nr) g.X = m.X, g.st = S(0xa8bac4, M_PANE, .08f, 0, .06f), e > 0 ? g.quad(P(.3f, z1, .03f), P(.3f, z0, .03f), P(1, z0, .03f), P(1, z1, .03f)) : g.quad(P(.3f, z0, .03f), P(.3f, z1, .03f), P(1, z1, .03f), P(1, z0, .03f));
    if (!nr) continue;
    m.st = bar;
    const int k_ = std::max(1, (int)roundf((z1 - z0) / every));
    for (int i = 0; i <= k_; i++) { const float z = clampf(lerp(z0, z1, (float)i / k_), z0 + .15f, z1 - .15f); face(.30f, 1, z - .12f, z + .12f, .14f); }
    for (float t : {.30f, .53f, .76f}) face(t, t + .5f / hw, z0, z1, .18f);
  }
  if (vent) {
    const float w = std::min(1.7f, hw * .2f), Y = y + rise * (1 - w / hw) - .1f, T = y + rise + w * .55f;
    m.st = S(0x59636a, M_METAL, .7f, 0, .1f), box({c - w, Y, z0}, {c + w, T, z1}, 4 | 8);
    m.st = low, gable(c - w - .3f, z0, c + w + .3f, z1, T, w * .55f, false, S(0x59636a, M_METAL, .7f, 0, .1f));
  }
  m.st = keep;
}
// The end of such a hall, closed with glass between iron bars: from the ground up to its eaves at y and its ridge. Looks along +z of the present frame.
void garenord_end(float x0, float x1, float y0, float y, float rise, float z, float every, Finish iron_) {
  const float c = (x0 + x1) * .5f, hw = (x1 - x0) * .5f;
  const Finish keep = m.st;
  std::vector<vec3> p{{x0, y0, z}, {x1, y0, z}, {x1, y, z}};
  if (rise > 0) p.push_back({c, y + rise, z});
  p.push_back({x0, y, z}), garenord_pane(p, 0, true);
  m.st = iron_;
  const float o = nr ? .14f : .16f, w = nr ? .16f : .5f;
  const int k_ = std::max(2, (int)roundf((x1 - x0) / (nr ? every : every * 3)));
  for (int i = 0; i <= k_; i++) { const float x = lerp(x0 + w, x1 - w, (float)i / k_); garenord_bar({x, y0}, {x, y + rise * (1 - fabsf(x - c) / hw)}, i % 3 ? w : w * 1.8f, z, z + o); }
  for (float h = y0 + 5.2f; h < y - .8f; h += nr ? 3.0f : 6) garenord_bar({x0, h}, {x1, h}, w * 1.2f, z, z + o + .04f);
  garenord_bar({x0, y}, {x1, y}, w * 2.6f, z, z + o + .06f);
  if (rise > 0) garenord_beam({x0, y - .3f}, {c, y + rise - .3f}, z - .4f, z + o + .1f, .7f), garenord_beam({c, y + rise - .3f}, {x1, y - .3f}, z - .4f, z + o + .1f, .7f);
  m.st = keep;
}

// ---- the station itself ----
static float garenord_top(float x) { const float a = fabsf(x); return a < 20 ? 22.6f + (20 - a) * .32f : a < 28.9f ? 20.2f - (a - 20) * .29f : 17.6f; }  // the upper edge of the middle of the front
void garenord_front() {
  const float fl = .020f, B = -3;  // floodlights; how far the walls go down
  const Finish wall = stone(0xcfc5b1, .55f, fl), trim = carved(0xdad1be, fl * 1.1f), statue = carved(0xd8d0bf, .027f), iron_ = S(0x2e3438, M_METAL, .5f, 0, .75f), roof = zinc(0x8f979c), low = zinc(0x9aa1a6);
  const int A = nr ? 20 : 10, a_ = nr ? 12 : 6;
  // an entablature from x0 to x1 over pilasters, its core from z0 to z1, its upper edge at y1
  auto entablature = [&](float x0, float x1, float z0, float z1, float y0, float y1, float out) {
    m.st = trim, box({x0, y0, z0}, {x1, y1, z1}, 16);
    const std::vector<vec2> way{{x0, z0}, {x0, z1}, {x1, z1}, {x1, z0}};
    const float h = y1 - y0;
    if (nr) mould(way, {{0, y0 + .01f}, {.10f, y0 + .02f}, {.10f, y0 + h * .18f}, {.18f, y0 + h * .20f}, {.18f, y0 + h * .32f}, {.05f, y0 + h * .34f}, {.05f, y0 + h * .62f}, {out * .35f, y0 + h * .68f}, {out * .9f, y0 + h * .80f}, {out, y0 + h * .97f}, {out, y1 + .02f}, {0, y1 + .06f}}, false);
    else mould(way, {{.05f, y0 + h * .6f}, {out, y0 + h * .82f}, {out, y1}, {0, y1 + .06f}}, false);
    if (nr) for (float x = x0 + .3f; x < x1 - .2f; x += .62f) box({x, y0 + h * .64f, z1}, {x + .30f, y0 + h * .76f, z1 + out * .62f}, 16 | 8);  // the blocks under the cornice
  };
  auto rake = [&](vec2 a, vec2 b, float z) {  // the sloping cornice of a gable
    m.st = trim, garenord_beam({a.x, a.y - .75f}, {b.x, b.y - .75f}, z - 1, z + .42f, .8f), garenord_beam({a.x, a.y - .05f}, {b.x, b.y - .05f}, z - 1, z + .95f, .55f);
  };
  // ---- the middle: one great arch between paired pilasters under a gable
  const float R = 9.7f, SP = 11.6f, Z = 11;
  m.st = wall, garenord_wall(-20, 20, B, garenord_top, Z, 0, R * 2, B, SP, 2, A);
  garenord_pane(garenord_shape(0, R * 2, 5, SP, Z - 2, A), .42f);
  m.st = trim, garenord_ring(0, SP, R, R + 1.25f, Z, Z + .32f, A), garenord_ring(0, SP, R + .9f, R + 1.45f, Z, Z + .5f, A);
  box({-.75f, SP + R - .5f, Z - .4f}, {.75f, SP + R + 1.9f, Z + .85f}, 16);
  if (nr) m.st = statue, m.ball({0, SP + R + .7f, Z + .95f}, {.55f, .75f, .4f}, 9, 6);
  for (float e : {-1.f, 1.f}) {
    m.st = trim;
    box({e * 10.4f - .75f, SP - .55f, Z - 1.9f}, {e * 10.4f + .75f, SP, Z + .4f}, 16);
    garenord_bar({e * 3.3f, 6.3f}, {e * 3.3f, SP + sqrtf(R * R - 3.3f * 3.3f)}, .95f, Z - 2, Z - 1.35f);
    m.st = wall;
    for (float x : {12.95f, 17.85f}) garenord_pilaster(e * x, Z, 2.5f, B + 1.4f, 19.6f, .85f);
  }
  m.st = trim, garenord_bar({-R, SP}, {R, SP}, .85f, Z - 2, Z - 1.25f);
  if (nr) {  // iron bars between the panes
    m.st = iron_;
    for (int i = -5; i <= 5; i++) if (const float x = i * 1.65f; abs(i) != 2) garenord_bar({x, 6}, {x, SP + sqrtf(R * R - x * x)}, .13f, Z - 2, Z - 1.8f);
    for (float y : {8.8f, 14.3f, 17.0f, 19.4f}) { const float x = y > SP ? sqrtf(R * R - (y - SP) * (y - SP)) : R; garenord_bar({-x, y}, {x, y}, .16f, Z - 2, Z - 1.76f); }
  }
  // the clock in the middle of it
  m.st = S(0x23282c, M_METAL, .4f, 0, .5f), m.cyl({0, 14.6f, Z - 1.9f}, {0, 14.6f, Z - 1.1f}, 1.85f, 1.85f, nr ? 28 : 10);
  garenord_clock(0, 14.6f, Z - 1.07f + (nr ? 0 : .1f), 1.6f, 10.15f);
  // the doors at its foot, between small columns
  m.st = wall, garenord_row(-R, R, B, 5.2f, Z - 1.6f, 5, 2.75f, B, 4.3f, false, .8f, 5, .6f, 1);
  m.st = trim, box({-R, 5.0f, Z - 2}, {R, 6.3f, Z - .75f}, 16);
  if (nr) cornice({{-R, Z - .75f}, {R, Z - .75f}}, 6.4f, .4f, .5f, false);
  for (int i = 0; i < 6; i++) { const float x = clampf(-R + i * R * .4f, -R + .5f, R - .5f); nr ? column({x, ground(x, Z) - .1f, Z - 1.15f}, .36f, 5.1f - ground(x, Z), false) : box({x - .4f, B, Z - 1.6f}, {x + .4f, 5, Z - .8f}, 16 | 4 | 8); }
  // the gable: its cornice, a wreathed shield in its field, Paris over it
  rake({-20.9f, 22.35f}, {0, 29.05f}, Z), rake({0, 29.05f}, {20.9f, 22.35f}, Z);
  if (nr) {
    m.st = statue, garenord_ring(0, 25.4f, .85f, 1.3f, Z, Z + .35f, 18, 0, TAU), m.ball({0, 25.4f, Z}, {.85f, .95f, .3f}, 10, 6);
    for (float e : {-1.f, 1.f}) for (int i = 0; i < 4; i++) m.ball({e * (1.9f + i * 1.15f), 24.7f - i * .22f, Z + .05f}, {.75f, .42f - i * .05f, .25f}, 7, 5);
  }
  m.st = trim, box({-1.5f, 28.3f, Z - 1.4f}, {1.5f, 31.2f, Z + 1.1f}, 4), box({-1.8f, 31.2f, Z - 1.7f}, {1.8f, 31.6f, Z + 1.4f});
  m.st = statue, garenord_statue({0, 31.6f, Z - .1f}, 5.9f, 0, RAISE);
  for (float e : {-1.f, 1.f}) {
    entablature(e > 0 ? 11.2f : -20.3f, e > 0 ? 20.3f : -11.2f, Z - .2f, Z + .95f, 19.6f, 22.6f, .95f);
    for (float x : {12.95f, 17.85f}) {  // four cities over the great pilasters
      m.st = trim, box({e * x - 1.05f, 22.6f, Z - 1.2f}, {e * x + 1.05f, 25.1f, Z + 1.05f}, 4), box({e * x - 1.25f, 25.1f, Z - 1.4f}, {e * x + 1.25f, 25.4f, Z + 1.25f});
      m.st = statue, garenord_statue({e * x, 25.4f, Z - .1f}, 4.6f, e * (x > 15 ? .3f : .1f));
    }
    if (nr) {  // a town of the north between them, on a console
      m.st = trim, box({e * 15.4f - .75f, 7.0f, Z}, {e * 15.4f + .75f, 7.35f, Z + .95f}, 16), box({e * 15.4f - .5f, 6.3f, Z}, {e * 15.4f + .5f, 7.0f, Z + .6f}, 16);
      m.st = statue, figure({e * 15.4f, 7.35f, Z + .45f}, 3.0f, 0);
      m.st = trim, box({e * 15.4f - .9f, 11.9f, Z}, {e * 15.4f + .9f, 12.2f, Z + .5f}, 16), box({e * 15.4f - .85f, 13.6f, Z}, {e * 15.4f + .85f, 16.4f, Z + .12f}, 16);
    }
  }
  // ---- either side of it a smaller arch, then two more pilasters with statues; far out a pavilion with the same arch under a pediment; between them a wing of two storeys
  for (float e : {-1.f, 1.f}) {
    auto lo = [&](float a, float b) { return e > 0 ? a : -b; };
    auto hi = [&](float a, float b) { return e > 0 ? b : -a; };
    const float z = Z - .3f, zw = 9.9f;
    auto portal = [&](float c, float pierL, float pierR, auto top) {  // an arch 7.7 m wide with its window and doors
      m.st = wall, garenord_wall(lo(pierL, pierR), hi(pierL, pierR), B, top, z, e * c, 7.7f, B, 9.2f, 1.4f, a_);
      garenord_pane(garenord_shape(e * c, 7.7f, B, 9.2f, z - 1.4f, a_), .38f);
      m.st = trim, garenord_ring(e * c, 9.2f, 3.85f, 4.75f, z, z + .3f, a_), box({e * c - .45f, 12.8f, z - .3f}, {e * c + .45f, 14.2f, z + .6f}, 16);
      garenord_bar({e * c - 3.85f, 9.2f}, {e * c + 3.85f, 9.2f}, .55f, z - 1.4f, z - .8f), garenord_bar({e * c - 3.85f, 4.9f}, {e * c + 3.85f, 4.9f}, .7f, z - 1.4f, z - .6f);
      for (float x : {-1.3f, 1.3f}) garenord_bar({e * c + x, B}, {e * c + x, 12.8f}, .5f, z - 1.4f, z - .9f);
      if (!nr) return;
      for (float o : {-1.f, 1.f}) box({e * c + o * 4.3f - .5f, 8.8f, z - 1.3f}, {e * c + o * 4.3f + .5f, 9.2f, z + .35f}, 16);
      m.st = iron_;
      for (float x : {-2.6f, 0.f, 2.6f}) garenord_bar({e * c + x, B}, {e * c + x, 9.2f + sqrtf(3.85f * 3.85f - x * x)}, .11f, z - 1.4f, z - 1.2f);
      for (float y : {2.6f, 7.0f, 11.1f}) { const float x = y > 9.2f ? sqrtf(3.85f * 3.85f - (y - 9.2f) * (y - 9.2f)) : 3.85f; garenord_bar({e * c - x, y}, {e * c + x, y}, .12f, z - 1.4f, z - 1.18f); }
    };
    portal(24.5f, 20, 37.4f, garenord_top);
    m.st = wall;
    for (float x : {30.6f, 35.4f}) garenord_pilaster(e * x, z, 2.1f, B + 1.2f, 14.6f, .8f);
    rake(e > 0 ? vec2{20, 20.3f} : vec2{-29.2f, 17.65f}, e > 0 ? vec2{29.2f, 17.65f} : vec2{-20, 20.3f}, z);
    entablature(lo(29, 37.5f), hi(29, 37.5f), z - .2f, z + .9f, 14.6f, 16.8f, .8f);
    m.st = trim, box({lo(28.9f, 37.4f), 16.8f, z - 1}, {hi(28.9f, 37.4f), 17.6f, z + .5f}, 4);
    for (float x : {30.6f, 35.4f}) {
      m.st = trim, box({e * x - .95f, 16.85f, z - 1.1f}, {e * x + .95f, 18.9f, z + .95f}, 4), box({e * x - 1.12f, 18.9f, z - 1.3f}, {e * x + 1.12f, 19.2f, z + 1.12f});
      m.st = statue, garenord_statue({e * x, 19.2f, z - .1f}, 4.3f, e * (x > 33 ? .35f : .15f), x > 33 ? RAISE : STAND);
    }
    if (nr) {
      m.st = trim, box({e * 33 - .8f, 3.6f, z}, {e * 33 + .8f, 4.0f, z + .4f}, 16), opening({e * 33, 4.6f, z}, 1.3f, 3.2f, true, dark(), .25f, .12f), opening({e * 33, 9.6f, z}, 1.3f, 2.6f, false, dark(), .25f, .12f);
    }
    // the pavilion at the end
    portal(69.7f, 58.8f, 80.6f, [](float) { return 16.8f; });
    m.st = wall;
    for (float x : {60.4f, 63.2f, 76.2f, 79.0f}) garenord_pilaster(e * x, z, 2.1f, B + 1.2f, 14.6f, .8f);
    entablature(lo(58.8f, 80.6f), hi(58.8f, 80.6f), z - .2f, z + .9f, 14.6f, 16.8f, .8f);
    m.st = wall, sheet({{lo(58.8f, 80.6f), 16.8f, z + .2f}, {hi(58.8f, 80.6f), 16.8f, z + .2f}, {e * 69.7f, 20.4f, z + .2f}});
    rake({lo(58.3f, 81.1f), 17.1f}, {e * 69.7f, 21.0f}, z + .6f), rake({e * 69.7f, 21.0f}, {hi(58.3f, 81.1f), 17.1f}, z + .6f);
    m.st = trim;
    if (nr) garenord_ring(e * 69.7f, 18.5f, .7f, 1.05f, z + .2f, z + .5f, 14, 0, TAU);
    box({e * 69.7f - .8f, 20.9f, z - .9f}, {e * 69.7f + .8f, 22.4f, z + .7f}, 4);
    if (nr) lathe({e * 69.7f, 22.4f, z - .1f}, {{.75f, 0}, {.4f, .35f}, {.8f, 1.0f}, {.75f, 1.3f}, {.3f, 1.7f}, {.35f, 1.9f}, {0, 2.4f}}, 10);
    m.st = wall, garenord_return(e * 20, z, Z, B, 20.8f, e), garenord_return(e * 37.4f, zw, z, B, 17, e), garenord_return(e * 58.8f, zw, z, B, 17, -e);
    // the wing
    const float P = (58.8f - 37.4f) / 5;
    m.st = wall, garenord_row(lo(37.4f, 58.8f), hi(37.4f, 58.8f), B, 7.0f, zw, 5, 2.5f, B, 4.3f, true, .7f, 11 + (int)e, .6f, 1);
    m.st = wall, garenord_row(lo(37.4f, 58.8f), hi(37.4f, 58.8f), 7.0f, 13.4f, zw, 5, 1.95f, 8.3f, 12.3f, false, .5f, 21 + (int)e, .45f, 1);
    m.st = trim, box({lo(37.4f, 58.8f), 6.3f, zw}, {hi(37.4f, 58.8f), 7.3f, zw + 1.0f}, 16);
    if (nr) cornice({{lo(37.4f, 58.8f), zw + 1.0f}, {hi(37.4f, 58.8f), zw + 1.0f}}, 7.4f, .3f, .45f, false);
    cornice({{lo(37.4f, 58.8f), zw}, {hi(37.4f, 58.8f), zw}}, 14.4f, .75f, 1.1f, false);
    balustrade({lo(37.4f, 58.8f), 14.4f, zw + .15f}, {hi(37.4f, 58.8f), 14.4f, zw + .15f}, 1.1f, .55f);
    for (int i = 0; i < 6; i++) {
      const float x = e * (i == 0 ? 38.0f : i == 5 ? 58.2f : 37.4f + i * P), y = ground(x, 11);
      m.st = trim;
      if (!nr) { box({x - .45f, B, zw}, {x + .45f, 6.3f, zw + .8f}, 16 | 4 | 8), box({x - .5f, 7.3f, zw}, {x + .5f, 10.4f, zw + .7f}, 16 | 4); continue; }
      column({x, y - .1f, zw + .5f}, .40f, 6.4f - y, false);
      box({x - .5f, 7.4f, zw}, {x + .5f, 8.0f, zw + 1.05f}, 16 | 4);
      m.st = statue, figure({x, 8.0f, zw + .5f}, 2.7f, 0);
      m.st = trim, box({x - .62f, 11.9f, zw}, {x + .62f, 13.3f, zw + .14f}, 16);
      if (i < 5) { const float c = e * (37.4f + (i + .5f) * P); box({c - 1.35f, 7.9f, zw}, {c + 1.35f, 8.25f, zw + .35f}, 16), box({c - 1.35f, 12.4f, zw}, {c + 1.35f, 12.9f, zw + .35f}, 16); }
    }
    // its roof, the ends of the building, the sides of the raised parts
    m.st = low, m.quad({lo(37.4f, 58.8f), 14.4f, zw}, {hi(37.4f, 58.8f), 14.4f, zw}, {hi(37.4f, 58.8f), 14.4f, -15}, {lo(37.4f, 58.8f), 14.4f, -15});
    m.st = roof, gable(lo(58.8f, 80.6f), -15, hi(58.8f, 80.6f), z + .3f, 16.9f, 3.6f, false, wall);
    {
      Turned t(*this, {0, 0, 0}, e > 0 ? -PI / 2 : PI / 2);
      const float a = e > 0 ? -z : -15, b = e > 0 ? 15 : z;
      m.st = wall, garenord_row(a, b, B, 7.2f, 80.6f, 5, 2.3f, B, 4.2f, true, .5f, 31, .5f, 1), m.st = wall, garenord_row(a, b, 7.2f, 14.8f, 80.6f, 5, 1.9f, 8.6f, 12.4f, false, .4f, 32, .45f, 1);
      cornice({{a, 80.6f}, {b, 80.6f}}, 16.8f, .8f, 1.6f, false), m.st = wall, m.quad({a, 14.8f, 80.6f}, {b, 14.8f, 80.6f}, {b, 16.8f, 80.6f}, {a, 16.8f, 80.6f});
      m.quad({a, 13, 37.4f}, {b, 13, 37.4f}, {b, 17.6f, 37.4f}, {a, 17.6f, 37.4f});
    }
    {
      Turned t(*this, {0, 0, 0}, e > 0 ? PI / 2 : -PI / 2);
      const float a = e > 0 ? -15 : -z, b = e > 0 ? z : 15;
      m.st = wall, m.quad({a, 13, -58.8f}, {b, 13, -58.8f}, {b, 16.9f, -58.8f}, {a, 16.9f, -58.8f});
    }
    solid({lo(37.4f, 58.8f), B, -15}, {hi(37.4f, 58.8f), 14, zw + .95f}), solid({lo(58.8f, 80.6f), B, -15}, {hi(58.8f, 80.6f), 17, z + .3f}), solid({lo(20, 37.4f), B, -15}, {hi(20, 37.4f), 18, z + .3f});
    solid({lo(58.8f, 65.2f), B, z}, {hi(58.8f, 65.2f), 17, z + 1}), solid({lo(74.2f, 80.6f), B, z}, {hi(74.2f, 80.6f), 17, z + 1}), solid({lo(29.4f, 36.7f), B, z}, {hi(29.4f, 36.7f), 17, z + 1}), solid({lo(10.4f, 20), B, 5}, {hi(10.4f, 20), 22, Z + 1.05f});
  }
  solid({-20, B, -15}, {20, 24, Z - .7f});
  // ---- the back: the wall over the wings, and the roofs that lead to the halls
  m.st = roof;
  gable(-20, -15, 20, Z - .8f, 20.8f, 6.1f, false, wall);
  for (float e : {-1.f, 1.f}) {
    e > 0 ? m.quad({37.4f, 14.9f, Z - 1}, {37.4f, 14.9f, -15}, {20, 18.8f, -15}, {20, 18.8f, Z - 1}) : m.quad({-37.4f, 14.9f, -15}, {-37.4f, 14.9f, Z - 1}, {-20, 18.8f, Z - 1}, {-20, 18.8f, -15});
    Turned t(*this, {0, 0, 0}, e > 0 ? -PI / 2 : PI / 2);
    const float a = e > 0 ? -Z + 1 : -15, b = e > 0 ? 15 : Z - 1;
    garenord_pane({{a, 18.7f, 20}, {b, 18.7f, 20}, {b, 20.8f, 20}, {a, 20.8f, 20}}, .25f);
  }
  {  // the wall that closes the building towards the halls beside the raised part
    Turned t(*this, {0, 0, 0}, PI);
    m.st = wall;
    for (float e : {-1.f, 1.f}) m.quad({e > 0 ? 37.4f : -80.6f, B, 15}, {e > 0 ? 80.6f : -37.4f, B, 15}, {e > 0 ? 80.6f : -37.4f, 14.4f, 15}, {e > 0 ? 37.4f : -80.6f, 14.4f, 15}), m.quad({e > 0 ? 58.8f : -80.6f, 14.4f, 15}, {e > 0 ? 80.6f : -58.8f, 14.4f, 15}, {e > 0 ? 80.6f : -58.8f, 16.9f, 15}, {e > 0 ? 58.8f : -80.6f, 16.9f, 15});
    m.st = trim;  // the back of the gable
    m.quad({-20, 20.8f, -Z + 1}, {20, 20.8f, -Z + 1}, {20, 23, -Z + 1}, {-20, 23, -Z + 1}), sheet({{-20, 23, -Z + 1}, {20, 23, -Z + 1}, {0, 29, -Z + 1}});
    for (float e : {-1.f, 1.f}) sheet({{e > 0 ? 20.f : -37.4f, 14.4f, -Z + 1.3f}, {e > 0 ? 37.4f : -20.f, 14.4f, -Z + 1.3f}, {e > 0 ? 37.4f : -20.f, e > 0 ? 17.4f : 20.2f, -Z + 1.3f}, {e > 0 ? 20.f : -37.4f, e > 0 ? 20.2f : 17.4f, -Z + 1.3f}});
  }
  lamp({0, 4.2f, Z + 3}, vec3{1, .76f, .46f} * 6, 26), lamp({-24.5f, 4, Z + 3}, vec3{1, .76f, .46f} * 4, 18), lamp({24.5f, 4.4f, Z + 3}, vec3{1, .76f, .46f} * 4, 18), lamp({-50, 4, Z + 3}, vec3{1, .76f, .46f} * 4, 20), lamp({50, 4.6f, Z + 3}, vec3{1, .76f, .46f} * 4, 20);
}
void garenord_halls() {
  const float Z0 = -195, Z1 = -15, B = -3;
  const Finish wall = stone(0xb9ad98, .5f, .010f), trim = carved(0xc6bca8, .010f), low = zinc(0x9aa1a6), iron_ = S(0x87949a, M_METAL, .6f, 0, .5f), steel = S(0xb9c0c2, M_METAL, .4f, 0, .5f);
  // the great hall: a nave and two aisles
  garenord_roof(-20, 20, Z0, Z1, 20.8f, 6.1f, 6, low);
  for (float e : {-1.f, 1.f}) {
    const float x0 = e > 0 ? 20.f : -37.4f, x1 = e > 0 ? 37.4f : -20.f;
    m.st = low, e > 0 ? m.quad({37.4f, 14.9f, Z1}, {37.4f, 14.9f, Z0}, {32, 16.1f, Z0}, {32, 16.1f, Z1}) : m.quad({-37.4f, 14.9f, Z0}, {-37.4f, 14.9f, Z1}, {-32, 16.1f, Z1}, {-32, 16.1f, Z0});
    m.st = garenord_glazing(), sheet(e > 0 ? std::vector<vec3>{{32, 16.1f, Z1}, {32, 16.1f, Z0}, {20, 18.8f, Z0}, {20, 18.8f, Z1}} : std::vector<vec3>{{-32, 16.1f, Z0}, {-32, 16.1f, Z1}, {-20, 18.8f, Z1}, {-20, 18.8f, Z0}});
    if (nr) {
      m.st = S(0x8b9499, M_METAL, .55f, 0, .3f);
      const vec3 up{e * .028f, .12f, 0};
      auto P = [&](float x, float z) { return vec3{e * x, 16.1f + (32 - x) * .225f, z} + up; };
      for (int i = 0; i <= 30; i++) { const float q = lerp(Z0 + .2f, Z1 - .2f, i / 30.f), a = q + e * .12f, b = q - e * .12f; m.quad(P(32, a), P(32, b), P(20, b), P(20, a)); }
      for (float x : {31.8f, 26.f}) e > 0 ? m.quad(P(x, Z1), P(x, Z0), P(x - .3f, Z0), P(x - .3f, Z1)) : m.quad(P(x, Z0), P(x, Z1), P(x - .3f, Z1), P(x - .3f, Z0));
    }
    // side halls, lower
    garenord_roof(e > 0 ? 37.4f : -72.f, e > 0 ? 72.f : -37.4f, Z0, Z1, 10.4f, 4.2f, 6, low);
    Turned t(*this, {0, 0, 0}, e > 0 ? -PI / 2 : PI / 2);
    const float a = e > 0 ? -Z1 : Z0, b = e > 0 ? -Z0 : Z1;
    garenord_pane({{a, 18.7f, 20}, {b, 18.7f, 20}, {b, 20.8f, 20}, {a, 20.8f, 20}}, .22f);
    garenord_pane({{a, 10.3f, 37.4f}, {b, 10.3f, 37.4f}, {b, 14.9f, 37.4f}, {a, 14.9f, 37.4f}}, .22f);
    m.st = iron_;
    const int n = nr ? 60 : 12;
    for (int i = 0; i <= n; i++) { const float x = lerp(a + .3f, b - .3f, (float)i / n), w = nr ? .14f : .5f; garenord_bar({x, 10.3f}, {x, 14.9f}, w, 37.4f, 37.56f); if (nr) garenord_bar({x, 18.7f}, {x, 20.8f}, w, 20, 20.14f); }
    m.st = wall, garenord_row(a, b, B, 10.0f, 72, nr ? 30 : 20, 3.2f, nr ? 1.9f : 1.9f, 5.2f, true, .5f, 41, .4f, 2);
    m.st = trim, cornice({{a, 72}, {b, 72}}, 10.5f, .6f, .9f, false);
    if (nr) for (int i = 0; i <= 30; i++) box({lerp(a + .5f, b - .5f, i / 30.f) - .5f, B, 72}, {lerp(a + .5f, b - .5f, i / 30.f) + .5f, 9.7f, 72.22f}, 16 | 4 | 8);
    solid({e > 0 ? 37.4f : -72.3f, B, Z0}, {e > 0 ? 72.3f : -37.4f, 14, Z1});
    (void)x0, (void)x1;
  }
  solid({-37.4f, B, Z0}, {37.4f, 20, Z1});
  {  // the end towards the tracks, all glass
    Turned t(*this, {0, 0, 0}, PI);
    garenord_end(-20, 20, B, 20.8f, 6.1f, -Z0, 2, iron_);
    for (float e : {-1.f, 1.f}) {
      const float x0 = e > 0 ? 20.f : -37.4f, x1 = e > 0 ? 37.4f : -20.f;
      garenord_end(x0, x1, B, 15, 0, -Z0, 2, iron_);
      garenord_pane({{x0, 15, -Z0}, {x1, 15, -Z0}, {e > 0 ? x0 : x1, 18.8f, -Z0}}, 0, true);
      garenord_end(e > 0 ? 37.4f : -72.f, e > 0 ? 72.f : -37.4f, B, 10.4f, 4.2f, -Z0, 2, iron_);
    }
  }
  // ---- the glass hall of 2001 for the suburban lines, on the right
  const float X0 = 72.3f, X1 = 128, H = 11.5f, F = -2.6f, K = -92;
  m.st = S(0xc3c8c8, M_METAL, .5f, 0, .3f), box({X0, H - .9f, K}, {X1, H, F}, 4 | 1);
  garenord_pane({{80.7f, -3, F - .3f}, {X1 - .2f, -3, F - .3f}, {X1 - .2f, H - .9f, F - .3f}, {80.7f, H - .9f, F - .3f}}, 0, true);
  {
    Turned t(*this, {0, 0, 0}, -PI / 2);
    garenord_pane({{-F, -3, X1 - .3f}, {-K, -3, X1 - .3f}, {-K, H - .9f, X1 - .3f}, {-F, H - .9f, X1 - .3f}}, 0, true);
    m.st = steel;
    for (int i = 0; i <= (nr ? 22 : 8); i++) { const float x = lerp(-F + .2f, -K - .2f, i / (nr ? 22.f : 8.f)); garenord_bar({x, -3}, {x, H - .9f}, nr ? .2f : .5f, X1 - .3f, X1 - .1f); }
    if (nr) for (float y : {3.4f, 6.4f}) garenord_bar({-F, y}, {-K, y}, .16f, X1 - .3f, X1 - .08f);
  }
  {
    Turned t(*this, {0, 0, 0}, PI);
    m.st = S(0x9aa0a2, M_METAL, .6f, 0, .2f), m.quad({-X1, -3, -K}, {-X0, -3, -K}, {-X0, H - .8f, -K}, {-X1, H - .8f, -K});
  }
  m.st = steel;
  for (int i = 0; i <= (nr ? 15 : 6); i++) { const float x = lerp(81, X1 - .2f, i / (nr ? 15.f : 6.f)); garenord_bar({x, -3}, {x, H - .9f}, nr ? .2f : .5f, F - .3f, F - .1f); }
  if (nr) for (float y : {3.6f, 6.6f}) garenord_bar({80.7f, y}, {X1, y}, .16f, F - .3f, F - .08f);
  for (int i = 0; i < 4; i++) {  // round skylights along it
    const float c = X0 + 7 + i * 13.9f, r = 3.6f;
    const int n = nr ? 10 : 5;
    for (int j = 0; j < n; j++) {
      const float a = PI * j / n, b = PI * (j + 1) / n;
      garenord_pane({{c + cosf(a) * r, H + sinf(a) * 2.6f, F - 3}, {c + cosf(a) * r, H + sinf(a) * 2.6f, K + 3}, {c + cosf(b) * r, H + sinf(b) * 2.6f, K + 3}, {c + cosf(b) * r, H + sinf(b) * 2.6f, F - 3}}, 0, true);
    }
    std::vector<vec3> p;
    for (int j = 0; j <= n; j++) p.push_back({c + cosf(PI * j / n) * r, H + sinf(PI * j / n) * 2.6f, F - 3});
    garenord_pane(p, 0, true);
    m.st = steel;
    if (nr) for (int j = 0; j <= 14; j++) { const float z = lerp(F - 3.1f, K + 3.1f, j / 14.f); for (int q = 0; q < 8; q++) { const float a = PI * q / 8, b = PI * (q + 1) / 8; m.quad({c + cosf(a) * 3.7f, H + sinf(a) * 2.7f, z + .1f}, {c + cosf(a) * 3.7f, H + sinf(a) * 2.7f, z - .1f}, {c + cosf(b) * 3.7f, H + sinf(b) * 2.7f, z - .1f}, {c + cosf(b) * 3.7f, H + sinf(b) * 2.7f, z + .1f}); } }
  }
  solid({X0, -3, K}, {X1, H, F - .1f}, SF_METAL);
  lamp({95, 6, F + 3}, vec3{.9f, .95f, 1} * 4, 22);
}
void garenord() { part ? garenord_halls() : garenord_front(); }
