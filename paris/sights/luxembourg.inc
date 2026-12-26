// The Palais du Luxembourg with its garden, as in 2002. z runs south, from the Rue de Vaugirard through the palace to the octagonal pond, whose water, lawns and paths are part of the map.
//   part 0 the street front with its domed gate, and the wings round the court; 1 the main block behind the court; 2 the garden front; 3, 4 the garden west and east of the axis;
//   5 the Medici fountain; 6 the Petit Luxembourg and the museum; 7 the gate by the Odeon; 8 the gate at the Boulevard Saint-Michel; 9 the fountain of the Observatory far to the south.
struct luxembourg_Row {  // one storey: its floor and the top of its cornice; the windows: sill over the floor, height, width, round head or not
  float y0, y1, sill, h, w;
  bool round;
};
typedef std::vector<luxembourg_Row> luxembourg_Rows;
static constexpr float LX_P = 1.9f, LX_1 = 8.0f, LX_2 = 14.1f, LX_3 = 19.3f;   // the main block: ground floor, first, second, top of the cornice
static constexpr float LX_N = -1.3f, LX_N1 = 4.9f, LX_N2 = 10.7f, LX_N3 = 15.6f;  // the same for the street front, which stands lower down the slope
static constexpr float LX_OX = -2.1f, LX_OZ = 814.2f;  // the middle of the fountain of the Observatory
static constexpr int LX_TUBS = 9, LX_THORNS = LX_TUBS + 27;                       // the outlines of the site from which on they are the spots of small trees
static Finish luxembourg_wall() { return stone(0xc6baa4, .62f, .019f); }
static Finish luxembourg_trim() { return carved(0xd9cfbb, .021f); }
static luxembourg_Rows luxembourg_main() { return {{LX_P, LX_1, .55f, 4.25f, 2.3f, true}, {LX_1, LX_2, .75f, 3.65f, 2.1f, false}, {LX_2, LX_3, .70f, 2.95f, 2.0f, false}}; }
static luxembourg_Rows luxembourg_street() { return {{LX_N, LX_N1, .75f, 4.1f, 2.0f, true}, {LX_N1, LX_N2, .75f, 3.5f, 1.9f, false}, {LX_N2, LX_N3, .65f, 2.75f, 1.8f, false}}; }

// A pilaster or a pair of them, bound with blocks of stone all the way up as everywhere on this palace: middle of its foot at (x, y0) on a wall at z = 0, up to y1.
void luxembourg_order(float x, float y0, float y1, bool pair) {
  if (!nr) { box({x - .85f, y0, 0}, {x + .85f, y1, .24f}, 4 | 8 | 16); return; }
  const float H = y1 - y0;
  for (float e : {-1.f, 1.f}) {
    if (!pair && e > 0) break;
    const float c = pair ? x + e * .56f : x, w = pair ? .36f : .92f;
    box({c - w, y0, 0}, {c + w, y1, .22f}, 4 | 8 | 16);
    box({c - w - .10f, y0, 0}, {c + w + .10f, y0 + .42f, .40f}, 4 | 16), box({c - w - .12f, y1 - .36f, 0}, {c + w + .12f, y1, .44f}, 8 | 16);
    const int n = pair ? 4 : 3;
    for (int i = 0; i < n; i++) { const float y = y0 + .42f + (H - .78f) * (i + .5f) / n, h = (H - .78f) / n * .26f; box({c - w - .06f, y - h, 0}, {c + w + .06f, y + h, .36f}, 4 | 16); }
  }
}
// One front from a to b (x, z), left to right as seen from outside, with n bays. rich: 0 no pilasters, 1 broad ones, 2 pairs; from: the storey it starts with.
void luxembourg_face(vec2 a, vec2 b, float foot, const luxembourg_Rows &R, int n, int rich, int id, int from = 0) {
  const vec2 d = b - a;
  const float L = len(d), y0 = from ? R[from].y0 : foot, y1 = R.back().y1;
  Turned t(*this, {a.x, 0, a.y}, atan2f(d.y, d.x));
  m.st = luxembourg_wall(), m.quad({0, y0, 0}, {L, y0, 0}, {L, y1, 0}, {0, y1, 0});
  if (n < 1) return;
  const float P = L / n;
  for (size_t j = from; j < R.size(); j++) {
    const luxembourg_Row &r = R[j];
    for (int i = 0; i < n; i++) {
      const float c = (i + .5f) * P;
      invalides_pane(c, r.y0 + r.sill, r.w, r.h, nr ? .035f : .16f, r.round, id + i * 5 + (int)j * 37);
      if (nr) m.st = luxembourg_trim(), invalides_frame(c, {r.sill, r.h, r.w, r.round}, r.y0, j == 1);
    }
    m.st = luxembourg_trim();
    if (rich)
      for (int i = 0; i <= n; i++) luxembourg_order(clampf(i * P, 1.12f, L - 1.12f), r.y0, r.y1 - 1.0f, rich == 2);
  }
}
// The mouldings along a row of fronts: the plinth, a cornice over every storey, the great one on top.
void luxembourg_bands(const std::vector<vec2> &p, float foot, const luxembourg_Rows &R, bool ring = false, int from = 0) {
  m.st = luxembourg_trim();
  if (nr && !from) mould(p, {{.46f, foot}, {.46f, R[0].y0 - .12f}, {.36f, R[0].y0}, {0, R[0].y0 + .01f}}, ring);
  for (size_t j = from; j < R.size(); j++) {
    const float y = R[j].y1;
    if (j + 1 == R.size()) {
      if (nr) mould(p, {{0, y - 1.02f}, {.26f, y - 1.0f}, {.26f, y - .55f}, {.80f, y - .30f}, {.90f, y - .05f}, {.90f, y}, {-.5f, y + .04f}}, ring);
      else mould(p, {{.1f, y - 1.0f}, {.9f, y - .35f}, {.9f, y}, {-.5f, y + .04f}}, ring);
    } else if (nr) mould(p, {{0, y - 1.02f}, {.26f, y - 1.0f}, {.26f, y - .5f}, {.56f, y - .25f}, {.56f, y}, {0, y + .02f}}, ring);
    else mould(p, {{.32f, y - .9f}, {.45f, y}, {0, y + .02f}}, ring);
  }
}
// A row of fronts in one go: the corners from left to right as seen from outside, and for every stretch between two of them the bays, plus 100 for pairs of pilasters, 200 for none.
void luxembourg_fronts(const std::vector<vec2> &p, const std::vector<int> &bays, float foot, const luxembourg_Rows &R, int id, int from = 0) {
  for (size_t i = 0; i + 1 < p.size(); i++)
    if (bays[i] >= 0) luxembourg_face(p[i], p[i + 1], foot, R, bays[i] % 100, bays[i] >= 200 ? 0 : bays[i] >= 100 ? 2 : 1, id + (int)i * 11, from);
  luxembourg_bands(p, foot, R, false, from);
}
void luxembourg_column(vec3 p, float r, float h) {  // bound with rings like the pilasters
  if (!nr) { m.cyl(p, p + vec3{0, h, 0}, r * 1.1f, r, 5, false); return; }
  std::vector<vec2> q{{r * 1.4f, 0}, {r * 1.4f, r * .5f}, {r, r * .7f}};
  const float a = r * .7f, H = h - r * 1.8f;
  for (int i = 0; i < 3; i++) { const float y = a + (H - a) * (i + .5f) / 3, k_ = (H - a) / 3 * .25f; q.push_back({r * .98f, y - k_}), q.push_back({r * 1.2f, y - k_ + .02f}), q.push_back({r * 1.2f, y + k_}), q.push_back({r * .95f, y + k_ + .02f}); }
  q.push_back({r * .86f, h - r * 1.0f}), q.push_back({r * 1.35f, h - r * .45f});
  lathe(p, q, 7);
  box({p.x - r * 1.4f, p.y + h - r * .45f, p.z - r * 1.4f}, {p.x + r * 1.4f, p.y + h, p.z + r * 1.4f}, 8);
}
void luxembourg_dormer(vec3 p, float turn, float w, float h, int id) {  // a stone one on the eaves: p the middle of its foot; it looks the way that Turned turn does
  Turned t(*this, p, turn);
  const float a = w * .5f;
  m.st = luxembourg_trim();
  if (nr) box({-a, 0, -h * 1.1f}, {a, h, 0}, 4 | 16); else m.quad({-a, 0, 0}, {a, 0, 0}, {a, h, 0}, {-a, h, 0});
  invalides_pane(0, h * .20f, w * .56f, h * .64f, nr ? .03f : .15f, false, id);
  m.st = luxembourg_trim();
  if (nr) {
    for (float e : {-1.f, 1.f}) box({e * a * .82f - a * .18f, 0, 0}, {e * a * .82f + a * .18f, h, .16f}, 4 | 8 | 16);
    box({-a - .18f, h, -.6f}, {a + .18f, h + .22f, .30f}, 16);
  }
  const float y = h + (nr ? .22f : 0), o = nr ? .30f : 0, q = a + (nr ? .18f : 0), z = -h * 1.3f;
  sheet({{-q, y, o}, {q, y, o}, {0, y + w * .34f, o}});
  m.st = slate();
  m.quad({q, y, o}, {q, y, z}, {0, y + w * .34f, z}, {0, y + w * .34f, o}), m.quad({-q, y, z}, {-q, y, o}, {0, y + w * .34f, o}, {0, y + w * .34f, z});
}
void luxembourg_chimney(vec3 p, float hx, float hz, float h) {
  m.st = stone(0xbfb39d, .4f, .008f), box({p.x - hx, p.y, p.z - hz}, {p.x + hx, p.y + h, p.z + hz}, nr ? 4 | 8 : 4);
  if (!nr) return;
  m.st = luxembourg_trim(), box({p.x - hx - .16f, p.y + h - .7f, p.z - hz - .16f}, {p.x + hx + .16f, p.y + h - .4f, p.z + hz + .16f}), box({p.x - hx - .2f, p.y + h - .05f, p.z - hz - .2f}, {p.x + hx + .2f, p.y + h + .2f, p.z + hz + .2f});
  m.st = tiles(0x9a5b43);
  const int n = (int)(std::max(hx, hz) * 2 / .6f);
  for (int i = 0; i < n; i++) { const float q = (i + .5f) / n * 2 - 1; const vec3 c = p + vec3{hx > hz ? q * hx * .9f : 0, h + .2f, hx > hz ? 0 : q * hz * .9f}; m.cyl(c, c + vec3{0, .55f, 0}, .14f, .11f, 5, false); }
}
// The steep roof of a corner pavilion: slates in two slopes, cut off flat, a dormer over each bay of the sides asked for (1 -x, 2 +x, 16 -z, 32 +z), two chimneys.
void luxembourg_crown(float x0, float z0, float x1, float z1, float y, float rise, int sides, int id) {
  const float in = std::min(x1 - x0, z1 - z0) * .5f, e = std::min(5.2f, in * .62f);
  invalides_crown(x0 - .3f, z0 - .3f, x1 + .3f, z1 + .3f, y, {{0, 0}, {.6f, rise * .15f}, {e, rise}}, true);
  const float cx = (x0 + x1) * .5f, cz = (z0 + z1) * .5f, w = 2.5f, h = 2.7f;
  for (int k_ = 0; k_ < 2; k_++) {
    const float a = (x1 - x0) * .25f * (k_ ? 1 : -1), b = (z1 - z0) * .25f * (k_ ? 1 : -1);
    if (sides & 32) luxembourg_dormer({cx + a, y, z1}, 0, w, h, id + k_);
    if (sides & 16) luxembourg_dormer({cx + a, y, z0}, PI, w, h, id + 3 + k_);
    if (sides & 2) luxembourg_dormer({x1, y, cz + b}, -PI / 2, w, h, id + 6 + k_);
    if (sides & 1) luxembourg_dormer({x0, y, cz + b}, PI / 2, w, h, id + 9 + k_);
  }
  if (x1 - x0 > z1 - z0) for (float s_ : {-1.f, 1.f}) luxembourg_chimney({cx + s_ * ((x1 - x0) * .5f - e * .62f), y + rise * .45f, cz}, .7f, 1.7f, rise * .55f + 2.9f);
  else for (float s_ : {-1.f, 1.f}) luxembourg_chimney({cx, y + rise * .45f, cz + s_ * ((z1 - z0) * .5f - e * .62f)}, 1.7f, .7f, rise * .55f + 2.9f);
}

// ---- part 0: the street front, the gate under the dome, the wings on both sides of the court ----
void luxembourg_gate() {  // two storeys of paired columns, a drum, a dome with its lantern; one walks through below
  const float Z = -81.6f, W = 6.3f, D = 6.7f, foot = -3.2f;
  const luxembourg_Rows R{{LX_N, LX_N1, 0, 0, 0, false}, {LX_N1, LX_N2, 0, 0, 0, false}};
  const float spring = LX_N + 2.9f, w = 3.7f;
  for (int e = 0; e < 2; e++) {
    Turned t(*this, {0, 0, Z}, e * PI);
    m.st = luxembourg_wall(), pierced(-W, W, foot, LX_N1, D, 1, w, foot, spring), pierced(-W, W, LX_N1, LX_N2, D, 1, 2.8f, LX_N1 + .5f, LX_N1 + 3.0f);
    m.st = luxembourg_trim();
    if (nr) invalides_ring({0, spring, D}, w * .5f, .45f, .22f, 10), invalides_ring({0, LX_N1 + 3.0f, D}, 1.4f, .35f, .2f, 8), box({-.3f, spring + w * .5f, D}, {.3f, spring + w * .5f + .8f, D + .38f}, 16);
    m.st = luxembourg_trim();
    if (nr) reveal(0, 2.8f, LX_N1 + .5f, LX_N1 + 3.0f, D - .5f, D, false, true, true);
    archPane(0, 2.8f, LX_N1 + .5f, LX_N1 + 3.0f, nr ? D - .5f : D + .15f, dark());
    for (int j = 0; j < 2; j++)
      for (float s_ : {-1.f, 1.f})
        for (int q = 0; q < 2; q++) {
          const float x = s_ * (q ? 5.35f : 3.55f), y = j ? LX_N1 + .5f : LX_N;
          m.st = luxembourg_trim();
          if (!nr && q) continue;
          if (nr && !e) {  // flat towards the court
            Turned u(*this, {0, 0, D});
            if (!q) luxembourg_order(s_ * 4.45f, y, R[j].y1 - 1, true);
            continue;
          }
          if (!nr) { box({s_ * 4.45f - 1.35f, j ? y : foot, D}, {s_ * 4.45f + 1.35f, R[j].y1 - 1, D + .6f}, 4 | 8 | 16); continue; }
          luxembourg_column({x, y, D + .55f}, .46f, R[j].y1 - 1 - y);
        }
    if (nr) {
      for (float s_ : {-1.f, 1.f}) {
        if (!e) break;
        box({s_ * 4.45f - 1.75f, foot, D}, {s_ * 4.45f + 1.75f, LX_N, D + 1.2f}, 4 | 16), box({s_ * 4.45f - 1.75f, LX_N1 - .02f, D}, {s_ * 4.45f + 1.75f, LX_N1 + .5f, D + 1.2f}, 4 | 16);
        for (int j = 0; j < 2; j++) box({s_ * 4.45f - 1.7f, R[j].y1 - 1, D}, {s_ * 4.45f + 1.7f, R[j].y1 - .45f, D + 1.15f}, 16 | 8), box({s_ * 4.45f - 1.95f, R[j].y1 - .45f, D}, {s_ * 4.45f + 1.95f, R[j].y1, D + 1.45f}, 16);
      }
    }
  }
  m.st = luxembourg_wall();
  for (float s_ : {-1.f, 1.f}) {
    Turned t(*this, {0, 0, Z}, s_ * PI / 2);
    m.quad({-D, LX_N1 - .5f, W}, {D, LX_N1 - .5f, W}, {D, LX_N2, W}, {-D, LX_N2, W});
    invalides_pane(0, LX_N1 + .9f, 1.8f, 3.4f, W + (nr ? .035f : .16f), true, 40);
  }
  {
    Turned t(*this, {0, 0, Z});
    m.st = carved(0xa89d88, .012f), reveal(0, w, foot, spring, -D, D);
  }
  const auto ring = Site::box(-W, Z - D, W, Z + D);
  luxembourg_bands(ring, foot, R, true);
  m.st = luxembourg_trim();
  if (nr) {
    for (int i = 0; i < 4; i++) { const vec2 a = ring[i], b = ring[(i + 1) % 4]; balustrade({a.x, LX_N2, a.y}, {b.x, LX_N2, b.y}, 1.1f, .7f); }
    for (float x : {-1.f, 1.f}) for (float z : {-1.f, 1.f}) box({x * 5.5f - .5f, LX_N2, Z + z * 5.9f - .5f}, {x * 5.5f + .5f, LX_N2 + 1.4f, Z + z * 5.9f + .5f}, 4), figure({x * 5.5f, LX_N2 + 1.4f, Z + z * 5.9f}, 2.5f, z > 0 ? x * .5f : PI - x * .5f);
  } else prism(Site::box(-W, Z - D, W, Z + D), LX_N2, LX_N2 + 1.1f);
  m.st = stone(0xb5aa96, .6f, .006f), m.quad({-W, LX_N2 + .05f, Z + D}, {W, LX_N2 + .05f, Z + D}, {W, LX_N2 + .05f, Z - D}, {-W, LX_N2 + .05f, Z - D});
  const vec3 C{0, 0, Z};  // the drum
  const float r = 4.75f, y0 = LX_N2, y1 = y0 + 5.6f, yd = y1 + .5f, hd = 5.3f, yl = yd + hd - .1f;
  const int N = nr ? 24 : 10;
  m.st = luxembourg_wall(), lathe(C, {{r, y0}, {r, y1 - .9f}}, N);
  m.st = luxembourg_trim();
  if (nr) lathe(C, {{r + .3f, y0}, {r + .3f, y0 + .7f}, {r, y0 + .8f}}, N), lathe(C, {{r, y1 - .9f}, {r + .22f, y1 - .85f}, {r + .22f, y1 - .5f}, {r + .7f, y1 - .2f}, {r + .7f, y1}, {r + .1f, y1 + .05f}, {r + .1f, yd}}, N);
  else lathe(C, {{r, y1 - .9f}, {r + .7f, y1 - .1f}, {r, yd}}, N);
  for (int i = 0; i < 8; i++) {
    const float a = TAU * i / 8 + PI / 8, b = a + PI / 8;
    {
      Turned t(*this, {cosf(a) * (r * cosf(PI / N) - .02f), 0, Z + sinf(a) * (r * cosf(PI / N) - .02f)}, a - PI / 2);
      invalides_pane(0, y0 + 1.2f, 1.5f, 3.2f, nr ? .08f : .2f, true, 60 + i);
      if (nr) m.st = luxembourg_trim(), invalides_ring({0, y0 + 3.65f, .02f}, .75f, .25f, .2f, 6);
    }
    Turned t(*this, {cosf(b) * r, 0, Z + sinf(b) * r}, b - PI / 2);
    m.st = luxembourg_trim();
    if (nr) for (float s_ : {-1.f, 1.f}) box({s_ * .42f - .27f, y0 + .75f, -.3f}, {s_ * .42f + .27f, y1 - .88f, .26f}, 4 | 8 | 16);
    else box({-.65f, y0, -.3f}, {.65f, y1 - .8f, .3f}, 4 | 8 | 16);
  }
  const auto B = bowl(r, hd, nr ? 8 : 4, 1.35f);
  m.st = slate(0x5f6872), lathe({0, yd, Z}, B, N);
  if (nr) m.st = lead(0x868f96), ribs({0, yd, Z}, B, 8, .42f, .10f, PI / 8 + PI / 8);
  m.st = luxembourg_trim();  // the lantern
  if (nr) lathe({0, yl, Z}, {{1.75f, 0}, {1.75f, .35f}, {1.3f, .4f}}, 12);
  m.st = nr ? dark(0x343a3e) : luxembourg_trim(), m.cyl({0, yl + .3f, Z}, {0, yl + 3.0f, Z}, nr ? .85f : 1.2f, nr ? .85f : 1.2f, nr ? 8 : 6, false);
  m.st = luxembourg_trim();
  if (nr) for (int i = 0; i < 8; i++) { const float a = TAU * i / 8; m.cyl({cosf(a) * 1.12f, yl + .4f, Z + sinf(a) * 1.12f}, {cosf(a) * 1.12f, yl + 2.7f, Z + sinf(a) * 1.12f}, .15f, .13f, 5, false); }
  if (nr) lathe({0, yl + 2.7f, Z}, {{1.1f, 0}, {1.55f, .15f}, {1.55f, .4f}, {1.2f, .45f}}, 12);
  m.st = slate(0x5f6872);
  if (nr) lathe({0, yl + 3.12f, Z}, {{1.25f, 0}, {1.1f, .7f}, {.6f, 1.2f}, {.16f, 1.5f}, {.10f, 2.3f}}, 12); else lathe({0, yl + 3.0f, Z}, {{1.5f, 0}, {1.0f, 1.0f}, {.12f, 2.4f}}, 6);
  if (nr) m.st = gold(), m.ball({0, yl + 5.5f, Z}, {.24f, .24f, .24f}, 8, 6);
  for (float s_ : {-1.f, 1.f}) solid({s_ > 0 ? w * .5f : -W, foot, Z - D}, {s_ > 0 ? W : -w * .5f, LX_N2, Z + D});
  solid({-W, spring + 1.9f, Z - D}, {W, LX_N2 + 12, Z + D});
}
void luxembourg_north() {
  const luxembourg_Rows S_ = luxembourg_street(), one{S_[0]}, wing{{-.1f, 5.6f, .6f, 3.75f, 1.9f, nr}, {5.6f, 10.9f, .7f, 3.2f, 1.8f, false}};
  const float f = -3.2f, zp = -87.3f, zs = -86.2f, zc = -75.0f, zq = -76.0f, X0 = 29.5f, X1 = 47.2f, XW = 40, zb = -24.5f;
  luxembourg_gate();
  for (int e = 0; e < 2; e++) {  // seen from the street the west side is on the right
    const float s_ = e ? 1.f : -1.f;
    auto chain = [&](std::vector<vec2> p, std::vector<int> b, const luxembourg_Rows &R, int id) {  // given for the east side
      if (!e) { for (vec2 &q : p) q.x = -q.x; std::reverse(p.begin(), p.end()), std::reverse(b.begin(), b.end()); }
      luxembourg_fronts(p, b, f, R, id + e * 50);
    };
    chain({{XW, zc}, {X1, zc}, {X1, zp}, {X0, zp}, {X0, zs}}, {nr ? 1 : 201, nr ? 2 : 202, 103, 200}, S_, 300);  // the corner pavilion
    // its sides over the low screen and the wing
    if (e) luxembourg_face({X0, zp}, {X0, zc}, f, S_, 2, 0, 330, 1), luxembourg_face({X0, zc}, {XW, zc}, f, S_, 0, 0, 0, 1), luxembourg_bands({{X0, zs}, {X0, zc}, {XW, zc}}, f, S_, false, 2);
    else luxembourg_face({-X0, zc}, {-X0, zp}, f, S_, 2, 0, 335, 1), luxembourg_face({-XW, zc}, {-X0, zc}, f, S_, 0, 0, 0, 1), luxembourg_bands({{-XW, zc}, {-X0, zc}, {-X0, zs}}, f, S_, false, 2);
    luxembourg_crown(e ? X0 : -X1, zp, e ? X1 : -X0, zc, LX_N3, 9.6f, nr ? 16 | (e ? 2 : 1) : 16, 320 + e * 20);
    chain({{X0, zs}, {6.3f, zs}}, {104}, one, 340);  // the screen towards the street, and towards the court
    if (nr) chain({{6.3f, zq}, {X0, zq}}, {4}, one, 350); else luxembourg_face({e ? 6.3f : -X0, zq}, {e ? X0 : -6.3f, zq}, f, one, 0, 0, 0);
    m.st = stone(0xb5aa96, .6f, .006f);
    { const float a = e ? 6.3f : -X0, b = e ? X0 : -6.3f; m.quad({a, LX_N1, zq}, {b, LX_N1, zq}, {b, LX_N1, zs}, {a, LX_N1, zs}); }
    m.st = luxembourg_trim();
    balustrade({s_ * 6.6f, LX_N1, zs + .1f}, {s_ * X0, LX_N1, zs + .1f}, 1.1f, .62f);
    if (nr) balustrade({s_ * 6.6f, LX_N1, zq - .1f}, {s_ * X0, LX_N1, zq - .1f}, 1.1f, 1.1f);
    // the wing: its front to the court and its back
    const vec2 c0{s_ * X0, e ? zc : zb}, c1{s_ * X0, e ? zb : zc}, o0{s_ * XW, e ? zb : zc}, o1{s_ * XW, e ? zc : zb};
    luxembourg_face(c0, c1, f, wing, 8, nr, 360 + e * 20), luxembourg_bands({c0, c1}, f, wing);
    luxembourg_Rows back = wing;
    back[0].round = false;
    luxembourg_face(o0, o1, f, back, 8, 0, 370 + e * 20), luxembourg_bands({o0, o1}, f, wing);
    const float a = e ? X0 : -XW, b = e ? XW : -X0;
    invalides_ridge(a, zc, b, zb, 10.9f, 6.2f, false);
    for (int i = nr ? 0 : 1; i < 4; i += nr ? 1 : 2) luxembourg_dormer({s_ * X0, 10.9f, lerp(zc, zb, (i * 2 + 1) / 8.f)}, s_ * PI / 2, 2.1f, 2.2f, 400 + i), luxembourg_dormer({s_ * XW, 10.9f, lerp(zc, zb, (i * 2 + 1) / 8.f)}, -s_ * PI / 2, 2.1f, 2.2f, 410 + i);
    for (int i = 0; i < 2; i++) luxembourg_chimney({s_ * (X0 + XW) * .5f, 14.5f, lerp(zc, zb, i ? .73f : .27f)}, 1.5f, .6f, 4.6f);
    solid({e ? X0 : -X1, f, zp}, {e ? X1 : -X0, LX_N3 + 8, zc}), solid({e ? 6.3f : -X0, f, zs}, {e ? X0 : -6.3f, LX_N1 + 1, zq}), solid({a, f, zc}, {b, 15, zb});
  }
}

// ---- part 1: the main block behind the court; two pavilions on either side, and between them its front to the court ----
void luxembourg_middle() {
  const luxembourg_Rows R = luxembourg_main();
  const float f = -2.0f;
  const std::vector<vec2> east{{45.5f, 31.2f}, {45.5f, 25.5f}, {48.5f, 25.5f}, {48.5f, 4.5f}, {45.5f, 4.5f}, {45.5f, -3.5f}, {48.5f, -3.5f}, {48.5f, -24.5f}, {39.5f, -24.5f}};
  std::vector<vec2> west;
  for (auto q = east.rbegin(); q != east.rend(); ++q) west.push_back({-q->x, q->y});
  luxembourg_fronts(east, {201, 200, 3, 200, 201, 200, 3, 201}, f, R, 500), luxembourg_fronts(west, {201, 3, 200, 201, 200, 3, 200, 201}, f, R, 540);
  luxembourg_fronts({{30, -24.5f}, {8.6f, -24.5f}, {8.6f, -26.6f}, {-8.6f, -26.6f}, {-8.6f, -24.5f}, {-30, -24.5f}}, {3, 200, 103, 200, 3}, f, R, 580);
  for (float s_ : {-1.f, 1.f}) {  // what shows of the pavilions over the roofs of the wings
    const vec2 a{s_ > 0 ? 39.6f : -29.9f, -24.5f}, b{s_ > 0 ? 29.9f : -39.6f, -24.5f};
    luxembourg_face(a, b, f, R, 0, 0, 0, 1), luxembourg_bands({a, b}, f, R, false, 2);
  }
  for (float s_ : {-1.f, 1.f})
    for (int i = 0; i < 2; i++) {
      const float z = i ? 4.5f : -24.5f;
      luxembourg_crown(s_ > 0 ? 28.5f : -48.5f, z, s_ > 0 ? 48.5f : -28.5f, z + 21, LX_3, 10.2f, (s_ > 0 ? 2 : 1) | (i ? 0 : 16), 600 + i * 20);
      solid({s_ > 0 ? 28.5f : -48.5f, f, z}, {s_ > 0 ? 48.5f : -28.5f, 28, z + 21});
    }
  invalides_ridge(-28.6f, -24.5f, 28.6f, -5, LX_3, 7.4f, true);
  luxembourg_crown(-8.6f, -26.6f, 8.6f, -11, LX_3, 10.6f, 16, 640);
  if (nr) for (float s_ : {-1.f, 1.f}) for (int i = 0; i < 2; i++) luxembourg_dormer({s_ * (13 + i * 8.f), LX_3, -24.5f}, PI, 2.3f, 2.5f, 650 + i);
  // the roofs in the middle, which nobody sees from below, and those of the short links between the pavilions
  m.st = zinc();
  hip(-45.5f, -5, 45.5f, 31.2f, LX_3, 12, 2.6f, zinc());
  solid({-45.5f, f, -24.5f}, {45.5f, 24, 31.5f}), solid({-8.6f, f, -26.6f}, {8.6f, 28, -24});
  steps(-4.6f, 4.6f, -31.8f, -26.6f, ground(0, -31.8f), LX_P, 3, stone(0xb8ad99, 0, .008f));  // the stairs to the door at the end of the court
  if (nr) {
    m.st = luxembourg_trim();
    for (float s_ : {-1.f, 1.f}) box({s_ * 5.1f - .5f, f, -31.6f}, {s_ * 5.1f + .5f, LX_P + .15f, -26.6f}, 4), solid({s_ * 5.1f - .5f, f, -31.6f}, {s_ * 5.1f + .5f, LX_P + .15f, -26.6f}), invalides_urn({s_ * 5.1f, LX_P + .15f, -31.0f}, 1.5f);
    lamp({0, 5.5f, -33}, vec3{1, .78f, .48f} * 6, 24);
  }
}

// ---- part 2: the front to the garden: two great pavilions, one with the clock in the middle, and between them two ranges with a terrace over their ground floor ----
void luxembourg_front() {
  const luxembourg_Rows R = luxembourg_main();
  luxembourg_Rows door = R;
  door[0].sill = .02f, door[0].h = 4.75f, door[0].w = 2.3f, door[1].round = true, door[1].h = 3.7f, door[1].sill = .7f;
  const float f = -.6f, X = 48.5f, Xi = 23, Xc = 9, Z = 57, Zc = 56, Zr = 50, Zu = 45.5f, Zb = 31.2f, Y = LX_3;
  const Finish trim = luxembourg_trim();
  for (int e = 0; e < 2; e++) {
    const float s_ = e ? 1.f : -1.f;
    auto chain = [&](std::vector<vec2> p, std::vector<int> b, int id, int from, const luxembourg_Rows &Q) {  // given for the east side, from the axis outwards
      if (!e) { for (vec2 &q : p) q.x = -q.x; std::reverse(p.begin(), p.end()), std::reverse(b.begin(), b.end()); }
      luxembourg_fronts(p, b, f, Q, id + e * 50, from);
    };
    chain({{Xi, Zu}, {Xi, Z}, {X, Z}, {X, 32}, {45.5f, 32}, {45.5f, Zb}}, {201, 103, 3, 200, 200}, 700, 0, R);
    chain({{Xc, Zr}, {Xi, Zr}}, {3}, 720, 0, {R[0]});  // the ground floor under the terrace
    chain({{Xc, Zu}, {Xi, Zu}}, {3}, 730, 1, R);
    m.st = stone(0xb5aa96, .6f, .006f);
    { const float a = e ? Xc : -Xi, b = e ? Xi : -Xc; m.quad({a, LX_1, Zr}, {b, LX_1, Zr}, {b, LX_1, Zu}, {a, LX_1, Zu}); }
    m.st = trim, balustrade({s_ * Xc, LX_1, Zr + .1f}, {s_ * Xi, LX_1, Zr + .1f}, 1.1f, .5f);
    luxembourg_crown(e ? Xi : -X, 32, e ? X : -Xi, Z, Y, 10.8f, 32 | 16 | 1 | 2, 740 + e * 20);
    const float a = e ? Xc - 1 : -Xi - 1, b = e ? Xi + 1 : -Xc + 1;
    invalides_ridge(a, Zb, b, Zu, Y, 6.4f, true);
    for (int i = 0; i < 2; i++) luxembourg_dormer({s_ * (Xc + 3.9f + i * 6.2f), Y, Zu}, 0, 2.3f, 2.5f, 780 + i);
    solid({e ? Xi : -X, f, Zb}, {e ? X : -Xi, 28, Z}), solid({e ? Xc : -Xi, f, Zb}, {e ? Xi : -Xc, LX_1 + 1, Zr}), solid({e ? Xc : -Xi, LX_1, Zb}, {e ? Xi : -Xc, 24, Zu});
  }
  // the pavilion in the middle: columns in pairs, statues before the top storey, the clock, a square dome with the flag
  luxembourg_fronts({{-Xc, Zu}, {-Xc, Zc}, {Xc, Zc}, {Xc, Zu}}, {-1, 203, -1}, f, door, 800);
  luxembourg_face({-Xc, Zr}, {-Xc, Zc}, f, {R[0]}, 0, 0, 0), luxembourg_face({Xc, Zc}, {Xc, Zr}, f, {R[0]}, 0, 0, 0), luxembourg_face({-Xc, Zu}, {-Xc, Zc}, f, R, 1, 0, 830, 1), luxembourg_face({Xc, Zc}, {Xc, Zu}, f, R, 1, 0, 834, 1);
  solid({-Xc, f, Zb}, {Xc, 30, Zc});
  for (int j = 0; j < 2; j++) {
    const float y0 = j ? LX_1 : LX_P, y1 = (j ? LX_2 : LX_1) - 1;
    for (float x : {-7.55f, -3.f, 3.f, 7.55f}) {
      m.st = trim;
      if (!nr) { box({x - 1.3f, j ? y0 : f, Zc}, {x + 1.3f, y1, Zc + .9f}, 4 | 8 | 16); continue; }
      for (float d : {-.72f, .72f}) luxembourg_column({x + d, y0 + .5f, Zc + .62f}, .45f, y1 - y0 - .5f);
      box({x - 1.4f, j ? y0 : f, Zc}, {x + 1.4f, y0 + .5f, Zc + 1.3f}, 4 | 16);
      box({x - 1.4f, y1, Zc}, {x + 1.4f, y1 + .6f, Zc + 1.2f}, 8 | 16), box({x - 1.6f, y1 + .6f, Zc}, {x + 1.6f, y1 + 1.02f, Zc + 1.5f}, 16);
    }
  }
  m.st = trim;
  for (float x : {-7.55f, -3.f, 3.f, 7.55f}) {
    box({x - 1.0f, LX_2, Zc}, {x + 1.0f, Y - 1, Zc + .35f}, 4 | 8 | 16);
    if (nr) for (float d : {-.66f, .66f}) figure({x + d, LX_2 + .3f, Zc + .85f}, 3.1f, x * .03f, STAND);
    else box({x - .9f, LX_2, Zc}, {x + .9f, LX_2 + 2.8f, Zc + .9f}, 4 | 16);
  }
  box({-3.6f, Y, Zc - 1.6f}, {3.6f, Y + 4.3f, Zc + .2f}, 4 | 8), box({-4.1f, Y + 4.3f, Zc - 1.6f}, {4.1f, Y + 4.8f, Zc + .7f});
  pediment(-3.7f, 3.7f, Y + 4.8f, 1.5f, Zc - 1.6f, Zc + .6f, .35f);
  if (nr) {
    for (float s_ : {-1.f, 1.f}) box({s_ * 2.9f - .45f, Y, Zc + .2f}, {s_ * 2.9f + .45f, Y + 4.3f, Zc + .5f}, 4 | 16), figure({s_ * 5.2f, Y + .1f, Zc - .3f}, 3.0f, s_ * -.5f, SEATED), box({s_ * 5.2f - 1.0f, Y, Zc - 1.2f}, {s_ * 5.2f + 1.0f, Y + .12f, Zc + .6f}, 4);
    m.st = S(0xb99a4e, M_METAL, .45f, 0, .6f), invalides_ring({0, Y + 2.25f, Zc + .2f}, 1.42f, .16f, .38f, 20, 0, TAU);
    m.st = trim, invalides_ring({0, Y + 2.25f, Zc + .2f}, 1.58f, .30f, .30f, 16, 0, TAU);
  }
  {  // the clock: ten past four
    Turned t(*this, {0, Y + 2.25f, Zc + .2f});
    std::vector<vec3> p;
    const int n = nr ? 20 : 8;
    for (int i = 0; i < n; i++) p.push_back({cosf(TAU * i / n) * 1.45f, sinf(TAU * i / n) * 1.45f, .16f});
    m.st = S(0xf2eee2, M_MONUMENT, .7f, .10f, 0), sheet(p);
    m.st = S(0x24221f, M_PLAIN, .6f);
    if (nr) {
      auto bar = [&](float a, float r0, float r1, float w, float z) { const vec3 u{sinf(a), cosf(a), 0}, v{cosf(a) * w, -sinf(a) * w, 0}, o{0, 0, z}; m.quad(u * r0 - v + o, u * r0 + v + o, u * r1 + v + o, u * r1 - v + o); };
      for (int i = 0; i < 12; i++) bar(TAU * i / 12, i % 3 ? 1.12f : 1.0f, 1.32f, .035f, .20f);
      bar(TAU * 4.17f / 12, -.2f, .75f, .06f, .22f), bar(TAU * 10 / 60, -.2f, 1.1f, .045f, .24f);
    }
  }
  invalides_crown(-Xc + .2f, Zb + 5, Xc - .2f, Zc - 1.4f, Y, nr ? std::vector<vec2>{{0, 0}, {.25f, 2.6f}, {.9f, 5.0f}, {2.1f, 7.1f}, {3.9f, 8.7f}, {5.6f, 9.5f}} : std::vector<vec2>{{0, 0}, {.5f, 3.9f}, {2.1f, 7.1f}, {5.6f, 9.5f}});
  m.st = lead();
  if (nr) { const float x = Xc - 6.0f, z0 = Zb + 11, z1 = Zc - 7.4f; for (int i = 0; i < 2; i++) box({-x, Y + 10.6f, i ? z1 : z0}, {x, Y + 10.7f, (i ? z1 : z0) + .08f}), box({(i ? x : -x), Y + 10.6f, z0}, {(i ? x : -x) + .08f, Y + 10.7f, z1}); for (float a : {-x, 0.f, x}) for (float b : {z0, (z0 + z1) * .5f, z1}) m.cyl({a, Y + 9.7f, b}, {a, Y + 10.65f, b}, .05f, .05f, 4, false); }
  flag({0, Y + 9.5f, (Zb + Zc) * .5f + 2}, nr ? 8 : 8, 0);
  steps(-9.6f, 9.6f, Zc + 1.2f, Zc + 2.4f, ground(0, Zc + 2.4f) - .02f, LX_P, 0, stone(0xb8ad99, 0, .008f));
  const Finish sand = S(0xa59882, M_SIDEWALK, .95f, 0, 1), grass = S(0x5c6f35, M_GRASS, .95f);  // gravel before the front, a bed of grass before either range
  floor(-50, Z + .4f, 50, 63.8f, sand, .06f, nr ? 5.f : 30.f);
  for (float s_ : {-1.f, 1.f}) floor(s_ > 0 ? Xc : -Xi, Zr, s_ > 0 ? Xi : -Xc, Z + .4f, sand, .06f, 8), floor(s_ > 0 ? 11 : -21, 51.4f, s_ > 0 ? 21 : -11, 57.2f, grass, nr ? .11f : .16f, 8);
  if (nr) {
    m.st = stone(0xb8ad99, 0, .008f), box({-9.6f, f, Zc}, {9.6f, LX_P, Zc + 1.2f}, 4 | 16);
    solid({-9.6f, f, Zc}, {9.6f, LX_P, Zc + 1.2f});
    lamp({0, 6.5f, Zc + 5}, vec3{1, .78f, .48f} * 8, 26), lamp({-36, 6.5f, Z + 5}, vec3{1, .78f, .48f} * 7, 26), lamp({36, 6.5f, Z + 5}, vec3{1, .78f, .48f} * 7, 26);
  }
}

// ---- parts 3 and 4: the garden round the pond, west and east of the axis ----
// The balustrade along the edge of a terrace, over sloping ground: a post at every corner of the line, balusters between them.
void luxembourg_rail(const std::vector<vec2> &p) {
  const Finish st = luxembourg_trim();
  for (size_t i = 0; i + 1 < p.size(); i++) {
    const vec2 d = p[i + 1] - p[i];
    const float L = len(d), turn = atan2f(d.y, d.x), ya = ground(p[i].x, p[i].y), yb = ground(p[i + 1].x, p[i + 1].y);
    const vec2 c = (p[i] + p[i + 1]) * .5f;
    solidTurned({c.x, 0, c.y}, L * .5f, .2f, turn, std::min(ya, yb) - .4f, std::max(ya, yb) + 1.0f, SF_CONCRETE, true);
    Turned t(*this, {p[i].x, 0, p[i].y}, turn);
    m.st = st;
    auto beam = [&](float w, float lo, float hi, bool under) {
      const vec3 A{0, ya + lo, w}, B{L, yb + lo, w}, C{L, yb + hi, w}, D{0, ya + hi, w}, z{0, 0, w * 2};
      m.quad(A, B, C, D), m.quad(B - z, A - z, D - z, C - z), m.quad(D, C, C - z, D - z);
      if (under) m.quad(A - z, B - z, B, A);
    };
    if (!nr) { m.st = carved(0xaaa08b, .014f), beam(.17f, -.4f, 1.0f, false); continue; }  // as dark as the gaps between the balusters make it
    beam(.18f, -.4f, .22f, false), beam(.19f, .84f, 1.0f, true);
    const int n = std::max(1, (int)(L / .56f));
    for (int k_ = 0; k_ < n; k_++) { const float x = (k_ + .5f) * L / n, y = lerp(ya, yb, x / L); m.cyl({x, y + .2f, 0}, {x, y + .86f, 0}, .115f, .07f, 4, false); }
    box({-.24f, ya - .4f, -.26f}, {.24f, ya + 1.1f, .26f}, 4);
  }
  if (nr) { const vec2 q = p.back(); const float y = ground(q.x, q.y); m.st = st, box({q.x - .26f, y - .4f, q.y - .26f}, {q.x + .26f, y + 1.1f, q.y + .26f}, 4); }
}
void luxembourg_vase(vec2 p, float turn) {  // a stone vase on a pedestal, on both sides of every opening of the balustrade
  const float y = ground(p.x, p.y);
  Turned t(*this, {p.x, y, p.y}, turn);
  m.st = luxembourg_trim();
  box({-.45f, -.5f, -.45f}, {.45f, 1.25f, .45f}, 4);
  solidTurned({p.x, 0, p.y}, .45f, .45f, turn, y - .5f, y + 1.25f);
  if (!nr) { m.cyl({0, 1.25f, 0}, {0, 2.5f, 0}, .28f, .5f, 5); return; }
  box({-.54f, 1.12f, -.54f}, {.54f, 1.28f, .54f});
  lathe({0, 1.28f, 0}, {{.26f, 0}, {.12f, .14f}, {.14f, .24f}, {.42f, .50f}, {.46f, .80f}, {.38f, .92f}, {.58f, 1.10f}, {.46f, 1.12f}, {0, 1.02f}}, 9);
  m.crown({0, 2.72f, 0}, {.52f, .42f, .52f}, rgb(0x9a4a2c), turn);
}
void luxembourg_queen(vec2 p, float turn, int k_) {  // one of the queens of France in white marble
  const float y = ground(p.x, p.y);
  {
    Turned t(*this, {p.x, y, p.y}, -turn);
    m.st = luxembourg_trim();
    box({-.55f, -.5f, -.55f}, {.55f, 1.55f, .55f}, 4 | 8);
    if (nr) box({-.68f, -.5f, -.68f}, {.68f, .28f, .68f}, 4), box({-.66f, 1.42f, -.66f}, {.66f, 1.62f, .66f}); else box({-.6f, 1.3f, -.6f}, {.6f, 1.6f, .6f}, 4);
  }
  m.st = carved(0xe2dfd6, .024f);
  trocadero_statue({p.x, y + 1.6f, p.y}, 2.55f, turn, k_ % 5 == 3 ? RAISE : STAND);
  solidTurned({p.x, 0, p.y}, .65f, .65f, turn, y - .5f, y + 4.1f);
}
void luxembourg_tub(vec2 p, int k_) {  // an orange tree or a laurel in its box, of the kind that is wheeled out from the Orangerie
  const float y = ground(p.x, p.y), h = .95f;
  m.st = S(0x5d7358, M_WOOD, .7f);
  box({p.x - .55f, y - .1f, p.y - .55f}, {p.x + .55f, y + h, p.y + .55f}, 4);
  const vec3 leaf = rgb(k_ % 3 == 1 ? 0x3d5230 : 0x32462a);
  if (nr) {
    m.st = S(0x42553e, M_WOOD, .7f);
    for (float a : {-1.f, 1.f}) for (float b : {-1.f, 1.f}) box({p.x + a * .55f - .07f, y - .1f, p.y + b * .55f - .07f}, {p.x + a * .55f + .07f, y + h + .14f, p.y + b * .55f + .07f}, 4);
    m.st = S(0x5a4632, M_WOOD, .8f), m.cyl({p.x, y + h - .1f, p.y}, {p.x + .05f, y + 2.4f, p.y}, .07f, .06f, 5, false);
    m.crown({p.x, y + 3.0f, p.y}, {.95f, .85f, .95f}, leaf, k_ * 1.3f), m.crown({p.x + .06f, y + 2.9f, p.y}, {.8f, .75f, .8f}, leaf * 1.25f, k_ * 1.3f + .5f);
    solid({p.x - .6f, y - .1f, p.y - .6f}, {p.x + .6f, y + 2.6f, p.y + .6f});
  } else m.crown({p.x, y + 2.7f, p.y}, {1.05f, 1.05f, 1.05f}, leaf, k_ * 1.3f);
}
void luxembourg_thorn(vec2 p, int k_) {  // a hawthorn, no taller than a room, from the ring at the foot of the terraces
  const float y = ground(p.x, p.y), a = k_ * 2.1f, s_ = 1 + (k_ * 7 % 5) * .06f;
  static const unsigned C[4] = {0x8d7a30, 0x9c6a2c, 0x7c7a34, 0xa5822f};
  const vec3 c = rgb(C[k_ % 4]);
  if (!nr) { m.crown({p.x, y + 2.9f * s_, p.y}, {1.8f * s_, 1.7f * s_, 1.8f * s_}, c, a); return; }
  m.st = S(0x4f4238, M_WOOD, .9f), m.cyl({p.x, y - .1f, p.y}, {p.x + .1f * sinf(a), y + 2.3f * s_, p.y + .1f * cosf(a)}, .13f, .09f, 6, false);
  m.crown({p.x, y + 3.0f * s_, p.y}, {1.7f * s_, 1.35f * s_, 1.7f * s_}, c, a), m.crown({p.x + .7f * sinf(a), y + 2.7f * s_, p.y + .7f * cosf(a)}, {1.15f, 1.0f, 1.15f}, c * 1.15f, a + .4f), m.crown({p.x - .7f * sinf(a), y + 3.1f * s_, p.y - .7f * cosf(a)}, {1.1f, .95f, 1.1f}, c * .85f, a + .9f);
  solidRound({p.x, 0, p.y}, .16f, y - .2f, y + 2.6f);
}
void luxembourg_chair(vec2 p, float turn, int kind) {  // the green iron chairs of the garden, with arms or without
  const float y = ground(p.x, p.y) + .02f;
  Turned t(*this, {p.x, y, p.y}, -turn);
  m.st = S(0x5e7450, M_METAL, .5f, 0, .2f);
  const float w = kind ? .30f : .22f, b = kind ? -.34f : -.22f;
  box({-w, .40f, -.22f}, {w, .43f, .24f});
  const vec3 A{-w, .46f, -.22f}, B{w, .46f, -.22f}, C{w, .88f, b}, D{-w, .88f, b};  // the back, seen from both sides
  m.quad(A, B, C, D), m.quad(B, A, D, C);
  for (float s_ : {-1.f, 1.f}) {
    for (float z : {-.20f, .22f}) m.cyl({s_ * w, 0, z}, {s_ * w, kind ? .64f : .42f, z}, .018f, .018f, 3, false);
    if (kind) box({s_ * w - .03f, .62f, -.26f}, {s_ * w + .03f, .65f, .26f}, 4 | 1 | 2);
  }
  solidTurned({p.x, 0, p.y}, w, .24f, -turn, y, y + .8f, SF_METAL, true);
}
void luxembourg_bed(const std::vector<vec2> &p, int seed) {  // a strip of autumn flowers along the rim of a lawn, a hand high
  static const unsigned C[5] = {0x9a5636, 0xa8803c, 0x7f4642, 0x9f8f58, 0x74505f};
  for (size_t i = 0; i + 1 < p.size(); i++) {
    const vec2 d = p[i + 1] - p[i], u = norm(d), v = vec2{-u.y, u.x} * .5f;
    const int n = nr ? std::max(1, (int)(len(d) / 3.6f)) : 1;
    for (int j = 0; j < n; j++) {
      const vec2 a = p[i] + d * ((float)j / n), b = p[i] + d * ((j + 1.f) / n);
      m.st = S(rgb(nr ? C[(seed + i * 2 + j * 3) % 5] : 0x96703e), M_LEAF, .9f, 0, 1);
      auto q = [&](vec2 w, float h) { return vec3{w.x, ground(w.x, w.y) + h, w.y}; };
      m.quad(q(a + v, .02f), q(b + v, .02f), q(b + v, .24f), q(a + v, .24f)), m.quad(q(b - v, .02f), q(a - v, .02f), q(a - v, .24f), q(b - v, .24f)), m.quad(q(a + v, .24f), q(b + v, .24f), q(b - v, .24f), q(a - v, .24f));
    }
  }
}
float luxembourg_water() const {  // the level of the pond, as the map has it
  float y = -1e9f;
  for (vec2 p : {vec2{23.9f, 150.8f}, vec2{24.1f, 179.4f}, vec2{10, 193.8f}, vec2{-9.7f, 193.8f}, vec2{-24, 179.9f}, vec2{-24.3f, 151.3f}, vec2{-9.8f, 137.2f}, vec2{9.9f, 137.2f}}) y = std::max(y, ground(p.x, p.y));
  return y + .08f;
}
void luxembourg_garden(bool east) {
  const float s_ = east ? 1.f : -1.f;
  // the edge of the terraces; where the stairs of the map lead through, it is open
  const std::vector<vec2> N1{{50.2f, 85.4f}, {50.2f, 91}, {50.2f, 97}, {50.2f, 103}, {50.2f, 109}, {50.2f, 114}}, N2{{50.6f, 85.2f}, {56.3f, 84.0f}, {61.4f, 82.4f}, {66.3f, 79.9f}, {71.4f, 76.4f}},
      A{{52.6f, 118.7f}, {56.2f, 119.6f}, {60.5f, 120.8f}, {65.4f, 123.0f}, {70.8f, 126.3f}, {75.2f, 129.6f}, {79.6f, 133.9f}, {82.9f, 137.9f}, {85.7f, 142.4f}, {87.9f, 147.4f}, {89.5f, 152.2f}, {90.7f, 157}, {91, 160.2f}},
      B{{91, 169.4f}, {90.5f, 174.1f}, {89.2f, 179.7f}, {87.6f, 183.9f}, {85.3f, 188.2f}, {82.7f, 192.2f}, {79.7f, 195.9f}, {76.3f, 199.5f}, {72.5f, 202.6f}, {68.4f, 205.2f}, {64.1f, 207.5f}, {59.7f, 209.1f}, {55.4f, 210.4f}, {50.2f, 211.3f}, {45.3f, 211.6f}},
      C{{45.3f, 211.6f}, {45.3f, 217.8f}, {45.3f, 224}, {45.3f, 230.2f}}, D{{45.3f, 239.4f}, {45.3f, 245.5f}, {45.3f, 251.6f}, {45.3f, 257.7f}, {45.3f, 263.8f}};
  auto side = [&](std::vector<vec2> p) { for (vec2 &q : p) q.x *= s_; return p; };
  for (auto *q : {&N1, &N2, &A, &B, &C, &D}) luxembourg_rail(side(*q));
  for (vec2 q : {vec2{71.9f, 76.0f}, vec2{77.6f, 70.2f}, vec2{50.2f, 114.6f}, vec2{52.0f, 118.6f}, vec2{91.1f, 160.9f}, vec2{91.1f, 168.7f}, vec2{45.3f, 230.8f}, vec2{45.3f, 238.8f}, vec2{45.3f, 264.4f}}) luxembourg_vase({q.x * s_, q.y}, 0);
  // the queens, between the trees behind the balustrade, looking at the pond
  static const vec2 Q[2][10] = {{{-52.2f, 90}, {-52.2f, 99.5f}, {-52.2f, 109}, {-62.4f, 85.4f}, {-84.2f, 134.2f}, {-90.0f, 143.2f}, {-92.9f, 152.6f}, {-93.0f, 177.6f}, {-88.9f, 187.2f}, {-82.0f, 196.9f}},
                                {{52.2f, 90}, {52.2f, 99.5f}, {52.2f, 109}, {62.4f, 85.4f}, {82.6f, 134.2f}, {88.6f, 142.6f}, {91.6f, 151.8f}, {92.0f, 177.4f}, {88.4f, 186.8f}, {81.6f, 196.2f}}};
  for (int i = 0; i < 10; i++) { const vec2 p = Q[east][i], d = vec2{0, i < 4 ? 115.f : 165.f} - p; luxembourg_queen(p, atan2f(d.x, d.y), i + east * 3); }
  const auto &foot = s.foot;  // the small trees
  for (int i = LX_TUBS; i < (int)foot.size(); i++) {
    const vec2 p = (foot[i][0] + foot[i][2]) * .5f;
    if ((p.x > 0) == east) { if (i < LX_THORNS) luxembourg_tub(p, i); else luxembourg_thorn(p, i); }
  }
  // flowers along the lawns
  luxembourg_bed(side({{1, 81}, {22.6f, 81}, {22.6f, 121.8f}, {1, 121.8f}}), 1), luxembourg_bed(side({{2, 207.8f}, {22.4f, 207.8f}, {22.4f, 262}}), 3);
  luxembourg_bed(side({{41, 138.6f}, {51, 138.4f}, {60, 142.2f}, {67, 148.6f}, {71, 157}, {71.6f, 166}, {69.4f, 175}, {63, 184.3f}, {54, 189.7f}, {41, 191.6f}, {41, 138.6f}}), 2);
  // the rim of the pond
  const float W = luxembourg_water();
  const std::vector<vec2> O = side({{0, 137.2f}, {9.85f, 137.2f}, {24.0f, 151.0f}, {24.05f, 179.6f}, {9.85f, 193.8f}, {0, 193.8f}});
  m.st = carved(0xc9bfab, .012f);
  {
    std::vector<vec2> r = O;  // left to right for somebody who stands before it: outside is away from the water
    if (east) std::reverse(r.begin(), r.end());
    if (nr) mould(r, {{.95f, -1 + W}, {.95f, W + .20f}, {1.08f, W + .24f}, {1.08f, W + .34f}, {1.0f, W + .38f}, {-.05f, W + .38f}, {-.05f, W - .3f}}, false);
    else mould(r, {{1.0f, -1 + W}, {1.0f, W + .38f}, {-.05f, W + .38f}, {-.05f, W - .3f}}, false);
  }
  for (size_t i = 0; i + 1 < O.size(); i++) {
    const vec2 d = O[i + 1] - O[i], u = norm(d), out = vec2{u.y, -u.x} * s_, c = (O[i] + O[i + 1]) * .5f + out * .5f;
    solidTurned({c.x, 0, c.y}, len(d) * .5f + .3f, .55f, atan2f(d.y, d.x), W - 1.2f, W + .38f);
  }
  // chairs in loose groups, turned to the sun and to each other
  if (nr) {
    Rng r(east ? 31 : 17);
    static const vec2 G[7] = {{27.6f, 146}, {30.5f, 158.5f}, {31.5f, 171.5f}, {27.5f, 184.5f}, {15.5f, 198.6f}, {17, 132}, {33.2f, 135}};
    for (vec2 g_ : G) {
      const int n = 2 + r.i(3);
      const float a0 = r.r(0, TAU);
      for (int i = 0; i < n; i++) {
        const float a = a0 + TAU * i / n + r.r(-.4f, .4f), R = r.r(.95f, 1.5f);
        const vec2 p{g_.x * s_ + cosf(a) * R, g_.y + sinf(a) * R}, d = vec2{0, 165} - p;
        luxembourg_chair(p, r.chance(.6f) ? atan2f(d.x, d.y) + r.r(-.5f, .5f) : atan2f(-cosf(a), -sinf(a)), r.chance(.45f));
      }
    }
    for (int i = 0; i < 4; i++) {  // the little sailing boats that children hire
      const float a = r.r(.3f, 2.8f), R = r.r(9, 19);
      Turned t(*this, {s_ * sinf(a) * R, W - .02f, 165 + cosf(a) * R}, r.r(0, TAU));
      static const unsigned C[4] = {0xb8332e, 0x2f5f9e, 0xe2c04a, 0x3f7f55};
      m.st = S(0x5b3a22, M_WOOD, .5f), box({-.32f, 0, -.08f}, {.32f, .10f, .08f}, 4), m.cyl({.03f, .1f, 0}, {.03f, .95f, 0}, .012f, .01f, 3, false);
      m.st = S(C[(i + east) % 4], M_CLOTH, .8f);
      const vec3 A_{.05f, .16f, 0}, B_{.05f, .92f, .02f}, C_{-.36f, .16f, .07f}, D_{.32f, .14f, .05f};
      sheet({A_, C_, B_}), sheet({A_, B_, C_});
      m.st = S(0xeeeae0, M_CLOTH, .8f), sheet({D_, A_, B_}), sheet({D_, B_, A_});
    }
  }
  if (!east) return;
  // the bowl in the middle with its jet
  const vec3 C0{0, W, 165};
  m.st = luxembourg_trim();
  if (nr) {
    lathe(C0, {{1.6f, -1}, {1.6f, .12f}, {1.2f, .2f}, {.7f, .35f}}, 12), lathe(C0, {{.42f, .3f}, {.34f, 1.6f}, {.5f, 1.75f}, {1.35f, 2.05f}, {1.5f, 2.25f}, {1.36f, 2.26f}, {.9f, 2.1f}, {0, 2.05f}}, 14);
    for (int i = 0; i < 3; i++) { const float a = TAU * i / 3 + .4f; figure(C0 + vec3{sinf(a) * .72f, .3f, cosf(a) * .72f}, 1.75f, a, RAISE); }
  } else lathe(C0, {{1.4f, -1}, {1.2f, .2f}, {.5f, .4f}, {.5f, 1.7f}, {1.5f, 2.2f}, {0, 2.2f}}, 7);
  m.st = trocadero_water();
  const float top = 8.2f;
  if (!nr) { m.cyl(C0 + vec3{0, 2.1f, 0}, C0 + vec3{0, top, 0}, .30f, .05f, 5, false); return; }
  m.cyl(C0 + vec3{0, 2.1f, 0}, C0 + vec3{0, top - .8f, 0}, .07f, .13f, 6, false), m.cyl(C0 + vec3{0, top - .8f, 0}, C0 + vec3{.02f, top + .2f, 0}, .15f, .02f, 6, false);
  for (int i = 0; i < 12; i++) {  // it breaks up at the top and falls back round itself
    const float a = TAU * i / 12 + (i & 1) * .2f, R = .45f + (i * 5 % 4) * .16f, h = top - (i * 7 % 5) * .32f;
    vec3 q = C0 + vec3{0, h - .5f, 0};
    for (int j = 1; j <= 5; j++) {
      const float v = j / 5.f, x = R * powf(v, .6f);
      const vec3 e = C0 + vec3{cosf(a) * x, j == 1 ? h : lerp(h, 2.25f, (v - .2f) * (v - .2f) / .64f), sinf(a) * x};
      m.cyl(q, e, .05f * (1 - v * .4f), .05f * (1 - v * .45f), 3, false), q = e;
    }
  }
}

// ---- part 5: the Medici fountain: a grotto at the end of a long basin under planes, and the fountain of Leda on its back ----
void luxembourg_medici() {
  const float G = 2.7f, W = G + .1f, X = 148.3f, Zm = 31.9f, H = 5.0f, B = G + 1.5f;  // the ground, the water, the front of the grotto and its middle
  const Finish wall = stone(0xb3a78f, .5f, .02f), trim = carved(0xbdb29b, .022f), wet = carved(0x7f7a68, .014f), marble = carved(0xe9e6de, .03f);
  {
    Turned t(*this, {X, 0, Zm}, PI / 2);  // it looks west, down the basin
    m.st = wall;
    const float y1 = B + H, wc = 2.9f, sp = B + 2.7f;
    pierced(-1.95f, 1.95f, B - 1.9f, y1, 0, 1, wc, B, sp);
    for (float s_ : {-1.f, 1.f}) {
      const float a = s_ > 0 ? 1.95f : -5.6f, b = s_ > 0 ? 5.6f : -1.95f;
      m.st = wall, m.quad({a, B - 1.9f, 0}, {b, B - 1.9f, 0}, {b, y1, 0}, {a, y1, 0});
      opening({s_ * 3.45f, B + .5f, 0}, 1.35f, 3.3f, true, S(0x4c473b, M_MONUMENT, .9f, .012f, 0), nr ? .22f : 0, .16f);
      if (nr) {
        m.st = marble, box({s_ * 3.45f - .4f, B + .3f, .02f}, {s_ * 3.45f + .4f, B + .62f, .6f}, 16), figure({s_ * 3.45f, B + .62f, .36f}, 2.1f, s_ * -.2f, STAND);
        m.st = trim, box({s_ * 3.45f - .8f, B + 3.95f, 0}, {s_ * 3.45f + .8f, B + 4.5f, .14f}, 16);
      }
    }
    if (!nr) { m.st = marble; for (float x : {-3.45f, 3.45f}) box({x - .32f, B + .6f, 0}, {x + .32f, B + 2.6f, .35f}, 4 | 16); }
    m.st = wet, reveal(0, wc, B, sp, -1.5f, 0, false, true, true);
    archPane(0, wc, B, sp, -1.5f, S(0x3a382f, M_MONUMENT, .95f, .012f, 0));
    m.st = trim;
    if (nr) invalides_ring({0, sp, 0}, wc * .5f, .4f, .2f, 10), box({-.3f, sp + 1.4f, 0}, {.3f, sp + 2.1f, .42f}, 16);
    for (float x : {-5.05f, -1.98f, 1.98f, 5.05f}) {
      m.st = trim;
      if (nr) {
        box({x - .62f, G - 1.2f, 0}, {x + .62f, B, 1.25f}, 4 | 16), box({x - .72f, B - .22f, 0}, {x + .72f, B, 1.38f}, 16);
        luxembourg_column({x, B, .68f}, .40f, H - .05f);
        m.st = wet;  // stone icicles hang down the shafts
        for (int i = 0; i < 5; i++) { const float a = PI * i / 4; for (int j = 0; j < 2; j++) m.cyl({x + cosf(a) * .43f, B + 4.1f - j * 1.6f, .68f + sinf(a) * .43f}, {x + cosf(a) * .45f, B + 3.2f - j * 1.6f - (i % 3) * .15f, .68f + sinf(a) * .45f}, .10f, .02f, 3, false); }
      } else box({x - .45f, G - 1.2f, 0}, {x + .45f, y1, 1.1f}, 4 | 16);
    }
    m.st = trim;
    const std::vector<vec2> e{{-5.75f, -3.6f}, {-5.75f, 1.15f}, {5.75f, 1.15f}, {5.75f, -3.6f}};
    if (nr) mould(e, {{0, y1}, {.02f, y1 + .5f}, {.12f, y1 + .52f}, {.12f, y1 + .85f}, {.5f, y1 + 1.1f}, {.5f, y1 + 1.25f}, {-.6f, y1 + 1.3f}}, false); else mould(e, {{0, y1}, {.1f, y1 + .9f}, {.5f, y1 + 1.25f}, {-.6f, y1 + 1.3f}}, false);
    m.quad({-5.75f, y1, -.1f}, {5.75f, y1, -.1f}, {5.75f, y1, 1.15f}, {-5.75f, y1, 1.15f});
    // the attic with the arms of the Medici, a curved gable, and two river gods leaning against it
    const float ya = y1 + 1.28f;
    m.st = wall, box({-2.3f, ya, -3.0f}, {2.3f, ya + 2.7f, .55f}, 4);
    m.st = trim, box({-2.65f, ya + 2.7f, -3.2f}, {2.65f, ya + 3.0f, .85f});
    std::vector<vec3> seg;
    const int n = nr ? 10 : 5;
    for (int i = 0; i <= n; i++) { const float a = PI * .2f + PI * .6f * i / n; seg.push_back({cosf(a) * 3.2f, ya + 3.0f + (sinf(a) - sinf(PI * .2f)) * 3.0f, .6f}); }
    sheet(seg);
    for (int i = 0; i < n; i++) m.quad(seg[i], vec3{seg[i].x, seg[i].y, -3}, vec3{seg[i + 1].x, seg[i + 1].y, -3}, seg[i + 1]), m.quad(seg[i] + vec3{0, .02f, .2f}, seg[i + 1] + vec3{0, .02f, .2f}, seg[i + 1] + vec3{0, -.28f, .2f}, seg[i] + vec3{0, -.28f, .2f});
    std::reverse(seg.begin(), seg.end());
    for (vec3 &q : seg) q.z = -3;
    sheet(seg);
    if (nr) {
      m.st = trim;
      m.ball({0, ya + 1.35f, .5f}, {.78f, 1.02f, .26f}, 12, 8);
      m.st = carved(0x9c917b, .02f);
      for (int i = 0; i < 6; i++) { const float a = TAU * i / 6 + PI / 6; m.ball({cosf(a) * .44f, ya + 1.38f + sinf(a) * .56f, .72f}, {.14f, .14f, .10f}, 7, 5); }
      m.st = trim;
      m.cyl({-.55f, ya + 2.35f, .5f}, {.55f, ya + 2.35f, .5f}, .16f, .16f, 6);
      for (float s_ : {-1.f, 1.f}) {
        figure({s_ * 3.9f, ya - .02f, .15f}, 2.3f, s_ * 1.0f, SEATED);
        lathe({s_ * 4.85f, ya, .3f}, {{.16f, 0}, {.34f, .25f}, {.30f, .6f}, {.16f, .75f}, {.24f, .85f}}, 8);
      }
    }
    // Polyphemus of bronze, bent over the rock on which the lovers rest
    m.st = S(0x4a4a3c, M_ROCK, .95f);
    if (nr) {
      Rng r(5);
      for (int i = 0; i < 11; i++) { const float x = r.r(-1.35f, 1.35f), z = r.r(-1.1f, .5f); m.ball({x, B + r.r(-.4f, .35f) - z * .25f, z}, {r.r(.45f, .75f), r.r(.4f, .7f), r.r(.4f, .65f)}, 6, 5); }
      for (int i = 0; i < 12; i++) m.ball({(i - 5.5f) * .98f, G + r.r(-.3f, .15f), 1.2f + r.r(0, .5f)}, {r.r(.5f, .75f), r.r(.35f, .6f), .5f}, 6, 4);
      m.st = S(0x587060, M_METAL, .6f, .03f, .3f);
      m.ball({0, B + 1.15f, -.85f}, {.75f, .55f, .5f}, 8, 6);
      figure({0, B + 1.0f, -.8f}, 2.7f, .25f, SEATED);
      m.st = marble;
      m.ball({-.05f, B + .42f, .35f}, {.95f, .22f, .34f}, 9, 6);  // the lovers, lying close together
      m.cyl({-.6f, B + .55f, .4f}, {-.25f, B + 1.0f, .25f}, .19f, .15f, 7), m.ball({-.18f, B + 1.2f, .22f}, {.13f, .16f, .14f}, 8, 6);
      m.cyl({.15f, B + .5f, .45f}, {-.05f, B + .9f, .5f}, .17f, .14f, 7), m.ball({-.02f, B + 1.08f, .5f}, {.12f, .15f, .13f}, 8, 6);
      m.cyl({.3f, B + .45f, .5f}, {1.05f, B + .3f, .6f}, .12f, .08f, 6), m.cyl({-.2f, B + .95f, .5f}, {.35f, B + .8f, .4f}, .06f, .05f, 5);
      m.st = trocadero_water();  // it trickles down over the steps
      for (int i = 0; i < 9; i++) { const float x = (i - 4) * .29f + (i * 7 % 3) * .05f, z = .95f + (i * 5 % 4) * .07f; m.cyl({x, B - .15f, z}, {x * 1.05f, B - .7f, z + .32f}, .018f, .022f, 3, false), m.cyl({x * 1.05f, B - .7f, z + .32f}, {x * 1.08f, W, z + .5f}, .022f, .034f, 3, false); }
    } else box({-1.3f, B - .3f, -1.2f}, {1.3f, B + .5f, .5f}, 4), m.st = S(0x36473c, M_METAL, .5f, .012f, .45f), box({-.5f, B + .5f, -1.2f}, {.5f, B + 2.6f, -.5f}, 4), m.st = marble, box({-.8f, B + .5f, 0}, {.8f, B + 1.0f, .5f}, 4);
    // sides and back
    m.st = wall;
    m.quad({5.6f, G - 1.5f, 0}, {5.6f, G - 1.5f, -3.4f}, {5.6f, y1, -3.4f}, {5.6f, y1, 0}), m.quad({-5.6f, G - 1.5f, -3.4f}, {-5.6f, G - 1.5f, 0}, {-5.6f, y1, 0}, {-5.6f, y1, -3.4f});
    m.quad({5.6f, G - 1.5f, -3.4f}, {-5.6f, G - 1.5f, -3.4f}, {-5.6f, y1 + 1.2f, -3.4f}, {5.6f, y1 + 1.2f, -3.4f}), m.quad({-5.6f, y1 + 1.24f, 1}, {5.6f, y1 + 1.24f, 1}, {5.6f, y1 + 1.24f, -3.5f}, {-5.6f, y1 + 1.24f, -3.5f});
  }
  {  // the fountain of Leda, on the back: a relief between two pilasters under a gable, over a small round basin
    Turned t(*this, {X + 3.4f, 0, Zm}, -PI / 2);
    const float g_ = ground(X + 6, Zm);
    m.st = trim;
    for (float x : {-2.7f, 2.7f}) pilaster({x, g_ - .6f, 0}, .9f, 5.2f, .35f);
    box({-3.4f, g_ + 4.6f, 0}, {3.4f, g_ + 5.3f, .55f}, 16), pediment(-3.2f, 3.2f, g_ + 5.3f, 1.3f, -.5f, .5f, .28f);
    opening({0, g_ + 1.5f, 0}, 2.6f, 2.9f, true, carved(0x9d927b, .016f), nr ? .24f : 0, .16f);
    if (nr) m.st = trim, figure({-.25f, g_ + 1.55f, .25f}, 2.1f, .3f, SEATED), m.ball({.75f, g_ + 1.95f, .3f}, {.42f, .24f, .2f}, 8, 6), m.cyl({.45f, g_ + 2.0f, .3f}, {.2f, g_ + 2.6f, .35f}, .07f, .05f, 5);
    const float y = g_ + .35f;
    std::vector<vec2> r;
    const int n = nr ? 12 : 6;
    for (int i = 0; i <= n; i++) r.push_back({-cosf(PI * i / n) * 4.6f, sinf(PI * i / n) * 6.0f});
    m.st = trim, mould(r, {{.45f, g_ - 1.2f}, {.45f, y + .12f}, {.5f, y + .16f}, {.5f, y + .3f}, {0, y + .3f}, {0, y - .3f}}, false);
    m.st = S(0x33463c, M_RIVER, .2f, 0, .1f);
    for (int i = 0; i < n; i++) sheet({{0, y, 0}, {r[i].x, y, r[i].y}, {r[i + 1].x, y, r[i + 1].y}});
    for (int i = 0; i < 6; i++) { const float a = PI * (i + .5f) / 6; const vec2 p{X + 3.4f + sinf(a) * 6.2f, Zm - cosf(a) * 4.8f}; solidTurned({p.x, 0, p.y}, 1.55f, .3f, atan2f(sinf(a) * 4.8f, cosf(a) * 6.2f), g_ - 1, y + .3f); }
  }
  solid({X, G - 2, Zm - 5.6f}, {X + 3.4f, B + H + 4, Zm + 5.6f});
  // the rim of the long basin, with vases on it
  m.st = trim;
  for (float s_ : {-1.f, 1.f}) {
    const float z = s_ < 0 ? 27.45f : 36.45f, a = z + (s_ < 0 ? -.75f : -.05f), b = z + (s_ < 0 ? .05f : .75f);
    m.st = trim, box({94.6f, G - 1, a}, {143.2f, W + .42f, b}, 4), solid({94.6f, G - 1, a}, {143.2f, W + .42f, b});
    for (int i = 0; i < 7; i++) {
      const float x = 97 + i * 7.4f, c = (a + b) * .5f;
      m.st = trim;
      if (!nr) { m.cyl({x, W, c}, {x, W + 1.6f, c}, .26f, .42f, 5, false); continue; }
      box({x - .34f, W + .42f, c - .34f}, {x + .34f, W + .75f, c + .34f}, 4), lathe({x, W + .75f, c}, {{.2f, 0}, {.10f, .12f}, {.36f, .42f}, {.38f, .62f}, {.30f, .7f}, {.46f, .84f}, {.36f, .85f}, {0, .8f}}, 9);
    }
  }
  m.st = trim, box({91.7f, G - 1, 27.2f}, {92.6f, W + .42f, 36.7f}, 4), solid({91.7f, G - 1, 27.2f}, {92.6f, W + .42f, 36.7f});
  for (float z : {27.2f, 35.9f}) m.st = trim, box({91.7f, G - 1, z}, {94.7f, W + .42f, z + .8f}, 4);
  lamp({X - 3.5f, G + 3.2f, Zm}, vec3{1, .82f, .55f} * 6, 14);
}

// ---- part 6: the Petit Luxembourg and the museum west of the palace, simple masses ----
void luxembourg_west() {
  {  // the Petit Luxembourg
    const luxembourg_Rows P{{-1.5f, 4.0f, .7f, 3.4f, 1.6f, true}, {4.0f, 9.2f, .7f, 3.1f, 1.6f, false}};
    luxembourg_fronts({{-78, -62}, {-78, -82.4f}, {-118, -82.4f}, {-118, -62}, {-78, -62}}, {204, 209, 204, 209}, -3.2f, P, 930);
    m.st = slate(), hip(-118.3f, -82.7f, -77.7f, -61.7f, 9.2f, 6.5f, 5.6f, lead());
    for (float x : {-108.f, -98.f, -88.f}) luxembourg_dormer({x, 9.2f, -82.4f}, PI, 1.9f, 2.0f, 960), luxembourg_dormer({x, 9.2f, -62}, 0, 1.9f, 2.0f, 961);
    for (float x : {-112.f, -84.f}) luxembourg_chimney({x, 11.5f, -72.2f}, .55f, 1.4f, 5.2f);
    solid({-118, -3, -82.4f}, {-78, 13, -62});
  }
  invalides_wing(-78.2f, -83.4f, -47.5f, -75.6f, 4.4f, 2.6f, 1, 22);  // the range along the street that ties it to the palace
  const float x0 = -176, x1 = -147, z0 = -64, z1 = -24, f = -3, H = 7.2f;  // the museum: one tall floor with high round-headed windows, glass on the roof
  const luxembourg_Rows R{{-1.6f, H, 1.6f, 5.2f, 2.4f, true}};
  luxembourg_fronts({{x1, z1}, {x1, z0}, {x0, z0}, {x0, z1}, {x1, z1}}, {6, 5, 6, 5}, f, R, 900);
  m.st = slate(), hip(x0 - .3f, z0 - .3f, x1 + .3f, z1 + .3f, H, 7, 3.6f, S(0x7d8a90, M_METAL, .25f, 0, .5f));
  solid({x0, f, z0}, {x1, H + 3, z1});
  // the wall and gate of the presidency's court between them
  const vec2 a{-147, -72.5f}, b{-118, -80.6f}, d = (b - a) * (1 / len(b - a));
  const float L = len(b - a), turn = atan2f(d.y, d.x);
  for (int i = 0; i < 2; i++) {
    const vec2 p = a + d * (i ? L * .5f + 2.6f : 0), c = p + d * (L * .25f - 1.3f);
    Turned t(*this, {p.x, 0, p.y}, turn);
    m.st = luxembourg_wall(), box({0, f, -.3f}, {L * .5f - 2.6f, 3.4f, .3f}, 4);
    m.st = luxembourg_trim(), box({0, 3.4f, -.42f}, {L * .5f - 2.6f, 3.75f, .42f});
    solidTurned({c.x, 0, c.y}, L * .25f - 1.3f, .35f, turn, f, 3.75f);
  }
  const vec2 g_ = a + d * (L * .5f);
  Turned t(*this, {g_.x, 0, g_.y}, turn);
  m.st = luxembourg_trim();
  for (float s_ : {-1.f, 1.f}) box({s_ * 2.9f - .6f, f, -.6f}, {s_ * 2.9f + .6f, 4.6f, .6f}, 4), box({s_ * 2.9f - .75f, 4.6f, -.75f}, {s_ * 2.9f + .75f, 5.0f, .75f});
  m.st = wood(0x2f4a3a), box({-2.4f, f, -.12f}, {2.4f, 3.6f, .12f}, 4);
  solidTurned({g_.x, 0, g_.y}, 3.5f, .5f, turn, f, 4.6f);
}

// ---- parts 7 and 8: the gates of the garden, iron with gilded spear heads ----
void luxembourg_grille(vec2 a, vec2 b, float h, bool swung = false) {  // a stretch of the fence from a to b; swung: a leaf of a gate, without the stone under it
  const vec2 d = b - a;
  const float L0 = len(d), turn = atan2f(d.y, d.x);
  const int n = std::max(1, (int)roundf(L0 / 5));
  const float L = L0 / n;
  for (int i = 0; i < n; i++) {
    const vec2 p = a + d * ((float)i / n), q = a + d * ((i + 1.f) / n), c = (p + q) * .5f;
    const float lo = std::min(ground(p.x, p.y), ground(q.x, q.y)), y = std::max(ground(p.x, p.y), ground(q.x, q.y)) + (swung ? .08f : .55f);
    Turned t(*this, {p.x, 0, p.y}, turn);
    if (!swung) m.st = stone(0xc0b5a0, .4f, .008f), box({0, lo - .5f, -.22f}, {L, y, .22f}, 4);
    const Finish black = S(0x1d2623, M_METAL, .5f, 0, .4f), bars = S(0x1d2623, M_FENCE, .5f, 0, 1);
    m.st = black;
    if (nr) box({0, y + h - .5f, -.03f}, {L, y + h - .43f, .03f}, 1 | 2), box({0, y + .12f, -.03f}, {L, y + .19f, .03f}, 1 | 2), box({-.05f, y, -.05f}, {.05f, y + h, .05f}, 4);
    m.st = bars;
    m.quadUV({0, y, 0}, {L, y, 0}, {L, y + h - .2f, 0}, {0, y + h - .2f, 0}, {0, 0, L * .75f, .84f}), m.quadUV({L, y, -.012f}, {0, y, -.012f}, {0, y + h - .2f, -.012f}, {L, y + h - .2f, -.012f}, {L * .75f, 0, 0, .84f});
    if (nr) {
      m.st = trocadero_gold();
      const int k_ = (int)(L / .33f);
      for (int j = 0; j < k_; j++) { const float x = (j + .5f) * L / k_; m.cyl({x, y + h - .25f, 0}, {x, y + h + (j % 4 ? .04f : .2f), 0}, .062f, .006f, 4, false); }
    }
    solidTurned({c.x, 0, c.y}, L * .5f, swung ? .06f : .2f, turn, lo - .5f, y + h - .3f, SF_METAL, true);
  }
}
void luxembourg_post(vec2 p, float turn, float h) {  // a pier of the gate with a vase on it
  const float y = ground(p.x, p.y);
  solidTurned({p.x, 0, p.y}, .6f, .6f, turn, y - .6f, y + h);
  Turned t(*this, {p.x, y, p.y}, turn);
  m.st = stone(0xc6baa4, .5f, .012f), box({-.6f, -.6f, -.6f}, {.6f, h, .6f}, 4);
  m.st = luxembourg_trim();
  if (nr) box({-.72f, -.6f, -.72f}, {.72f, .5f, .72f}, 4), box({-.78f, h - .1f, -.78f}, {.78f, h + .28f, .78f});
  invalides_urn({0, h + (nr ? .28f : 0), 0}, 1.7f);
}
// Four piers from a to b with an open passage in the middle and one on either side; the leaves of the middle one stand open towards the garden, which lies on the side of `in`.
void luxembourg_portal(vec2 a, vec2 b, vec2 in) {
  const vec2 d = b - a;
  const float turn = atan2f(d.y, d.x), L = len(d);
  const vec2 u = d * (1 / L);
  for (float f : {0.f, .27f, .73f, 1.f}) luxembourg_post(a + d * f, turn, f > .1f && f < .9f ? 4.6f : 3.9f);
  for (float f : {.27f, .73f}) { const vec2 p = a + d * f + u * (f < .5f ? .62f : -.62f); luxembourg_grille(p + in * .3f, p + in * 3.2f, 3.6f, true); }
}
void luxembourg_odeon() {
  const vec2 a{74.6f, -77.2f}, b{88.6f, -70.6f};
  luxembourg_grille({47.4f, -85.0f}, a - vec2{.6f, .2f}, 2.9f);  // from the corner of the palace along the street
  luxembourg_portal(a, b, norm(vec2{-(b - a).y, (b - a).x}));
  luxembourg_grille(b + vec2{.6f, .35f}, {101, -61.6f}, 2.9f);
}
void luxembourg_michel() {
  const vec2 a{204.6f, 92.6f}, b{212.0f, 106.4f}, u = norm(b - a);
  luxembourg_grille(a - u * 10.6f, a - u * .6f, 2.9f), luxembourg_portal(a, b, {-u.y, u.x}), luxembourg_grille(b + u * .6f, {216.4f, 116}, 2.9f);
}

// ---- part 9: the fountain at the far end of the gardens: four women of bronze carry the globe, eight horses leap out of the water below them ----
void luxembourg_horse(float turn, float R, float y, float lean) {  // a sea horse of bronze that rears outwards, R from the middle of the fountain
  Turned t(*this, {LX_OX + sinf(turn) * R, y, LX_OZ + cosf(turn) * R}, -turn);
  if (!nr) { m.cyl({0, 0, -.6f}, {0, 1.7f, .5f}, .5f, .22f, 4, false); return; }
  m.ball({lean * .1f, .85f, -.1f}, {.40f, .48f, .85f}, 8, 6);
  m.cyl({lean * .1f, 1.05f, .35f}, {lean * .3f, 1.95f, .85f}, .34f, .20f, 7, false), m.cyl({lean * .3f, 2.0f, .78f}, {lean * .4f, 1.65f, 1.35f}, .20f, .11f, 6);
  for (float s_ : {-1.f, 1.f}) m.cyl({s_ * .24f, .75f, .5f}, {s_ * .3f, 1.0f, 1.15f}, .13f, .09f, 5, false), m.cyl({s_ * .3f, 1.0f, 1.15f}, {s_ * .3f, .55f, 1.4f + s_ * .1f}, .09f, .06f, 5, false);
  m.cyl({0, .75f, -.7f}, {0, .2f, -1.3f}, .32f, .14f, 6, false);
  const vec3 a{0, 1.35f, .15f}, b{lean * .3f, 2.25f, .65f}, c{lean * .3f, 2.0f, .25f}, d{0, 1.2f, -.3f};  // the mane
  m.quad(a, b, c, d), m.quad(d, c, b, a);
}
void luxembourg_observatory() {
  const float W = ground(LX_OX, LX_OZ) + .08f;
  const vec3 C{LX_OX, W, LX_OZ};
  const Finish green = S(0x43604f, M_METAL, .55f, .014f, .35f);
  m.st = stone(0xb9ae99, .5f, .02f);
  if (nr) lathe(C, {{3.5f, -1}, {3.5f, .25f}, {3.3f, .4f}, {2.3f, .5f}, {2.2f, 1.7f}, {2.45f, 1.85f}, {2.45f, 2.1f}, {1.7f, 2.3f}, {1.55f, 3.2f}, {1.8f, 3.35f}, {1.8f, 3.6f}, {0, 3.62f}}, 16);
  else lathe(C, {{3.4f, -1}, {3.3f, .4f}, {2.2f, .5f}, {2.3f, 2.1f}, {1.6f, 2.3f}, {1.7f, 3.6f}, {0, 3.62f}}, 8);
  m.st = green;
  for (int i = 0; i < 8; i++) luxembourg_horse(TAU * i / 8 + (i & 1 ? -.12f : .12f), 3.6f, W - .1f, i & 1 ? -1.f : 1.f);
  for (int i = 0; i < 4; i++) {
    const float a = TAU * (i + .5f) / 4;
    if (nr) figure(C + vec3{sinf(a) * .95f, 3.6f, cosf(a) * .95f}, 2.75f, a, RAISE); else m.cyl(C + vec3{sinf(a) * .9f, 3.6f, cosf(a) * .9f}, C + vec3{sinf(a) * .8f, 6.4f, cosf(a) * .8f}, .42f, .3f, 4, false);
  }
  const vec3 G = C + vec3{0, 7.6f, 0};  // the globe with its hoops
  m.st = nr ? S(0x3c5a4e, M_METAL, .5f, .014f, .4f) : green, m.ball(G, {nr ? .95f : 1.2f, nr ? .95f : 1.2f, nr ? .95f : 1.2f}, nr ? 14 : 7, nr ? 9 : 5);
  if (nr) {
    m.st = green;
    auto hoop = [&](float r, float w, float tilt, float yaw_) {
      const mat4 keep = m.X;
      m.X = m.X * mAt(G, yaw_);
      for (int i = 0; i < 24; i++) {
        const float a = TAU * i / 24, b = TAU * (i + 1) / 24;
        auto q = [&](float u, float R, float z) { const vec3 p{cosf(u) * R, z, sinf(u) * R}; return vec3{p.x, p.y * cosf(tilt) - p.z * sinf(tilt), p.y * sinf(tilt) + p.z * cosf(tilt)}; };
        m.quad(q(a, r, w), q(b, r, w), q(b, r, -w), q(a, r, -w)), m.quad(q(b, r, w), q(a, r, w), q(a, r, -w), q(b, r, -w));
      }
      m.X = keep;
    };
    hoop(1.34f, .12f, .41f, 0), hoop(1.36f, .06f, PI / 2, .3f), hoop(1.38f, .06f, PI / 2, .3f + PI / 2);
    m.st = trocadero_water();
    for (int i = 0; i < 8; i++) {  // turtles at the rim throw thin jets inwards
      const float a = TAU * (i + .5f) / 8;
      vec3 q = C + vec3{sinf(a) * 8.3f, .3f, cosf(a) * 8.3f};
      for (int j = 1; j <= 6; j++) { const float v = j / 6.f, r = lerp(8.3f, 4.4f, v); const vec3 e = C + vec3{sinf(a) * r, .3f + 7.6f * v * (1 - v) - .3f * v, cosf(a) * r}; m.cyl(q, e, .035f, .035f, 3, false), q = e; }
    }
    m.st = bronze(0x3a4a3e);
    for (int i = 0; i < 8; i++) { const float a = TAU * (i + .5f) / 8; const vec3 p = C + vec3{sinf(a) * 8.4f, .05f, cosf(a) * 8.4f}; m.ball(p, {.42f, .24f, .42f}, 7, 5), m.ball(p - vec3{sinf(a) * .45f, -.1f, cosf(a) * .45f}, {.14f, .12f, .14f}, 6, 4); }
    lamp(C + vec3{0, 1.2f, 6.2f}, vec3{1, .82f, .55f} * 6, 16);
  }
  solidRound({LX_OX, 0, LX_OZ}, 3.6f, W - 1, W + 8);
}
void luxembourg() {
  switch (part) {
    case 0: luxembourg_north(); break;
    case 1: luxembourg_middle(); break;
    case 2: luxembourg_front(); break;
    case 3: luxembourg_garden(false); break;
    case 4: luxembourg_garden(true); break;
    case 5: luxembourg_medici(); break;
    case 6: luxembourg_west(); break;
    case 7: luxembourg_odeon(); break;
    case 8: luxembourg_michel(); break;
    default: luxembourg_observatory(); break;
  }
}
