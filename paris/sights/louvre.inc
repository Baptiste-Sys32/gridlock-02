// The Louvre as it was in 2002. The middle of the frame is the glass pyramid, z runs to the Tuileries (west), x to the Seine (south).
//   part 0 pyramid; 1 to 4 the Cour Carree (east with the colonnade, north, south, west with the clock pavilion); 5, 6 Richelieu, 14 its side to Rue de Rivoli; 7, 8 Denon, 15 the gallery
//   behind it by the water; 9, 10 the arm along Rue de Rivoli to the Pavillon de Marsan; 11, 12 the one along the quay to the Pavillon de Flore; 13 the arch of the Carrousel.
// A front is put together from rows (storeys) of openings with an order of pilasters or columns between them, see louvre_Row.
enum { LV_RECT = 1, LV_ROUND, LV_ARCADE };                 // hole: a window, one with a round head, an arch with a window deep in it. 0: only the order of this row
enum { LV_FRAME = 1, LV_HOOD, LV_POINTED, LV_CURVED, LV_BOTH };  // what crowns a window
enum { LV_PILASTER = 1, LV_PAIR, LV_COLUMN, LV_COLUMNS, LV_MAIDS };  // what stands between two windows
struct louvre_Row {
  float y0, y1, w, sill, head;
  int hole, cap, order;
  float band;  // the entablature at its top, 0: none
};
typedef std::vector<louvre_Row> louvre_Rows;
static const louvre_Rows &louvre_rows(int kind) {
  static const louvre_Rows T[] = {
    // 0: the wings on the Cour Napoleon, above their portico
    {{7.4f, 15.6f, 2.3f, 9.2f, 13.5f, LV_ROUND, LV_HOOD, LV_PILASTER, .9f}, {15.6f, 20.6f, 1.9f, 16.7f, 19.2f, LV_RECT, LV_FRAME, LV_PILASTER, 1.3f}},
    // 1: that portico
    {{0, 7.6f, 3.3f, .9f, 6.2f, LV_ARCADE, 0, LV_PILASTER, .9f}},
    // 2: the Cour Carree inside
    {{0, 8.2f, 2.7f, 1.2f, 6.5f, LV_ARCADE, 0, LV_PILASTER, 1.0f}, {8.2f, 16.4f, 1.9f, 9.9f, 13.6f, LV_RECT, LV_BOTH, LV_PILASTER, 1.0f}, {16.4f, 24.0f, 1.8f, 17.8f, 21.6f, LV_ROUND, LV_HOOD, LV_PILASTER, 1.4f}},
    // 3: the same in the west, by Lescot, with a low storey under a slate roof
    {{0, 8.2f, 2.7f, 1.2f, 6.5f, LV_ARCADE, 0, LV_PILASTER, 1.0f}, {8.2f, 16.4f, 1.9f, 9.9f, 13.6f, LV_RECT, LV_BOTH, LV_PILASTER, 1.0f}, {16.4f, 20.6f, 1.8f, 17.3f, 19.3f, LV_RECT, LV_FRAME, LV_PILASTER, 1.1f}},
    // 4: the Cour Carree outside: a plain foot, one great order over two rows of windows
    {{0, 8.6f, 1.7f, 2.2f, 6.0f, LV_ROUND, LV_FRAME, 0, .7f}, {8.6f, 16.4f, 1.9f, 10.0f, 14.0f, LV_RECT, LV_BOTH, 0, 0}, {16.4f, 24.0f, 1.7f, 17.4f, 20.2f, LV_RECT, LV_FRAME, 0, 1.7f}, {8.6f, 22.3f, 0, 0, 0, 0, 0, LV_PILASTER, 0}},
    // 5: Rue de Rivoli
    {{0, 7.6f, 2.7f, 1.2f, 6.1f, LV_ARCADE, 0, LV_PILASTER, .8f}, {7.6f, 15.6f, 2.0f, 9.2f, 13.1f, LV_RECT, LV_BOTH, LV_PILASTER, .9f}, {15.6f, 20.6f, 1.8f, 16.5f, 19.0f, LV_RECT, LV_FRAME, LV_PILASTER, 1.3f}},
    // 6: the long gallery by the water and its twin on Rue de Rivoli
    {{0, 5.0f, 1.6f, 1.5f, 3.7f, LV_RECT, LV_HOOD, LV_PILASTER, .5f}, {5.0f, 7.9f, 1.6f, 5.6f, 6.9f, LV_RECT, LV_FRAME, 0, .7f}, {7.9f, 14.8f, 2.1f, 9.1f, 13.0f, LV_RECT, LV_HOOD, LV_PAIR, 1.2f}},
    // 7: the wide wings towards Marsan and Flore
    {{0, 6.6f, 2.4f, 1.2f, 5.4f, LV_ARCADE, 0, LV_PILASTER, .8f}, {6.6f, 13.4f, 2.0f, 7.9f, 11.6f, LV_RECT, LV_BOTH, LV_PILASTER, .8f}, {13.4f, 18.6f, 1.7f, 14.5f, 17.0f, LV_RECT, LV_FRAME, LV_PILASTER, 1.2f}},
    // 8: the pavilions Richelieu and Denon
    {{0, 8.2f, 4.6f, -3, 6.8f, LV_ARCADE, 0, LV_COLUMNS, 1.0f}, {8.2f, 16.6f, 2.8f, 9.9f, 14.6f, LV_ROUND, LV_HOOD, LV_COLUMNS, 1.0f}, {16.6f, 24.2f, 2.6f, 18.0f, 21.8f, LV_ROUND, LV_CURVED, LV_COLUMNS, 1.5f}},
    // 9: the smaller ones at the corners of that court
    {{0, 7.6f, 3.3f, .9f, 6.2f, LV_ARCADE, 0, LV_COLUMNS, .9f}, {7.6f, 15.6f, 2.4f, 9.2f, 13.6f, LV_ROUND, LV_HOOD, LV_COLUMNS, .9f}, {15.6f, 22.4f, 2.1f, 16.9f, 20.0f, LV_RECT, LV_POINTED, LV_COLUMNS, 1.4f}},
    // 10: the clock pavilion
    {{0, 8.2f, 3.8f, -3, 6.5f, LV_ARCADE, 0, LV_COLUMNS, 1.0f}, {8.2f, 16.4f, 2.4f, 9.9f, 13.9f, LV_ROUND, LV_BOTH, LV_COLUMNS, 1.0f}, {16.4f, 22.4f, 2.0f, 17.6f, 20.4f, LV_RECT, LV_FRAME, LV_COLUMNS, 1.1f}, {22.4f, 28.8f, 1.9f, 23.6f, 26.6f, LV_RECT, LV_FRAME, LV_MAIDS, 1.4f}},
    // 11: Marsan and Flore
    {{0, 6.6f, 2.4f, 1.2f, 5.4f, LV_ARCADE, 0, LV_PAIR, .8f}, {6.6f, 13.4f, 2.2f, 7.9f, 11.8f, LV_ROUND, LV_BOTH, LV_COLUMNS, .8f}, {13.4f, 19.8f, 2.0f, 14.6f, 17.8f, LV_RECT, LV_HOOD, LV_PAIR, .9f}, {19.8f, 26.0f, 1.9f, 20.8f, 23.8f, LV_ROUND, LV_FRAME, LV_PILASTER, 1.5f}},
    // 12: the gates of the Cour Carree
    {{0, 8.2f, 3.6f, -3, 6.2f, LV_ARCADE, 0, LV_COLUMNS, 1.0f}, {8.2f, 16.4f, 2.0f, 9.9f, 13.6f, LV_ROUND, LV_HOOD, LV_COLUMNS, 1.0f}, {16.4f, 24.0f, 1.9f, 17.8f, 21.6f, LV_ROUND, LV_HOOD, LV_COLUMNS, 1.4f}},
    // 13: the great gates to the quay and to Rue de Rivoli
    {{0, 10.2f, 5.2f, -3, 7.9f, LV_ARCADE, 0, LV_COLUMN, .9f}, {10.2f, 16.6f, 2.6f, 11.4f, 14.4f, LV_ROUND, LV_FRAME, LV_PILASTER, 1.4f}},
    // 14: the pavilions beside them
    {{0, 7.9f, 1.9f, 1.4f, 5.6f, LV_ROUND, LV_FRAME, LV_PAIR, .9f}, {7.9f, 14.8f, 2.1f, 9.2f, 13.0f, LV_RECT, LV_CURVED, LV_PAIR, 1.0f}, {14.8f, 20.4f, 1.9f, 15.9f, 18.6f, LV_RECT, LV_FRAME, LV_PAIR, 1.3f}}};
  return T[kind];
}
static Finish louvre_wall() { return stone(0xc3b9a5, .52f, .019f); }
static Finish louvre_trim() { return carved(0xdbd3c2, .021f); }
static Finish louvre_shade() { return carved(0xb3a892, .019f); }
static float louvre_e(bool nr_) { return nr_ ? .04f : .16f; }

// A window as the houses have them, glass, bars, curtains and lights, cut out to the shape given; middle of its sill at (c, y) on a wall at depth z. id: which one, so that they differ.
void louvre_pane(float c, float y, float w, float h, float z, bool round_, int id) {
  const Finish keep = m.st;
  m.st = CityKit::front(rgb(0xb9ad98), HS_BRICK, 0, 15);  // of that pattern only the window itself falls on the shape
  const float u = 64 * 5 + (id % 24 + .5f) * 64 / 24, v = 2.9f * (1 + id / 24 % 12) + .74f;
  const uint32_t i0 = (uint32_t)m.out->v.size();
  int n = 0;
  auto put = [&](float x, float q) { m.vert({c + x, y + q, z}, {0, 0, 1}, {u + x * 1.31f / w, v + q * 1.67f / h}), n++; };
  put(-w * .5f, 0), put(w * .5f, 0);
  if (round_) {
    const int seg = nr ? (z < 0 ? 10 : 7) : 3;
    for (int j = 0; j <= seg; j++) put(cosf(PI * j / seg) * w * .5f, h - w * .5f + sinf(PI * j / seg) * w * .5f);
  } else put(w * .5f, h), put(-w * .5f, h);
  for (int j = 1; j + 1 < n; j++) m.tri(i0, i0 + j, i0 + j + 1);
  m.st = keep;
}
// A raised band round the head of an arch: r its inner radius, t how wide, out how far it stands off.
void louvre_ring(vec3 c, float r, float t, float out, int seg, float a0 = 0, float a1 = PI) {
  for (int i = 0; i < seg; i++) {
    const float a = a0 + (a1 - a0) * i / seg, b = a0 + (a1 - a0) * (i + 1) / seg, R = r + t;
    auto p = [&](float q, float s_, float z) { return c + vec3{cosf(q) * s_, sinf(q) * s_, z}; };
    m.quad(p(a, r, out), p(a, R, out), p(b, R, out), p(b, r, out)), m.quad(p(a, R, 0), p(b, R, 0), p(b, R, out), p(a, R, out));
  }
}
// The cap of a window: kind LV_HOOD, LV_POINTED or LV_CURVED; c its middle, y its foot, w its width.
void louvre_cap(float c, float y, float w, int kind, float out = .42f) {
  box({c - w * .5f, y, 0}, {c + w * .5f, y + .30f, out}, 16);
  if (kind == LV_HOOD) return;
  const float h = w * (kind == LV_POINTED ? .27f : .24f), Y = y + .30f;
  std::vector<vec3> p{{c - w * .5f, Y, out * .45f}, {c + w * .5f, Y, out * .45f}};
  const int seg = kind == LV_POINTED ? 2 : 5;
  std::vector<vec2> top;
  for (int j = 0; j <= seg; j++) {
    const float t = 1 - 2.f * j / seg;
    top.push_back({c + t * w * .5f, Y + h * (kind == LV_POINTED ? 1 - fabsf(t) : (1 - t * t))});
  }
  for (int j = 1; j < seg; j++) p.push_back({top[j].x, top[j].y, out * .45f});
  sheet(p);
  for (int j = 0; j < seg; j++) {  // the moulding along its upper edge
    const vec2 a = top[j], b = top[j + 1], u{0, .22f};
    m.quad({b.x, b.y, out}, {a.x, a.y, out}, {a.x, a.y + u.y, out}, {b.x, b.y + u.y, out}), m.quad({b.x, b.y + u.y, out}, {a.x, a.y + u.y, out}, {a.x, a.y + u.y, 0}, {b.x, b.y + u.y, 0});
  }
}
// A column with its foot and its leafy head, in few triangles; there are hundreds.
void louvre_column(vec3 p, float r, float h, bool free_ = false) {  // free_: seen from all sides, else it stands before a wall behind it (-z)
  if (!nr) { box({p.x - r, p.y, p.z - r}, {p.x + r, p.y + h, p.z + r}, 4 | 8 | 16); return; }
  lathe(p, {{r * 1.34f, 0}, {r * 1.30f, r * .5f}, {r, r * .75f}, {r * .86f, h - r * 2.6f}, {r * 1.08f, h - r * 2.45f}, {r * 1.36f, h - r * .4f}}, free_ ? 9 : 6, free_ ? 0 : -.35f, free_ ? TAU : PI + .35f);
  box({p.x - r * 1.42f, p.y + h - r * .45f, p.z - r * 1.42f}, {p.x + r * 1.42f, p.y + h, p.z + r * 1.42f}, free_ ? 8 : 8 | 16);
}
// The stone rail of a roof or a terrace: lighter than balustrade(), there are three kilometres of it.
void louvre_rail(vec2 a, vec2 b, float y, float h = 1.25f) {
  const vec2 d = b - a;
  const float L = len(d);
  if (L < .3f) return;
  Turned t(*this, {a.x, y, a.y}, atan2f(d.y, d.x));
  m.st = louvre_trim();
  if (!nr) { box({0, 0, -.15f}, {L, h, .15f}, 4); return; }
  box({0, 0, -.16f}, {L, h * .15f, .16f}, 4), box({0, h * .84f, -.18f}, {L, h, .18f});
  const int n = std::max(1, (int)(L / .72f)), q = std::max(1, (int)roundf(L / 5));
  for (int i = 0; i < n; i++) m.cyl({(i + .5f) * L / n, h * .15f, 0}, {(i + .5f) * L / n, h * .84f, 0}, .15f, .10f, 4, false);
  for (int i = 0; i <= q; i++) { const float x = clampf(i * L / q, .24f, L - .24f); box({x - .24f, 0, -.22f}, {x + .24f, h * 1.05f, .22f}, 4); }
}
// One of the many stone men: a robe, a head, two arms. h: his height.
void louvre_man(vec3 p, float h, float turn, int k_ = 0) {
  const mat4 keep = m.X;
  m.X = m.X * mAt(p, -turn) * mStretch({h, h, h});
  if (!nr) m.cyl({0, 0, 0}, {0, .97f, 0}, .16f, .07f, 4, false);
  else {
    lathe({0, 0, 0}, {{.16f, -.10f}, {.115f, .22f}, {.107f, .46f}, {.137f, .74f}, {.045f, .86f}}, 6);
    m.ball({0, .925f, .01f}, {.055f, .072f, .062f}, 5, 4);
    const float s_ = k_ & 1 ? -1.f : 1.f;
    m.cyl({s_ * .13f, .77f, 0}, {s_ * .18f, .58f, .04f}, .04f, .033f, 3, false), m.cyl({s_ * .18f, .58f, .04f}, {s_ * .02f, k_ % 3 == 1 ? .70f : .56f, .15f}, .033f, .025f, 3, false);
    if (k_ % 3 == 2) m.cyl({-s_ * .13f, .77f, 0}, {-s_ * .22f, .90f, .06f}, .04f, .03f, 3, false), m.cyl({-s_ * .22f, .90f, .06f}, {-s_ * .19f, 1.06f, .09f}, .03f, .022f, 3, false);
    else m.cyl({-s_ * .13f, .77f, 0}, {-s_ * .17f, .46f, .05f}, .04f, .025f, 3, false);
  }
  m.X = keep;
}
// A front from a to b (x, z), left to right as seen from outside. B: the height its rows are counted from. open: this bay of an arcade is a way through, -2: all of them.
void louvre_face(vec2 a, vec2 b, const louvre_Rows &R, float B, float bay, int id, int open = -1, float foot = -3.2f) {
  const vec2 d = b - a;
  const float L = len(d);
  if (L < .4f || R.empty()) return;
  Turned t(*this, {a.x, B, a.y}, atan2f(d.y, d.x));
  const int n = std::max(1, (int)roundf(L / bay));
  const float P = L / n, e = louvre_e(nr);
  const Finish wall = louvre_wall(), trim = louvre_trim();
  float y = R[0].y0 > 0 ? R[0].y0 : foot, top = y;
  auto up = [&](float to) {
    if (to > y + .01f) m.st = wall, m.quad({0, y, 0}, {L, y, 0}, {L, to, 0}, {0, to, 0});
    y = std::max(y, to);
  };
  for (auto &r : R) {
    if (r.hole) top = std::max(top, r.y1);
    const bool way = open != -1 && r.hole == LV_ARCADE;
    const float spring = r.head - r.w * .5f, deep = .85f;
    if (r.hole == LV_ARCADE && (nr || way)) {
      if (r.y0 > 0) up(r.y0);
      m.st = wall;
      pierced(0, L, y, r.y1, 0, n, r.w, r.sill, spring);
      for (int i = 0; i < n; i++) {
        const float c = (i + .5f) * P;
        if (open == -2 || open == i) continue;
        m.st = wall, reveal(c, r.w, r.sill, spring, -deep, 0, false, true, r.sill > y);
        louvre_pane(c, r.sill, r.w, r.head - r.sill, -deep, true, id + i * 5);
      }
      y = r.y1;
    } else if (r.hole)
      for (int i = 0; i < n; i++) louvre_pane((i + .5f) * P, r.sill, r.w, r.head - r.sill, e, r.hole == LV_ARCADE || (nr && r.hole == LV_ROUND), id + i * 5 + (int)r.y0 * 3);
    if (nr && r.hole) {
      m.st = trim;
      for (int i = 0; i < n; i++) {
        const float c = (i + .5f) * P, w = r.w * .5f;
        if (r.hole != LV_RECT) {
          louvre_ring({c, spring, 0}, w, .34f, .13f, 7);
          box({c - .24f, r.head - .05f, 0}, {c + .24f, r.head + .62f, .26f}, 16);
          if (r.hole == LV_ARCADE) for (float s_ : {-1.f, 1.f}) box({c + s_ * (w + .36f) - .36f, spring - .34f, 0}, {c + s_ * (w + .36f) + .36f, spring, .16f}, 16);
        }
        if (r.hole == LV_ARCADE) continue;
        const float h = r.hole == LV_RECT ? r.head : spring;
        for (float s_ : {-1.f, 1.f}) box({c + s_ * (w + .16f) - .16f, r.sill, 0}, {c + s_ * (w + .16f) + .16f, h, .13f}, 16 | 4 | 8);
        if (r.hole == LV_RECT) box({c - w - .32f, h, 0}, {c + w + .32f, h + .34f, .13f}, r.cap > LV_FRAME ? 16 | 8 : 16);
        box({c - w - .5f, r.sill - .28f, 0}, {c + w + .5f, r.sill, .30f}, 16 | 4);
        if (r.sill - r.y0 > 1.15f && r.y0 > 1) box({c - w - .3f, r.y0 + .1f, 0}, {c + w + .3f, r.sill - .28f, .14f}, 16 | 4 | 8);
        const float cy = r.head + (r.hole == LV_RECT ? .34f : .62f);
        if (r.cap > LV_FRAME) louvre_cap(c, cy, r.w + 1.5f, r.cap == LV_BOTH ? (i & 1 ? LV_CURVED : LV_POINTED) : r.cap);
      }
    }
    if (r.order) {
      m.st = trim;
      const float y0 = r.y0, h = r.y1 - r.band - y0;
      for (int i = 0; i <= n; i++) {
        const bool two = r.order == LV_PAIR || r.order >= LV_COLUMNS, col = r.order >= LV_COLUMN;
        const float w = r.order == LV_PAIR ? .62f : .8f, rad = std::min(.46f, P * .055f), off = two ? (col ? rad * 1.75f : .62f) : 0, half = off + (col ? rad * 1.4f : w * .62f);
        const float c = clampf(i * P, half, L - half);
        if (nr && col && y0 < .1f) { const vec2 u = d * (1 / L), q = a + u * c + vec2{-u.y, u.x} * (rad * 1.45f); solidTurned({q.x, 0, q.y}, half, rad * 1.45f, atan2f(u.y, u.x), B - 3, B + r.y1); }
        if (!nr) {  // from afar one flat strip for one or two pilasters, one post for a pair of columns
          const float q = two ? off + (col ? rad : .31f) : w * .5f, y_ = y0 < .1f ? (r.sill < 0 ? foot : 0) : y0;
          if (col) box({c - q, y_, 0}, {c + q, y0 + h, rad * 2}, 4 | 8 | 16);
          else m.quad({c - q, y_, .2f}, {c + q, y_, .2f}, {c + q, y0 + h, .2f}, {c - q, y0 + h, .2f});
          continue;
        }
        for (int k_ = 0; k_ < (two ? 2 : 1); k_++) {
          const float x = c + (k_ ? off : -off);
          if (r.order == LV_MAIDS) { louvre_man({x, y0 + .2f, rad * 1.2f}, h - .1f, 0, i + k_); continue; }
          if (col) {
            const float f = y0 < .1f ? 1.5f : .7f;  // on a pedestal
            box({x - rad * 1.45f, y0 < .1f ? foot : y0, 0}, {x + rad * 1.45f, y0 + f, rad * 2.9f}, 16 | 4), louvre_column({x, y0 + f, rad * 1.4f}, rad, h - f);
          } else {
            const float f = y0 < .1f ? .95f : y0 + .4f, H = y0 + h;
            box({x - w * .62f, y0 < .1f ? foot : y0, 0}, {x + w * .62f, f, .34f}, 16 | 4);
            box({x - w * .5f, f, 0}, {x + w * .5f, H - .7f, .22f}, 16 | 4 | 8), box({x - w * .64f, H - .7f, 0}, {x + w * .64f, H, .36f}, 16 | 8);
          }
        }
      }
    }
  }
  up(top);
}
// The cornices of all rows round a body; p as for mould().
void louvre_bands(const std::vector<vec2> &p, const louvre_Rows &R, float B, float out, bool ring) {
  m.st = louvre_trim();
  float top = 0;
  for (auto &r : R) top = std::max(top, r.y1);
  for (auto &r : R)
    if (r.band > 0) {
      const bool last = r.y1 > top - .1f;
      const float o = last ? out * 1.45f : out;
      if (!nr) { mould(p, {{0, B + r.y1 - r.band}, {o, B + r.y1 - r.band * .45f}, {o, B + r.y1}}, ring); if (last) mould(p, {{o, B + r.y1}, {0, B + r.y1 + .02f}}, ring); continue; }
      cornice(p, B + r.y1, o, r.band, ring);
      if (!last) continue;
      const int n = (int)p.size();  // small blocks under the uppermost
      for (int i = 0; i < (ring ? n : n - 1); i++) {
        const vec2 a = p[i], b = p[(i + 1) % n], d = b - a;
        const float L = len(d);
        if (L < 2) continue;
        Turned t(*this, {a.x, B + r.y1 - r.band * .62f, a.y}, atan2f(d.y, d.x));
        const int k_ = (int)(L / 1.7f);
        for (int j = 0; j < k_; j++) { const float x = (j + .5f) * L / k_; box({x - .19f, -.02f, o * .2f}, {x + .19f, r.band * .22f, o * .78f}, 16 | 8 | 4); }
      }
    }
}
static std::vector<vec2> louvre_inset(const std::vector<vec2> &p, float in, bool ring) {  // the same line, `in` metres further inside
  const int n = (int)p.size();
  std::vector<vec2> q;
  for (int i = 0; i < n; i++) {
    const vec2 a = ring || i > 0 ? norm(p[i] - p[(i + n - 1) % n]) : norm(p[i + 1] - p[i]), b = ring || i + 1 < n ? norm(p[(i + 1) % n] - p[i]) : a;
    const vec2 na{-a.y, a.x}, nb{-b.y, b.x}, s_ = na + nb;
    q.push_back(p[i] - s_ * (in / std::max(.35f, dot(s_, na))));
  }
  return q;
}
// A slate roof with a steep foot over a body with the outline p, zinc along its edge and on top.
void louvre_roof(const std::vector<vec2> &p, bool ring, float y, float run, float rise) {
  m.st = slate();
  mould(p, {{0, y}, {-run * .42f, y + rise * .55f}, {-run, y + rise}}, ring);
  m.st = zinc();
  mould(p, {{-run + .35f, y + rise - .35f}, {-run + .35f, y + rise + .25f}, {-run - .3f, y + rise + .3f}}, ring);
  if (p.size() > 2) prism(louvre_inset(p, run + .2f, ring), 0, y + rise + .1f, true, false);
}
// Stone dormers on the foot of such a roof, one over every `step`th window of the front from a to b.
void louvre_dormers(vec2 a, vec2 b, float y, float bay, float run, int step, int id, bool grand = false) {
  const vec2 d = b - a;
  const float L = len(d);
  Turned t(*this, {a.x, y, a.y}, atan2f(d.y, d.x));
  const int n = std::max(1, (int)roundf(L / bay));
  const float z = -run * .10f, w = grand ? 1.5f : 1.2f, h = grand ? 3.7f : 3.0f;
  if (!nr && !grand) step = 2;
  for (int i = step / 2; i < n; i += step) {
    const float c = (i + .5f) * L / n;
    m.st = louvre_trim();
    box({c - w, -.1f, z - run * .62f}, {c + w, h, z}, 16 | 4);
    { Turned q(*this, {0, 0, z}); louvre_pane(c, .55f, w * 1.05f, h - 1.0f, louvre_e(nr), true, id + i * 3); }
    if (!nr) continue;
    m.st = louvre_trim();
    Turned q(*this, {0, 0, z});
    louvre_ring({c, h - .45f - w * .525f, 0}, w * .525f, .2f, .12f, 6), louvre_cap(c, h - .02f, w * 2 + .5f, i & 1 ? LV_CURVED : LV_POINTED, .36f);
    for (float s_ : {-1.f, 1.f}) box({c + s_ * (w - .17f) - .17f, 0, 0}, {c + s_ * (w - .17f) + .17f, h, .15f}, 16 | 4 | 8);
  }
}
void louvre_stack(float x, float z, float y0, float y1, float w, float d) {  // a chimney
  m.st = louvre_wall();
  box({x - w, y0, z - d}, {x + w, y1, z + d}, nr ? 4 | 8 : 4);
  if (!nr) return;
  m.st = louvre_trim();
  box({x - w - .2f, y1 - .5f, z - d - .2f}, {x + w + .2f, y1, z + d + .2f});
  box({x - w - .12f, y0 + (y1 - y0) * .45f, z - d - .12f}, {x + w + .12f, y0 + (y1 - y0) * .45f + .3f, z + d + .12f});
  m.st = tiles();
  const int n = std::max(1, (int)(w * 2 / .6f));
  for (int i = 0; i < n; i++) m.cyl({x - w + (i + .5f) * 2 * w / n, y1, z}, {x - w + (i + .5f) * 2 * w / n, y1 + .7f, z}, .17f, .13f, 5, false);
}
// The inside of a way through a building, from the front at a to the one at b. skew: how much the front at b is out of the square, as a slope.
void louvre_way(vec2 a, vec2 b, float w, float head, float skew = 0, float foot = -3.2f) {
  const vec2 n = norm(a - b);
  const float L = len(a - b), sp = head - w * .5f;
  Turned t(*this, {a.x, 0, a.y}, atan2f(-n.x, n.y));
  m.st = louvre_shade();
  const float l = -w * .5f, r = w * .5f;
  auto E = [&](float x) { return -L + x * skew; };
  m.quad({l, foot, 0}, {l, foot, E(l)}, {l, sp, E(l)}, {l, sp, 0}), m.quad({r, foot, E(r)}, {r, foot, 0}, {r, sp, 0}, {r, sp, E(r)});
  for (int j = 0; j < fine(); j++) {
    const vec2 u = arch((float)j / fine(), w, false), v = arch((j + 1.f) / fine(), w, false);
    m.quad({u.x, sp + u.y, E(u.x)}, {v.x, sp + v.y, E(v.x)}, {v.x, sp + v.y, 0}, {u.x, sp + u.y, 0});
  }
  if (!nr) return;
  m.st = louvre_trim();
  const int k_ = std::max(2, (int)(L / 5.5f));
  for (int i = 0; i <= k_; i++) {
    const float z = -.5f - (L - 1) * i / k_;
    for (float s_ : {-1.f, 1.f}) box({s_ * w * .5f - (s_ > 0 ? .14f : 0), foot, z - .4f}, {s_ * w * .5f + (s_ > 0 ? 0 : .14f), sp, z + .4f}, (s_ > 0 ? 2 : 1) | 4 | 8);
    for (int j = 0; j < 8; j++) {
      const vec2 u = arch(j / 8.f, w - .28f, false), v = arch((j + 1) / 8.f, w - .28f, false);
      m.quad({u.x, sp + u.y, z - .4f}, {v.x, sp + v.y, z - .4f}, {v.x, sp + v.y, z + .4f}, {u.x, sp + u.y, z + .4f});
    }
  }
}
// A long wing: the front from a to b with the rows R, the one at its back with the rows Q, D metres behind. cut: what is not to be seen at the left and right end of the front, and of the back (left and right as seen from there).
// roof 0: flat behind a balustrade, 1: a slate ridge, 2: a steep foot and a flat top, with dormers, 3: only the dormers of such a one.
void louvre_wing(vec2 a, vec2 b, float D, const louvre_Rows &R, const louvre_Rows &Q, float B, float bay, float bayQ, int roof, float rise, int id, vec4 cut = {0, 0, 0, 0}) {
  const vec2 u = norm(b - a), n{-u.y, u.x}, c = b - n * D, d = a - n * D;
  const vec2 f0 = a + u * cut.x, f1 = b - u * cut.y, g0 = c - u * cut.z, g1 = d + u * cut.w;
  float H = 0;
  for (auto &r : R) H = std::max(H, r.y1);
  louvre_face(f0, f1, R, B, bay, id), louvre_face(g0, g1, Q, B, bayQ, id + 40);
  louvre_bands({f0, f1}, R, B, .5f, false), louvre_bands({g0, g1}, Q, B, .5f, false);
  const float y = B + H;
  if (roof == 1 || roof == 2) {  // the two ends of the roof
    const float run = roof == 1 ? D * .5f : std::min(3.6f, D * .4f), q = roof == 1 ? 0 : .42f;
    m.st = louvre_wall();
    for (int e = 0; e < 2; e++) {
      const vec2 o = e ? b : a;
      auto at_ = [&](float in, float h) { const vec2 v = o - n * in; return vec3{v.x, y + h, v.y}; };
      std::vector<vec3> p{at_(D, 0), at_(0, 0)};
      if (roof == 2) p.push_back(at_(run * q, rise * .55f));
      p.push_back(at_(run, rise));
      if (roof == 2) p.push_back(at_(D - run, rise)), p.push_back(at_(D - run * q, rise * .55f));
      if (e) std::reverse(p.begin(), p.end());
      sheet(p);
    }
  }
  if (roof == 0) {
    m.st = zinc();
    m.quad({a.x, y, a.y}, {b.x, y, b.y}, {c.x, y, c.y}, {d.x, y, d.y});
    const vec2 o = n * .1f;
    louvre_rail(f0 + o, f1 + o, y), louvre_rail(g0 - o, g1 - o, y);
  } else if (roof == 1) {
    m.st = slate();
    mould({a, b}, {{0, y}, {-D * .5f, y + rise}}, false), mould({c, d}, {{0, y}, {-D * .5f, y + rise}}, false);
    const vec2 p = a - n * (D * .5f), q = b - n * (D * .5f);
    m.st = zinc();
    m.cyl({p.x, y + rise, p.y}, {q.x, y + rise, q.y}, .3f, .3f, nr ? 6 : 4, false);
  } else {
    const float run = std::min(3.6f, D * .4f);
    if (roof == 2) {
      louvre_roof({a, b}, false, y, run, rise), louvre_roof({c, d}, false, y, run, rise);
      m.st = zinc();
      const vec2 p[4] = {a - n * run, b - n * run, c + n * run, d + n * run};
      m.quad({p[0].x, y + rise + .1f, p[0].y}, {p[1].x, y + rise + .1f, p[1].y}, {p[2].x, y + rise + .1f, p[2].y}, {p[3].x, y + rise + .1f, p[3].y});
    }
    louvre_dormers(f0, f1, y, bay, run, 2, id + 70); if (Q.size()) louvre_dormers(g0, g1, y, bayQ, run, 2, id + 90);
  }
}
// A pavilion: a taller block, w wide and d deep round c, its front turned by `turn`. side: which faces have windows, 1 front, 2 right, 4 back, 8 left; the others are bare.
// gate: which of these faces have a way through their middle arch; the inside of it is louvre_way(). bays: across the front.
// roof 0: flat with a pediment on each face with windows of the front and back, 1: a square dome, 2: a steep cut-off pyramid with chimneys.
void louvre_pavilion(vec2 c, float turn, float w, float d, float B, const louvre_Rows &R, int bays, int side, int gate, int roof, float rise, int id) {
  const vec2 X_{cosf(turn), sinf(turn)}, Z_{-sinf(turn), cosf(turn)};
  auto P = [&](float x, float z) { return c + X_ * x + Z_ * z; };
  const std::vector<vec2> q{P(-w * .5f, d * .5f), P(w * .5f, d * .5f), P(w * .5f, -d * .5f), P(-w * .5f, -d * .5f)};
  float H = 0;
  for (auto &r : R) H = std::max(H, r.y1);
  const float y = B + H, bay = w / bays;
  for (int e = 0; e < 4; e++) {
    const vec2 a = q[e], b = q[(e + 1) % 4];
    if (side >> e & 1) louvre_face(a, b, R, B, bay, id + e * 17, gate >> e & 1 ? bays / 2 : -1);
    else m.st = louvre_wall(), m.quad({a.x, -3, a.y}, {b.x, -3, b.y}, {b.x, y, b.y}, {a.x, y, a.y});
  }
  louvre_bands(q, R, B, 1.15f, true);
  Turned t(*this, {c.x, y, c.y}, turn);
  const float hx = w * .5f, hz = d * .5f, S_ = std::min(hx, hz);
  if (roof == 0) {
    m.st = zinc();
    m.quad({-hx, 0, hz}, {hx, 0, hz}, {hx, 0, -hz}, {-hx, 0, -hz});
    for (int e = 0; e < 4; e += 2) {
      if (!(side >> e & 1)) continue;
      Turned p(*this, {0, 0, 0}, e ? PI : 0);
      m.st = louvre_trim();
      pediment(-hx - .6f, hx + .6f, 0, rise, hz - 4, hz + 1.2f, .5f);
      m.st = louvre_shade();
      const float g_ = nr ? 1 : 0;
      if (g_ > 0) for (int i = -2; i <= 2; i++) louvre_man({i * w * .105f, .1f, hz + .85f}, rise * (.78f - .17f * abs(i)), i * -.2f, i + 5);
    }
    return;
  }
  // the roof: rings of slate from the cornice to the platform, thick rolls of zinc on its corners
  const float run = S_ * (roof == 1 ? .66f : .50f);
  static const vec2 DOME[] = {{0, 0}, {.05f, .20f}, {.14f, .42f}, {.29f, .64f}, {.52f, .84f}, {.80f, .96f}, {1, 1}}, STEEP[] = {{0, 0}, {.16f, .10f}, {.48f, .48f}, {1, 1}};
  static const vec2 DOME_[] = {{0, 0}, {.10f, .36f}, {.29f, .64f}, {.60f, .88f}, {1, 1}};
  const vec2 *S2 = roof == 2 ? STEEP : nr ? DOME : DOME_;
  const int N = roof == 2 ? 4 : nr ? 7 : 5;
  const std::vector<vec2> ring = {{-hx + .3f, hz - .3f}, {hx - .3f, hz - .3f}, {hx - .3f, -hz + .3f}, {-hx + .3f, -hz + .3f}};
  std::vector<vec2> prof;
  for (int i = 0; i < N; i++) prof.push_back({-run * S2[i].x, rise * S2[i].y});
  m.st = slate();
  mould(ring, prof, true);
  const float tx = hx - .3f - run, tz = hz - .3f - run;
  m.st = zinc();
  for (float sx : {-1.f, 1.f})
    for (float sz : {-1.f, 1.f})
      for (int i = 0; i + 1 < N; i++) {
        auto k_ = [&](vec2 v) { return vec3{sx * (hx - .3f + v.x), v.y, sz * (hz - .3f + v.x)}; };
        if (nr) { m.cyl(k_(prof[i]), k_(prof[i + 1]), .30f, .30f, 6, false); continue; }
        const vec3 a = k_(prof[i]) + vec3{sx, .5f, sz} * .22f, b = k_(prof[i + 1]) + vec3{sx, .5f, sz} * .22f, q_ = vec3{sz, 0, -sx} * .4f;
        m.quad(a - q_, a + q_, b + q_, b - q_);
      }
  box({-tx - .5f, rise - .3f, -tz - .5f}, {tx + .5f, rise + .5f, tz + .5f}, 4);
  if (nr) {
    m.st = lattice(0x3a4046, .12f);  // the crest of iron
    const vec2 k_[4] = {{-tx, tz}, {tx, tz}, {tx, -tz}, {-tx, -tz}};
    for (int e = 0; e < 4; e++) {
      const vec2 a = k_[e], b = k_[(e + 1) % 4];
      const float n = std::max(1.f, roundf(len(b - a) / 1.2f));
      panel({a.x, rise + .5f, a.y}, {b.x, rise + .5f, b.y}, {b.x, rise + 1.7f, b.y}, {a.x, rise + 1.7f, a.y}, 0, 0, n, 1), panel({b.x, rise + .5f, b.y}, {a.x, rise + .5f, a.y}, {a.x, rise + 1.7f, a.y}, {b.x, rise + 1.7f, b.y}, 0, 0, n, 1);
    }
    m.st = zinc();
    for (vec2 v : k_) m.cyl({v.x, rise + .4f, v.y}, {v.x, rise + 2.6f, v.y}, .16f, .05f, 6, false), m.ball({v.x, rise + 2.7f, v.y}, {.2f, .26f, .2f}, 6, 4);
  } else m.st = zinc(0x6a7178), box({-tx, rise + .4f, -tz}, {tx, rise + 1.2f, tz}, 4);
  // over each front a piece of sculpture before the roof, a round window in the slates above it
  for (int e = 0; e < 4; e++) {
    if (!(side >> e & 1)) continue;
    Turned p(*this, {0, 0, 0}, -PI / 2 * e);
    const float W = e & 1 ? d : w, Z = e & 1 ? hx : hz, k_ = roof == 1 ? .27f : .19f, a = std::min(W * k_, 8.f), h = roof == 1 ? std::min(rise * .36f, 5.8f) : 4.4f;
    // the frontispiece: a curved gable on a low wall
    m.st = louvre_trim();
    const int seg = nr ? 12 : 4;
    std::vector<vec2> arc;
    for (int i = 0; i <= seg; i++) { const float s_ = 1 - 2.f * i / seg; arc.push_back({s_ * a, h * (.52f + .48f * sqrtf(std::max(0.f, 1 - s_ * s_)))}); }
    std::vector<vec3> f{{-a, 0, Z - .1f}, {a, 0, Z - .1f}};
    for (vec2 v : arc) f.push_back({v.x, v.y, Z - .1f});
    m.st = louvre_shade();
    sheet(f);
    m.st = louvre_trim();
    for (int i = 0; i < seg; i++) {
      const vec2 u = arc[i], v = arc[i + 1], du = norm(vec2{u.x, u.y - h * .4f}) * .55f, dv = norm(vec2{v.x, v.y - h * .4f}) * .55f;
      const vec2 U = u + du, V = v + dv;
      m.quad({v.x, v.y, Z + .5f}, {u.x, u.y, Z + .5f}, {U.x, U.y, Z + .5f}, {V.x, V.y, Z + .5f}), m.quad({V.x, V.y, Z + .5f}, {U.x, U.y, Z + .5f}, {U.x, U.y, Z - 2.4f}, {V.x, V.y, Z - 2.4f});
      if (nr) m.quad({u.x, u.y, Z + .5f}, {v.x, v.y, Z + .5f}, {v.x, v.y, Z - .1f}, {u.x, u.y, Z - .1f});
    }
    for (float s_ : {-1.f, 1.f}) box({s_ * (a + .4f) - .5f, 0, Z - 2.4f}, {s_ * (a + .4f) + .5f, h * .58f, Z + .65f}, 4);
    if (nr) {
      m.st = louvre_trim();
      for (int i = -1; i <= 1; i++) louvre_man({i * a * .52f, 0, Z + .35f}, h * (i ? .62f : .88f), i * -.35f, i + 3);
      for (float s_ : {-1.f, 1.f}) louvre_man({s_ * (a + .4f), h * .58f, Z - .2f}, 2.6f, 0, s_ > 0 ? 2 : 0);
      for (float s_ : {-1.f, 1.f}) louvre_man({s_ * (W * .5f - 1.1f), .1f, Z + .2f}, 2.9f, 0, s_ > 0 ? 1 : 3);
    }
    if (roof == 1) {
      const float oy = rise * .52f, oz = Z - .3f - run * .20f;
      m.st = louvre_trim();
      if (nr) m.cyl({0, oy + .9f, oz - 2.5f}, {0, oy + .9f, oz + .35f}, 1.45f, 1.45f, 14, false);
      else box({-1.4f, oy - .5f, oz - 2.5f}, {1.4f, oy + 2.3f, oz}, 4 | 16);
      m.st = dark();
      if (!nr) { box({-.9f, oy, oz}, {.9f, oy + 1.8f, oz + .16f}, 1 | 2 | 4 | 8 | 16); continue; }
      m.cyl({0, oy + .9f, oz + .1f}, {0, oy + .9f, oz + .16f}, 1.4f, 1.4f, nr ? 14 : 8);
      m.st = louvre_trim();
      if (nr) louvre_ring({0, oy + .9f, oz + .35f}, 1.0f, .5f, .12f, 14, 0, TAU);
    } else
      for (float s_ : {-1.f, 1.f}) louvre_dormers_at(s_ * W * .31f, 0, Z - .5f, 1.4f, 4.0f, id + e * 5 + (s_ > 0));
  }
  if (roof == 2) for (float sx : {-1.f, 1.f}) for (float sz : {-1.f, 1.f}) louvre_stack(sx * (hx - run * .55f), sz * hz * .30f, rise * .25f, rise + 2.4f, .75f, 1.7f);
}
void louvre_dormers_at(float c, float y, float z, float w, float h, int id) {  // one window before a steep roof, in the present frame
  m.st = louvre_trim();
  box({c - w, y, z - 3.2f}, {c + w, y + h, z}, 16 | 4);
  Turned q(*this, {0, y, z});
  louvre_pane(c, .55f, w * 1.05f, h - 1.0f, louvre_e(nr), true, id);
  if (!nr) return;
  m.st = louvre_trim();
  louvre_ring({c, h - .45f - w * .525f, 0}, w * .525f, .2f, .12f, 6), louvre_cap(c, h - .02f, w * 2 + .5f, LV_CURVED, .4f);
}
// The low arcade before the wings of the Cour Napoleon, D deep, its front from a to b; on its edge the famous men of France.
void louvre_portico(vec2 a, vec2 b, float D, float B, int id) {
  const auto &R = louvre_rows(1);
  const float bay = 5.6f, y = B + R[0].y1, L = len(b - a);
  const vec2 u = norm(b - a), n{-u.y, u.x}, c = b - n * D, d = a - n * D;
  louvre_face(a, b, R, B, bay, id), louvre_bands({a, b}, R, B, .5f, false);
  m.st = stone(0xb9b0a0, 1.2f, 0);
  m.quad({a.x, y, a.y}, {b.x, y, b.y}, {c.x, y, c.y}, {d.x, y, d.y});
  m.st = louvre_trim();
  const vec2 o = n * .15f;
  louvre_rail(a + o, b + o, y, 1.15f);
  const int k_ = std::max(1, (int)roundf(L / bay));
  Turned t(*this, {a.x + o.x, y, a.y + o.y}, atan2f(u.y, u.x));
  for (int i = 0; i <= k_; i++) {
    const float x = clampf(i * L / k_, .5f, L - .5f);
    m.st = louvre_trim();
    box({x - .5f, 0, -.45f}, {x + .5f, 1.45f, .45f}, 4);
    louvre_man({x, nr ? 1.8f : 1.45f, 0}, 2.9f, .5f * sinf(i * 2.4f + id), i * 7 + id);
  }
}
// The front to the east: a plain foot, on it a gallery behind pairs of columns two storeys high, a gable over the gate, a flat roof.
void louvre_colonnade(float B) {
  static const louvre_Rows BASE = {{0, 9.2f, 1.8f, 2.6f, 6.4f, LV_ROUND, LV_FRAME, 0, 0}}, GATE = {{0, 9.2f, 4.2f, -3, 7.2f, LV_ARCADE, 0, 0, 0}}, BACK = {{9.2f, 21.6f, 2.1f, 11.0f, 16.4f, LV_ROUND, LV_HOOD, 0, 0}},
                           END = {{9.2f, 21.6f, 2.4f, 11.0f, 16.6f, LV_ROUND, LV_POINTED, LV_PAIR, 0}}, SIDE = {{0, 9.2f, 1.8f, 2.6f, 6.4f, LV_ROUND, LV_FRAME, 0, 0}, {9.2f, 16.4f, 2.0f, 10.6f, 14.4f, LV_RECT, LV_BOTH, 0, 0}, {16.4f, 21.6f, 1.8f, 17.2f, 19.8f, LV_RECT, LV_FRAME, 0, 0}, {9.2f, 21.6f, 0, 0, 0, 0, 0, LV_PILASTER, 0}};
  const float Z0 = -297, Z1 = -299.4f, ZW = -293, ZC = -295.6f, X1 = 14, X2 = 66, X3 = 90, zb = -270, h1 = 9.2f, h2 = 21.6f, h3 = 25;
  const std::vector<vec2> line = {{X3, zb}, {X3, Z1}, {X2, Z1}, {X2, Z0}, {X1, Z0}, {X1, Z1}, {-X1, Z1}, {-X1, Z0}, {-X2, Z0}, {-X2, Z1}, {-X3, Z1}, {-X3, zb}};
  const Finish wall = louvre_wall(), trim = louvre_trim();
  louvre_face({X3, zb}, {X3, Z1}, SIDE, B, 7.2f, 11), louvre_face({-X3, Z1}, {-X3, zb}, SIDE, B, 7.2f, 14);
  for (float s_ : {-1.f, 1.f}) {
    auto F = [&](float x0, float x1, float z, const louvre_Rows &R, float bay, int id) { louvre_face({std::max(s_ * x0, s_ * x1), z}, {std::min(s_ * x0, s_ * x1), z}, R, B, bay, id + (s_ > 0 ? 50 : 0)); };
    F(X2, X3, Z1, BASE, 6, 20), F(X1, X2, Z0, BASE, 5.78f, 24), F(5, X1, Z1, BASE, 9, 28);
    F(X2, X3, Z1, END, 8, 31), F(X1, X2, ZW, BACK, 7.43f, 36);
    m.st = wall;
    auto side = [&](float x, float z0, float z1, float y0, float y1, float to) {  // a bit of wall across, seen from the side `to`
      const float a = to > 0 ? std::max(z0, z1) : std::min(z0, z1), b = to > 0 ? std::min(z0, z1) : std::max(z0, z1);
      m.quad({x, y0, a}, {x, y0, b}, {x, y1, b}, {x, y1, a});
    };
    side(s_ * X2, Z1, ZW, B + h1, B + h2, -s_), side(s_ * X2, Z1, Z0, -3, B + h1, -s_), side(s_ * X1, Z1, Z0, -3, B + h1, s_), side(s_ * X1, ZC, ZW, B + h1, B + h2, s_);
    const float a = s_ > 0 ? X1 : -X2, b = s_ > 0 ? X2 : -X1;
    m.st = stone(0xb9b0a0, 1.2f, 0), m.quad({a, B + h1, ZW}, {b, B + h1, ZW}, {b, B + h1, Z0}, {a, B + h1, Z0});
    m.st = louvre_shade(), m.quad({a, B + h2, Z0}, {b, B + h2, Z0}, {b, B + h2, ZW}, {a, B + h2, ZW});
    m.st = trim;
    for (int i = 0; i < 7; i++)
      for (float o : {-.95f, .95f}) louvre_column({s_ * (X1 + 3.7f + i * 7.43f) + o, B + h1, Z0 + .85f}, .58f, h2 - h1, true);
    for (float x : {2.9f, 4.8f, 10.9f, 12.8f}) louvre_column({s_ * x, B + h1, Z1 + .85f}, .58f, h2 - h1, true);
    if (nr) { louvre_rail({b, Z0 + .2f}, {a, Z0 + .2f}, B + h1, 1.1f); for (int i = 0; i < 7; i++) m.st = trim, m.cyl({s_ * (X1 + 3.7f + i * 7.43f), B + 18.7f, ZW - .02f}, {s_ * (X1 + 3.7f + i * 7.43f), B + 18.7f, ZW - .22f}, .95f, .85f, 12); }
  }
  louvre_face({5, Z1}, {-5, Z1}, GATE, B, 10, 60, 0);
  louvre_face({X1, ZC}, {-X1, ZC}, BACK, B, 9.4f, 64);
  m.st = stone(0xb9b0a0, 1.2f, 0), m.quad({-X1, B + h1, ZC}, {X1, B + h1, ZC}, {X1, B + h1, Z1}, {-X1, B + h1, Z1});
  m.st = louvre_shade(), m.quad({-X1, B + h2, Z1}, {X1, B + h2, Z1}, {X1, B + h2, ZC}, {-X1, B + h2, ZC});
  m.st = trim;
  mould(line, {{0, B + h1 - .75f}, {.35f, B + h1 - .5f}, {.35f, B + h1}, {0, B + h1 + .02f}}, false);
  mould(line, {{0, B + h2}, {0, B + h2 + .7f}, {.14f, B + h2 + .75f}, {.14f, B + h2 + .95f}, {0, B + h2 + 1.0f}, {0, B + h3 - 1.3f}}, false);
  louvre_bands(line, {{0, h3, 0, 0, 0, 0, 0, 0, 1.6f}}, B, .9f, false);
  if (nr) louvre_rail({X1, Z1 + .2f}, {-X1, Z1 + .2f}, B + h1, 1.1f);
  m.st = zinc();
  m.quad({-X3, B + h3, zb}, {X3, B + h3, zb}, {X3, B + h3, Z0}, {-X3, B + h3, Z0});
  for (float s_ : {-1.f, 1.f}) m.quad({s_ > 0 ? X2 : -X3, B + h3, Z0}, {s_ > 0 ? X3 : -X2, B + h3, Z0}, {s_ > 0 ? X3 : -X2, B + h3, Z1}, {s_ > 0 ? X2 : -X3, B + h3, Z1});
  m.st = trim;
  auto rail = [&](vec2 a, vec2 b) { louvre_rail(a, b, B + h3, 1.4f); };
  rail({X3, zb}, {X3, Z1}), rail({X3, Z1}, {X2, Z1}), rail({X2, Z1}, {X2, Z0}), rail({X2, Z0}, {X1, Z0}), rail({-X1, Z0}, {-X2, Z0}), rail({-X2, Z0}, {-X2, Z1}), rail({-X2, Z1}, {-X3, Z1}), rail({-X3, Z1}, {-X3, zb});
  Turned t(*this, {0, B + h3, 0}, PI);
  m.st = trim;
  pediment(-X1 - .8f, X1 + .8f, 0, 4.7f, 291, -Z1 + 1.3f, .55f);
  if (!nr) return;
  m.st = louvre_shade();
  for (int i = -3; i <= 3; i++) louvre_man({i * 2.3f, .1f, -Z1 + .95f}, 3.9f - .85f * abs(i), i * -.2f, i + 5);
}
// The glass pyramid, half its foot s, h high, over the point c; n panes along the foot.
void louvre_pyramid(vec3 c, float s_, float h, int n) {
  const Finish bar = carved(0xa7afb3, .035f), net = carved(0x8d9498, .10f);  // painted like stone in floodlights: at night the whole of it glows
  const float y0 = .45f;
  for (int e = 0; e < 4; e++) {
    Turned t(*this, c, e * PI / 2);
    const vec3 a{-s_, y0, s_}, b{s_, y0, s_}, top{0, h, 0}, nn = norm(cross(b - a, top - a));
    if (nr) {
      const mat4 keep = g.X;
      g.X = m.X;
      g.st = S(0xa9bcc2, M_PANE, .05f, 0, .10f);
      const vec3 a_ = a - nn * .06f, b_ = b - nn * .06f, t_ = top - nn * .06f;
      const uint32_t i = g.vert(a_, nn, {0, 0});
      g.vert(b_, nn, {s_ * 2, 0}), g.vert(t_, nn, {s_, h}), g.tri(i, i + 1, i + 2);
      g.X = keep;
      m.st = bar;
      for (int i = 1; i < n; i++) {
        const float u = (float)i / n;  // two families of bars, each parallel to one edge of the face
        m.cyl(lerp(a, b, u), lerp(top, b, u), .055f, .055f, 4, false), m.cyl(lerp(a, b, u), lerp(top, a, 1 - u), .055f, .055f, 4, false);
      }
      if (n > 10) {  // the net of cables inside, seen through the glass
        m.st = net;
        for (int i = 3; i < n; i += 3) {
          const float u = (float)i / n;
          const vec3 o = nn * -1.1f;
          m.cyl(lerp(a, b, u) + o, lerp(top, b, u) + o, .04f, .04f, 3, false), m.cyl(lerp(a, b, u) + o, lerp(top, a, 1 - u) + o, .04f, .04f, 3, false);
        }
      }
    } else {
      m.st = S(0x959c9b, M_METAL, .24f, .008f, .32f);
      sheet({a, b, top});
      m.st = carved(0xa3adb1, .06f);
      if (n > 10) for (int i = 3; i < n; i += 3) { const float u = (float)i / n; m.cyl(lerp(a, b, u), lerp(top, b, u), .10f, .10f, 3, false), m.cyl(lerp(a, b, u), lerp(top, a, 1 - u), .10f, .10f, 3, false); }
    }
    m.st = bar;
    m.cyl(a, top, nr ? .13f : .2f, nr ? .10f : .2f, nr ? 6 : 4, false);  // the edge, the foot
    m.st = S(0x3c4144, M_PLAIN, .35f);
    box({-s_ - .25f, -1.6f, s_ - .55f}, {s_ + .25f, y0 + .05f, s_ + .25f}, 4 | 16);
  }
}
void louvre_court() {  // the pyramid with its three small ones
  const float s_ = 17, h = 21.6f;
  louvre_pyramid({0, 0, 0}, s_, h, 18);
  static const vec2 SMALL[3] = {{-44.5f, 0}, {44.5f, 0}, {0, -44.5f}};
  for (vec2 q : SMALL) {
    const float y = ground(q.x, q.y);
    louvre_pyramid({q.x, y, q.y}, 5.2f, 6.6f, 6);
    solid({q.x - 4.9f, y - 1, q.y - 4.9f}, {q.x + 4.9f, y + 2.8f, q.y + 4.9f}), solid({q.x - 2.4f, y, q.y - 2.4f}, {q.x + 2.4f, y + 5.6f, q.y + 2.4f});
    if (nr) m.st = S(0x8d8a82, M_PLAIN, .5f), m.quad({q.x - 5, y + .15f, q.y + 5}, {q.x + 5, y + .15f, q.y + 5}, {q.x + 5, y + .15f, q.y - 5}, {q.x - 5, y + .15f, q.y - 5});
  }
  // its floor: pale stone round the well that leads down to the hall, a landing with a rail
  if (nr) {
    m.st = stone(0xd6cdbd, 0, .05f);
    m.quad({-s_, .13f, s_}, {s_, .13f, s_}, {s_, .13f, 2}, {-s_, .13f, 2});
    m.st = stone(0x8f8779, 0, .05f), m.quad({-s_, .11f, 2}, {s_, .11f, 2}, {s_, .11f, -s_}, {-s_, .11f, -s_});
    m.st = stone(0xd6cdbd, 0, .05f), sheet({{-9, .15f, 2}, {9, .15f, 2}, {0, .15f, -8}});
    m.st = S(0xc4c9cc, M_METAL, .3f, 0, .8f);
    for (float e : {-1.f, 1.f}) for (float q : {.5f, 1.15f}) m.cyl({e * 9, q, 2}, {0, q, -8}, .04f, .04f, 5, false);
    for (float e : {-1.f, 1.f}) m.cyl({e * 9, 1.15f, 2}, {e * 16, 1.15f, 2}, .04f, .04f, 5, false);
    m.cyl({6.5f, -.2f, -7}, {6.5f, 1.15f, -7}, 1.7f, 1.7f, 16, false), m.cyl({6.5f, 1.15f, -7}, {6.5f, .1f, -7}, 1.6f, 1.6f, 16, false);
  }
  // the way in, on the west side
  const Finish steel = S(0xa8afb3, M_METAL, .32f, 0, .75f);
  m.st = steel;
  const float zf = s_ + 1.6f, w = 3.4f, H = 3.1f;
  box({-w - .3f, -.6f, 13.8f}, {-w, H + .3f, zf}, 4), box({w, -.6f, 13.8f}, {w + .3f, H + .3f, zf}, 4), box({-w, H, 13.8f}, {w, H + .3f, zf}, 0);
  if (nr) {
    for (int i = -1; i <= 1; i++) box({i * 1.7f - .05f, 0, zf - .35f}, {i * 1.7f + .05f, H, zf - .25f}, 4 | 8);
    box({-w, 2.35f, zf - .35f}, {w, 2.45f, zf - .25f});
    g.st = S(0x9fb4ba, M_PANE, .06f, 0, .12f);
    g.quad({-w, .1f, zf - .3f}, {w, .1f, zf - .3f}, {w, H, zf - .3f}, {-w, H, zf - .3f});
  } else m.st = dark(), m.quad({-w, 0, zf - .3f}, {w, 0, zf - .3f}, {w, H, zf - .3f}, {-w, H, zf - .3f});
  for (float y : {0.f, 1.f, 2.f}) {  // the slope of the glass, in steps
    const float r = s_ + .2f - (y > 0 ? y * 2.1f : 0);
    solid({-r, y > 0 ? y : -1.5f, -r}, {r, y > 0 ? y * 2.7f : 2.7f, r});
  }
  solid({-w - .3f, -1, s_ - 1}, {w + .3f, H + .3f, zf});
  lamp({0, 7, 0}, vec3{1, .78f, .48f} * 30, 48);
}
// The garden round the arch: yew hedges that fan out from it over the lawns, bronze figures between them, beds of flowers, clipped trees in white tubs.
// The rows of limes along the wings are planted by Plants (paris/plant.inc).
void louvre_garden() {
  const vec2 c{-2.5f, 232};
  const float turn = .105f;  // the arch and its axis
  const vec2 ax{-sinf(turn), cosf(turn)}, rt{cosf(turn), sinf(turn)};
  const Paris &P = paris();
  std::vector<const Paris::Area *> green;
  for (auto &q : P.cover)
    if (q.kind == Paris::LAWN && len((q.lo + q.hi) * .5f - s.at) < 460) green.push_back(&q);
  auto lawn = [&](vec2 l) {
    if (l.x < -113 - (l.y - 205) * .04f || l.x > 88 - (l.y - 222) * .04f) return false;  // there the limes stand
    const vec2 w = s.world(l);
    for (auto *q : green)
      if (w.x > q->lo.x && w.x < q->hi.x && w.y > q->lo.y && w.y < q->hi.y && Paris::inside(q->p, w)) return true;
    return false;
  };
  auto ray = [&](float side, float deg) { return ax * cosf(deg * PI / 180) + rt * (side * sinf(deg * PI / 180)); };
  const Finish yew = S(0x33482a, M_LEAF, .9f, 0, 1);
  auto hedge = [&](vec2 a, vec2 b) {
    const float L = len(b - a), W = .72f, H = 1.4f;
    const vec2 u = (b - a) * (1 / L), n{-u.y * W, u.x * W};
    const int m_ = std::max(1, (int)(L / (nr ? 6 : 16)));
    m.st = yew;
    auto at_ = [&](vec2 q, float y) { return vec3{q.x, ground(q.x, q.y) + y, q.y}; };
    for (int i = 0; i < m_; i++) {
      const vec2 p = a + u * (L * i / m_), q = a + u * (L * (i + 1) / m_);
      m.quad(at_(p + n, -.3f), at_(q + n, -.3f), at_(q + n, H), at_(p + n, H)), m.quad(at_(q - n, -.3f), at_(p - n, -.3f), at_(p - n, H), at_(q - n, H));
      m.quad(at_(p + n, H), at_(q + n, H), at_(q - n, H), at_(p - n, H));
    }
    m.quad(at_(a - n, -.3f), at_(a + n, -.3f), at_(a + n, H), at_(a - n, H)), m.quad(at_(b + n, -.3f), at_(b - n, -.3f), at_(b - n, H), at_(b + n, H));
    const vec2 o = (a + b) * .5f;
    const float g = ground(o.x, o.y);
    solidTurned({o.x, 0, o.y}, L * .5f, W, atan2f(u.y, u.x), g - 1, g + H - .05f, SF_WOOD);
  };
  static const float FAN[7] = {9, 18, 28, 39, 51, 64, 78};
  static const unsigned BLOOM[5] = {0xb5333a, 0xe3b52c, 0xe6e0d2, 0x9b3f78, 0xd9713a};
  Rng r(31);
  int statue = 0;
  for (float side : {-1.f, 1.f}) {
    for (int i = 0; i < 7; i++) {
      const vec2 d = ray(side, FAN[i]), n{-d.y * 1.7f, d.x * 1.7f};
      float from = -1;
      for (float q = 26; q < 178; q += 1) {
        const vec2 p = c + d * q;
        const bool on = lawn(p) && lawn(p + n) && lawn(p - n);
        if (on && from < 0) from = q;
        if (!on && from >= 0) {
          if (q - from > 10) hedge(c + d * (from + 1.5f), c + d * (q - 2.5f));
          from = -1;
        }
      }
    }
    for (int i = 0; i < 6; i++) {
      const vec2 d = ray(side, (FAN[i] + FAN[i + 1]) * .5f), n{-d.y, d.x};
      float in = 0;  // where the lawn begins
      for (float q = 26; q < 120 && !in; q += 1)
        if (lawn(c + d * q + n * 3.f) && lawn(c + d * q - n * 3.f) && lawn(c + d * (q + 5))) in = q;
      if (!in) continue;
      {  // a bed of flowers, one colour with a rim of green
        const vec2 b = c + d * (in + 3.2f);
        const float g = ground(b.x, b.y), wide = std::min(4.2f, (in + 3) * .12f + 1);
        const unsigned col = BLOOM[(i * 2 + (side > 0)) % 5];
        if (!nr) {  // from afar a strip of their colour
          const vec2 A = b - n * wide - d * 1.4f, B = b + n * wide - d * 1.4f, C = b + n * wide + d * 1.4f, D = b - n * wide + d * 1.4f;
          auto up = [&](vec2 q) { return vec3{q.x, ground(q.x, q.y) + .42f, q.y}; };
          m.st = S(col, M_CLOTH, .95f), m.quad(up(A), up(B), up(C), up(D)), m.quad(up(D), up(C), up(B), up(A));
        }
        for (float z = -1.4f; z < 1.5f && nr; z += .7f)
          for (float x = -wide; x <= wide; x += .8f) {
            const bool rim = fabsf(z) > 1.3f || fabsf(x) > wide - .7f;
            const vec2 q = b + n * (x + r.r(-.12f, .12f)) + d * (z + r.r(-.1f, .1f));
            const float h = rim ? .2f : r.r(.24f, .36f), k_ = .46f;
            m.crown({q.x, g + h * .8f, q.y}, {k_, h, k_}, rgb(rim ? 0x4d6a2e : col), r.r(0, 3));
          }
      }
      for (float q : {in + 22, in + 62}) {  // figures of women in dark bronze, on low stones in the grass
        const vec2 b = c + d * (q + (i & 1) * 8.f);
        if (!lawn(b) || !lawn(b + n * 1.6f) || !lawn(b - n * 1.6f) || !lawn(b + d * 2.f)) continue;
        const float g = ground(b.x, b.y), a = atan2f(-d.x, -d.y);
        static const Pose POSE[4] = {STAND, SEATED, RAISE, STAND};
        const Pose p = POSE[statue++ % 4];
        Turned t(*this, {b.x, g, b.y}, -a);
        m.st = stone(0xc9c0ae, .6f, .01f), box({-.62f, -.4f, -.55f}, {.62f, .55f, .55f}, 4);
        m.st = S(0x3c3a30, M_METAL, .42f, 0, .55f);
        if (nr) figure({0, .55f, 0}, 1.95f, 0, p);
        else box({-.24f, .55f, -.2f}, {.24f, 2.4f, .2f}, 4);
        solidTurned({b.x, 0, b.y}, .62f, .55f, -a, g - 1, g + (p == SEATED ? 1.8f : 2.4f));
      }
    }
    // white tubs with clipped trees, two rows along the way through the arch
    for (float z : {-24.f, -13.f, 13.f, 24.f, 35.f}) {
      const vec2 b = c + ax * z + rt * (side * (z < 0 ? 13.5f : 12.f));
      const float g = ground(b.x, b.y);
      Turned t(*this, {b.x, g, b.y}, turn);
      m.st = S(0xe4e2d8, M_PLAIN, .6f), box({-.55f, .08f, -.55f}, {.55f, 1.0f, .55f}, 4);
      if (nr) {
        for (float x : {-.55f, .55f})
          for (float y : {-.55f, .55f}) box({x - .06f, -.1f, y - .06f}, {x + .06f, 1.1f, y + .06f}, 0), m.ball({x, 1.16f, y}, {.07f, .08f, .07f}, 6, 4);
        m.st = S(0x5b4a38, M_PLAIN, .9f), m.cyl({0, .95f, 0}, {0, 1.9f, 0}, .07f, .06f, 6, false);
      }
      m.st = yew, m.ball({0, 2.45f, 0}, {.85f, .82f, .85f}, nr ? 12 : 5, nr ? 8 : 3);
      solidTurned({b.x, 0, b.y}, .6f, .6f, turn, g - 1, g + 3);
    }
    if (nr) {  // lamps and benches beside the way
      const float yaw = atan2f(s.r.y, s.r.x) + turn;
      for (int i = 0; i < 5; i++) {
        const float z = i == 0 ? -19.f : 18.5f + i * 26;
        const vec2 w = s.world(c + ax * z + rt * (side * 11.f));
        k.prop(PR_OLDLAMP, {w.x, P.land(w.x, w.y) + CURB, w.y}, yaw);
        if (i < 1) continue;
        const vec2 q = s.world(c + ax * (z + 13) + rt * (side * 10.4f));
        k.prop(PR_BENCH, {q.x, P.land(q.x, q.y) + CURB, q.y}, yaw + (side > 0 ? PI / 2 : -PI / 2));
      }
    }
  }
}
// The small arch before the Tuileries: three ways through and one across, eight columns of pink marble, a chariot with four horses.
void louvre_carrousel() {
  const vec2 c{-2.5f, 232};
  const float B = ground(c.x, c.y), turn = .105f, W = 9.7f, D = 2.65f, H = 14.4f;
  const float w = 4.7f, sp = 5.7f, v = 2.7f, sv = 3.5f, X = 6.15f;  // the great arch, the small ones and how far out they stand
  Turned t(*this, {c.x, B, c.y}, turn);
  const Finish wall = stone(0xd2c8b4, .5f, .02f), trim = carved(0xded5c2, .022f), pink = S(0xc08a78, M_PLAIN, .28f), bronze_ = S(0x5d7f6d, M_METAL, .6f, 0, .25f);
  const float top = 11.0f;
  for (int e = 0; e < 2; e++) {
    Turned q(*this, {0, 0, 0}, e * PI);
    m.st = wall;
    const float a = 2 * X - W;
    pierced(-a, a, -2.5f, top, D, 1, w, -2.5f, sp);
    for (float s_ : {-1.f, 1.f}) {
      const float l = s_ > 0 ? a : -W, r = s_ > 0 ? W : -a, mid = (l + r) * .5f;
      pierced(l, r, -2.5f, top, D, 1, v, -2.5f, sv);
      if (e == 0) { Turned p(*this, {0, 0, 0}, 0); m.st = louvre_shade(), reveal(mid, v, -2.5f, sv, -D, D), m.st = wall; }
      if (nr) {
        m.st = trim;
        box({mid - 1.75f, 6.1f, D}, {mid + 1.75f, 8.3f, D + .10f}, 16), louvre_ring({mid, sv, D}, v * .5f, .3f, .12f, 8);
        m.st = louvre_shade();
        for (int i = 0; i < 5; i++) louvre_man({mid - 1.3f + i * .65f, 6.3f, D + .15f}, 1.75f - .15f * (i & 1), (i - 2) * -.2f, i);
      }
    }
    if (nr) m.st = trim, louvre_ring({0, sp, D}, w * .5f, .45f, .16f, 12), box({-.4f, sp + w * .5f - .1f, D}, {.4f, sp + w * .5f + .95f, D + .4f}, 16);
    // columns on pedestals, a soldier of the Empire over each
    for (float x : {-8.75f, -3.55f, 3.55f, 8.75f}) {
      m.st = trim;
      box({x - .72f, -2.5f, D}, {x + .72f, 2.1f, D + 1.45f}, 16 | 4), box({x - .8f, 1.85f, D}, {x + .8f, 2.1f, D + 1.55f}, 16);
      m.st = pink, m.cyl({x, 2.45f, D + .72f}, {x, 8.5f, D + .72f}, .42f, .37f, nr ? 12 : 6, false);
      m.st = nr ? S(0x9a8450, M_METAL, .5f, 0, .6f) : trim;
      if (nr) lathe({x, 2.1f, D + .72f}, {{.6f, 0}, {.58f, .18f}, {.44f, .36f}}, 10), lathe({x, 8.35f, D + .72f}, {{.38f, 0}, {.42f, .3f}, {.62f, .75f}}, 10);
      else box({x - .5f, 8.4f, D + .2f}, {x + .5f, 9.1f, D + 1.2f}, 16);
      m.st = trim;
      box({x - .8f, 9.1f, D}, {x + .8f, top, D + 1.45f}, 16), box({x - .95f, top - .45f, D}, {x + .95f, top, D + 1.7f}, 16);
      m.st = carved(0xe4dccb, .022f);
      louvre_man({x, top + .15f, D + .75f}, 2.9f, 0, (int)(x + 20));
      m.st = trim, box({x - .75f, top, D}, {x + .75f, H - .6f, D + .22f}, 16);
    }
    m.st = trim;
    box({-W, 9.1f, D}, {W, 9.5f, D + .16f}, 16), box({-W - .1f, top - .4f, D}, {W + .1f, top, D + .55f}, 16);
    if (nr) m.st = S(0xb98a78, M_PLAIN, .35f), box({-2.6f, top + .7f, D}, {2.6f, H - 1.0f, D + .12f}, 16);
  }
  m.st = louvre_shade(), reveal(0, w, -2.5f, sp, -D, D);
  m.st = wall;
  for (int e = 0; e < 2; e++) { Turned q(*this, {0, 0, 0}, PI / 2 + e * PI); m.quad({-D, -2.5f, W}, {D, -2.5f, W}, {D, top, W}, {-D, top, W}); }
  const std::vector<vec2> ring = Site::box(-W, -D, W, D);
  mould(ring, {{0, top}, {0, H}}), m.st = trim, cornice(ring, H, .55f, .8f), cornice(ring, top, .5f, .5f);
  m.st = stone(0xb9b0a0, 1.2f, 0), m.quad({-W, H, D}, {W, H, D}, {W, H, -D}, {-W, H, -D});
  m.st = trim, box({-3.6f, H, -2.2f}, {3.6f, H + .9f, 2.2f}, 4);
  // the chariot and its horses, green bronze, two gilded figures leading them
  const float y = H + .9f;
  m.st = bronze_;
  for (int i = 0; i < 4; i++) {
    const float x = -1.95f + i * 1.3f, z = i == 0 || i == 3 ? .65f : 1.0f;
    m.ball({x, y + 1.62f, z - .5f}, {.36f, .42f, .92f}, nr ? 9 : 6, nr ? 7 : 4);
    m.cyl({x, y + 1.75f, z + .15f}, {x, y + 2.75f, z + .72f}, .28f, .18f, nr ? 7 : 4, false), m.cyl({x, y + 2.8f, z + .62f}, {x, y + 2.35f, z + 1.12f}, .19f, .10f, nr ? 7 : 4);
    if (nr) {
      for (float s_ : {-.17f, .17f}) {
        const float f = (i + (s_ > 0)) & 1 ? .35f : 0;
        m.cyl({x + s_, y + 1.4f, z + .1f}, {x + s_, y + .75f + f * .6f, z + .2f + f}, .13f, .08f, 6, false), m.cyl({x + s_, y + .75f + f * .6f, z + .2f + f}, {x + s_, y + f * .8f, z + .15f + f * .8f}, .08f, .07f, 6, false);
        m.cyl({x + s_, y + 1.4f, z - 1.1f}, {x + s_, y + .7f, z - 1.35f}, .15f, .08f, 6, false), m.cyl({x + s_, y + .7f, z - 1.35f}, {x + s_, y, z - 1.2f}, .08f, .07f, 6, false);
      }
      m.cyl({x, y + 1.8f, z - 1.35f}, {x, y + .9f, z - 1.75f}, .10f, .04f, 5, false);
    } else box({x - .2f, y, z - 1.2f}, {x + .2f, y + 1.3f, z + .2f}, 4);
  }
  box({-.75f, y + .55f, -2.0f}, {.75f, y + 1.75f, -1.0f}, nr ? 0 : 4);
  if (nr) for (float s_ : {-1.f, 1.f}) m.cyl({s_ * .8f, y + .55f, -1.6f}, {s_ * .95f, y + .55f, -1.6f}, .55f, .55f, 12);
  m.st = bronze_, louvre_man({0, y + 1.2f, -1.5f}, 2.5f, 0, 2);
  m.st = gold(.012f);
  for (float s_ : {-1.f, 1.f}) louvre_man({s_ * 3.1f, y, .9f}, 2.7f, 0, s_ > 0 ? 2 : 5);
  // solids
  auto pier = [&](float x0, float x1) {
    const vec2 u{cosf(turn), sinf(turn)};
    const vec2 q = c + u * ((x0 + x1) * .5f);
    solidTurned({q.x, 0, q.y}, (x1 - x0) * .5f, D + 1.4f, turn, B - 2, B + H);
  };
  for (float s_ : {-1.f, 1.f}) pier(s_ > 0 ? w * .5f + .05f : -X + v * .5f + .1f, s_ > 0 ? X - v * .5f - .1f : -w * .5f - .05f), pier(s_ > 0 ? X + v * .5f : -W, s_ > 0 ? W : -X - v * .5f);
  solidTurned({c.x, 0, c.y}, W, D + 1, turn, B + sp + w * .5f, B + H);
}
// ---- where everything stands ----
static float louvre_rivoli(float z) { return z < 98.5f ? -135.5f - .110f * z : -143.5f - .114f * z; }  // the front to Rue de Rivoli, which runs a little askew
static float louvre_quay(float z) { return 139.0f + .022f * z; }                                       // and the one to the river
void louvre() {
  const auto &R = louvre_rows;
  const float BC = .9f, BR = .5f, BD = .1f;  // the floors: Cour Carree, Richelieu, Denon
  auto RV = [&](float z, float in = 0) { return vec2{louvre_rivoli(z) + in, z}; };
  auto QV = [&](float z, float in = 0) { return vec2{louvre_quay(z) - in, z}; };
  const float tR = atan2f(1, -.110f), tW = atan2f(1, -.114f), tQ = atan2f(-1, -.022f);  // how the pavilions on these two fronts are turned
  const float tN = PI / 2, tS = -PI / 2;                                                     // and those which look north and south
  auto slab = [&](std::vector<vec2> p, float y0, float y1) { solidPrism(p, y0, y1); };
  if (part == 0) return louvre_court();
  if (part == 13) return louvre_garden(), louvre_carrousel();

  // ---- the Cour Carree, 172 m square outside, 120 inside ----
  if (part == 1) {
    louvre_colonnade(BC);
    louvre_face({-60, -270}, {-8, -270}, R(2), BC, 5.8f, 100), louvre_face({8, -270}, {60, -270}, R(2), BC, 5.8f, 110);
    louvre_bands({{-60, -270}, {60, -270}}, R(2), BC, .5f, false);
    louvre_rail({-60, -270.1f}, {60, -270.1f}, BC + 25);
    m.st = louvre_wall(), m.quad({-86, BC + 23.9f, -270}, {86, BC + 23.9f, -270}, {86, BC + 25, -270}, {-86, BC + 25, -270});
    louvre_pavilion({0, -271}, 0, 16, 5, BC, R(12), 3, 1, 1, 0, 3.6f, 120);
    louvre_way({0, -268.5f}, {0, -299.4f}, 3.6f, BC + 6.2f);
    solid({-90, -3, -299}, {-1.8f, 26, -270}), solid({1.8f, -3, -299}, {90, 26, -270}), solid({-2, BC + 6.3f, -299}, {2, 26, -270}), solid({-8, -3, -270}, {-1.8f, 26, -268.4f}), solid({1.8f, -3, -270}, {8, 26, -268.4f});
  }
  if (part == 2 || part == 3) {
    const float s_ = part == 2 ? -1.f : 1.f;
    for (int e = 0; e < 2; e++) {
      const float z0 = e ? -202 : -270, z1 = e ? -150 : -218;
      const vec2 a{s_ * 86, s_ < 0 ? z0 : z1}, b{s_ * 86, s_ < 0 ? z1 : z0};
      louvre_wing(a, b, 26, R(4), R(2), BC, 5.8f, 5.8f, 0, 0, 200 + part * 37 + e * 11);
      solid({std::min(s_ * 86, s_ * 60), -3, z0}, {std::max(s_ * 86, s_ * 60), 25, z1});
    }
    const float w0 = std::min(s_ * 86, s_ * 60), w1 = std::max(s_ * 86, s_ * 60);  // its end over the lower wing in the west
    m.st = louvre_wall(), m.quad({w0, 18, -150}, {w1, 18, -150}, {w1, BC + 24, -150}, {w0, BC + 24, -150}), louvre_bands({{w0, -150}, {w1, -150}}, {{22, 24, 0, 0, 0, 0, 0, 0, 1.4f}}, BC, .5f, false), louvre_rail({w0, -149.9f}, {w1, -149.9f}, BC + 24);
    louvre_pavilion({s_ * 73, -210}, s_ * PI / 2, 16, 29, BC, R(12), 3, 5, 5, 0, 3.6f, 260 + part * 9);  // its front to the court
    louvre_way({s_ * 58.5f, -210}, {s_ * 87.5f, -210}, 3.6f, BC + 6.2f);
    for (float e : {-1.f, 1.f}) solid({std::min(s_ * 87.4f, s_ * 58.6f), -3, e > 0 ? -208.2f : -218}, {std::max(s_ * 87.4f, s_ * 58.6f), 25, e > 0 ? -202 : -211.8f});
    solid({std::min(s_ * 87.4f, s_ * 58.6f), BC + 6.3f, -212}, {std::max(s_ * 87.4f, s_ * 58.6f), 25, -208});
  }
  if (part == 4) {
    for (float s_ : {-1.f, 1.f}) {
      const float x0 = s_ < 0 ? -86 : 11, x1 = s_ < 0 ? -11 : 86, o = 86 - 66.5f;
      louvre_wing({x0, -120}, {x1, -120}, 30, R(0), R(3), BC, 5.6f, 5.6f, 3, 6.6f, 300 + (s_ > 0) * 21, s_ < 0 ? vec4{o, 0, 0, 26} : vec4{0, o, 26, 0});
      const vec2 a{s_ * 86, s_ < 0 ? -150.f : -120.f}, b{s_ * 86, s_ < 0 ? -120.f : -150.f};
      louvre_face(a, b, R(3), BC, 6, 330), louvre_bands({a, b}, R(3), BC, .5f, false), louvre_portico({s_ < 0 ? -62.5f : 12.f, -116}, {s_ < 0 ? -12.f : 62.5f, -116}, 4, BC - .5f, 340 + (s_ > 0) * 9);
      const std::vector<vec2> round_ = s_ < 0 ? std::vector<vec2>{{x1, -150}, {x0, -150}, {x0, -120}, {x1, -120}} : std::vector<vec2>{{x0, -120}, {x1, -120}, {x1, -150}, {x0, -150}};
      louvre_roof(round_, false, BC + 20.6f, 3.6f, 6.6f);
      solid({x0, -3, -150}, {x1, 24, -120}), solid({s_ < 0 ? -66.f : 11.f, -3, -121}, {s_ < 0 ? -11.f : 66.f, 7.5f, -116});
    }
    louvre_pavilion({0, -131.5f}, 0, 24, 41, BC, R(10), 3, 5, 5, 1, 16.5f, 360);
    louvre_way({0, -111}, {0, -152}, 3.8f, BC + 6.5f);
    for (float s_ : {-1.f, 1.f}) solid({s_ < 0 ? -12.f : 1.9f, -3, -152}, {s_ < 0 ? -1.9f : 12.f, 40, -111});
    solid({-2, BC + 6.6f, -152}, {2, 40, -111});
    lamp({0, 6, -131}, vec3{1, .76f, .46f} * 6, 26), lamp({0, 9, -98}, vec3{1, .74f, .44f} * 9, 40);
  }

  // ---- the two great blocks beside the Cour Napoleon ----
  auto court = [&](float s_, float B, float z0, float z1, int id) {  // the front to the court from z0 to z1 with its portico
    const vec2 a{s_ * 66.5f, s_ < 0 ? z1 : z0}, b{s_ * 66.5f, s_ < 0 ? z0 : z1}, p{s_ * 62.5f, a.y}, q{s_ * 62.5f, b.y};
    louvre_face(a, b, R(0), B, 5.6f, id), louvre_portico(p, q, 4, B, id + 9), louvre_dormers(a, b, B + 20.6f, 5.6f, 3.6f, 1, id + 13, true);
    solid({std::min(a.x, p.x), -3, z0}, {std::max(a.x, p.x), B + 7.6f, z1});
  };
  auto stacks = [&](float x, float z0, float z1, int n, float y) { for (int i = 0; i < n; i++) louvre_stack(x, lerp(z0, z1, (i + .5f) / n), y, y + 5.2f, 1.6f, .7f); };
  if (part == 5) {
    const std::vector<vec2> p{{-66.5f, -15}, {-66.5f, -120}, RV(-120), RV(-15)};
    court(-1, BR, -75, -15, 400), court(-1, BR, -120, -97, 415);
    louvre_bands(p, R(5), BR, .5f, false), louvre_roof(p, false, BR + 20.6f, 3.6f, 7.8f);
    louvre_pavilion({-71, -86}, tS, 22, 21, BR, R(9), 3, 1, 0, 2, 13.5f, 460), louvre_pavilion(RV(-116, 8), tR, 19, 19, BR, R(9), 3, 9, 0, 2, 12.5f, 480);
    stacks(-80, -70, -20, 3, BR + 27), stacks(-112, -100, -20, 4, BR + 27);
    slab({{-66.5f, -2.5f}, {-66.5f, -120}, RV(-120), RV(-2.5f)}, -3, 28), solid({-66.5f, -3, -97}, {-60.5f, 23, -75}), slab({RV(-126, -1.5f), RV(-106.5f, -1.5f), RV(-106.5f, 17.5f), RV(-126, 17.5f)}, -3, 23);
  }
  if (part == 6) {
    const std::vector<vec2> p{RV(-15), RV(98), {-66.5f, 98}, {-66.5f, -15}};
    court(-1, BR, 15, 74, 500);
    louvre_bands(p, R(5), BR, .5f, false), louvre_roof(p, false, BR + 20.6f, 3.6f, 7.8f);
    louvre_pavilion({-72, 0}, tS, 30, 23, BR, R(8), 3, 1, 1, 1, 16.5f, 550), louvre_pavilion({-71, 86}, tS, 24, 21, BR, R(9), 3, 9, 0, 2, 13.5f, 570);
    stacks(-80, 20, 70, 3, BR + 27), stacks(-122, 20, 76, 4, BR + 27);
    slab({{-66.5f, 98}, {-66.5f, 2.4f}, RV(2.4f), RV(98)}, -3, 28);
    for (float s_ : {-1.f, 1.f}) solid({-67, -3, s_ < 0 ? -15.f : 2.4f}, {-60.5f, 25, s_ < 0 ? -2.4f : 15.f});
    slab({RV(-2.6f, -1.5f), RV(2.6f, -1.5f), {-60.5f, 2.6f}, {-60.5f, -2.6f}}, BR + 6.9f, 28), solid({-66.5f, -3, 74}, {-60.5f, 23, 98});
  }
  if (part == 14) {
    louvre_face(RV(-107), RV(-13), R(5), BR, 6, 430), louvre_face({-86, -120}, RV(-120, 10), R(5), BR, 6, 450);
    louvre_face(RV(13), RV(79), R(5), BR, 6, 520), louvre_face(RV(98, 14), {-80, 98}, R(5), BR, 6, 540);
    louvre_dormers(RV(-107), RV(-13), BR + 20.6f, 6, 3.6f, 2, 455), louvre_dormers(RV(13), RV(79), BR + 20.6f, 6, 3.6f, 2, 545), louvre_dormers(RV(98, 14), {-80, 98}, BR + 20.6f, 6, 3.6f, 2, 547);
    louvre_pavilion(RV(0, 9) + vec2{0, 1.15f}, tR, 26, 21, BR, R(8), 3, 1, 1, 1, 14.5f, 590), louvre_pavilion(RV(89, 9), tR, 20, 20, BR, R(9), 3, 3, 0, 2, 12.5f, 610);
    louvre_way({-60.5f, 0}, RV(0, -1.44f), 4.6f, BR + 6.8f, .11f);
    for (float s_ : {-1.f, 1.f}) slab({RV(s_ < 0 ? -13.f : 2.4f, -1.5f), RV(s_ < 0 ? -2.4f : 13.f, -1.5f), RV(s_ < 0 ? -2.4f : 13.f, 5), RV(s_ < 0 ? -13.f : 2.4f, 5)}, -3, 25);
    slab({RV(79, -1), RV(99, -1), RV(99, 19), RV(79, 19)}, -3, 23);
    lamp({-100, 6, 0}, vec3{1, .76f, .46f} * 8, 34);
  }
  if (part == 7 || part == 8) {
    const bool w = part == 8;
    const float z0 = w ? -15 : -120, z1 = w ? 98 : -15;
    const std::vector<vec2> p = w ? std::vector<vec2>{{66.5f, -15}, {66.5f, 98}, {125, 98}, {125, -15}} : std::vector<vec2>{{125, -15}, {125, -120}, {66.5f, -120}, {66.5f, -15}};
    if (w) court(1, BD, 15, 74, 700), louvre_face({80, 98}, QV(98, 14.5f), R(5), BD, 6, 720), louvre_dormers({80, 98}, {125, 98}, BD + 20.6f, 6, 3.6f, 2, 725);
    else court(1, BD, -75, -15, 730), court(1, BD, -120, -97, 745), louvre_face(QV(-120, 14), {86, -120}, R(5), BD, 6, 750), louvre_dormers({125, -120}, {86, -120}, BD + 20.6f, 6, 3.6f, 2, 755);
    louvre_bands(p, R(5), BD, .5f, false), louvre_roof(p, false, BD + 20.6f, 3.6f, 7.8f);
    m.st = louvre_wall(), m.quad({125, 8, z1}, {125, 8, z0}, {125, BD + 20.6f, z0}, {125, BD + 20.6f, z1});
    if (w) louvre_pavilion({72, 0}, tN, 30, 23, BD, R(8), 3, 1, 0, 1, 16.5f, 760), louvre_pavilion({71, 86}, tN, 24, 21, BD, R(9), 3, 3, 0, 2, 13.5f, 780);
    else louvre_pavilion({71, -86}, tN, 22, 21, BD, R(9), 3, 1, 0, 2, 13.5f, 790);
    if (w) stacks(80, 20, 70, 3, BD + 27), stacks(112, -8, 90, 5, BD + 27); else stacks(80, -70, -20, 3, BD + 27), stacks(112, -112, -20, 4, BD + 27);
    slab({{66.5f, z0}, {66.5f, z1}, {126, z1}, {126, z0}}, -3, 28);
    if (w) solid({60.5f, -3, -15}, {66.5f, 25, 15}), solid({60.5f, -3, 74}, {66.5f, 23, 98}); else solid({60.5f, -3, -97}, {66.5f, 23, -75});
  }
  if (part == 15) {
    louvre_wing(QV(98), QV(-108), 14, R(6), {}, 0, 7.2f, 7.2f, 1, 6.6f, 800), louvre_gables(QV(98), QV(-108), 14.8f, 7.2f, 0);
    louvre_pavilion(QV(-114, 7.6f), tQ, 13, 16.5f, 0, R(14), 2, 7, 0, 2, 9, 840);
    slab({QV(98), QV(-108), QV(-108, 15), QV(98, 15)}, -3, 20), slab({QV(-107, -.8f), QV(-120.5f, -.8f), QV(-120.5f, 16), QV(-107, 16)}, -3, 22);
  }

  // ---- the two long arms to the Tuileries ----
  if (part == 9) {
    louvre_wing(RV(99), RV(152), 15, R(6), R(6), BR, 7.2f, 7.2f, 1, 6.8f, 900), louvre_gables(RV(99), RV(152), BR + 14.8f, 7.2f, 0);
    louvre_gables(RV(152, 15), RV(99, 15), BR + 14.8f, 7.2f, 1);
    louvre_wing(RV(178), RV(215), 15, R(6), R(6), BR, 7.2f, 7.2f, 1, 6.8f, 930), louvre_gables(RV(178), RV(215), BR + 14.8f, 7.2f, 0), louvre_gables(RV(215, 15), RV(178, 15), BR + 14.8f, 7.2f, 1);
    louvre_gates(RV(165, 7.5f), tW, 26, 18, BR, 950);
    slab({RV(99), RV(152.5f), RV(152.5f, 15), RV(99, 15)}, -3, 20), slab({RV(177.5f), RV(215), RV(215, 15), RV(177.5f, 15)}, -3, 20);
  }
  if (part == 11) {
    louvre_wing(QV(158), QV(98), 14, R(6), R(6), 0, 7.2f, 7.2f, 1, 6.6f, 1000), louvre_gables(QV(158), QV(98), 14.8f, 7.2f, 0), louvre_gables(QV(98, 14), QV(158, 14), 14.8f, 7.2f, 1);
    louvre_pavilion(QV(164, 7), tQ, 13, 17, 0, R(14), 2, 5, 0, 2, 11, 1030), louvre_pavilion(QV(210, 7), tQ, 13, 17, 0, R(14), 2, 5, 0, 2, 11, 1040);
    louvre_gates(QV(187, 7), tQ, 33, 16, 0, 1050);
    slab({QV(98), QV(170.4f), QV(170.4f, 14), QV(98, 14)}, -3, 20), slab({QV(203.6f), QV(217), QV(217, 14), QV(203.6f, 14)}, -3, 20);
  }
  if (part == 10 || part == 12) {
    const bool n = part == 10;
    const float B = n ? .4f : .3f, D = 27, z0 = n ? 215 : 216.5f, z1 = 334;
    const vec2 a = n ? RV(z0) : QV(z1), b = n ? RV(z1) : QV(z0), u = norm(b - a), k_{-u.y, u.x}, c = b - k_ * D, d = a - k_ * D;
    louvre_wing(a, b, D, R(7), R(7), B, 6.5f, 6.5f, 2, 7.6f, 1100 + n * 60);
    const vec2 e0 = n ? a : b, e1 = n ? d : c;  // the end to the narrow arm
    louvre_face(n ? e1 : e0, n ? e0 : e1, R(7), B, 5.9f, 1230);
    for (int i = 0; i < 5; i++) { const vec2 q = a + (b - a) * ((i + .5f) / 5) - k_ * (D * .5f); louvre_stack(q.x, q.y, B + 25.5f, B + 31.5f, 2.2f, .8f); }
    const float zp = 347, w = 30, dp = 36;
    const vec2 p = n ? RV(zp, dp * .5f - 1.5f) : QV(zp, dp * .5f - 1.5f);
    louvre_pavilion(p, n ? tW : tQ, w, dp, B, R(11), 4, n ? 7 : 13, 0, 2, 17.5f, 1250 + n * 40);
    slab({a, b, c, d}, -3, 27);
    solidTurned({p.x, 0, p.y}, w * .5f, dp * .5f, n ? tW : tQ, -4, 40);
  }
}
// Over each bay of the long galleries a flat gable at the edge of the roof, by turns pointed and curved.
void louvre_gables(vec2 a, vec2 b, float y, float bay, int odd) {
  const vec2 d = b - a;
  const float L = len(d);
  const int n = std::max(1, (int)roundf(L / bay));
  const float P = L / n;
  Turned t(*this, {a.x, y, a.y}, atan2f(d.y, d.x));
  for (int i = 0; i < n; i++) {
    const float c = (i + .5f) * P, w = P * .43f, h = 2.1f;
    const bool round_ = (i + odd) & 1;
    const int seg = round_ ? (nr ? 8 : 4) : 2;
    std::vector<vec2> top;
    for (int j = 0; j <= seg; j++) { const float s_ = 1 - 2.f * j / seg; top.push_back({c + s_ * w, .1f + h * (round_ ? sqrtf(std::max(0.f, 1 - s_ * s_ * .96f)) - .2f + .2f * (1 - fabsf(s_)) : 1 - fabsf(s_))}); }
    m.st = louvre_shade();
    const float fz = nr ? .05f : .5f, up = nr ? 0 : .34f;
    std::vector<vec3> f{{c - w, 0, fz}, {c + w, 0, fz}};
    for (vec2 v : top) if (v.y > .12f) f.push_back({v.x, v.y + up, fz});
    sheet(f);
    m.st = louvre_trim();
    for (int j = 0; j < seg; j++) {
      const vec2 u = top[j], v = top[j + 1];
      if (nr) m.quad({v.x, v.y, .55f}, {u.x, u.y, .55f}, {u.x, u.y + .34f, .55f}, {v.x, v.y + .34f, .55f});
      m.quad({v.x, v.y + .34f, .55f}, {u.x, u.y + .34f, .55f}, {u.x, u.y + .34f, -1.6f}, {v.x, v.y + .34f, -1.6f});
      if (nr) m.quad({u.x, u.y, .55f}, {v.x, v.y, .55f}, {v.x, v.y, .05f}, {u.x, u.y, .05f});
    }
    if (nr) { m.ball({c, h * .42f, .1f}, {.55f, .6f, .22f}, 7, 4); for (float s_ : {-1.f, 1.f}) m.ball({c + s_ * 1.15f, h * .26f, .1f}, {.75f, .34f, .2f}, 5, 3); }
  }
}
// Three great arches side by side for carriages, a storey and a carved group over them; turned like a pavilion.
void louvre_gates(vec2 c, float turn, float w, float d, float B, int id) {
  const vec2 X_{cosf(turn), sinf(turn)}, Z_{-sinf(turn), cosf(turn)};
  auto P = [&](float x, float z) { return c + X_ * x + Z_ * z; };
  const auto &R = louvre_rows(13);
  const std::vector<vec2> q{P(-w * .5f, d * .5f), P(w * .5f, d * .5f), P(w * .5f, -d * .5f), P(-w * .5f, -d * .5f)};
  const float H = R[1].y1, y = B + H, p = w / 3, aw = R[0].w;
  louvre_face(q[0], q[1], R, B, p, id, -2), louvre_face(q[2], q[3], R, B, p, id + 9, -2);
  for (int e = 1; e < 4; e += 2) m.st = louvre_wall(), m.quad({q[e].x, -3, q[e].y}, {q[(e + 1) % 4].x, -3, q[(e + 1) % 4].y}, {q[(e + 1) % 4].x, y, q[(e + 1) % 4].y}, {q[e].x, y, q[e].y});
  louvre_bands(q, R, B, .8f, true), louvre_roof(q, true, y, 4.2f, 6.2f);
  for (int i = -1; i <= 1; i++) {
    louvre_way(P(i * p, d * .5f), P(i * p, -d * .5f), aw, B + R[0].head);
  }
  for (int i = 0; i < 4; i++) {
    const float x0 = i == 0 ? -w * .5f : (i - 2) * p + aw * .5f, x1 = i == 3 ? w * .5f : (i - 1) * p - aw * .5f;
    const vec2 k_ = P((x0 + x1) * .5f, 0);
    solidTurned({k_.x, 0, k_.y}, (x1 - x0) * .5f, d * .5f, turn, -3, y);
  }
  solidTurned({c.x, 0, c.y}, w * .5f, d * .5f, turn, B + R[0].head + .2f, y);
  for (int e = 0; e < 2; e++) {  // the group over the middle
    Turned t(*this, {c.x, y, c.y}, turn + e * PI);
    m.st = louvre_trim();
    box({-4.2f, 0, d * .5f - 2}, {4.2f, 2.6f, d * .5f + .4f}, 4), box({-4.7f, 2.6f, d * .5f - 2.2f}, {4.7f, 3.1f, d * .5f + .8f});
    if (nr) figure({0, 3.1f, d * .5f - .6f}, 3.6f, 0, RIDER), louvre_man({-2.9f, 3.1f, d * .5f - .4f}, 2.5f, -.3f, 1), louvre_man({2.9f, 3.1f, d * .5f - .4f}, 2.5f, .3f, 2);
    else box({-.8f, 3.1f, d * .5f - 1.4f}, {.8f, 6.2f, d * .5f}, 4);
  }
  lamp({P(p * .5f, 0).x, B + 6.2f, P(p * .5f, 0).y}, vec3{1, .76f, .46f} * 7, 26);
}
