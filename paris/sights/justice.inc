// The Palace of Justice on the Ile de la Cite, with the Sainte-Chapelle and the Conciergerie. x runs to the northern quay, z to Boulevard du Palais.
//   part 0 the Cour du Mai with its grille, steps and square dome; 1 the Sainte-Chapelle; 2 the boulevard north of the court, the clock tower and the Conciergerie with its twin towers;
//   3 the tower Bonbec and the Court of Cassation on the quay; 4 the front to Rue de Harlay; 5 the ranges round the court of the chapel and what fills the rest.
struct justice_Row {  // a row of windows: height of the sill, height, width; kind 0 square, 1 with a round head, 2 pointed
  float sill, h, w;
  int kind;
};
static constexpr float JP_H = 17.4f;  // the eaves of the main body behind the Cour du Mai
static Finish justice_wall() { return stone(0xc6bca7, .5f, .019f); }
static Finish justice_old() { return stone(0xbcb19b, .42f, .020f); }   // the walls of the Middle Ages
static Finish justice_trim() { return carved(0xd9d0be, .021f); }
static Finish justice_pale() { return stone(0xcdc3ae, .42f, .017f); }  // the chapel
static Finish justice_paleTrim() { return carved(0xdad1be, .018f); }

// ---- pointed work: all of it looks along +z of the present frame ----
void justice_cut(float x0, float x1, float y0, float y1, float z, float c, float w, float sill, float sp, int n) {  // a wall with one pointed hole
  const float l = c - w * .5f, r = c + w * .5f;
  if (l > x0 + .01f) m.quad({x0, y0, z}, {l, y0, z}, {l, y1, z}, {x0, y1, z});
  if (r < x1 - .01f) m.quad({r, y0, z}, {x1, y0, z}, {x1, y1, z}, {r, y1, z});
  if (sill > y0 + .01f) m.quad({l, y0, z}, {r, y0, z}, {r, sill, z}, {l, sill, z});
  for (int j = 0; j < n; j++) { const vec2 u = arch((float)j / n, w, true), v = arch((j + 1.f) / n, w, true); m.quad({c + u.x, sp + u.y, z}, {c + v.x, sp + v.y, z}, {c + v.x, y1, z}, {c + u.x, y1, z}); }
}
void justice_jamb(float c, float w, float sill, float sp, float z0, float z1, int n) {  // its inside, from z1 back to z0
  const float l = c - w * .5f, r = c + w * .5f;
  m.quad({l, sill, z1}, {l, sill, z0}, {l, sp, z0}, {l, sp, z1}), m.quad({r, sill, z0}, {r, sill, z1}, {r, sp, z1}, {r, sp, z0}), m.quad({l, sill, z1}, {r, sill, z1}, {r, sill, z0}, {l, sill, z0});
  for (int j = 0; j < n; j++) { const vec2 u = arch((float)j / n, w, true), v = arch((j + 1.f) / n, w, true); m.quad({c + u.x, sp + u.y, z0}, {c + v.x, sp + v.y, z0}, {c + v.x, sp + v.y, z1}, {c + u.x, sp + u.y, z1}); }
}
void justice_fill(float c, float w, float sill, float sp, float z, int n) {  // what closes it
  std::vector<vec3> p{{c - w * .5f, sill, z}, {c + w * .5f, sill, z}};
  for (int j = n; j >= 0; j--) { const vec2 u = arch((float)j / n, w, true); p.push_back({c + u.x, sp + u.y, z}); }
  sheet(p);
}
void justice_band(const std::vector<vec2> &p, float w, float z, float d, bool ring = false) {  // a flat band w wide along a line in the wall, its face at z, d thick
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
static std::vector<vec2> justice_bow(float c, float w, float sill, float sp, int n) {  // the line round an opening, from its left foot over the top to its right one
  std::vector<vec2> p;
  if (sill < sp - .05f) p.push_back({c - w * .5f, sill});
  for (int j = 0; j <= n; j++) p.push_back(vec2{c, sp} + arch((float)j / n, w, true));
  if (sill < sp - .05f) p.push_back({c + w * .5f, sill});
  return p;
}
static std::vector<vec2> justice_circle(vec2 c, float r, int n, float a0 = 0) {
  std::vector<vec2> p;
  for (int i = 0; i < n; i++) p.push_back(c + vec2{cosf(a0 + TAU * i / n), sinf(a0 + TAU * i / n)} * r);
  return p;
}
void justice_disc(vec2 c, float r, float z, int n, float a0 = 0) {
  std::vector<vec3> p;
  for (vec2 q : justice_circle(c, r, n, a0)) p.push_back({q.x, q.y, z});
  sheet(p);
}
void justice_bud(vec3 p, float r) {  // a crocket, a knob of leaves
  const vec3 e[5] = {{r, 0, r * .6f}, {-r, 0, r * .6f}, {0, 0, -r * 1.1f}, {0, r * 1.2f, 0}, {0, -r, 0}};
  for (int i = 0; i < 3; i++) { const vec3 a = p + e[i], b = p + e[(i + 1) % 3]; sheet({a, p + e[3], b}), sheet({b, p + e[4], a}); }
}
void justice_spike(vec3 p, float w, float h) {  // a pyramid w wide, h high
  const float r = w * .5f;
  const vec3 c[4] = {{-r, 0, r}, {r, 0, r}, {r, 0, -r}, {-r, 0, -r}};
  for (int i = 0; i < 4; i++) sheet({p + c[i], p + c[(i + 1) % 4], p + vec3{0, h, 0}});
}
void justice_pinnacle(vec3 p, float w, float h) {  // a little tower: a shaft, four small gables, a spire with knobs
  box({p.x - w * .5f, p.y, p.z - w * .5f}, {p.x + w * .5f, p.y + h * .36f, p.z + w * .5f}, 4 | 8);
  justice_spike({p.x, p.y + h * .36f, p.z}, w * 1.1f, h * .64f);
  if (!nr) return;
  const float y = p.y + h * .36f, r = w * .56f;
  for (int i = 0; i < 4; i++) {
    Turned t(*this, {p.x, y, p.z}, i * PI / 2);
    sheet({{-r, -w * .25f, r}, {r, -w * .25f, r}, {0, w * .95f, r}});
    m.quad({r, -w * .25f, r}, {r * .8f, -w * .25f, 0}, {0, w * .95f, 0}, {0, w * .95f, r}), m.quad({-r * .8f, -w * .25f, 0}, {-r, -w * .25f, r}, {0, w * .95f, r}, {0, w * .95f, 0});
  }
  for (int j = 1; j < 4; j++) { const float q = (1 - j * .22f) * w * .55f, Y = y + h * .64f * j * .22f; for (int i = 0; i < 2; i++) justice_bud({p.x + (i ? q : -q), Y, p.z + (i ? -q : q)}, w * .12f); }
  justice_bud({p.x, p.y + h * .985f, p.z}, w * .22f);
}
void justice_pane(float c, float y, float w, float h, float z, int id) {  // a pointed window as the houses have them, with bars, curtains and lights
  const Finish keep = m.st;
  m.st = CityKit::front(rgb(0xb9ad98), HS_BRICK, 0, 15);  // of that pattern only the window itself falls on the shape
  const float u = 64 * 7 + (id % 24 + .5f) * 64 / 24, v = 2.9f * (1 + id / 24 % 12) + .74f, sp = h - w * .866f;
  const uint32_t i0 = (uint32_t)m.out->v.size();
  int n = 0;
  auto put = [&](float x, float q) { m.vert({c + x, y + q, z}, {0, 0, 1}, {u + x * 1.31f / w, v + q * 1.67f / h}), n++; };
  put(-w * .5f, 0), put(w * .5f, 0);
  const int S_ = nr ? 6 : 2;
  for (int j = S_; j >= 0; j--) { const vec2 a = arch((float)j / S_, w, true); put(a.x, sp + a.y); }
  for (int j = 1; j + 1 < n; j++) m.tri(i0, i0 + j, i0 + j + 1);
  m.st = keep;
}

// ---- ranges ----
static float justice_turn(vec2 a, vec2 b) { return atan2f(b.y - a.y, b.x - a.x); }
void justice_slab(vec2 a, vec2 b, float D, float y0, float y1) {  // the solid of a body whose front runs from a to b, left to right as seen from outside, D deep
  const vec2 u = norm(b - a), n{-u.y, u.x}, c = (a + b) * .5f - n * (D * .5f);
  solidTurned({c.x, 0, c.y}, len(b - a) * .5f, D * .5f, justice_turn(a, b), y0, y1);
}
void justice_face(vec2 a, vec2 b, float foot, float top, int n, const std::vector<justice_Row> &R, int id, Finish wall) {  // a plain front with n windows in each row
  const float L = len(b - a);
  Turned t(*this, {a.x, 0, a.y}, justice_turn(a, b));
  m.st = wall, m.quad({0, foot, 0}, {L, foot, 0}, {L, top, 0}, {0, top, 0});
  for (size_t j = 0; j < R.size(); j++)
    for (int i = 0; i < n; i++) {
      const justice_Row &r = R[j];
      const float c = (i + .5f) * L / n, e = nr ? .035f : .16f;
      if (r.kind == 2) justice_pane(c, r.sill, r.w, r.h, e, id + i * 5 + (int)j * 37);
      else invalides_pane(c, r.sill, r.w, r.h, e, r.kind == 1, id + i * 5 + (int)j * 37);
      if (!nr) continue;
      m.st = justice_trim();
      if (r.kind < 2) { invalides_frame(c, {r.sill, r.h, r.w, r.kind == 1}, 0, j == 1 && r.kind == 0); continue; }
      const float sp = r.sill + r.h - r.w * .866f;
      justice_band(justice_bow(c, r.w + .30f, r.sill, sp, 6), .30f, .16f, .16f);
      box({c - .07f, r.sill, 0}, {c + .07f, r.sill + r.h - .2f, .10f}, 4 | 8 | 16), box({c - r.w * .5f, sp - .15f, 0}, {c + r.w * .5f, sp, .09f}, 1 | 2 | 16);
      box({c - r.w * .5f - .4f, r.sill - .24f, 0}, {c + r.w * .5f + .4f, r.sill, .26f}, 16);
    }
}
// The roof over a body with its front from a to b, D deep: two slopes of slate to a ridge. hips: 1 the end at a slopes too, 2 the one at b; else that end is a gable of stone.
void justice_roof(vec2 a, vec2 b, float D, float y, float rise, int hips) {
  const float L = len(b - a), o = .35f, ra = hips & 1 ? std::min(D * .42f, L * .45f) : 0, rb = hips & 2 ? std::min(D * .42f, L * .45f) : 0;
  Turned t(*this, {a.x, y, a.y}, justice_turn(a, b));
  const float xa = hips & 1 ? -o : 0, xb = hips & 2 ? L + o : L, c = -D * .5f;
  const vec3 A{xa, 0, o}, B{xb, 0, o}, C{xb, 0, -D - o}, E{xa, 0, -D - o}, P{ra, rise, c}, Q{L - rb, rise, c};
  m.st = slate();
  m.quad(A, B, Q, P), m.quad(C, E, P, Q);
  if (!(hips & 1)) m.st = justice_wall();
  sheet({E, A, P});
  m.st = hips & 2 ? slate() : justice_wall();
  sheet({B, C, Q});
  if (!nr) return;
  m.st = lead();
  box({ra, rise - .15f, c - .16f}, {L - rb, rise + .12f, c + .16f}, 4);
}
struct justice_Range {
  float D, H, rise;             // how deep, to the eaves, how high the slates rise above them
  int n;                        // windows across
  std::vector<justice_Row> R;
  int hips, back, dormers;      // see justice_roof(); back: 1 painted windows on its other long side, 2 real ones when near; dormers: one over every so many windows, 0 none
};
void justice_range(vec2 a, vec2 b, const justice_Range &r, int id, Finish wall, float foot = -2) {
  const vec2 u = norm(b - a), n{-u.y, u.x}, c = b - n * r.D, d = a - n * r.D;
  justice_face(a, b, foot, r.H, r.n, r.R, id, wall);
  m.st = justice_trim();
  if (nr) mould({a, b}, {{0, r.H - .75f}, {.14f, r.H - .7f}, {.14f, r.H - .45f}, {.42f, r.H - .25f}, {.45f, r.H}, {-.3f, r.H + .02f}}, false);
  else mould({a, b}, {{0, r.H - .7f}, {.45f, r.H - .2f}, {.45f, r.H}, {-.3f, r.H + .02f}}, false);
  if (nr && r.R.size() > 1) { const float y = r.R[1].sill - 1.0f; mould({a, b}, {{0, y - .3f}, {.18f, y - .25f}, {.18f, y}, {0, y + .05f}}, false); }
  if (r.back == 2 && nr) justice_face(c, d, foot, r.H, (int)(len(d - c) / 4.6f), r.R, id + 30, wall), m.st = justice_trim(), mould({c, d}, {{0, r.H - .7f}, {.45f, r.H - .2f}, {.45f, r.H}, {-.3f, r.H + .02f}}, false);
  else if (r.back) windows({c.x, 0, c.y}, {d.x, 0, d.y}, 0, r.H, std::max(2, (int)r.R.size()), 3.6f, rgb(0xc6bca7), id + 3, HS_STONE);
  if (r.rise > 0) justice_roof(a, b, r.D, r.H, r.rise, r.hips);
  if (r.dormers) louvre_dormers(a, b, r.H, len(b - a) / r.n, r.D * .45f, r.dormers, id + 60);
  justice_slab(a, b, r.D, foot, r.H);
}
void justice_block(const std::vector<vec2> &p, float y0, float y1, Finish roof) {  // a body that nobody sees much of
  m.st = justice_wall(), prism(p, y0, y1, false), m.st = roof, prism(p, y0, y1, true, false);
}

// ---- part 0: the Cour du Mai ----
void justice_grille(float x0, float x1, float z, float h, bool pylons = true) {  // the gilded iron fence before the court
  const float g_ = std::min(ground(x0, z), ground(x1, z)), L = x1 - x0;
  const Finish black = S(0x17191a, M_METAL, .45f, 0, .4f);
  m.st = stone(0xc4baa6, .5f, .01f), box({x0, g_ - .5f, z - .3f}, {x1, g_ + .75f, z + .3f}, 4);
  m.st = S(0x17191a, M_FENCE, .5f, 0, 1);
  m.quadUV({x0, g_ + .75f, z}, {x1, g_ + .75f, z}, {x1, h - .6f, z}, {x0, h - .6f, z}, {0, 0, L * .75f, .84f}), m.quadUV({x1, g_ + .75f, z - .012f}, {x0, g_ + .75f, z - .012f}, {x0, h - .6f, z - .012f}, {x1, h - .6f, z - .012f}, {L * .75f, 0, 0, .84f});
  m.st = black;
  for (float y : {g_ + 1.0f, h - 1.5f, h - .65f}) box({x0, y, z - .04f}, {x1, y + .08f, z + .04f}, 1 | 2);
  solid({x0, g_ - .5f, z - .2f}, {x1, h, z + .2f}, SF_CONCRETE, true);
  if (!nr) return;
  m.st = gold(.01f);
  const int n = std::max(1, (int)(L / .5f));
  for (int i = 0; i < n; i++) { const float x = x0 + (i + .5f) * L / n; m.cyl({x, h - .6f, z}, {x, h - (i & 1 ? .25f : .05f), z}, .06f, .005f, 4, false); }
  const int k_ = std::max(1, (int)(L / 1.5f));
  for (int i = 0; i < k_; i++) justice_disc({x0 + (i + .5f) * L / k_, h - 1.04f}, .26f, z + .05f, 8);
  if (!pylons) return;
  const int q = std::max(1, (int)roundf(L / 5.4f));
  for (int i = 0; i <= q; i++) {  // the posts, with a globe on each
    const float x = lerp(x0 + .3f, x1 - .3f, (float)i / q);
    m.st = black, box({x - .17f, g_ + .75f, z - .17f}, {x + .17f, h + .5f, z + .17f}, 4);
    m.st = gold(.01f), box({x - .26f, h + .5f, z - .26f}, {x + .26f, h + .64f, z + .26f}), box({x - .06f, g_ + 1.2f, z + .17f}, {x + .06f, h - .2f, z + .21f}, 16);
    m.ball({x, h + .92f, z}, {.25f, .29f, .25f}, 8, 6);
  }
}
void justice_dome(float cx, float z0, float z1, float hw, float y) {  // the square dome over the steps, slate with rolls of lead on its corners
  const std::vector<vec2> P = nr ? std::vector<vec2>{{0, 0}, {.12f, 1.9f}, {.5f, 3.9f}, {1.15f, 5.8f}, {2.1f, 7.6f}, {3.3f, 9.1f}, {4.8f, 10.3f}, {5.6f, 10.7f}} : std::vector<vec2>{{0, 0}, {.5f, 3.9f}, {2.1f, 7.6f}, {5.6f, 10.7f}};
  invalides_crown(cx - hw, z0, cx + hw, z1, y, P);
  const float e = P.back().x, Y = y + P.back().y, tx = hw - e, a0 = z0 + e, a1 = z1 - e;
  m.st = lead(0x8a9298);
  for (float sx : {-1.f, 1.f})
    for (int sz = 0; sz < 2; sz++)
      for (size_t i = 0; i + 1 < P.size(); i++) {
        auto k_ = [&](vec2 v) { return vec3{cx + sx * (hw - v.x), y + v.y, sz ? z1 - v.x : z0 + v.x}; };
        m.cyl(k_(P[i]), k_(P[i + 1]), .32f, .32f, nr ? 6 : 3, false);
      }
  box({cx - tx - .7f, Y, a0 - .7f}, {cx + tx + .7f, Y + .5f, a1 + .7f}, 4);
  if (!nr) { box({cx - tx, Y + .5f, a0}, {cx + tx, Y + 1.6f, a1}, 4); return; }
  balustrade({cx - tx, Y + .5f, a1}, {cx + tx, Y + .5f, a1}, 1.2f), balustrade({cx + tx, Y + .5f, a1}, {cx + tx, Y + .5f, a0}, 1.2f), balustrade({cx + tx, Y + .5f, a0}, {cx - tx, Y + .5f, a0}, 1.2f), balustrade({cx - tx, Y + .5f, a0}, {cx - tx, Y + .5f, a1}, 1.2f);
  for (float sx : {-1.f, 1.f}) for (float z : {a0, a1}) lathe({cx + sx * tx, Y + 1.6f, z}, {{.3f, 0}, {.12f, .3f}, {.34f, .8f}, {.2f, 1.2f}, {.02f, 1.8f}}, 7);
}
void justice_court() {
  const float AX = -12, FL = 4, H = 13.4f, HM = JP_H;  // the axis; the floor at the head of the steps; the eaves of the two arms and of the main body
  const Finish wall = justice_wall(), trim = justice_trim(), relief = carved(0xc9bfaa, .023f);
  const louvre_Rows arm{{0, 5.4f, 2.6f, 1.0f, 4.7f, LV_ARCADE, 0, 0, .6f}, {5.4f, H, 1.7f, 6.9f, 10.6f, LV_RECT, LV_HOOD, LV_PILASTER, 1.2f}};
  const louvre_Rows end{{0, 5.4f, 2.6f, 1.0f, 4.7f, LV_ARCADE, 0, 0, .6f}, {5.4f, H + .9f, 1.9f, 6.9f, 11.0f, LV_ROUND, LV_POINTED, LV_COLUMN, 1.5f}};
  const louvre_Rows body{{0, 5.4f, 1.8f, 1.5f, 4.2f, LV_RECT, LV_FRAME, 0, .6f}, {5.4f, HM, 1.8f, 6.9f, 10.6f, LV_ROUND, LV_HOOD, LV_PILASTER, 1.4f}, {5.4f, 12.4f, 1.7f, 12.8f, 15.2f, LV_RECT, LV_FRAME, 0, 0}};
  // the two arms along the court, each ends in a pavilion with a gable on the boulevard
  louvre_face({7, 12}, {7, 42}, arm, 0, 4.3f, 210), louvre_bands({{7, 12}, {7, 42}}, arm, 0, .4f, false);
  louvre_face({-31, 41}, {-31, 12}, arm, 0, 4.2f, 240), louvre_bands({{-31, 41}, {-31, 12}}, arm, 0, .4f, false);
  const std::vector<justice_Row> B_{{1.8f, 2.8f, 1.5f, 1}, {7.4f, 3.4f, 1.5f, 0}};  // the sides to the court of the chapel
  if (nr) justice_face({-38.4f, 12}, {-38.4f, 41}, -2, H, 7, B_, 1400, wall); else windows({-38.4f, 0, 12}, {-38.4f, 0, 41}, 0, H, 2, 4.2f, rgb(0xc6bca7), 31, HS_STONE);
  justice_roof({7, 12}, {7, 42}, 13, H, 3.9f, 0), justice_roof({-31, 41}, {-31, 12}, 7.4f, H, 3.6f, 0);
  solid({7, -2, 12}, {20, H, 42}), solid({-38.4f, -2, 12}, {-31, H, 41});
  louvre_pavilion({13.5f, 49}, 0, 13, 14, 0, end, 3, 1 | 8, 0, 0, 3.0f, 270), louvre_pavilion({-37.5f, 48.5f}, 0, 13, 15, 0, end, 3, 1 | 2, 0, 0, 3.0f, 300);
  solid({7, -2, 42}, {20, H, 56}), solid({-44, -2, 41}, {-31, H, 56});
  // the main body behind
  louvre_face({-31, 12}, {-22.4f, 12}, body, 0, 4.3f, 330), louvre_face({-1.6f, 12}, {7, 12}, body, 0, 4.3f, 350);
  louvre_bands({{-31, 12}, {-22.4f, 12}}, body, 0, .45f, false), louvre_bands({{-1.6f, 12}, {7, 12}}, body, 0, .45f, false);
  if (nr) justice_face({-38.4f, -14}, {-38.4f, 12}, -2, HM, 6, {B_[0], B_[1], {12.6f, 2.4f, 1.4f, 0}}, 1420, wall); else windows({-38.4f, 0, -14}, {-38.4f, 0, 12}, 0, HM, 3, 4.2f, rgb(0xc6bca7), 33, HS_STONE);
  m.st = wall;
  m.quad({-38.4f, H, 12}, {-31, H, 12}, {-31, HM, 12}, {-38.4f, HM, 12}), m.quad({7, H, 12}, {20, H, 12}, {20, HM, 12}, {7, HM, 12});  // over the roofs of the arms
  m.quad({20, H, 12}, {20, H, -14}, {20, HM, -14}, {20, HM, 12}), m.quad({20, H, -14}, {-38.4f, H, -14}, {-38.4f, HM, -14}, {20, HM, -14});
  m.st = trim, mould({{20, 12}, {20, -14}, {-38.4f, -14}, {-38.4f, 12}, {-31, 12}}, {{0, HM - .8f}, {.5f, HM - .3f}, {.5f, HM}, {-.3f, HM + .02f}}, false);
  m.st = slate(), hip(-38.7f, -14.3f, 20.3f, 12.3f, HM, 13.3f, 6.2f, lead());
  solid({-38.4f, -2, -14}, {20, HM, 12});
  // the middle: four tall columns at the head of the steps, statues over them, an attic, the dome
  const float X0 = AX - 10.5f, X1 = AX + 10.5f, YC = 15.4f, YE = 18.2f, YA = 22.8f, ZC = 13.35f;
  m.st = wall, m.quad({X0, FL - 1, 12.05f}, {X1, FL - 1, 12.05f}, {X1, YC, 12.05f}, {X0, YC, 12.05f});
  for (int i = 0; i < 3; i++) {
    const float x = AX + (i - 1) * 6.2f;
    m.st = trim;
    Turned t(*this, {0, 0, 12.05f});
    opening({x, FL, 0}, 2.7f, 5.6f, true, wood(0x4a3423), .34f, nr ? .2f : .3f);
    if (nr) box({x - 1.9f, FL + 6.0f, 0}, {x + 1.9f, FL + 6.3f, .45f}, 16), m.st = dark(), sheet({{x - 1.3f, FL + 3.9f, .06f}, {x + 1.3f, FL + 3.9f, .06f}, {x + 1.05f, FL + 5.0f, .06f}, {x, FL + 5.5f, .06f}, {x - 1.05f, FL + 5.0f, .06f}});
    invalides_pane(x, 11.3f, 1.9f, 3.0f, nr ? .05f : .16f, false, 370 + i * 5);
    if (nr) m.st = trim, invalides_frame(x, {11.3f, 3.0f, 1.9f, false}, 0, false);
  }
  m.st = trim;
  for (int i = 0; i < 4; i++) {
    const float x = AX + (i - 1.5f) * 6.2f;
    column({x, FL, ZC}, .78f, YC - FL, false), solidRound({x, 0, ZC}, .95f, 0, YC);
    if (nr) pilaster({x, FL, 12.05f}, 1.3f, YC - FL, .2f);
  }
  const std::vector<vec2> E{{X0 - .1f, 12}, {X0 - .1f, 14.2f}, {X1 + .1f, 14.2f}, {X1 + .1f, 12}};
  mould(E, {{0, YC}, {0, YE - 1.0f}}, false), cornice(E, YE, .9f, 1.0f, false);
  if (nr) {
    for (int i = 0; i < 22; i++) { const float x = X0 + .4f + i * (X1 - X0 - .8f) / 21; box({x - .3f, YC + 1.0f, 14.2f}, {x + .3f, YE - 1.0f, 14.28f}, 16); }
    mould(E, {{0, YC + .75f}, {.1f, YC + .78f}, {.1f, YC + .95f}, {0, YC + .97f}}, false);
  }
  m.st = carved(0xa89e8a, .012f), m.quad({X0, YC, 12}, {X1, YC, 12}, {X1, YC, 14.2f}, {X0, YC, 14.2f});
  m.st = lead(), m.quad({X0, YE + .02f, 14.2f}, {X1, YE + .02f, 14.2f}, {X1, YE + .02f, 12}, {X0, YE + .02f, 12});
  m.st = trim;
  for (int i = 0; i < 4; i++) {  // Force, Plenty, Justice, Prudence
    const float x = AX + (i - 1.5f) * 6.2f;
    box({x - .7f, YE, 12.7f}, {x + .7f, YE + .5f, 14.0f}, 4);
    if (nr) figure({x, YE + .5f, 13.3f}, 3.5f, (i - 1.5f) * -.2f, i == 2 ? RAISE : STAND); else m.cyl({x, YE + .5f, 13.3f}, {x, YE + 3.9f, 13.3f}, .55f, .25f, 4, false);
  }
  const std::vector<vec2> A = Site::box(AX - 9.6f, -7.2f, AX + 9.6f, 12.1f);
  m.st = wall, prism(A, HM, YA, false), m.st = trim, cornice(A, YA, .7f, .8f);
  m.st = lead(), m.quad({AX - 9.6f, YA, 12.1f}, {AX + 9.6f, YA, 12.1f}, {AX + 9.6f, YA, -7.2f}, {AX - 9.6f, YA, -7.2f});
  {
    Turned t(*this, {0, 0, 12.1f});
    m.st = trim;
    for (float s_ : {-1.f, 1.f}) opening({AX + s_ * 6.2f, YE + 1.2f, 0}, 2.2f, 2.0f, false, dark(), .3f, nr ? .18f : .25f);
    if (nr) {  // the arms of France between two seated figures, under a crown
      m.st = relief;
      box({AX - 2.6f, YE + .1f, 0}, {AX + 2.6f, YE + .7f, 1.2f}, 16 | 4);
      m.ball({AX, YE + 2.2f, .35f}, {1.15f, 1.45f, .35f}, 12, 8);
      m.st = gold(.012f), m.ball({AX, YE + 2.2f, .5f}, {.72f, .95f, .30f}, 10, 6), lathe({AX, YE + 3.7f, .4f}, {{.5f, 0}, {.62f, .35f}, {.42f, .75f}, {.06f, 1.0f}}, 8);
      m.st = relief;
      for (float s_ : {-1.f, 1.f}) figure({AX + s_ * 2.0f, YE + .7f, .7f}, 3.1f, s_ * -.5f, s_ > 0 ? WINGS : RAISE);
    } else m.st = relief, box({AX - 2.2f, YE + .1f, 0}, {AX + 2.2f, YE + 3.8f, .7f}, 16 | 4);
  }
  justice_dome(AX, -6.6f, 11.5f, 9.0f, YA);
  m.st = trim;
  {  // a round window in the slates of the dome
    Turned t(*this, {AX, YA + 2.3f, 11.0f});
    if (nr) { m.cyl({0, 0, -1.6f}, {0, 0, .35f}, 1.35f, 1.35f, 14, false); louvre_ring({0, 0, .35f}, .85f, .5f, .15f, 12, 0, TAU); m.st = dark(), justice_disc({0, 0}, .98f, .36f, 12); }
    else box({-1.2f, -1.2f, -1.6f}, {1.2f, 1.2f, .4f}, 16);
  }
  // the steps, between two walls with lamps
  const float SX0 = AX - 10.6f, SX1 = AX + 10.6f, g0 = ground(AX, 20) - .05f;
  const Finish tread = stone(0xcbc2b0, 0, .014f);
  steps(SX0 + .9f, SX1 - .9f, 14.5f, 20.4f, g0, FL, 0, tread);
  m.st = tread, box({SX0, -1.5f, 12}, {SX1, FL, 14.5f}, 4 | 16), solid({SX0, -1.5f, 12}, {SX1, FL, 14.5f});
  for (float s_ : {-1.f, 1.f}) {
    const float a = s_ < 0 ? SX0 : SX1 - .9f, b = a + .9f, c = (a + b) * .5f;
    m.st = wall;
    const vec3 p[4] = {{a, g0 + 1.0f, 20.4f}, {b, g0 + 1.0f, 20.4f}, {b, FL + .9f, 14.5f}, {a, FL + .9f, 14.5f}};
    m.quad(p[0], p[1], p[2], p[3]), m.quad({a, -1.5f, 20.4f}, {b, -1.5f, 20.4f}, p[1], p[0]);
    m.quad({b, -1.5f, 20.4f}, {b, -1.5f, 14.5f}, p[2], p[1]), m.quad({a, -1.5f, 14.5f}, {a, -1.5f, 20.4f}, p[0], p[3]);
    box({a, FL, 12}, {b, FL + .9f, 14.5f}, 4 | 16);
    for (int i = 0; i < 3; i++) solid({a, -1.5f, 14.5f + i * 1.97f}, {b, lerp(FL + .9f, g0 + 1.0f, (i + .3f) / 3), 14.5f + (i + 1) * 1.97f});
    solid({a, -1.5f, 12}, {b, FL + .9f, 14.5f});
    m.st = trim, block({c - .75f, -1.5f, 20.4f}, {c + .75f, g0 + 1.7f, 21.8f});
    if (!nr) continue;
    m.st = bronze(), lathe({c, g0 + 1.7f, 21.1f}, {{.42f, 0}, {.3f, .25f}, {.12f, .45f}, {.16f, 1.2f}, {.09f, 1.5f}, {.08f, 2.9f}, {.22f, 3.0f}}, 8);
    m.st = S(0xf2e6cc, M_MONUMENT, .3f, .30f), m.ball({c, g0 + 5.05f, 21.1f}, {.32f, .38f, .32f}, 10, 7);
    m.st = bronze(), m.cyl({c, g0 + 5.4f, 21.1f}, {c, g0 + 5.75f, 21.1f}, .16f, .02f, 6, false);
    lamp({c, g0 + 5.2f, 21.6f}, vec3{1, .78f, .48f} * 5, 16);
  }
  // the court and its fence
  if (nr) floor(-31, 12, 7, 53.6f, stone(0xa9a193, .5f, 0), .06f, 6);
  const float GZ = 54.2f, W = 3.0f, top = 4.9f, g1 = ground(AX, GZ);
  justice_grille(-30.9f, AX - W - .9f, GZ, g1 + top), justice_grille(AX + W + .9f, 6.9f, GZ, g1 + top);
  const Finish black = S(0x17191a, M_METAL, .45f, 0, .4f);
  for (float s_ : {-1.f, 1.f}) {  // the pylons of the great gate, one leaf stands open
    const float x = AX + s_ * (W + .45f);
    m.st = black, box({x - .36f, -.6f, GZ - .36f}, {x + .36f, g1 + 6.6f, GZ + .36f}, 4), solid({x - .45f, -.6f, GZ - .45f}, {x + .45f, 7, GZ + .45f});
    m.st = gold(.012f);
    if (nr) {
      for (int e = 0; e < 2; e++) for (float q : {-.27f, .19f}) box({x + q, g1 + .9f, e ? GZ + .36f : GZ - .4f}, {x + q + .08f, g1 + 5.9f, e ? GZ + .4f : GZ - .36f}, e ? 16 : 32);
      for (float y : {1.6f, 3.4f, 5.2f}) { Turned q(*this, {0, 0, GZ + .36f}); justice_disc({x, g1 + y}, .17f, .05f, 8); }
      box({x - .47f, g1 + 6.6f, GZ - .47f}, {x + .47f, g1 + 6.8f, GZ + .47f}), lathe({x, g1 + 6.8f, GZ}, {{.34f, 0}, {.15f, .22f}, {.38f, .7f}, {.42f, .95f}, {.15f, 1.25f}, {.19f, 1.4f}, {.03f, 2.0f}}, 9);
    } else box({x - .5f, g1 + 6.6f, GZ - .5f}, {x + .5f, g1 + 8.2f, GZ + .5f}, 4);
  }
  if (nr) {
    for (float s_ : {-1.f, 1.f}) {  // the leaves, folded back into the court
      Turned t(*this, {AX + s_ * W, 0, GZ - .3f}, s_ > 0 ? -PI / 2 - .12f : -PI / 2 + .12f);
      const float y0 = g1 + .15f, y1 = g1 + 4.4f;
      m.st = S(0x17191a, M_FENCE, .5f, 0, 1);
      m.quadUV({0, y0, 0}, {2.8f, y0, 0}, {2.8f, y1, 0}, {0, y1, 0}, {0, 0, 2.2f, .84f}), m.quadUV({2.8f, y0, -.012f}, {0, y0, -.012f}, {0, y1, -.012f}, {2.8f, y1, -.012f}, {2.2f, 0, 0, .84f});
      m.st = black;
      for (float y : {y0, lerp(y0, y1, .32f), y1 - .1f}) box({0, y, -.05f}, {2.8f, y + .1f, .05f});
      box({2.7f, y0, -.05f}, {2.8f, y1 + .3f, .05f});
      m.st = gold(.012f);
      for (int e = 0; e < 2; e++) { Turned q(*this, {e ? 2.8f : 0, 0, 0}, e ? PI : 0); justice_disc({1.4f, lerp(y0, y1, .62f)}, .5f, .06f, 10); }
    }
    for (float s_ : {-1.f, 1.f}) solidTurned({AX + s_ * (W + .15f), 0, GZ - 1.7f}, .12f, 1.4f, s_ * -.12f, -.5f, 5, SF_CONCRETE, true);
  }
  // over the gate the arms with globe and crown, all gilded
  const float Y = g1 + 5.0f;
  m.st = black, box({AX - W, Y, GZ - .1f}, {AX + W, Y + .2f, GZ + .1f});
  if (nr) {
    m.st = gold(.014f);
    justice_band({{AX - W + .1f, Y + .3f}, {AX - 2.4f, Y + 1.0f}, {AX - 1.6f, Y + 1.15f}, {AX - 1.0f, Y + 1.7f}, {AX - .9f, Y + 2.8f}}, .16f, GZ + .06f, .12f), justice_band({{AX + .9f, Y + 2.8f}, {AX + 1.0f, Y + 1.7f}, {AX + 1.6f, Y + 1.15f}, {AX + 2.4f, Y + 1.0f}, {AX + W - .1f, Y + .3f}}, .16f, GZ + .06f, .12f);
    for (float s_ : {-1.f, 1.f}) for (int i = 0; i < 3; i++) m.ball({AX + s_ * (1.35f + i * .55f), Y + .75f - i * .13f, GZ}, {.22f, .2f, .1f}, 6, 4);
    m.ball({AX, Y + 1.9f, GZ}, {.78f, .95f, .22f}, 12, 8);
    lathe({AX, Y + 2.9f, GZ}, {{.5f, 0}, {.55f, .25f}, {.72f, .55f}, {.5f, .95f}, {.08f, 1.2f}, {.14f, 1.35f}, {.02f, 1.6f}}, 10);
    m.st = S(0x24408c, M_PLAIN, .5f), m.ball({AX, Y + 1.9f, GZ + .08f}, {.5f, .62f, .2f}, 10, 6);
  } else m.st = gold(.014f), box({AX - .8f, Y + .2f, GZ - .2f}, {AX + .8f, Y + 3.6f, GZ + .2f}, 4);
}

// ---- part 1: the Sainte-Chapelle. Its axis is x = -47.3, the west front lies at z = -3, the apse ends at z = 28 ----
static constexpr float JC_X = -47.3f, JC_W = 5.9f, JC_ZW = -3, JC_ZE = 22, JC_TOP = 29.2f, JC_RIDGE = 42.4f;
// The stained glass of one window, seen from outside: dark, with lozenges of red, blue and gold in rows. sp: where its head begins.
void justice_glass(float c, float w, float sill, float sp, float z, int lancets, int seed) {
  static const unsigned C[] = {0x5c1a22, 0x17336a, 0x4a2038, 0x1c3f66, 0x661c1c, 0x54431f};
  m.st = S(0x131a30, M_MONUMENT, .28f, .07f, 0), justice_fill(c, w, sill, sp, z, nr ? 8 : 4);
  const float P = w / lancets;
  if (!nr) {  // from afar two soft stripes of colour
    m.st = S(0x2c1a2a, M_MONUMENT, .3f, .08f, 0);
    for (int i = 0; i < 2; i++) { const float x = c + (i - .5f) * w * .5f; sheet({{x - w * .11f, sill + .5f, z + .05f}, {x + w * .11f, sill + .5f, z + .05f}, {x + w * .11f, sp + .4f, z + .05f}, {x - w * .11f, sp + .4f, z + .05f}}); }
    return;
  }
  for (int i = 0; i < lancets; i++) {
    const float x = c + (i - (lancets - 1) * .5f) * P, r = P * .34f;
    const int n = std::max(2, (int)((sp - sill) / 1.02f));
    for (int j = 0; j < n; j++) {  // medallions, a round one and a pointed one by turns
      const float y = sill + (j + .5f) * (sp - sill) / n, q = r * (j & 1 ? .92f : .80f), h = j & 1 ? .36f : .48f;
      m.st = S(C[(j * 5 + i * 2 + seed) % 6], M_MONUMENT, .28f, .095f, 0);
      if (j & 1) sheet({{x - q, y - h * .5f, z + .03f}, {x, y - h, z + .03f}, {x + q, y - h * .5f, z + .03f}, {x + q, y + h * .5f, z + .03f}, {x, y + h, z + .03f}, {x - q, y + h * .5f, z + .03f}});
      else sheet({{x, y - h, z + .03f}, {x + q, y, z + .03f}, {x, y + h, z + .03f}, {x - q, y, z + .03f}});
    }
    m.st = S(0x35131b, M_MONUMENT, .28f, .07f, 0);
    for (float e : {-1.f, 1.f}) { const float q = x + e * P * .40f; sheet({{q - .04f, sill, z + .025f}, {q + .04f, sill, z + .025f}, {q + .04f, sp, z + .025f}, {q - .04f, sp, z + .025f}}); }
  }
}
// One bay of the walls from a to b (left to right as seen from outside): the low window of the lower chapel, the tall one over it with its gable, the open rail of the roof.
void justice_bay(vec2 a, vec2 b, float w, int lancets, int id) {
  const float L = len(b - a), c = L * .5f, sill = 10.3f, sp = 25.7f - w * .866f, deep = .65f;
  const Finish wall = justice_pale(), trim = justice_paleTrim();
  Turned t(*this, {a.x, 0, a.y}, justice_turn(a, b));
  const float w1 = std::min(2.8f, w * .72f), s1 = 4.3f, p1 = 4.9f;  // the low window
  const bool big = lancets > 2;
  if (!nr) {
    m.st = wall, m.quad({0, -2, 0}, {L, -2, 0}, {L, JC_TOP, 0}, {0, JC_TOP, 0});
    justice_glass(c, w, sill, sp, .16f, lancets, id);
    m.st = dark(0x232a3c), justice_fill(c, w1, s1, p1, .16f, 2);
    m.st = trim, box({0, 9.2f, 0}, {L, 9.8f, .3f}, 1 | 2 | 16);
    sheet({{c - w * .5f - .5f, sp + 1.0f, .3f}, {c - w * .5f + .15f, sp + 1.0f, .3f}, {c, 30.6f, .3f}, {c, 32, .3f}}), sheet({{c + w * .5f - .15f, sp + 1.0f, .3f}, {c + w * .5f + .5f, sp + 1.0f, .3f}, {c, 32, .3f}, {c, 30.6f, .3f}});
    box({0, JC_TOP, -.3f}, {L, JC_TOP + 1.5f, .25f}, 1 | 2 | 4);
    return;
  }
  m.st = wall;
  justice_cut(0, L, -2, 9.4f, 0, c, w1, s1, p1, 6), justice_cut(0, L, 9.4f, JC_TOP, 0, c, w, sill, sp, big ? 8 : 6);
  m.st = trim, justice_jamb(c, w1, s1, p1, -.4f, 0, 6), justice_jamb(c, w, sill, sp, -deep, 0, big ? 8 : 6);
  justice_glass(c, w1, s1, p1, -.4f, 2, id + 3), justice_glass(c, w, sill, sp, -deep, lancets, id);
  m.st = trim;
  justice_band(justice_bow(c, w1 + .3f, s1, p1, 6), .3f, .14f, .14f);
  mould({{0, 0}, {L, 0}}, {{0, .9f}, {.3f, .75f}, {.3f, .55f}, {.45f, .4f}, {.45f, -2}}, false);
  m.quad({0, 9.2f, .02f}, {L, 9.2f, .02f}, {L, 9.35f, .32f}, {0, 9.35f, .32f}), m.quad({0, 9.35f, .32f}, {L, 9.35f, .32f}, {L, 9.6f, .32f}, {0, 9.6f, .32f}), m.quad({0, 9.6f, .32f}, {L, 9.6f, .32f}, {L, 10.2f, 0}, {0, 10.2f, 0});
  // the stone bars of the window: posts, two arches under the head and a wheel between them
  const float z = -deep, P = w / lancets, y1 = sp - (big ? .5f : .1f);
  for (int i = 1; i < lancets; i++) { const float x = c - w * .5f + i * P, r = big && i == 2 ? .11f : .07f; box({x - r, sill, z}, {x + r, y1, z + .24f}, 4 | 8 | 16); }
  if (big) {
    for (float e : {-1.f, 1.f}) justice_band(justice_bow(c + e * w * .25f, w * .5f, 9, y1, 6), .13f, z + .22f, .15f), justice_band(justice_circle({c + e * w * .25f, y1 + w * .19f}, w * .10f, 7), .09f, z + .2f, .12f, true);
    justice_band(justice_circle({c, sp + w * .47f}, w * .19f, 10), .13f, z + .24f, .16f, true);
    for (int i = 0; i < 4 * lancets / 4; i++) { const float x = c - w * .5f + (i + .5f) * P; justice_band(justice_bow(x, P, 99, y1 - .7f, 4), .08f, z + .18f, .1f); }
    m.st = S(0x5a1b26, M_MONUMENT, .28f, .07f, 0), justice_disc({c, sp + w * .47f}, w * .12f, z + .05f, 8);
  } else {
    justice_band(justice_circle({c, sp + w * .42f}, w * .20f, 8), .10f, z + .22f, .15f, true);
    for (int i = 0; i < lancets; i++) justice_band(justice_bow(c - w * .5f + (i + .5f) * P, P, 99, y1 - .3f, 4), .09f, z + .2f, .12f);
  }
  m.st = trim;
  justice_band(justice_bow(c, w + .34f, sill + .4f, sp, big ? 8 : 6), .34f, .20f, .20f);
  // the gable over it with knobs of leaves on its slopes
  const float h0 = sp + 1.1f, H = 32.4f, W = w * .5f + .42f;
  justice_band({{c - W, h0}, {c, H}, {c + W, h0}}, .36f, .52f, .52f);
  justice_band(justice_circle({c, 28.1f}, w * .125f, 8), .14f, .28f, .28f, true);
  m.st = dark(0x2a2a2c), justice_disc({c, 28.1f}, w * .12f, .05f, 8);
  m.st = trim;
  const int q = big ? 5 : 3;
  for (float e : {-1.f, 1.f}) for (int i = 1; i < q; i++) { const float f = (float)i / q; justice_bud({c + e * (lerp(W, 0, f) + .24f), lerp(h0, H, f) + .12f, .30f}, .20f); }
  m.cyl({c, H, .3f}, {c, H + 1.1f, .3f}, .10f, .05f, 5, false), justice_bud({c, H + 1.0f, .3f}, .28f);
  // cornice, rail of pierced stone
  box({0, JC_TOP - .1f, 0}, {L, JC_TOP + .32f, .42f}, 1 | 2 | 16), box({0, JC_TOP + 1.42f, .05f}, {L, JC_TOP + 1.6f, .36f}, 1 | 2);
  const int k_ = std::max(2, (int)roundf(L / 1.05f));
  for (int i = 0; i < k_; i++) { const float x = (i + .5f) * L / k_; justice_band(justice_circle({x, JC_TOP + .87f}, L / k_ * .46f, 5, PI / 10), .11f, .24f, .10f, true); }
}
void justice_buttress(vec2 p, vec2 o, float d) {  // it stands before the corner p of the walls and points along o, d deep at its foot
  Turned t(*this, {p.x, 0, p.y}, atan2f(-o.x, o.y));
  const Finish wall = justice_pale(), trim = justice_paleTrim();
  const float w = .58f, d1 = d - .28f, d2 = d - .75f;
  m.st = wall;
  if (!nr) { box({-w, -2, -.2f}, {w, 28.4f, d1}, 4 | 16); m.st = trim, justice_pinnacle({0, 28.4f, d2 - .6f}, 1.15f, 6.7f); return; }
  auto body = [&](float y0, float y1, float z) { box({-w, y0, -.2f}, {w, y1, z}, 4 | 8 | 16); };
  auto weather = [&](float y0, float y1, float z0, float z1) {  // a sloping step in it
    m.quad({-w - .06f, y0, z0 + .06f}, {w + .06f, y0, z0 + .06f}, {w + .06f, y1, z1}, {-w - .06f, y1, z1});
    sheet({{w + .06f, y0, z0 + .06f}, {w + .06f, y0, z1 - .1f}, {w + .06f, y1, z1}}), sheet({{-w - .06f, y0, z1 - .1f}, {-w - .06f, y0, z0 + .06f}, {-w - .06f, y1, z1}});
    box({-w - .06f, y0 - .22f, z1 - .1f}, {w + .06f, y0, z0 + .06f}, 8 | 16);
  };
  body(-2, 9.6f, d), body(9.6f, 20.4f, d1), body(20.4f, 28.4f, d2);
  m.st = trim;
  weather(9.5f, 10.3f, d, d1), weather(20.3f, 21.3f, d1, d2);
  box({-w - .12f, -2, -.2f}, {w + .12f, .6f, d + .12f}, 4 | 16);
  sheet({{-w - .1f, 26.6f, d2 + .1f}, {w + .1f, 26.6f, d2 + .1f}, {0, 28.6f, d2 + .1f}});
  box({-w - .12f, 28.2f, -.2f}, {w + .12f, 28.5f, d2 + .12f}, 16);
  justice_pinnacle({0, 28.5f, d2 - .62f}, 1.05f, 6.6f);
  m.cyl({0, 28.75f, d2}, {0, 29.1f, d2 + 1.5f}, .17f, .10f, 5), justice_bud({0, 29.2f, d2 + 1.45f}, .2f);  // the beast that spouts the rain
}
void justice_spire(vec3 p) {  // of cedar and lead over the third bay, 33 m high; p: where it leaves the ridge
  const Finish skin = S(0x6d787e, M_METAL, .65f, .014f, .1f), gilt = gold(.02f);
  const int N = nr ? 8 : 6;
  m.st = skin;
  if (!nr) {
    lathe(p, {{1.9f, -2.4f}, {1.9f, 1.4f}, {1.45f, 1.5f}, {1.45f, 8.2f}, {1.75f, 8.4f}, {1.15f, 8.7f}, {1.05f, 13.2f}, {1.3f, 13.4f}, {.86f, 14.0f}, {.10f, 32.2f}}, N);
    m.st = dark(0x20262a);
    for (int i = 0; i < 4; i++) { Turned t(*this, p, i * PI / 2); sheet({{-.5f, 2.2f, 1.62f}, {.5f, 2.2f, 1.62f}, {.5f, 7.4f, 1.62f}, {-.5f, 7.4f, 1.62f}}); }
    return;
  }
  lathe(p, {{1.95f, -2.6f}, {1.95f, 1.1f}, {2.2f, 1.25f}, {2.2f, 1.5f}, {1.5f, 1.6f}}, N, PI / 8, TAU + PI / 8);
  m.st = dark(0x1b2024), lathe(p, {{.75f, 1.5f}, {.75f, 13.2f}}, 6);
  m.st = skin;
  auto tier = [&](float y0, float y1, float r, float w) {  // an open storey: eight posts, pointed arches with small gables between them
    for (int i = 0; i < 8; i++) {
      const float a = PI / 8 + TAU * i / 8;
      m.cyl(p + vec3{cosf(a) * r, y0, sinf(a) * r}, p + vec3{cosf(a) * r, y1, sinf(a) * r}, .13f, .12f, 5, false);
      justice_spike(p + vec3{cosf(a) * (r + .12f), y1 - .1f, sinf(a) * (r + .12f)}, .34f, 2.0f);
      const float b = a + TAU / 16, h = r * cosf(TAU / 16);
      Turned t(*this, p + vec3{cosf(b) * h, 0, sinf(b) * h}, b - PI / 2);
      justice_band(justice_bow(0, w * 2, y0 + .2f, y1 - 1.6f, 5), .12f, .06f, .12f);
      justice_band({{-w, y1 - 1.0f}, {0, y1 + .9f}, {w, y1 - 1.0f}}, .14f, .16f, .2f);
      box({-w, y0, -.05f}, {w, y0 + .75f, .06f}, 1 | 2 | 4);
    }
    lathe(p, {{r - .1f, y1 - .25f}, {r + .16f, y1 - .1f}, {r + .16f, y1 + .1f}, {r - .5f, y1 + .3f}}, 8, PI / 8, TAU + PI / 8);
  };
  tier(1.6f, 8.2f, 1.5f, .55f), tier(8.4f, 13.2f, 1.12f, .40f);
  const float y0 = 13.2f, y1 = 31.4f;
  lathe(p, {{.98f, y0 + .2f}, {.80f, y0 + 1.0f}, {.09f, y1}}, 8, PI / 8, TAU + PI / 8);
  m.st = gilt;
  for (int j = 0; j < 9; j++) {
    const float f = (j + .8f) / 10, y = lerp(y0 + 1, y1, f), r = lerp(.80f, .09f, f) + .06f;
    for (int i = 0; i < 4; i++) { const float a = PI / 8 + TAU * (i * 2 + (j & 1)) / 8; justice_bud(p + vec3{cosf(a) * r, y, sinf(a) * r}, .13f - f * .05f); }
  }
  lathe(p, {{.10f, y1 - .1f}, {.26f, y1 + .15f}, {.08f, y1 + .4f}}, 7), box(p + vec3{-.05f, y1 + .4f, -.05f}, p + vec3{.05f, y1 + 1.7f, .05f}, 4), box(p + vec3{-.42f, y1 + 1.05f, -.04f}, p + vec3{.42f, y1 + 1.17f, .04f});
  m.st = skin;
  for (int i = 0; i < 8; i++) { const float a = TAU * i / 8; louvre_man(p + vec3{cosf(a) * 2.15f, 1.5f, sinf(a) * 2.15f}, 1.75f, PI / 2 - a, i); }  // the apostles round its foot
}
void justice_chapel() {
  const Finish wall = justice_pale(), trim = justice_paleTrim(), roof = slate(0x59626e), needle = lead(0x79838a);
  const float W = JC_W, ZE = JC_ZE, bay = (ZE - JC_ZW) / 4;
  auto apse = [&](int i, float r) { const float a = PI * i / 7; return vec2{cosf(a) * r, ZE + sinf(a) * r}; };
  {
    Turned t(*this, {JC_X, 0, 0});
    for (int i = 0; i < 4; i++) {
      const float z = JC_ZW + i * bay;
      justice_bay({W, z + bay}, {W, z}, 4.4f, 4, i), justice_bay({-W, z}, {-W, z + bay}, 4.4f, 4, i + 4);
    }
    for (int i = 0; i < 7; i++) justice_bay(apse(i + 1, W), apse(i, W), 1.95f, 2, i + 9);
    for (float s_ : {-1.f, 1.f}) for (int i = 1; i < 4; i++) justice_buttress({s_ * W, JC_ZW + i * bay}, {s_, 0}, 2.5f);
    for (int i = 0; i <= 7; i++) justice_buttress(apse(i, W), apse(i, 1) - vec2{0, ZE}, 2.4f);
    // the roof: slate, a cresting of lead along the ridge, an angel at its end
    const float R = W - .35f, y = JC_TOP + .3f;
    m.st = roof;
    m.quad({-R, y, JC_ZW}, {-R, y, ZE}, {0, JC_RIDGE, ZE}, {0, JC_RIDGE, JC_ZW}), m.quad({R, y, ZE}, {R, y, JC_ZW}, {0, JC_RIDGE, JC_ZW}, {0, JC_RIDGE, ZE});
    for (int i = 0; i < 7; i++) { const vec2 a = apse(i + 1, R), b = apse(i, R); sheet({{a.x, y, a.y}, {b.x, y, b.y}, {0, JC_RIDGE, ZE}}); }
    m.st = lead(0x6d767c), prism({{-W, JC_ZW}, {-W, ZE}, apse(6, W), apse(5, W), apse(4, W), apse(3, W), apse(2, W), apse(1, W), {W, ZE}, {W, JC_ZW}}, y, JC_TOP + .31f, true, false);
    m.st = needle, box({-.16f, JC_RIDGE - .25f, JC_ZW}, {.16f, JC_RIDGE + .15f, ZE}, 4);
    if (nr) {
      m.st = lattice(0x7d868a, .16f);
      panel({.02f, JC_RIDGE + .15f, ZE}, {.02f, JC_RIDGE + .15f, JC_ZW}, {.02f, JC_RIDGE + 1.0f, JC_ZW}, {.02f, JC_RIDGE + 1.0f, ZE}, 0, 0, 30, 1), panel({-.02f, JC_RIDGE + .15f, JC_ZW}, {-.02f, JC_RIDGE + .15f, ZE}, {-.02f, JC_RIDGE + 1.0f, ZE}, {-.02f, JC_RIDGE + 1.0f, JC_ZW}, 0, 0, 30, 1);
      m.st = S(0x6b8f80, M_METAL, .7f, .012f, .1f), lathe({0, JC_RIDGE - .3f, ZE}, {{.5f, 0}, {.3f, .6f}, {.36f, .9f}}, 8), figure({0, JC_RIDGE + .5f, ZE}, 2.8f, 0, WINGS);
    }
    justice_spire({0, JC_RIDGE, 11.8f});
  }
  // the west front, in a frame that looks out of it
  Turned t(*this, {JC_X, 0, JC_ZW}, PI);
  const float DP = 6.6f, HP = 6.1f, F2 = 8.8f, T2 = 19.6f;  // depth and half width of the porch, its upper floor, its top
  m.st = wall;
  m.quad({-W, -2, 0}, {W, -2, 0}, {W, JC_TOP + .5f, 0}, {-W, JC_TOP + .5f, 0}), sheet({{-W - .1f, JC_TOP + .5f, .02f}, {W + .1f, JC_TOP + .5f, .02f}, {0, JC_RIDGE + 1.1f, .02f}});
  sheet({{W + .1f, JC_TOP + .5f, -.6f}, {-W - .1f, JC_TOP + .5f, -.6f}, {0, JC_RIDGE + 1.1f, -.6f}});
  m.st = trim;
  for (float e : {-1.f, 1.f}) {
    const vec3 a{e * (W + .1f), JC_TOP + .5f, .3f}, b{0, JC_RIDGE + 1.1f, .3f}, back{0, 0, -.9f}, up{0, .42f, 0};
    const vec3 l = e < 0 ? a : b, r = e < 0 ? b : a;
    m.quad(l, r, r + up, l + up), m.quad(l + up, r + up, r + up + back, l + up + back);
    if (nr) for (int i = 1; i < 9; i++) justice_bud(lerp(a, b, i / 9.f) + vec3{0, .5f, -.4f}, .26f);
  }
  // the great rose, burnt out of flames of stone about 1490, and a small one in the gable
  const vec2 C{0, 25.0f};
  const float RR = 4.45f;
  m.st = S(0x131a30, M_MONUMENT, .28f, .07f, 0), justice_disc(C, RR, nr ? .05f : .16f, nr ? 24 : 12);
  m.st = trim;
  if (nr) {
    justice_band(justice_circle(C, RR + .15f, 24), .5f, .5f, .5f, true), justice_band(justice_circle(C, RR * .22f, 10), .16f, .26f, .22f, true);
    for (int i = 0; i < 12; i++) {
      const float a = TAU * i / 12;
      auto q = [&](float r, float d) { return C + vec2{cosf(a + d), sinf(a + d)} * r; };
      m.st = trim, justice_band({q(RR * .22f, 0), q(RR * .46f, .10f), q(RR * .72f, .02f), q(RR, .16f)}, .13f, .24f, .20f), justice_band({q(RR * .68f, .03f), q(RR * .84f, .24f), q(RR, .40f)}, .10f, .22f, .16f);
      static const unsigned K[] = {0x5c1a22, 0x17336a, 0x54431f};
      m.st = S(K[i % 3], M_MONUMENT, .28f, .095f, 0), justice_disc(q(RR * .55f, .30f), .48f, .09f, 6, a), justice_disc(q(RR * .83f, .33f), .36f, .09f, 6, a);
    }
    m.st = S(0x7a6030, M_MONUMENT, .28f, .095f, 0), justice_disc(C, RR * .17f, .09f, 8);
    m.st = trim, justice_band(justice_circle({0, 34.2f}, 1.15f, 12), .3f, .22f, .22f, true);
    for (int i = 0; i < 6; i++) { const float a = TAU * i / 6; justice_band({vec2{0, 34.2f} + vec2{cosf(a), sinf(a)} * .3f, vec2{0, 34.2f} + vec2{cosf(a), sinf(a)} * 1.1f}, .09f, .14f, .1f); }
    m.st = dark(0x20242c), justice_disc({0, 34.2f}, 1.05f, .05f, 10);
    m.st = trim, box({-W, JC_TOP + .55f, 0}, {W, JC_TOP + .85f, .55f}, 16), box({-W, JC_TOP + 1.75f, .28f}, {W, JC_TOP + 1.95f, .52f});
    for (int i = 0; i < 11; i++) justice_band(justice_circle({-W + (i + .5f) * W / 5.5f, JC_TOP + 1.3f}, .42f, 6, PI / 6), .11f, .44f, .1f, true);
  } else {
    louvre_ring({0, C.y, 0}, RR, .5f, .4f, 12, 0, TAU);
    m.st = S(0x43202e, M_MONUMENT, .3f, .08f, 0), justice_disc(C, RR * .62f, .2f, 8), m.st = dark(0x20242c), justice_disc({0, 34.2f}, 1.1f, .2f, 8);
  }
  for (float e : {-1.f, 1.f}) {  // two stair turrets with crowned spires
    const vec3 c{e * (W + .75f), 0, -.35f};
    const int N = nr ? 8 : 6;
    m.st = wall, lathe(c, {{1.55f, -2}, {1.55f, 9.6f}, {1.42f, 10}, {1.42f, 33.4f}}, N, PI / 8, TAU + PI / 8);
    m.st = trim;
    lathe(c, {{1.42f, 33.4f}, {1.85f, 33.9f}, {1.85f, 34.3f}, {1.2f, 34.4f}}, N, PI / 8, TAU + PI / 8);
    if (nr) {
      for (float y : {9.4f, 19.4f, 29.4f}) lathe(c, {{1.42f, y - .15f}, {1.68f, y}, {1.68f, y + .2f}, {1.42f, y + .4f}}, 8, PI / 8, TAU + PI / 8);
      for (int i = 0; i < 8; i++) {
        const float a = PI / 8 + TAU * i / 8;
        justice_spike(c + vec3{cosf(a) * 1.55f, 34.2f, sinf(a) * 1.55f}, .42f, 2.4f);
        if (i & 1) continue;
        Turned q(*this, c + vec3{cosf(a + PI / 8) * 1.32f, 0, sinf(a + PI / 8) * 1.32f}, a + PI / 8 - PI / 2);
        m.st = dark(0x23272c); for (float y : {5.f, 13.f, 22.f, 31.f}) sheet({{-.13f, y, .03f}, {.13f, y, .03f}, {.13f, y + 1.3f, .03f}, {-.13f, y + 1.3f, .03f}});
        m.st = trim;
      }
    }
    lathe(c, {{1.2f, 34.3f}, {1.1f, 36.2f}, {.92f, 36.5f}, {.10f, 45.4f}}, N, PI / 8, TAU + PI / 8);
    if (nr) {
      m.st = gold(.01f), lathe(c + vec3{0, 40.4f, 0}, {{.62f, 0}, {.74f, .1f}, {.80f, .55f}, {.66f, .6f}}, 8), m.st = trim;
      justice_bud(c + vec3{0, 45.5f, 0}, .3f);
    }
  }
  // the porch: two open storeys, one for each chapel
  const float a1 = 6.6f, p1 = 2.6f, a2 = 7.2f, p2 = 12.2f, th = 1.1f, s1 = 4.0f;
  m.st = wall;
  const int n = nr ? 10 : 4;
  auto skin = [&](float x0, float x1, float w1, float w2, float q1, float q2, bool in) {
    justice_cut(x0, x1, -2, F2, 0, (x0 + x1) * .5f, w1, -2, q1, n), justice_cut(x0, x1, F2, T2, 0, (x0 + x1) * .5f, w2, F2 + (in ? 0 : .02f), q2, n);
  };
  if (nr) {
    { Turned q(*this, {0, 0, DP}); skin(-HP, HP, a1, a2, p1, p2, false); m.st = trim, justice_jamb(0, a1, -2, p1, -th, 0, n), justice_jamb(0, a2, F2, p2, -th, 0, n); m.st = wall; }
    { Turned q(*this, {0, 0, DP - th}, PI); skin(-HP + th, HP - th, a1, a2, p1, p2, true); }
    for (float e : {-1.f, 1.f}) {
      const float c = DP * .5f - .1f;
      { Turned q(*this, {e * HP, 0, c}, e > 0 ? -PI / 2 : PI / 2); m.st = wall, skin(-c, DP - c, s1, s1, 4.0f, 14.6f, false); m.st = trim, justice_jamb(0, s1, -2, 4.0f, -th, 0, n), justice_jamb(0, s1, F2, 14.6f, -th, 0, n), m.st = wall; }
      { Turned q(*this, {e * (HP - th), 0, c}, e > 0 ? PI / 2 : -PI / 2); m.st = wall, skin(-c, c, s1, s1, 4.0f, 14.6f, true); }
    }
    m.st = trim;
    m.quad({-HP, 8.35f, 0}, {HP, 8.35f, 0}, {HP, 8.35f, DP}, {-HP, 8.35f, DP}), m.quad({-HP, T2 - .5f, 0}, {HP, T2 - .5f, 0}, {HP, T2 - .5f, DP}, {-HP, T2 - .5f, DP});  // the ceilings
    for (int j = 0; j < 2; j++) {  // the portals inside, with Christ or the Virgin between their doors
      const float y = j ? F2 : ground(JC_X, -6) - .05f, w = j ? 5.4f : 4.6f, sp = j ? F2 + 5.0f : 3.6f;
      m.st = trim, justice_band(justice_bow(0, w + .5f, y, sp, 8), .5f, .55f, .55f), justice_band(justice_bow(0, w - .3f, y, sp, 8), .4f, .3f, .3f);
      m.st = carved(0xbfb49f, .017f), justice_fill(0, w - .5f, sp - .05f, sp, .08f, 8);
      for (int i = -2; i <= 2; i++) louvre_man({i * .62f, sp + .1f, .22f}, (i ? 1.5f - abs(i) * .15f : 2.2f), i * -.2f, i + 4);
      m.st = wood(0x46301f), sheet({{-w * .5f + .25f, y, .07f}, {w * .5f - .25f, y, .07f}, {w * .5f - .25f, sp - .15f, .07f}, {-w * .5f + .25f, sp - .15f, .07f}});
      m.st = trim, box({-w * .5f + .2f, sp - .15f, 0}, {w * .5f - .2f, sp + .15f, .3f}, 16), box({-.24f, y, 0}, {.24f, sp - .15f, .3f}, 16 | 4), figure({0, y + 1.1f, .45f}, 1.9f, 0);
    }
  } else {
    box({-HP, -2, 0}, {HP, T2, DP}, 4 | 16);
    m.st = S(0x4a453c, M_MONUMENT, .9f, .008f, 0);
    { Turned q(*this, {0, 0, DP}); justice_fill(0, a1, -1, p1, .16f, 4), justice_fill(0, a2, F2, p2, .16f, 4); }
    for (float e : {-1.f, 1.f}) { Turned q(*this, {e * HP, 0, DP * .5f}, e > 0 ? -PI / 2 : PI / 2); justice_fill(0, s1, -1, 4, .16f, 2), justice_fill(0, s1, F2, 14.6f, .16f, 2); }
  }
  m.st = trim;
  const std::vector<vec2> ring{{-HP, 0}, {-HP, DP}, {HP, DP}, {HP, 0}};
  mould(ring, {{0, F2 - .6f}, {.35f, F2 - .3f}, {.35f, F2}, {0, F2 + .1f}}, false), mould(ring, {{0, T2 - .5f}, {.4f, T2 - .1f}, {.4f, T2 + .2f}, {-.4f, T2 + .25f}}, false);
  m.st = lead(), m.quad({-HP, T2 + .22f, DP}, {HP, T2 + .22f, DP}, {HP, T2 + .22f, 0}, {-HP, T2 + .22f, 0});
  m.st = trim;
  if (nr) {
    for (int i = 0; i < 14; i++) justice_band(justice_circle({-HP + (i + .5f) * HP / 7, T2 + .75f}, .40f, 6, PI / 6), .11f, DP + .28f, .1f, true);
    box({-HP, T2 + 1.2f, DP + .1f}, {HP, T2 + 1.4f, DP + .35f});
    for (float e : {-1.f, 1.f}) box({e * HP - .15f, T2 + .25f, 0}, {e * HP + .15f, T2 + 1.4f, DP}, 4 | 16);
    justice_band({{-a2 * .5f - .2f, p2 + 1}, {0, T2 + 2.6f}, {a2 * .5f + .2f, p2 + 1}}, .36f, DP + .3f, .3f);
  } else box({-HP, T2 + .2f, 0}, {HP, T2 + 1.4f, DP + .3f}, 4 | 16);
  for (float e : {-1.f, 1.f}) {  // the piers at its corners, with pinnacles
    m.st = wall, box({e * (HP + .3f) - .7f, -2, DP - .7f}, {e * (HP + .3f) + .7f, T2, DP + .7f}, 4);
    m.st = trim, justice_pinnacle({e * (HP + .3f), T2, DP}, 1.3f, 7.0f);
    if (nr) for (float y : {2.f, 11.f}) figure({e * (HP + .3f), y, DP + .75f}, 1.9f, 0);
  }
  // solids, in the frame of the palace
  const float X = JC_X, Z = JC_ZW;
  solid({X - W, -2, Z}, {X + W, JC_TOP, ZE}), solidRound({X, 0, ZE}, W, -2, JC_TOP);
  for (float s_ : {-1.f, 1.f}) {
    for (int i = 1; i <= 4; i++) solid({X + s_ * (W + 1.2f) - 1.35f, -2, Z + i * bay - .62f}, {X + s_ * (W + 1.2f) + 1.35f, 28, Z + i * bay + .62f});
    solidRound({X + s_ * (W + .75f), 0, Z + .35f}, 1.5f, -2, 34);
    solid({X + s_ * (HP - .35f) - 1.05f, -2, Z - DP - .7f}, {X + s_ * (HP - .35f) + 1.35f * (s_ > 0 ? 1.f : 1.f), T2, Z - DP + th + .3f});
    solid({X + s_ * (HP - .55f) - .55f, -2, Z - 1.1f}, {X + s_ * (HP - .55f) + .55f, T2, Z});
  }
  for (int i = 1; i < 7; i++) { const vec2 o = apse(i, 1) - vec2{0, ZE}, c = apse(i, W + 1.2f); solidTurned({X + c.x, 0, c.y}, .6f, 1.2f, atan2f(-o.x, o.y), -2, 28); }
}

// ---- part 2: the boulevard north of the court, the clock tower, the Conciergerie ----
void justice_tower(vec2 c, float r, float H, float cone, bool battle, int id) {  // a round tower with a pointed roof; battle: battlements round its head
  const int N = nr ? 20 : 10;
  const vec3 C{c.x, 0, c.y};
  const Finish wall = justice_old(), trim = justice_trim();
  m.st = wall, lathe(C, {{r + .45f, -2}, {r + .45f, 1.4f}, {r, 2.6f}, {r, H - (battle ? 1.4f : .9f)}}, N);
  m.st = trim;
  if (nr) for (float f : {.36f, .66f}) lathe(C, {{r, H * f}, {r + .22f, H * f + .12f}, {r + .22f, H * f + .3f}, {r, H * f + .42f}}, N);
  const float y = H - (battle ? 1.4f : .9f);
  if (nr) for (int i = 0; i < N * (battle ? 2 : 1); i++) {  // the stones that carry the gallery
    const float a = TAU * (i + .5f) / (N * (battle ? 2 : 1));
    Turned t(*this, C + vec3{cosf(a) * r, y - .7f, sinf(a) * r}, a - PI / 2);
    m.quad({-.13f, 0, 0}, {.13f, 0, 0}, {.13f, .9f, .5f}, {-.13f, .9f, .5f}), m.quad({.13f, 0, 0}, {.13f, .9f, 0}, {.13f, .9f, .5f}, {.13f, .9f, .5f}), sheet({{.13f, 0, 0}, {.13f, .9f, 0}, {.13f, .9f, .5f}}), sheet({{-.13f, 0, 0}, {-.13f, .9f, .5f}, {-.13f, .9f, 0}});
  }
  const float R = r + .55f;
  m.st = trim, lathe(C, {{r, y}, {R, y + .25f}, {R, y + .55f}, {R - .1f, y + .6f}, {R - .1f, H}, {r - .3f, H + .02f}}, N);
  float y1 = H, r1 = R + .1f;
  if (battle) {
    m.st = wall, r1 = r - .25f;
    const int n = nr ? 14 : 8;
    for (int i = 0; i < n; i++) {
      const float a = TAU * (i + .5f) / n;
      Turned t(*this, C + vec3{cosf(a) * (R - .3f), H, sinf(a) * (R - .3f)}, a - PI / 2);
      box({-.62f, 0, -.2f}, {.62f, 1.3f, .2f}, 4);
      if (nr) m.st = trim, box({-.68f, 1.3f, -.27f}, {.68f, 1.46f, .27f}), m.st = wall;
    }
    m.st = wall, lathe(C, {{r1, H}, {r1, H + 1.6f}}, N), y1 = H + 1.6f, r1 += .35f;
  }
  m.st = slate();
  lathe(C, {{r1, y1 - .05f}, {r1 * .82f, y1 + cone * .15f}, {.12f, y1 + cone}}, N);
  m.st = lead();
  if (nr) lathe(C, {{.32f, y1 + cone - .9f}, {.16f, y1 + cone + .1f}, {.30f, y1 + cone + .4f}, {.06f, y1 + cone + .7f}, {.04f, y1 + cone + 2.4f}}, 8), m.st = gold(.01f), sheet({{c.x, y1 + cone + 1.7f, c.y}, {c.x, y1 + cone + 1.7f, c.y - 1.0f}, {c.x, y1 + cone + 2.2f, c.y}}), sheet({{c.x, y1 + cone + 1.7f, c.y - 1.0f}, {c.x, y1 + cone + 1.7f, c.y}, {c.x, y1 + cone + 2.2f, c.y}});
  else m.cyl(C + vec3{0, y1 + cone - .5f, 0}, C + vec3{0, y1 + cone + 1.6f, 0}, .2f, .1f, 4, false);
  for (int i = 0; i < 5; i++)  // narrow windows on the side of the quay
    for (int j = 0; j < 3; j++) {
      if (((i + j) & 1) || (!nr && j == 1)) continue;
      const float a = (i - 2) * .52f, y0 = lerp(4.0f, H - 5.2f, j * .5f);
      Turned t(*this, C + vec3{cosf(a) * (r + .02f), 0, sinf(a) * (r + .02f)}, a - PI / 2);
      if (!nr) { m.st = dark(0x2a2f33), sheet({{-.45f, y0, .1f}, {.45f, y0, .1f}, {.45f, y0 + 2.2f, .1f}, {-.45f, y0 + 2.2f, .1f}}); continue; }
      justice_pane(0, y0, .85f, 2.3f, .05f, id + i * 7 + j * 31);
      m.st = trim, justice_band(justice_bow(0, 1.05f, y0, y0 + 2.3f - .74f, 5), .2f, .13f, .2f), box({-.75f, y0 - .22f, -.1f}, {.75f, y0, .22f}, 16);
    }
  for (float a : {PI * .72f, -PI * .72f}) {
    Turned t(*this, C + vec3{cosf(a) * (r + .03f), 0, sinf(a) * (r + .03f)}, a - PI / 2);
    m.st = dark(0x2a2f33), sheet({{-.3f, H - 4.6f, .06f}, {.3f, H - 4.6f, .06f}, {.3f, H - 2.8f, .06f}, {-.3f, H - 2.8f, .06f}});
  }
  solidRound({c.x, 0, c.y}, r + .3f, -2, H + 1);
}
void justice_clock(vec3 p) {  // the first public clock of Paris: a dial on a field of blue with golden lilies, Law and Justice beside it, a gilded roof over it. p: middle of the dial on the wall
  Turned t(*this, p);
  const Finish blue = S(0x1f3f86, M_MONUMENT, .5f, .035f, 0), gilt = gold(.03f);
  if (!nr) {
    m.st = blue, box({-2.4f, -3.4f, 0}, {2.4f, 3.1f, .2f}, 16);
    m.st = gilt, justice_disc({0, 0}, 1.25f, .4f, 10), box({-2.7f, -3.8f, 0}, {2.7f, -3.3f, .5f}, 16), box({-2.9f, 3.1f, 0}, {2.9f, 3.6f, 1.2f}, 16), sheet({{-2.9f, 3.6f, 1.2f}, {2.9f, 3.6f, 1.2f}, {0, 5.0f, 1.2f}});
    for (float e : {-1.f, 1.f}) box({e * 2.05f - .4f, -1.6f, .2f}, {e * 2.05f + .4f, 1.4f, .5f}, 16);
    return;
  }
  m.st = blue, box({-2.4f, -3.4f, 0}, {2.4f, 3.1f, .12f}, 16);
  m.st = gilt;
  for (int i = 0; i < 9; i++)
    for (int j = 0; j < 12; j++) {  // lilies all over the blue
      const float x = (i - 4) * .52f + (j & 1 ? .26f : 0), y = -3.15f + j * .55f;
      if (len(vec2{x, y}) < 1.45f || fabsf(x) > 2.2f || (fabsf(x) > 1.35f && y > -1.9f && y < 1.6f) || (fabsf(x) < 1.3f && (y < -1.7f || y > 1.75f))) continue;
      sheet({{x, y - .14f, .15f}, {x + .11f, y + .04f, .15f}, {x, y + .18f, .15f}, {x - .11f, y + .04f, .15f}});
    }
  for (float e : {-1.f, 1.f}) box({e * 2.5f - .14f, -3.4f, 0}, {e * 2.5f + .14f, 3.1f, .30f}, 16);
  for (int i = 0; i < 24; i++) {  // the rays
    const float a = TAU * i / 24, r = i & 1 ? .82f : .66f;
    sheet({{cosf(a - .13f) * .3f, sinf(a - .13f) * .3f, .22f}, {cosf(a - .09f) * r * .7f, sinf(a - .09f) * r * .7f, .24f}, {cosf(a) * r, sinf(a) * r, .22f}, {cosf(a + .09f) * r * .7f, sinf(a + .09f) * r * .7f, .24f}});
  }
  m.st = S(0xb9a271, M_MONUMENT, .4f, .04f, 0), justice_disc({0, 0}, 1.24f, .17f, 24);
  m.st = blue, justice_band(justice_circle({0, 0}, 1.02f, 24), .26f, .19f, 0, true);
  m.st = gilt;
  justice_band(justice_circle({0, 0}, 1.28f, 24), .16f, .34f, .30f, true), justice_band(justice_circle({0, 0}, .88f, 24), .05f, .21f, 0, true);
  for (int i = 0; i < 12; i++) { const vec2 q{cosf(TAU * i / 12), sinf(TAU * i / 12)}; justice_band({q * .92f, q * 1.13f}, i % 3 ? .06f : .11f, .215f, 0); }
  m.st = S(0x1a1a1c, M_METAL, .4f), justice_band({vec2{.10f, -.10f}, vec2{-.42f, .38f}}, .10f, .27f, .02f), justice_band({vec2{-.06f, -.14f}, vec2{.40f, .88f}}, .07f, .29f, .02f);
  m.st = carved(0xd6c79a, .035f);
  figure({-1.9f, -1.5f, .45f}, 2.55f, -.15f), figure({1.9f, -1.5f, .45f}, 2.55f, .15f, RAISE);
  m.st = gilt;
  for (float e : {-1.f, 1.f}) box({e * 1.9f - .5f, -1.8f, .1f}, {e * 1.9f + .5f, -1.5f, .8f}, 16);
  box({-1.2f, -2.9f, .1f}, {1.2f, -1.75f, .26f}, 16), box({-1.1f, 1.72f, .1f}, {1.1f, 2.75f, .26f}, 16);
  m.st = S(0x18181a, M_PLAIN, .5f), box({-1.05f, -2.75f, .26f}, {1.05f, -1.9f, .29f}, 16), box({-.95f, 1.86f, .26f}, {.95f, 2.6f, .29f}, 16);
  m.st = gilt;
  for (int i = 0; i < 2; i++) for (float y : {-2.2f, -2.5f}) box({-.8f, y - .04f, .29f}, {.8f, y + .04f, .31f}, 16);
  m.ball({-.4f, 2.24f, .3f}, {.28f, .32f, .1f}, 8, 5), m.ball({.4f, 2.24f, .3f}, {.28f, .32f, .1f}, 8, 5);
  box({-2.8f, -3.85f, 0}, {2.8f, -3.4f, .55f}, 16), box({-2.9f, 3.1f, 0}, {2.9f, 3.4f, 1.3f}, 16);
  pediment(-2.9f, 2.9f, 3.4f, 1.3f, 0, 1.4f, .22f);
  m.st = blue, sheet({{-2.6f, 3.45f, 1.22f}, {2.6f, 3.45f, 1.22f}, {0, 4.6f, 1.22f}});
  m.st = gilt, m.ball({0, 3.9f, 1.25f}, {.4f, .34f, .12f}, 8, 5);
  for (float e : {-1.f, 0.f, 1.f}) lathe({e * 2.8f, e ? 3.6f : 4.9f, 1.1f}, {{.12f, 0}, {.05f, .15f}, {.16f, .4f}, {.02f, .8f}}, 6);
}
void justice_clocktower(float x0, float z0, float x1, float z1) {  // 47 m high, square: battlements and a small open bell turret on top
  const Finish wall = justice_old(), trim = justice_trim();
  const float H = 31.0f, cx = (x0 + x1) * .5f, cz = (z0 + z1) * .5f, hx = (x1 - x0) * .5f;
  const auto ring = Site::box(x0, z0, x1, z1);
  m.st = wall, prism(ring, -2, H, false);
  m.st = trim, mould(ring, {{0, -2}, {.4f, -2}, {.4f, 1.6f}, {0, 2.4f}});
  if (nr) for (float y : {5.0f, 15.2f, 22.8f}) mould(ring, {{0, y}, {.2f, y + .1f}, {.2f, y + .3f}, {0, y + .42f}});
  mould(ring, {{0, H - .9f}, {.75f, H - .3f}, {.75f, H + .4f}, {.6f, H + .45f}, {.6f, H + 1.0f}, {.2f, H + 1.02f}, {.2f, H + .1f}});
  m.st = lead(), m.quad({x0 - .3f, H + .12f, z1 + .3f}, {x1 + .3f, H + .12f, z1 + .3f}, {x1 + .3f, H + .12f, z0 - .3f}, {x0 - .3f, H + .12f, z0 - .3f});
  for (int e = 0; e < 4; e++) {
    Turned t(*this, {cx, 0, cz}, e * PI / 2);
    const float F = hx;  // it is square
    const int n = nr ? 6 : 4;
    m.st = wall;
    for (int i = 0; i < n; i++) { const float x = -F - .4f + (i + .5f) * (2 * F + .8f) / n; box({x - .5f, H + 1.0f, F + .18f}, {x + .5f, H + 2.3f, F + .62f}, 4); if (nr) m.st = trim, box({x - .56f, H + 2.3f, F + .12f}, {x + .56f, H + 2.45f, F + .68f}), m.st = wall; }
    if (nr) {
      m.st = trim;
      for (int i = 0; i < 14; i++) { const float x = -F + (i + .5f) * 2 * F / 14; m.quad({x - .14f, H - 1.7f, F}, {x + .14f, H - 1.7f, F}, {x + .14f, H - .6f, F + .6f}, {x - .14f, H - .6f, F + .6f}), sheet({{x + .14f, H - 1.7f, F}, {x + .14f, H - .6f, F}, {x + .14f, H - .6f, F + .6f}}), sheet({{x - .14f, H - 1.7f, F}, {x - .14f, H - .6f, F + .6f}, {x - .14f, H - .6f, F}}); }
      if (e < 2 || e == 3) for (float s_ : {-1.f, 1.f}) for (int i = 0; i < 18; i++) box({s_ * (F - (i & 1 ? .35f : .55f)) - (i & 1 ? .35f : .55f), 2.4f + i * 1.45f, F}, {s_ * (F - (i & 1 ? .35f : .55f)) + (i & 1 ? .35f : .55f), 3.6f + i * 1.45f, F + .07f}, 16);
    }
    for (int j = 0; j < 3; j++) {  // windows, two in each storey above the clock
      const float y = j == 0 ? 16.8f : j == 1 ? 24.2f : 6.4f;
      if (j == 2 && e == 0) continue;
      for (float s_ : {-1.f, 1.f}) {
        const float w = j == 1 ? 1.1f : .95f, h = j == 1 ? 4.2f : 3.0f;
        if (!nr) { m.st = dark(0x2a2f33), sheet({{s_ * 1.5f - .55f, y, F + .15f}, {s_ * 1.5f + .55f, y, F + .15f}, {s_ * 1.5f + .55f, y + h, F + .15f}, {s_ * 1.5f - .55f, y + h, F + .15f}}); continue; }
        Turned q(*this, {0, 0, F});
        justice_pane(s_ * 1.5f, y, w, h, .035f, 500 + e * 9 + j * 27 + (s_ > 0));
        m.st = trim, justice_band(justice_bow(s_ * 1.5f, w + .24f, y, y + h - w * .866f, 5), .24f, .16f, .16f), box({s_ * 1.5f - w * .5f - .3f, y - .24f, 0}, {s_ * 1.5f + w * .5f + .3f, y, .24f}, 16);
      }
    }
  }
  // the roof: a steep foot of slate, the open turret with the bell, a pointed cap
  m.st = slate();
  hip(x0 + .5f, z0 + .5f, x1 - .5f, z1 - .5f, H + .5f, 2.3f, 4.6f, lead());
  const float y = H + 5.1f, r = hx - 2.8f;
  m.st = lead(0x747d84);
  box({cx - r - .35f, y, cz - r - .35f}, {cx + r + .35f, y + .5f, cz + r + .35f}, 4);
  if (nr) {
    for (float sx : {-1.f, 1.f}) for (float sz : {-1.f, 1.f}) box({cx + sx * (r - .2f) - .2f, y + .5f, cz + sz * (r - .2f) - .2f}, {cx + sx * (r - .2f) + .2f, y + 4.2f, cz + sz * (r - .2f) + .2f}, 4 | 8);
    for (int e = 0; e < 4; e++) { Turned t(*this, {cx, 0, cz}, e * PI / 2); justice_band(justice_bow(0, 2 * r - .9f, 99, y + 2.8f, 6), .2f, r, .3f), box({-r, y + .5f, r - .12f}, {r, y + 1.4f, r}, 1 | 2 | 4); }
    m.st = bronze(0x59664f), lathe({cx, y + 1.7f, cz}, {{.78f, 0}, {.62f, .35f}, {.46f, 1.0f}, {.2f, 1.2f}}, 10);
  } else { m.st = dark(0x2c3236), box({cx - r + .2f, y + .5f, cz - r + .2f}, {cx + r - .2f, y + 4.2f, cz + r - .2f}, 4 | 8); m.st = lead(0x747d84); for (float sx : {-1.f, 1.f}) for (float sz : {-1.f, 1.f}) box({cx + sx * (r - .25f) - .3f, y + .5f, cz + sz * (r - .25f) - .3f}, {cx + sx * (r - .25f) + .3f, y + 4.2f, cz + sz * (r - .25f) + .3f}, 4 | 8); }
  m.st = lead(0x747d84), box({cx - r - .3f, y + 4.2f, cz - r - .3f}, {cx + r + .3f, y + 4.7f, cz + r + .3f});
  m.st = slate(), hip(cx - r - .2f, cz - r - .2f, cx + r + .2f, cz + r + .2f, y + 4.7f, r + .2f, 4.6f, lead());
  m.st = lead(), lathe({cx, y + 9.0f, cz}, {{.26f, 0}, {.12f, .5f}, {.30f, .9f}, {.05f, 1.2f}, {.04f, 2.6f}}, nr ? 8 : 4);
  justice_clock({cx, 10.0f, z1});
  solid({x0, -2, z0}, {x1, H, z1});
}
void justice_dormers(vec2 a, vec2 b, float y, float D, float rise, int n, int id) {  // tall dormers of stone with pointed gables, as on the Conciergerie
  const float L = len(b - a);
  Turned t(*this, {a.x, y, a.y}, justice_turn(a, b));
  const float w = .95f, h = 3.0f, back = -(h + .4f) * D * .5f / rise - .4f;
  for (int i = 0; i < n; i++) {
    const float c = (i + .5f) * L / n;
    m.st = justice_trim();
    box({c - w, -.1f, back}, {c + w, h, .12f}, 4 | 16 | 8);
    sheet({{c - w - .15f, h, .12f}, {c + w + .15f, h, .12f}, {c, h + 2.1f, .12f}});
    m.st = slate();
    const float zb = -(h + 2.0f) * D * .5f / rise - .2f;
    m.quad({c + w + .2f, h - .1f, .1f}, {c + w + .2f, h - .1f, back}, {c, h + 2.05f, zb}, {c, h + 2.05f, .1f}), m.quad({c - w - .2f, h - .1f, back}, {c - w - .2f, h - .1f, .1f}, {c, h + 2.05f, .1f}, {c, h + 2.05f, zb});
    justice_pane(c, .5f, 1.15f, 2.7f, .12f + (nr ? .035f : .12f), id + i * 5);
    if (!nr) continue;
    m.st = justice_trim();
    justice_band({{c - w - .25f, h - .15f}, {c, h + 2.25f}, {c + w + .25f, h - .15f}}, .26f, .34f, .3f), justice_bud({c, h + 2.6f, .2f}, .28f);
    for (float e : {-1.f, 1.f}) justice_pinnacle({c + e * (w + .02f), .1f, .15f}, .3f, h + 1.2f);
  }
}
void justice_quay() {
  const Finish wall = justice_wall(), old = justice_old(), trim = justice_trim();
  // the end of the great hall (Salle des Pas Perdus) on the boulevard: arches below, two great round windows above, a gable over each
  const louvre_Rows R{{0, 6.8f, 2.7f, 1.0f, 5.6f, LV_ARCADE, 0, 0, .7f}};
  const float X0 = 20, X1 = 52, ZF = 56, H = 17.6f, W2 = (X1 - X0) * .25f;
  louvre_face({X0, ZF}, {X1, ZF}, R, 0, 4.0f, 400), louvre_bands({{X0, ZF}, {X1, ZF}}, R, 0, .4f, false);
  m.st = wall, m.quad({X0, 6.8f, ZF}, {X1, 6.8f, ZF}, {X1, H, ZF}, {X0, H, ZF});
  m.quad({X0, H - 4.6f, 42}, {X0, H - 4.6f, ZF}, {X0, H, ZF}, {X0, H, 42});  // over the pavilion of the court
  for (int e = 0; e < 2; e++) {
    const float c = X0 + W2 * (e * 2 + 1), r = 4.7f, y = 9.4f;
    Turned t(*this, {0, 0, ZF});
    m.st = dark(0x232a2f);
    std::vector<vec3> p{{c - r, y - .9f, nr ? .04f : .16f}, {c + r, y - .9f, nr ? .04f : .16f}};
    for (int i = 0; i <= fine(); i++) p.push_back({c + cosf(PI * i / fine()) * r, y + sinf(PI * i / fine()) * r, nr ? .04f : .16f});
    sheet(p);
    m.st = trim;
    louvre_ring({c, y, 0}, r, .7f, nr ? .3f : .35f, nr ? 16 : 6);
    if (nr) {
      for (float x : {-1.6f, 1.6f}) box({c + x - .22f, y - .9f, 0}, {c + x + .22f, y + sqrtf(r * r - 2.56f), .24f}, 16 | 4 | 8);
      box({c - r, y - .15f, 0}, {c + r, y + .12f, .2f}, 16), box({c - .5f, y + r - .1f, 0}, {c + .5f, y + r + 1.2f, .5f}, 16);
      m.st = iron(0x3a4044);
      for (int i = -8; i <= 8; i++) { const float x = i * .55f, q = sqrtf(std::max(.0f, r * r - x * x)); if (fabsf(fabsf(x) - 1.6f) > .3f) box({c + x - .03f, y - .9f, .04f}, {c + x + .03f, y + q, .09f}, 16 | 4 | 8); }
      for (float q : {1.6f, 3.1f}) { const float w = sqrtf(r * r - q * q); box({c - w, y + q - .03f, .04f}, {c + w, y + q + .03f, .1f}, 16); }
      m.st = trim;
    }
    for (float x : {X0 + W2 * 2 * e + .9f, X0 + W2 * 2 * (e + 1) - .9f}) pilaster({x, 6.8f, 0}, 1.4f, H - 8.0f, nr ? .3f : .35f);
  }
  m.st = trim, cornice({{X0, 42}, {X0, ZF}, {X1, ZF}, {X1, 47}}, H, .8f, 1.3f, false);
  for (int e = 0; e < 2; e++) {
    const float a = X0 + W2 * 2 * e, b = a + W2 * 2;
    m.st = trim, pediment(a + .3f, b - .3f, H, 4.6f, ZF - 1.4f, ZF + .5f, .5f);
    if (nr) justice_band(justice_circle({(a + b) * .5f, H + 1.7f}, 1.0f, 12), .28f, ZF + .22f, .24f, true);
    m.st = slate(), gable(a - (e ? 0 : .3f), -16, b, ZF - 1.2f, H, 5.4f, false, wall);
  }
  m.st = wall, m.quad({X0, JP_H, 12}, {X0, JP_H, 42}, {X0, H, 42}, {X0, H, 12}), m.quad({X1, 10, 47}, {X1, 10, -16}, {X1, H, -16}, {X1, H, 47}), m.quad({X1, 0, -16}, {X0, 0, -16}, {X0, H, -16}, {X1, H, -16});
  solid({X0, -2, -16}, {X1, H, ZF});
  justice_clocktower(52, 47, 61, 56);
  // the wing between the clock tower and the towers of the gate, pointed windows of the fourteenth century style
  const std::vector<justice_Row> G{{2.4f, 3.0f, 1.5f, 2}, {8.2f, 4.2f, 1.9f, 2}};
  justice_range({61, 47}, {61, 11}, {12, 14.6f, 10, 8, G, 0, 0, 0}, 420, old), justice_dormers({61, 47}, {61, 11}, 14.6f, 12, 10, 4, 440);
  justice_range({60.6f, 3.6f}, {60.6f, -5.6f}, {11.6f, 13.6f, 8.6f, 2, {{8.4f, 3.6f, 1.5f, 2}}, 0, 0, 0}, 460, old);
  justice_range({60.6f, -13}, {60.3f, -42.6f}, {11.6f, 13.6f, 9.6f, 6, G, 0, 0, 0}, 480, old), justice_dormers({60.6f, -13}, {60.3f, -42.6f}, 13.6f, 11.6f, 9.6f, 3, 495);
  m.st = old, m.quad({61, -2, 11}, {52, -2, 11}, {52, 14, 11}, {61, 14, 11});
  if (nr) {  // the gate between the two towers
    Turned t(*this, {60.6f, 0, -1}, -PI / 2);
    m.st = trim, justice_band(justice_bow(0, 3.0f, .3f, 3.2f, 8), .5f, .4f, .4f), justice_band(justice_bow(0, 2.3f, .3f, 3.2f, 8), .35f, .22f, .22f);
    m.st = wood(0x3d2a1c), justice_fill(0, 2.2f, .3f, 3.2f, .06f, 8);
    m.st = trim, box({-2.6f, 6.9f, 0}, {2.6f, 7.3f, .35f}, 16);
    for (float e : {-1.f, 1.f}) figure({e * 1.9f, 4.6f, .35f}, 1.9f, 0);
  } else { Turned t(*this, {60.6f, 0, -1}, -PI / 2); m.st = dark(0x332a22), justice_fill(0, 2.4f, 0, 3.2f, .16f, 3); }
  justice_tower({58.9f, 7.2f}, 4.2f, 19.5f, 14.5f, false, 520), justice_tower({58.9f, -9.2f}, 4.2f, 19.5f, 14.5f, false, 540);
  for (float z : {40.f, 20.f, -20.f}) louvre_stack(51.5f, z, 14, 26.5f, .6f, 1.4f);
  lamp({58, 15, 60}, vec3{1, .80f, .52f} * 8, 26), lamp({66, 6, -1}, vec3{1, .78f, .5f} * 6, 20);
}

// ---- part 3: the tower Bonbec, the Court of Cassation on the quay ----
void justice_cassation() {
  justice_tower({57.0f, -44.6f}, 3.8f, 17.6f, 13.0f, true, 560);
  const louvre_Rows R{{0, 6.0f, 2.6f, 1.2f, 4.9f, LV_ARCADE, 0, 0, .7f}, {6.0f, 14.2f, 2.0f, 7.8f, 12.2f, LV_ROUND, LV_HOOD, LV_PILASTER, .7f}, {14.2f, 18.6f, 1.7f, 15.0f, 17.0f, LV_RECT, LV_FRAME, LV_PILASTER, 1.2f}};
  const louvre_Rows M{{0, 6.0f, 2.8f, 1.2f, 4.9f, LV_ARCADE, 0, LV_COLUMN, .7f}, {6.0f, 14.2f, 2.3f, 7.8f, 12.4f, LV_ROUND, LV_POINTED, LV_COLUMN, .7f}, {14.2f, 20.2f, 1.9f, 15.4f, 18.2f, LV_RECT, LV_FRAME, LV_PILASTER, 1.5f}};
  const vec2 A{58.43f, -47.2f}, B{44.8f, -130.5f}, C{44.8f, -147.6f};
  const vec2 u = norm(B - A), n{-u.y, u.x};
  const float L = len(B - A), s0 = 32.4f, s1 = 53.4f, turn = justice_turn(A, B);
  const vec2 p0 = A + u * s0, p1 = A + u * s1;
  louvre_wing(A, p0, 13, R, {}, 0, 4.4f, 4.4f, 2, 5.0f, 600, {.9f, 0, 0, 0}), louvre_wing(p1, B, 13, R, {}, 0, 4.4f, 4.4f, 2, 5.0f, 640), louvre_wing(B, C, 13, R, {}, 0, 4.3f, 4.3f, 2, 5.0f, 680);
  justice_slab(A, p0, 13, -2, 18.6f), justice_slab(p1, B, 13, -2, 18.6f), justice_slab(B, C, 13, -2, 18.6f);
  const vec2 mid = (p0 + p1) * .5f - n * 6.2f;
  louvre_pavilion(mid, turn, s1 - s0, 15, 0, M, 5, 1, 0, 1, 7.5f, 700);
  justice_slab(p0 + n * 1.3f, p1 + n * 1.3f, 14, -2, 20);
  louvre_pavilion({38.0f, -154.0f}, -PI / 2, 12.8f, 13.6f, 0, R, 3, 1 | 2, 0, 2, 7.0f, 740);
  solid({31.2f, -2, -160.4f}, {44.8f, 18.6f, -147.6f});
  // what lies behind, seen from nowhere near
  justice_block({{44.6f, -43}, {58, -43}, {45.6f, -51}, {32, -130}, {32, -148}, {12, -148}, {12, -43}}, 0, 15.5f, zinc(0x8d9499));
  m.st = justice_wall(), m.quad({60.3f, -2, -42.6f}, {50, -2, -42.6f}, {50, 13.6f, -42.6f}, {60.3f, 13.6f, -42.6f});
  solid({46, -2, -51}, {57, 15, -40});
}

// ---- part 4: the front to Rue de Harlay, by Louis Duc, 1868 ----
void justice_eagle(vec3 p, float h, float turn) {  // of stone, its wings half open
  Turned t(*this, p, turn);
  const mat4 keep = m.X;
  m.X = m.X * mStretch({h, h, h});
  const int s = nr ? 9 : 5;
  m.cyl({0, .12f, .02f}, {0, .62f, .10f}, .17f, .20f, s, false), m.ball({0, .62f, .10f}, {.21f, .22f, .20f}, s, nr ? 6 : 4), m.ball({0, .88f, .17f}, {.10f, .11f, .12f}, s, nr ? 6 : 3);
  if (nr) m.cyl({0, .88f, .26f}, {0, .83f, .36f}, .045f, .01f, 5, false);
  m.cyl({0, .3f, -.05f}, {0, .02f, -.22f}, .14f, .07f, nr ? 6 : 3, false);
  for (float e : {-1.f, 1.f}) {
    const vec3 a{e * .12f, .72f, .02f}, b{e * .50f, .98f, -.08f}, c{e * .62f, .52f, -.12f}, d{e * .36f, .06f, -.10f}, f{e * .14f, .22f, -.02f}, o{0, 0, -.07f};
    sheet({a, b, c, d, f}), sheet({f, d, c, b, a});
    if (e > 0) m.quad(b, a, a + o, b + o), m.quad(c, b, b + o, c + o); else m.quad(a, b, b + o, a + o), m.quad(b, c, c + o, b + o);
  }
  m.X = keep;
}
void justice_lion(vec3 p, float h, float turn) {  // lying, his head up. h: with the head
  Turned t(*this, p, turn);
  const mat4 keep = m.X;
  m.X = m.X * mStretch({h, h, h});
  const int s = 9, r = 7;
  if (!nr) { box({-.26f, 0, -.9f}, {.26f, .55f, .5f}, 4), box({-.26f, .4f, .1f}, {.26f, 1, .65f}, 4), m.X = keep; return; }
  m.ball({0, .32f, -.35f}, {.27f, .32f, .62f}, s, r), m.ball({0, .42f, .22f}, {.27f, .36f, .30f}, s, r), m.ball({0, .74f, .34f}, {.28f, .28f, .26f}, s, r), m.ball({0, .74f, .54f}, {.15f, .16f, .16f}, s, r);
  for (float e : {-1.f, 1.f}) m.cyl({e * .19f, .10f, .15f}, {e * .19f, .08f, .80f}, .10f, .09f, nr ? 6 : 4), m.ball({e * .26f, .22f, -.72f}, {.13f, .22f, .26f}, s, r);
  m.X = keep;
}
void justice_harlay() {
  const Finish wall = justice_wall(), trim = justice_trim(), deep = carved(0xa99f8b, .014f);
  const louvre_Rows R{{0, 6.0f, 2.5f, 1.2f, 4.9f, LV_ARCADE, 0, 0, .7f}, {6.0f, 14.2f, 1.9f, 7.8f, 12.0f, LV_RECT, LV_HOOD, LV_PILASTER, .7f}, {14.2f, 18.6f, 1.7f, 15.0f, 17.0f, LV_RECT, LV_FRAME, LV_PILASTER, 1.2f}};
  louvre_wing({31.2f, -160}, {12, -160}, 13, R, {}, 0, 4.4f, 4.4f, 2, 5.0f, 800), louvre_wing({-52, -160}, {-85, -160}, 13, R, {}, 0, 4.4f, 4.4f, 2, 5.0f, 830);
  solid({12, -2, -160}, {31.2f, 18.6f, -147}), solid({-85, -2, -160}, {-52, 18.6f, -147});
  m.st = wall;
  const std::vector<justice_Row> S_{{1.6f, 3.0f, 1.6f, 1}, {7.8f, 4.2f, 1.8f, 0}, {15.0f, 2.0f, 1.6f, 0}};
  justice_face({12, -160}, {12, -150}, -2, 18.6f, 2, S_, 880, wall), justice_face({-52, -150}, {-52, -160}, -2, 18.6f, 2, S_, 890, wall);
  m.st = trim, mould({{12, -160}, {12, -150}}, {{0, 17.6f}, {.6f, 18.2f}, {.6f, 18.6f}, {-.3f, 18.62f}}, false), mould({{-52, -150}, {-52, -160}}, {{0, 17.6f}, {.6f, 18.2f}, {.6f, 18.6f}, {-.3f, 18.62f}}, false);
  justice_face({-85, -160}, {-92.6f, -155.8f}, -2, 18.6f, 2, {{1.6f, 3.0f, 1.4f, 0}, {7.8f, 3.8f, 1.6f, 0}, {14.8f, 2.2f, 1.4f, 0}}, 870, wall);
  m.st = trim, mould({{-85, -160}, {-92.6f, -155.8f}}, {{0, 17.6f}, {.6f, 18.2f}, {.6f, 18.6f}, {-.3f, 18.62f}}, false);
  m.st = zinc(), prism({{-85, -160}, {-92.6f, -155.8f}, {-90, -147}, {-85, -147}}, 18.6f, 18.6f, true, false);
  m.st = wall, m.quad({-92.6f, -2, -155.8f}, {-90, -2, -147}, {-90, 18.6f, -147}, {-92.6f, 18.6f, -155.8f}), m.quad({-90, 0, -147}, {-52, 0, -147}, {-52, 18.6f, -147}, {-90, 18.6f, -147});
  solidPrism({{-85, -160}, {-92.6f, -155.8f}, {-90, -147}, {-85, -147}}, -2, 18.6f);
  // the great front, in a frame that looks out of it: eight columns 15 m high between two piers
  Turned t(*this, {-20, 0, -150}, PI);
  const float F = 2.8f, HX = 32, YC = 19.6f, YE = 23.4f, YA = 26.0f, P = 6.3f, r = .98f;
  const float g_ = ground(-20, -158) - .05f;
  m.st = wall;
  m.quad({-HX, -2, 0}, {HX, -2, 0}, {HX, YA, 0}, {-HX, YA, 0});
  m.quad({HX, 0, 0}, {HX, 0, -26}, {HX, YA, -26}, {HX, YA, 0}), m.quad({-HX, 0, -26}, {-HX, 0, 0}, {-HX, YA, 0}, {-HX, YA, -26}), m.quad({HX, 0, -26}, {-HX, 0, -26}, {-HX, YA, -26}, {HX, YA, -26});
  for (int i = 0; i < 7; i++) {  // between the columns: doors in the three in the middle, statues in the others, tall windows over them
    const float c = (i - 3) * P;
    m.st = trim;
    if (abs(i - 3) < 2) {
      opening({c, F, 0}, 2.9f, 5.8f, false, bronze(0x3b4a3e), .5f, nr ? .35f : .4f);
      if (nr) { box({c - 2.2f, F + 6.3f, 0}, {c + 2.2f, F + 6.8f, .7f}, 16); m.st = bronze(0x4d5d4f); for (float s_ : {-1.f, 1.f}) for (int j = 0; j < 3; j++) box({c + s_ * .72f - .5f, F + .5f + j * 1.7f, .03f}, {c + s_ * .72f + .5f, F + 1.9f + j * 1.7f, .09f}, 16); }
    } else {
      m.st = trim, box({c - 1.5f, -2, 0}, {c + 1.5f, F + 1.5f, 1.3f}, 16 | 4);
      m.st = deep, sheet({{c - 1.3f, F + 1.5f, nr ? .04f : .16f}, {c + 1.3f, F + 1.5f, nr ? .04f : .16f}, {c + 1.3f, F + 6.4f, nr ? .04f : .16f}, {c - 1.3f, F + 6.4f, nr ? .04f : .16f}});
      m.st = trim;
      if (nr) figure({c, F + 1.5f, .6f}, 3.6f, 0, i & 1 ? RAISE : STAND), box({c - 1.7f, F + 6.4f, 0}, {c + 1.7f, F + 6.8f, .5f}, 16);
      else m.cyl({c, F + 1.5f, .6f}, {c, F + 5.0f, .6f}, .6f, .3f, 5, false);
    }
    m.st = trim, box({c - P * .5f, F + 8.0f, 0}, {c + P * .5f, F + 8.6f, .35f}, 16 | 1 | 2);
    if (nr) {
      box({c - 1.95f, F + 8.6f, 0}, {c - 1.6f, 17.4f, .25f}, 16 | 4), box({c + 1.6f, F + 8.6f, 0}, {c + 1.95f, 17.4f, .25f}, 16 | 4), box({c - 1.95f, 17.4f, 0}, {c + 1.95f, 17.9f, .35f}, 16);
      invalides_pane(c - .8f, F + 9.0f, 1.45f, 5.4f, .04f, false, 900 + i * 7), invalides_pane(c + .8f, F + 9.0f, 1.45f, 5.4f, .04f, false, 903 + i * 7);
      box({c - .08f, F + 8.6f, 0}, {c + .08f, 17.4f, .16f}, 16);
    } else invalides_pane(c, F + 8.8f, 3.1f, 5.6f, .16f, false, 900 + i * 7);
  }
  for (int i = 0; i < 8; i++) {
    const float c = (i - 3.5f) * P;
    m.st = trim, box({c - 1.5f, -2, 0}, {c + 1.5f, F + 1.2f, 2.3f}, 16 | 4);
    if (!nr) { m.cyl({c, F + 1.2f, .75f}, {c, YC, .75f}, r, r * .88f, 6, false); continue; }
    box({c - 1.6f, F + .9f, 0}, {c + 1.6f, F + 1.2f, 2.4f}, 16);
    const float y0 = F + 1.2f, h = YC - y0;  // fluted, with a plain round head
    lathe({c, y0, .85f}, {{r * 1.28f, 0}, {r * 1.28f, .3f}, {r * 1.05f, .5f}, {r, .7f}}, 10, -.3f, PI + .3f);
    for (int j = 0; j < 12; j++) {
      auto q = [&](float a, float y, float f, float k_) { return vec3{c + cosf(a) * r * f * k_, y0 + y, .85f + sinf(a) * r * f * k_}; };
      const float a = -.25f + j * (PI + .5f) / 12, b = a + (PI + .5f) / 24, d = a + (PI + .5f) / 12;
      m.quad(q(b, .7f, .92f, 1), q(a, .7f, 1, 1), q(a, h - 1.2f, 1, .87f), q(b, h - 1.2f, .92f, .87f)), m.quad(q(d, .7f, 1, 1), q(b, .7f, .92f, 1), q(b, h - 1.2f, .92f, .87f), q(d, h - 1.2f, 1, .87f));
    }
    lathe({c, y0 + h - 1.2f, .85f}, {{r * .9f, 0}, {r * .98f, .12f}, {r * .9f, .22f}, {r * .9f, .4f}, {r * 1.28f, .75f}, {r * 1.3f, .85f}}, 10, -.3f, PI + .3f), box({c - r * 1.35f, YC - .36f, 0}, {c + r * 1.35f, YC, .85f + r * 1.35f}, 16);
  }
  for (float e : {-1.f, 1.f}) {  // the piers at both ends, an eagle over each
    const float a = e > 0 ? 24.0f : -HX, b = e > 0 ? HX : -24.0f, c = (a + b) * .5f;
    m.st = wall, box({a, -2, 0}, {b, YC, 1.5f}, 16 | 4);
    m.st = trim;
    if (nr) {
      Turned q(*this, {0, 0, 1.5f});
      box({a - .1f, -2, 0}, {b + .1f, F + 1.0f, .25f}, 16 | 4);
      for (float x : {a + .8f, b - .8f}) pilaster({x, F + 1.0f, 0}, 1.3f, YC - F - 1.0f, .22f);
      invalides_pane(c, F + 9.2f, 2.0f, 4.8f, .04f, false, 960 + (e > 0)), m.st = trim, invalides_frame(c, {F + 9.2f, 4.8f, 2.0f, false}, 0, false);
      box({c - 1.7f, F + 14.6f, 0}, {c + 1.7f, F + 15.0f, .5f}, 16);
      m.st = carved(0xcfc5b1, .021f);
      louvre_ring({c, F + 5.0f, 0}, 1.1f, .35f, .25f, 14, 0, TAU), justice_disc({c, F + 5.0f}, 1.15f, .05f, 12), louvre_man({c - .3f, F + 4.1f, .12f}, 1.7f, .3f, 2), louvre_man({c + .35f, F + 4.1f, .1f}, 1.5f, -.3f, 1);
    } else { Turned q(*this, {0, 0, 1.5f}); invalides_pane(c, F + 9.2f, 2.0f, 4.8f, .16f, false, 960 + (e > 0)); }
  }
  // the beam on the columns, the attic, a flat roof with a skylight over the hall behind
  const std::vector<vec2> E{{-HX, -8}, {-HX, 2.0f}, {HX, 2.0f}, {HX, -8}};
  m.st = trim;
  mould(E, {{0, YC}, {0, YE - 1.2f}}, false), cornice(E, YE, 1.1f, 1.2f, false);
  m.st = deep, m.quad({-24, YC, 0}, {24, YC, 0}, {24, YC, 2.0f}, {-24, YC, 2.0f});
  m.st = trim;
  if (nr) {
    mould(E, {{0, YC + 1.1f}, {.15f, YC + 1.15f}, {.15f, YC + 1.35f}, {0, YC + 1.4f}}, false);
    for (int i = 0; i < 44; i++) { const float x = -HX + .8f + i * (2 * HX - 1.6f) / 43; box({x - .32f, YC + 1.45f, 2.0f}, {x + .32f, YE - 1.2f, 2.09f}, 16); if (i % 2) box({x - .2f, YE - 1.0f, 2.1f}, {x + .2f, YE - .7f, 2.8f}, 16 | 8); }
  }
  m.st = lead(), m.quad({-HX, YE + .02f, 2.0f}, {HX, YE + .02f, 2.0f}, {HX, YE + .02f, 0}, {-HX, YE + .02f, 0});
  m.st = trim, mould({{-HX, -26}, {-HX, 0}, {HX, 0}, {HX, -26}}, {{0, YA - .6f}, {.4f, YA - .3f}, {.4f, YA}, {-.4f, YA + .02f}}, false);
  for (int i = 0; i < 8; i++) { const float c = (i - 3.5f) * P; if (nr) box({c - .7f, YE, 0}, {c + .7f, YA - .6f, .3f}, 16 | 4); }
  for (float e : {-1.f, 1.f}) {
    m.st = trim, box({e * 28 - 1.4f, YE, .1f}, {e * 28 + 1.4f, YE + .8f, 2.4f}, 4);
    m.st = carved(0xcdc3af, .024f), justice_eagle({e * 28, YE + .8f, 1.3f}, 3.3f, 0);
  }
  m.st = zinc(0x98a0a4), hip(-HX - .2f, -26, HX + .2f, -.3f, YA, 8, 4.0f, lead());
  m.st = S(0x7f9aa2, M_METAL, .25f, 0, .6f), hip(-16, -19, 16, -8, YA + 4.0f, 5.5f, 2.2f, lead());
  // the steps with a lion at either end
  const Finish tread = stone(0xcbc2b0, 0, .013f);
  const float SX = 25;
  m.st = tread, box({-SX, -2, 0}, {SX, F, 2.6f}, 4 | 16);
  {  // steps() counts in the frame of the palace: they rise from z = -159.4 to -152.6
    Turned back(*this, {0, 0, 0});
    m.X = X;
    steps(-20 - SX, -20 + SX, -159.4f, -152.6f, g_, F, 3, tread);
  }
  solid({-20 - SX, -2, -152.6f}, {-20 + SX, F, -150});
  for (float e : {-1.f, 1.f}) {
    m.st = wall, box({e * 26.6f - 1.6f, -2, 1.5f}, {e * 26.6f + 1.6f, F + .3f, 8.2f}, 4 | 16);
    m.st = trim, box({e * 26.6f - 1.75f, F + .3f, 1.5f}, {e * 26.6f + 1.75f, F + .6f, 8.4f}, 16 | 4), justice_lion({e * 26.6f, F + .6f, 5.4f}, 2.1f, 0);
    solid({-20 - e * 26.6f - 1.7f, -2, -158.3f}, {-20 - e * 26.6f + 1.7f, F + 2.6f, -151.5f});
  }
  solid({-52, -2, -151.5f}, {-20 - 24, YA, -124}), solid({-20 + 24, -2, -151.5f}, {12, YA, -124}), solid({-44, -2, -150}, {4, YA, -124});
  for (int i = 0; i < 8; i++) solidRound({-20 + (i - 3.5f) * P, 0, -150.9f}, 1.45f, -2, YC);
  if (nr) for (float x : {-44.f, -20.f, 4.f}) lamp({x, 4.5f, -161}, vec3{1, .79f, .5f} * 7, 24);
}

// ---- part 5: the ranges round the court of the chapel, the way into it, and what fills the rest ----
void justice_rest() {
  const Finish wall = justice_wall(), trim = justice_trim();
  const vec2 A{-133.5f, 45.3f}, B{-44, 55}, u = norm(B - A), n{-u.y, u.x};
  auto on = [&](float x) { return A + u * ((x - A.x) / u.x); };
  const vec2 P0 = on(-64.6f), P1 = on(-59.4f);
  const float H = 16.2f, D = 16.5f, turn = justice_turn(A, B);
  const std::vector<justice_Row> R{{1.7f, 2.9f, 1.6f, 1}, {6.9f, 3.6f, 1.6f, 0}, {12.0f, 2.4f, 1.4f, 0}};
  justice_range(A, P0, {D, H, 0, 17, R, 0, 2, 0}, 1000, wall), justice_range(P1, B, {D, H, 0, 4, R, 0, 2, 0}, 1060, wall);
  {  // the way through to the court
    const float w = 4.0f, head = 5.6f, L = len(P1 - P0);
    for (int e = 0; e < 2; e++) {
      const vec2 o = e ? P1 - n * D : P0;
      Turned t(*this, {o.x, 0, o.y}, turn + e * PI);
      m.st = wall;
      if (nr || !e) pierced(0, L, -2, H, 0, 1, w, -2, head - w * .5f); else m.quad({0, -2, 0}, {L, -2, 0}, {L, H, 0}, {0, H, 0});
      m.st = trim;
      louvre_ring({L * .5f, head - w * .5f, 0}, w * .5f, .5f, .22f, nr ? 12 : 5);
      invalides_pane(L * .5f, 6.9f, 1.8f, 3.6f, nr ? .035f : .16f, false, 1090 + e), invalides_pane(L * .5f, 12.0f, 1.4f, 2.4f, nr ? .035f : .16f, false, 1093 + e);
      if (!nr) continue;
      m.st = trim, invalides_frame(L * .5f, {6.9f, 3.6f, 1.8f, false}, 0, true), invalides_frame(L * .5f, {12.0f, 2.4f, 1.4f, false}, 0, false);
      if (!e) for (float s_ : {-1.f, 1.f}) box({L * .5f + s_ * 2.3f - .28f, -2, 0}, {L * .5f + s_ * 2.3f + .28f, head - w * .5f, .25f}, 16 | 4);
    }
    louvre_way((P0 + P1) * .5f, (P0 + P1) * .5f - n * D, w, head, 0, -2);
    const float t_ = (L - w) * .5f;
    justice_slab(P0, P0 + u * t_, D, -2, H), justice_slab(P1 - u * t_, P1, D, -2, H), justice_slab(P0, P1, D, head + .1f, H);
    m.st = trim, mould({P0, P1}, {{0, H - .7f}, {.45f, H - .2f}, {.45f, H}, {-.3f, H + .02f}}, false);
  }
  justice_roof(A, B, D, H, 7.0f, 0);
  louvre_dormers(A, P0, H, len(P0 - A) / 17, D * .45f, 2, 1100), louvre_dormers(P1, B, H, len(B - P1) / 4, D * .45f, 2, 1140);
  for (float x : {-116.f, -92.f, -70.f}) { const vec2 c = on(x) - n * (D * .5f); louvre_stack(c.x, c.y, H + 3, H + 10.2f, 1.5f, .55f); }
  m.st = wall, m.quad({-44, 0, 41}, {-44, 0, 55}, {-44, H, 55}, {-44, H, 41});
  // three sides of the court of the chapel
  const std::vector<justice_Row> Q{{1.6f, 3.0f, 1.6f, 1}, {7.2f, 3.8f, 1.7f, 0}, {12.6f, 2.2f, 1.4f, 0}};
  justice_range({-84, 36.5f}, {-84, -46}, {13, 16.4f, 7, 18, Q, 0, 1, 2}, 1200, wall);
  justice_range({-84, -46}, {-31.4f, -46}, {14, 16.4f, 7, 12, Q, 0, 1, 2}, 1300, wall);
  justice_range({-38.4f, -46}, {-38.4f, -14}, {7, 12.0f, 3.4f, 7, {{1.4f, 4.0f, 2.0f, 2}, {7.4f, 3.0f, 1.8f, 2}}, 0, 1, 0}, 1360, wall);
  if (nr) {
    floor(-84, -46, -38.4f, 37, stone(0xa49c8e, .5f, 0), .06f, 7);
    lamp({-60, 6, 30}, vec3{1, .78f, .5f} * 5, 18);
    m.st = trim;
    for (int i = 0; i < 9; i++) if (i != 4) { const vec2 c = on(-62) - n * (D + 3) + u * ((i - 4) * 2.2f); m.cyl({c.x, -.2f, c.y}, {c.x, .75f, c.y}, .16f, .13f, 6), solidRound({c.x, 0, c.y}, .18f, -.2f, .75f); }
  }
  // what nobody sees from a street, closed and flat
  justice_block({{-80, -60}, {-31, -60}, {-31, -124}, {-80, -124}}, 0, 15.5f, zinc(0x8d9499)), justice_block({{-31, -46}, {12.2f, -46}, {12.2f, -124}, {-31, -124}}, 0, 15.5f, zinc(0x8d9499));
  justice_block({{-31.4f, -14.2f}, {20, -14.2f}, {20, -46}, {-31.4f, -46}}, 0, 12.0f, zinc(0x8d9499)), justice_block({{-90, -124}, {-52, -124}, {-52, -147}, {-90, -147}}, 0, 15.5f, zinc(0x8d9499));
  justice_block({{-97, -32}, {-97, 34}, {-130, 30}, {-121, -32}}, 0, 14.0f, zinc(0x8d9499));
  solid({-80, -2, -124}, {12.2f, 15, -60}), solid({-31, -2, -46}, {20, 12, -14}), solid({-90, -2, -147}, {-52, 15, -124}), solid({-113, -2, -32}, {-97, 14, 34});
}
void justice() {
  switch (part) {
    case 0: justice_court(); break;
    case 1: justice_chapel(); break;
    case 2: justice_quay(); break;
    case 3: justice_cassation(); break;
    case 4: justice_harlay(); break;
    default: justice_rest();
  }
}
