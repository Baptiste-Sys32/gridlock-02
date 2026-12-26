// The Hotel de Ville, the city hall of Paris, rebuilt from 1874 to 1882 after the old palace of the Renaissance: a front of 143 m to the square in the west (z), 80 m deep, four pavilions with steep roofs
// on each long side, statues between the windows, the clock and the slender bell turret in the middle, knights of copper on the ridge. The three courts inside are closed with low roofs.
//   part 0 the middle of the front with its two gates and the turret; 1 and 2 the left and the right end from front to back; 3 the middle of the back and the courts; 4 the square with its two fountains.
struct hoteldeville_Row {
  float y0, y1, w, sill, head;  // one storey: its foot and top, the width of its openings, where they begin and end
  bool round;
  float band;  // the entablature at its top
  int pier;    // between two openings 0: pilasters, 1: columns; + 2: with a statue
};
typedef std::vector<hoteldeville_Row> hoteldeville_Rows;
static const hoteldeville_Rows &hoteldeville_rows(int kind) {
  static const hoteldeville_Rows T[] = {
    // 0: the long fronts, two storeys
    {{0, 8.0f, 2.2f, 2.0f, 6.4f, true, .9f, 0}, {8.0f, 16.6f, 2.2f, 9.6f, 13.5f, false, 1.4f, 3}},
    // 1: the sides, plainer
    {{0, 8.0f, 2.1f, 2.0f, 6.4f, true, .9f, 0}, {8.0f, 16.6f, 2.1f, 9.6f, 13.5f, false, 1.4f, 2}},
    // 2: the corner pavilions
    {{0, 8.0f, 1.9f, 2.0f, 6.3f, true, .9f, 0}, {8.0f, 16.6f, 1.9f, 9.6f, 13.5f, false, 1.1f, 3}, {16.6f, 23.4f, 1.9f, 18.0f, 21.4f, true, 1.5f, 0}},
    // 3: the pavilions over the gates
    {{0, 8.0f, 4.4f, -3, 6.9f, true, .9f, 1}, {8.0f, 16.6f, 3.2f, 9.6f, 14.6f, true, 1.1f, 3}, {16.6f, 23.4f, 2.8f, 17.9f, 21.6f, true, 1.5f, 3}},
    // 4: the great hall at the back
    {{0, 8.0f, 2.3f, 2.0f, 6.4f, true, .9f, 0}, {8.0f, 16.6f, 3.2f, 9.4f, 14.8f, true, 1.4f, 1}}};
  return T[kind];
}
static Finish hoteldeville_wall() { return stone(0xd2c9b5, .5f, .019f); }
static Finish hoteldeville_trim() { return carved(0xe0d9c9, .021f); }
static Finish hoteldeville_shade() { return carved(0xb4a993, .017f); }

// A front from a to b (x, z), left to right as seen from outside, n openings wide. What stands between two of them follows from the room there: a statue in a niche between two columns, two pilasters, or one.
// door: this opening of the ground floor is a door on a stair.
void hoteldeville_face(vec2 a, vec2 b, int n, const hoteldeville_Rows &R, int id, int door = -1) {
  const vec2 d = b - a;
  const float L = len(d), P = L / n, foot = -3;
  Turned t(*this, {a.x, 0, a.y}, atan2f(d.y, d.x));
  const Finish wall = hoteldeville_wall(), trim = hoteldeville_trim(), shade = hoteldeville_shade();
  for (auto &r : R) {
    const bool gate = r.sill < -1, low = r.y0 < .1f;
    const float spring = r.round ? r.head - r.w * .5f : r.head, y0 = low ? foot : r.y0, deep = gate ? 1.5f : .5f;
    if (!nr) m.st = wall, m.quad({0, y0, 0}, {L, y0, 0}, {L, r.y1, 0}, {0, r.y1, 0});
    for (int i = 0; i < n; i++) {
      const float c = (i + .5f) * P, w = r.w * .5f;
      const bool in = low && i == door;
      const float sill = in ? 1.1f : r.sill;
      m.st = wall;
      if (nr) garenord_wall(c - P * .5f, c + P * .5f, y0, [&](float) { return r.y1; }, 0, c, r.w, sill, spring, deep, r.round ? 10 : 0);
      if (gate || in) {  // two leaves of oak, a grille over them
        const float z = nr ? -deep : .16f, y = gate ? foot : sill;
        m.st = wood(0x5b3d28), m.quad({c - w, y, z}, {c + w, y, z}, {c + w, spring, z}, {c - w, spring, z});
        if (nr) {
          const float y_ = gate ? garenord_land({c, 0, 0}) : sill;
          m.st = wood(0x442c1c);
          for (float s_ : {-1.f, 1.f})
            for (int j = 0; j < 3; j++) { const float h = (spring - y_ - .3f) / 3; box({c + s_ * w * .5f - w * .36f, y_ + .25f + j * h, z}, {c + s_ * w * .5f + w * .36f, y_ + .05f + (j + 1) * h, z + .07f}, 16); }
          m.st = trim, box({c - w, spring - .15f, z}, {c + w, spring + .2f, z + .3f}, 16 | 1 | 2);
        }
        Finish g_ = dark(0x2c3034);
        archPane(c, r.w, spring - .02f, spring, z, g_);
        if (nr) m.st = iron(0x2a2e30), garenord_ring(c, spring, w * .45f, w * .52f, z, z + .08f, 8);
        if (nr) for (int j = 1; j < 6; j++) { const float q = PI * j / 6; garenord_bar({c + cosf(q) * w * .5f, spring + sinf(q) * w * .5f}, {c + cosf(q) * w, spring + sinf(q) * w}, .07f, z, z + .08f); }
      } else louvre_pane(c, sill, r.w, r.head - sill, nr ? -deep : .16f, r.round, id + i * 5 + (int)r.y0 * 3);
      if (!nr) continue;
      m.st = trim;
      if (r.round) {
        louvre_ring({c, spring, 0}, w, .36f, .14f, 8), box({c - .26f, r.head - .08f, 0}, {c + .26f, r.head + .66f, .30f}, 16);
        for (float s_ : {-1.f, 1.f}) box({c + s_ * (w + .20f) - .20f, spring - .32f, 0}, {c + s_ * (w + .20f) + .20f, spring, .20f}, 16);
        if (!low) for (float s_ : {-1.f, 1.f}) box({c + s_ * (w + .16f) - .16f, sill, 0}, {c + s_ * (w + .16f) + .16f, spring - .32f, .12f}, 16 | 4 | 8);
      } else {
        for (float s_ : {-1.f, 1.f}) box({c + s_ * (w + .16f) - .16f, sill, 0}, {c + s_ * (w + .16f) + .16f, r.head, .14f}, 16 | 4 | 8);
        box({c - w - .34f, r.head, 0}, {c + w + .34f, r.head + .34f, .14f}, 16 | 8);
        louvre_cap(c, r.head + .34f, r.w + 1.3f, i & 1 ? LV_CURVED : LV_POINTED);
        garenord_bar({c, sill}, {c, r.head}, .17f, -deep, -deep + .24f), garenord_bar({c - w, sill + (r.head - sill) * .64f}, {c + w, sill + (r.head - sill) * .64f}, .17f, -deep, -deep + .24f);  // the cross of stone in it
      }
      if (!gate && !in) box({c - w - .42f, sill - .28f, 0}, {c + w + .42f, sill, .28f}, 16 | 4);
      if (!low && sill - r.y0 > 1.2f) box({c - w - .1f, r.y0 + .25f, 0}, {c + w + .1f, sill - .45f, .10f}, 16 | 4);
    }
    for (int i = 0; i <= n; i++) {  // the piers
      const float g_ = r.w * .5f + .45f, l = i ? (i - .5f) * P + g_ : 0, q = i < n ? (i + .5f) * P - g_ : L, c = (l + q) * .5f, half = (q - l) * .5f, top = r.y1 - r.band;
      m.st = trim;
      if (low) box({i ? l - .3f : 0, foot, 0}, {i < n ? q + .3f : L, 1.15f, .24f}, 16 | 4);  // the plinth of the house
      if (half < .4f) continue;
      const bool two = half > 1.2f, col = r.pier & 1;
      const float off = two ? std::min(half - .42f, 1.4f) : 0, rad = .29f, f = low ? 1.15f : r.y0 + .95f;
      if (!nr) {
        const float w = off + .36f;
        m.quad({c - w, low ? foot : r.y0, .22f}, {c + w, low ? foot : r.y0, .22f}, {c + w, top, .22f}, {c - w, top, .22f});
        if (two && r.pier > 1) m.st = carved(0xc9bfab, .018f), m.quad({c - off * .5f, f, .36f}, {c + off * .5f, f, .36f}, {c + off * .4f, f + 3.8f, .36f}, {c - off * .4f, f + 3.8f, .36f});
        continue;
      }
      if (!low && (col || two)) box({c - off - .42f, r.y0, 0}, {c + off + .42f, f, col ? rad * 2.6f : .34f}, 16 | 4);
      for (int k_ = 0; k_ < (two ? 2 : 1); k_++) {
        const float x = c + (k_ ? off : -off);
        if (col) { louvre_column({x, f, rad * 1.25f}, rad, top - f); continue; }
        box({x - .30f, f, 0}, {x + .30f, top - .55f, .20f}, 16 | 4 | 8), box({x - .40f, top - .55f, 0}, {x + .40f, top, .34f}, 16 | 8);
      }
      if (!two || r.pier < 2) continue;
      const float w = std::min(1.5f, off * 2 - .72f), h = 3.2f, y = f + .35f;  // the niche with its man or woman of fame
      m.st = shade, sheet({{c - w * .5f, y, .05f}, {c + w * .5f, y, .05f}, {c + w * .5f, y + h - w * .5f, .05f}, {c + w * .35f, y + h - w * .15f, .05f}, {c, y + h, .05f}, {c - w * .35f, y + h - w * .15f, .05f}, {c - w * .5f, y + h - w * .5f, .05f}});
      m.st = trim, louvre_ring({c, y + h - w * .5f, 0}, w * .5f, .17f, .16f, 5);
      box({c - w * .5f, y - .35f, 0}, {c + w * .5f, y, .72f}, 16);
      louvre_man({c, y + .18f, .40f}, 2.45f, ((i * 7 + id) % 5 - 2) * .1f, i * 5 + id);
    }
  }
}
void hoteldeville_bands(const std::vector<vec2> &p, const hoteldeville_Rows &R, float out, bool ring) {
  louvre_Rows q;
  for (auto &r : R) q.push_back({r.y0, r.y1, 0, 0, 0, 0, 0, 0, r.band});
  louvre_bands(p, q, 0, out, ring);
}
// A great dormer of stone over a front whose face is at z of the present frame: a window between pilasters, a small temple with a round window on it, scrolls and needles beside it.
void hoteldeville_dormer(float c, float y, float z, float w, float h, int id) {
  const Finish trim = hoteldeville_trim();
  const float a = w * .5f, y1 = y + h * .56f, y2 = y + h * .82f, b = a * .56f;
  m.st = hoteldeville_wall();
  box({c - a, y, z - 3.4f}, {c + a, y1, z}, 16 | 4 | 8), box({c - b, y1, z - 3.0f}, {c + b, y2, z - .1f}, 16 | 4);
  { Turned t(*this, {0, y, z}); louvre_pane(c, h * .08f, w * .42f, h * .40f, nr ? .03f : .16f, true, id); }
  m.st = trim;
  if (!nr) {
    box({c - a - .3f, y1 - .3f, z - 3.4f}, {c + a + .3f, y1 + .25f, z + .4f}, 16 | 4);
    sheet({{c - b - .4f, y2, z + .2f}, {c + b + .4f, y2, z + .2f}, {c, y + h * 1.06f, z + .2f}}), sheet({{c + b + .4f, y2, z - .4f}, {c - b - .4f, y2, z - .4f}, {c, y + h * 1.06f, z - .4f}});
    return;
  }
  { Turned t(*this, {0, 0, z}); louvre_ring({c, y + h * .48f - w * .21f, 0}, w * .21f, .22f, .14f, 7); }
  for (float s_ : {-1.f, 1.f}) {
    box({c + s_ * (a - .30f) - .30f, y, z}, {c + s_ * (a - .30f) + .30f, y1 - .4f, z + .24f}, 16 | 4 | 8);
    const float x0 = c + s_ * b, x1 = c + s_ * (a - .1f);  // a scroll down to the side
    std::vector<vec3> p{{x0, y1 + .2f, z - .25f}, {x1, y1 + .2f, z - .25f}, {lerp(x0, x1, .45f), lerp(y1, y2, .42f), z - .25f}, {x0, y2 - .2f, z - .25f}}, q;
    if (s_ < 0) std::reverse(p.begin(), p.end());
    sheet(p);
    for (int i = 3; i >= 0; i--) q.push_back(p[i] - vec3{0, 0, .6f});
    sheet(q);
    for (int i = 0; i < 4; i++) { const vec3 u = p[i], v = p[(i + 1) % 4]; if (std::max(u.y, v.y) > y1 + .3f) m.quad(v, u, u - vec3{0, 0, .6f}, v - vec3{0, 0, .6f}); }
    lathe({c + s_ * (a - .1f), y1 + .15f, z - .1f}, {{.24f, 0}, {.20f, .5f}, {.30f, .65f}, {.10f, 1.6f}, {0, 2.2f}}, 6);
  }
  box({c - a - .32f, y1 - .4f, z - 3.4f}, {c + a + .32f, y1 + .2f, z + .45f}, 16);
  { Turned t(*this, {0, 0, z - .1f}); m.st = dark(), m.cyl({c, (y1 + y2) * .5f + .1f, -.1f}, {c, (y1 + y2) * .5f + .1f, .04f}, b * .42f, b * .42f, 10), m.st = trim, louvre_ring({c, (y1 + y2) * .5f + .1f, 0}, b * .40f, .2f, .13f, 10, 0, TAU); louvre_cap(c, y2, b * 2 + .7f, LV_CURVED, .5f); }
  box({c - b - .2f, y2 - .02f, z - 2.6f}, {c + b + .2f, y2 + .28f, z - .1f}, 32 | 4);
  lathe({c, y2 + .3f + (b * 2 + .7f) * .24f, z + .05f}, {{.22f, 0}, {.26f, .4f}, {.10f, .7f}, {0, 1.7f}}, 6);
}
// A pavilion from (x0, z0) to (x1, z1): on each side n[e] openings, none: a bare wall; e: 0 front, 1 right, 2 back, 3 left. A steep roof with a stone dormer over each of these fronts, a pair of tall chimneys.
void hoteldeville_pavilion(float x0, float z0, float x1, float z1, const hoteldeville_Rows &R, std::array<int, 4> n, bool stacksX, int id) {
  const std::vector<vec2> q{{x0, z1}, {x1, z1}, {x1, z0}, {x0, z0}};
  const float Y = R.back().y1, hx = (x1 - x0) * .5f, hz = (z1 - z0) * .5f, rise = 13.2f;
  for (int e = 0; e < 4; e++) {
    const vec2 a = q[e], b = q[(e + 1) % 4];
    if (n[e]) hoteldeville_face(a, b, n[e], R, id + e * 17);
    else m.st = hoteldeville_wall(), m.quad({a.x, -3, a.y}, {b.x, -3, b.y}, {b.x, Y, b.y}, {a.x, Y, a.y});
  }
  hoteldeville_bands(q, R, .52f, true);
  Turned t(*this, {(x0 + x1) * .5f, Y, (z0 + z1) * .5f});
  const float run = std::min(hx, hz) - 2.6f, tx = hx - .3f - run, tz = hz - .3f - run;
  static const vec2 STEEP[] = {{0, 0}, {.10f, .06f}, {.42f, .44f}, {1, 1}};
  std::vector<vec2> prof;
  for (int i = 0; i < 4; i++) if (nr || i != 1) prof.push_back({-run * STEEP[i].x, rise * STEEP[i].y});
  m.st = slate(0x59626e), mould({{-hx + .3f, hz - .3f}, {hx - .3f, hz - .3f}, {hx - .3f, -hz + .3f}, {-hx + .3f, -hz + .3f}}, prof, true);
  m.st = zinc(0x8f979d);
  for (float sx : {-1.f, 1.f})
    for (float sz : {-1.f, 1.f})
      for (size_t i = 0; i + 1 < prof.size(); i++) {
        auto k_ = [&](vec2 v) { return vec3{sx * (hx - .3f + v.x), v.y, sz * (hz - .3f + v.x)}; };
        if (nr) { m.cyl(k_(prof[i]), k_(prof[i + 1]), .26f, .24f, 5, false); continue; }
        const vec3 a = k_(prof[i]) + vec3{sx, .5f, sz} * .2f, b = k_(prof[i + 1]) + vec3{sx, .5f, sz} * .2f, w = vec3{sz, 0, -sx} * .38f;
        m.quad(a - w, a + w, b + w, b - w);
      }
  box({-tx - .45f, rise - .3f, -tz - .45f}, {tx + .45f, rise + .4f, tz + .45f}, 4);
  if (nr) {  // the crest of iron, a needle on each corner
    const vec2 k_[4] = {{-tx, tz}, {tx, tz}, {tx, -tz}, {-tx, -tz}};
    for (int e = 0; e < 4; e++) {
      const vec2 a = k_[e], b = k_[(e + 1) % 4];
      const float u = std::max(1.f, roundf(len(b - a) / 1.1f));
      m.st = lattice(0x3a4046, .12f);
      panel({a.x, rise + .4f, a.y}, {b.x, rise + .4f, b.y}, {b.x, rise + 1.5f, b.y}, {a.x, rise + 1.5f, a.y}, 0, 0, u, 1), panel({b.x, rise + .4f, b.y}, {a.x, rise + .4f, a.y}, {a.x, rise + 1.5f, a.y}, {b.x, rise + 1.5f, b.y}, 0, 0, u, 1);
      m.st = zinc(0x8f979d), lathe({a.x, rise + .4f, a.y}, {{.16f, 0}, {.13f, .9f}, {.30f, 1.2f}, {.10f, 1.6f}, {0, 3.4f}}, 6);
    }
  } else m.st = zinc(0x6a7178), box({-tx, rise + .4f, -tz}, {tx, rise + 1.2f, tz}, 4);
  for (int e = 0; e < 4; e++) {
    if (!n[e]) continue;
    Turned p(*this, {0, 0, 0}, -PI / 2 * e);
    const float W = e & 1 ? hz : hx, Z = e & 1 ? hx : hz;
    hoteldeville_dormer(0, 0, Z + .1f, 4.8f, 7.6f, id + e * 5);
    if (!nr) continue;
    m.st = hoteldeville_trim();
    for (float s_ : {-1.f, 1.f}) {
      box({s_ * (W - .75f) - .62f, 0, Z - .9f}, {s_ * (W - .75f) + .62f, 1.1f, Z + .35f}, 4), louvre_man({s_ * (W - .75f), 1.28f, Z - .25f}, 2.7f, 0, e + (s_ > 0 ? 2 : 1));
      box({std::min(s_ * 2.5f, s_ * (W - 1.4f)), 0, Z - .1f}, {std::max(s_ * 2.5f, s_ * (W - 1.4f)), .95f, Z + .15f}, 4);
    }
  }
  for (float s_ : {-1.f, 1.f}) stacksX ? louvre_stack(s_ * (hx - run * .50f), -.4f, rise * .2f, rise + 2.4f, .65f, 1.45f) : hoteldeville_stack(-.4f, s_ * (hz - run * .50f), rise * .2f, rise + 2.4f);
}
void hoteldeville_stack(float x, float z, float y0, float y1) {
  Turned t(*this, {x, 0, z}, PI / 2);
  louvre_stack(0, 0, y0, y1, .65f, 1.45f);
}
// The roof of a wing behind the front from a to b, D deep, with a stone rail along its edge and n dormers. on: how far it runs on into what stands at its ends.
void hoteldeville_roof(vec2 a, vec2 b, float y, float run, float rise, float D, int n, int id, float on = 3) {
  const vec2 u = norm(b - a), o{-u.y, u.x}, A = a - u * on, B = b + u * on;
  const std::vector<vec2> prof{{-.7f, y}, {-.7f - run * .42f, y + rise * .56f}, {-.7f - run, y + rise}};
  m.st = slate(0x59626e), mould({A, B}, prof, false), mould({B - o * D, A - o * D}, prof, false);
  const vec2 p = A - o * (run + .7f), q = B - o * (run + .7f), r = B - o * (D - run - .7f), s_ = A - o * (D - run - .7f);
  m.st = zinc(0x8f979d);
  m.quad({p.x, y + rise, p.y}, {q.x, y + rise, q.y}, {r.x, y + rise, r.y}, {s_.x, y + rise, s_.y});
  const float t0 = -.7f - run;
  mould({A, B}, {{t0 + .3f, y + rise - .4f}, {t0 + .35f, y + rise + .3f}, {t0 - .35f, y + rise + .3f}}, false);
  m.quad({A.x, y + .02f, A.y}, {B.x, y + .02f, B.y}, {B.x - o.x * .8f, y + .02f, B.y - o.y * .8f}, {A.x - o.x * .8f, y + .02f, A.y - o.y * .8f});
  louvre_rail(a - o * .05f, b - o * .05f, y, 1.15f);
  Turned t(*this, {a.x, y, a.y}, atan2f(u.y, u.x));
  const float L = len(b - a);
  for (int i = 0; i < n; i++) {
    const float c = (i + .5f) * L / n;
    if (id >= 0 && !(nr || n < 6 || i % 2 == 0)) continue;
    louvre_dormers_at(c, .1f, -.55f, 1.35f, 4.3f, abs(id) + i * 3);
    if (nr) m.st = hoteldeville_trim(), lathe({c, 5.35f, -.4f}, {{.16f, 0}, {.22f, .3f}, {.08f, .6f}, {0, 1.4f}}, 5);
  }
}
// The bell turret on the ridge, standing at c on the roof: a square base, two open storeys one over the other, a dome and a needle whose tip is y1 over the street.
void hoteldeville_turret(vec3 c, float y1) {
  const Finish lead_ = lead(0x8a9298), trim = hoteldeville_trim(), gold_ = gold(.012f);
  const float h = y1 - c.y, a = 2.75f;
  Turned t(*this, c);
  m.st = trim;
  box({-a, -2, -a}, {a, h * .16f, a}, 4 | 8), box({-a - .3f, h * .16f, -a - .3f}, {a + .3f, h * .16f + .5f, a + .3f});
  auto storey = [&](float y0, float y2, float r, int n, float th) {  // posts in a ring, round heads between them, a cornice
    const float H = y2 - y0;
    m.st = trim;
    for (int i = 0; i < n; i++) {
      const float t0 = TAU * (i + .5f) / n, x = cosf(t0) * r, z = sinf(t0) * r;
      if (nr) lathe({x, y0, z}, {{th * 1.3f, 0}, {th * 1.3f, .25f}, {th, .35f}, {th * .85f, H * .70f}, {th * 1.35f, H * .78f}}, 6);
      else m.cyl({x, y0, z}, {x, y0 + H * .78f, z}, th * 1.25f, th * 1.25f, 4, false);
      const float t1 = TAU * (i + 1.5f) / n;
      const vec3 A{x, 0, z}, B{cosf(t1) * r, 0, sinf(t1) * r}, T = norm(B - A), O{T.z, 0, -T.x};
      const float w = len(B - A);
      Turned q(*this, (A + B) * .5f, atan2f(-T.z, -T.x));
      const int S_ = nr ? 6 : 1;
      for (float z_ : {th * .8f, -th * .8f}) {
        if (!nr && z_ < 0) continue;
        Turned f(*this, {0, 0, 0}, z_ > 0 ? 0 : PI);
        for (int j = 0; j < S_; j++) {
          const vec2 u = arch((float)j / S_, w - th * 1.6f, false), v = arch((j + 1.f) / S_, w - th * 1.6f, false);
          const float s0 = y0 + H * .72f, k_ = std::min(1.f, H * .2f / ((w - th * 1.6f) * .5f)), d = fabsf(z_);
          m.quad({u.x, s0 + u.y * k_, d}, {v.x, s0 + v.y * k_, d}, {v.x, y2, d}, {u.x, y2, d});
          if (nr && z_ > 0) m.quad({u.x, s0 + u.y * k_, -d}, {v.x, s0 + v.y * k_, -d}, {v.x, s0 + v.y * k_, d}, {u.x, s0 + u.y * k_, d});
        }
        m.quad({-w * .5f, y0 + H * .72f, fabsf(z_)}, {-w * .5f + th * .8f, y0 + H * .72f, fabsf(z_)}, {-w * .5f + th * .8f, y2, fabsf(z_)}, {-w * .5f, y2, fabsf(z_)}), m.quad({w * .5f - th * .8f, y0 + H * .72f, fabsf(z_)}, {w * .5f, y0 + H * .72f, fabsf(z_)}, {w * .5f, y2, fabsf(z_)}, {w * .5f - th * .8f, y2, fabsf(z_)});
      }
    }
    lathe({0, y2, 0}, {{r * .4f, -.02f}, {r + th, 0}, {r + th * 1.9f, .28f}, {r + th * 1.9f, .5f}, {r * .7f, .6f}}, nr ? n * 2 : n);
  };
  const float y0 = h * .16f + .5f, y2 = h * .47f, y3 = h * .58f, y4 = h * .78f, y5 = h * .88f;
  m.st = lead_, lathe({0, y0, 0}, {{2.75f, 0}, {2.75f, .35f}, {0, .4f}}, 8);
  storey(y0 + .3f, y2, 2.2f, 8, .30f);
  if (nr) {  // needles on the corners of the base
    m.st = trim;
    for (float x : {-1.f, 1.f}) for (float z : {-1.f, 1.f}) lathe({x * (a - .1f), y0, z * (a - .1f)}, {{.32f, 0}, {.28f, .8f}, {.42f, 1.0f}, {.14f, 2.4f}, {0, 3.8f}}, 6);
  }
  m.st = lead_, lathe({0, y2 + .5f, 0}, {{2.3f, 0}, {2.15f, (y3 - y2) * .3f}, {1.75f, (y3 - y2) * .62f}, {1.45f, y3 - y2 - .5f}, {1.6f, y3 - y2 - .3f}, {0, y3 - y2 - .2f}}, nr ? 16 : 8);
  storey(y3 + .3f, y4, 1.2f, nr ? 8 : 4, .19f);
  m.st = lead_, lathe({0, y4 + .5f, 0}, {{1.5f, 0}, {1.42f, (y5 - y4) * .35f}, {.95f, (y5 - y4) * .72f}, {.35f, y5 - y4 - .3f}, {.42f, y5 - y4 - .1f}, {.16f, y5 - y4 + .4f}, {.05f, h - y4 - .6f}}, nr ? 12 : 6);
  if (nr) m.st = gold_, m.ball({0, y5 + .6f, 0}, {.36f, .36f, .36f}, 8, 6), m.ball({0, h, 0}, {.14f, .2f, .14f}, 6, 4), box({-.5f, h - .9f, -.03f}, {.5f, h - .55f, .03f});
}
// The great clock over the middle of the front, on the roof edge at y with its face at z: the Seine and the Marne lie beside it, the city sits on top.
void hoteldeville_clock(float y, float z) {
  const Finish trim = hoteldeville_trim(), wall = hoteldeville_wall(), shade = hoteldeville_shade();
  m.st = wall, box({-4.1f, y, z - 5}, {4.1f, y + 6.6f, z}, 16 | 4 | 8), box({-2.7f, y + 7.2f, z - 4}, {2.7f, y + 10.2f, z - .3f}, 16 | 4 | 8);
  m.st = trim, box({-4.5f, y + 6.6f, z - 5}, {4.5f, y + 7.2f, z + .7f}, 16);
  const int n = nr ? 10 : 4;
  std::vector<vec3> f{{-2.7f, y + 10.2f, z - .3f}, {2.7f, y + 10.2f, z - .3f}}, g_{{2.7f, y + 10.2f, z - 1.6f}, {-2.7f, y + 10.2f, z - 1.6f}};
  auto rim = [&](int i, float r) { const float q = PI * i / n; return vec2{cosf(q) * (2.7f + r), y + 10.2f + sinf(q) * (1.5f + r)}; };
  for (int i = 1; i < n; i++) f.push_back({rim(i, 0).x, rim(i, 0).y, z - .3f}), g_.push_back({-rim(i, 0).x, rim(i, 0).y, z - 1.6f});
  m.st = shade, sheet(f), m.st = trim, sheet(g_);
  for (int i = 0; i < n; i++) { const vec2 a = rim(i, 0), b = rim(i + 1, 0), A = rim(i, .5f), B = rim(i + 1, .5f); m.quad({a.x, a.y, z + .15f}, {A.x, A.y, z + .15f}, {B.x, B.y, z + .15f}, {b.x, b.y, z + .15f}), m.quad({A.x, A.y, z + .15f}, {A.x, A.y, z - 1.6f}, {B.x, B.y, z - 1.6f}, {B.x, B.y, z + .15f}); }
  if (nr) m.st = trim, garenord_ring(0, y + 3.7f, 1.62f, 2.0f, z, z + .28f, 24, 0, TAU, true);
  garenord_clock(0, y + 3.7f, z + (nr ? .06f : .2f), nr ? 1.65f : 1.9f, 10.15f);
  for (float s_ : {-1.f, 1.f}) {
    m.st = trim;
    if (nr) for (float x : {2.55f, 3.55f}) box({s_ * x - .42f, y, z}, {s_ * x + .42f, y + 1.1f, z + .85f}, 16 | 4), louvre_column({s_ * x, y + 1.1f, z + .42f}, .27f, 5.5f, true);
    else box({s_ * 3.05f - .8f, y, z}, {s_ * 3.05f + .8f, y + 6.6f, z + .6f}, 16 | 4 | 8);
    box({std::min(s_ * 4.1f, s_ * 7.6f), y, z - 1.6f}, {std::max(s_ * 4.1f, s_ * 7.6f), y + 1.9f, z + .45f}, 4);
    m.st = carved(0xd6cebd, .021f);
    if (!nr) { box({s_ * 5.6f - 1.1f, y + 1.9f, z - 1}, {s_ * 5.6f + 1.1f, y + 4.0f, z}, 4); box({s_ * 3.5f - .5f, y + 7.2f, z - .8f}, {s_ * 3.5f + .5f, y + 10.0f, z + .1f}, 4); continue; }
    m.ball({s_ * 5.9f, y + 2.55f, z - .25f}, {1.35f, .42f, .5f}, 9, 6), m.ball({s_ * 7.0f, y + 2.35f, z - .1f}, {.75f, .3f, .4f}, 7, 5);  // a river god leaning on his urn
    figure({s_ * 5.0f, y + 1.9f, z - .3f}, 2.9f, s_ * .5f, SEATED), m.cyl({s_ * 4.55f, y + 2.0f, z + .1f}, {s_ * 4.55f, y + 2.7f, z + .1f}, .3f, .2f, 7);
    figure({s_ * 3.5f, y + 7.2f, z - .2f}, 2.8f, s_ * .3f, s_ > 0 ? RAISE : STAND);
  }
  m.st = carved(0xd6cebd, .021f);
  if (nr) figure({0, y + 7.2f, z + .25f}, 3.9f, 0, SEATED), m.ball({0, y + 12.6f, z - .4f}, {.75f, .9f, .4f}, 8, 6);
  else box({-.8f, y + 7.2f, z - .3f}, {.8f, y + 10.0f, z + .3f}, 16 | 4), box({-.6f, y + 11.6f, z - 1.2f}, {.6f, y + 13.2f, z - .2f}, 4);
}
// Knights in armour with their lances along a ridge.
void hoteldeville_knights(float x0, float x1, float y, float z, int n) {
  m.st = S(0x8a7038, M_METAL, .5f, .006f, .75f);
  for (int i = 0; i < n; i++) {
    const float x = lerp(x0, x1, (i + .5f) / n);
    if (!nr) { box({x - .32f, y, z - .32f}, {x + .32f, y + 3.0f, z + .32f}, 4 | 8 | 16); continue; }
    lathe({x, y, z}, {{.42f, 0}, {.30f, .5f}}, 6);
    louvre_man({x, y + .7f, z}, 2.6f, 0, i * 2 + 1);
    m.cyl({x + (i & 1 ? .55f : -.55f), y + .3f, z + .12f}, {x + (i & 1 ? .55f : -.55f), y + 4.5f, z + .12f}, .045f, .03f, 4, false);
  }
}
void hoteldeville_lamppost(float x, float z) {
  const float y = ground(x, z);
  m.st = iron(0x25302c);
  lathe({x, y, z}, {{.42f, -.3f}, {.42f, .35f}, {.26f, .55f}, {.20f, 1.1f}, {.10f, 1.3f}, {.08f, 4.0f}, {.16f, 4.15f}, {.07f, 4.3f}, {.06f, 4.7f}}, 8);
  for (float s_ : {-1.f, 1.f}) m.cyl({x, y + 3.9f, z}, {x + s_ * .75f, y + 4.15f, z}, .045f, .04f, 5, false);
  for (int i = -1; i <= 1; i++) { m.st = S(0xf4e6c4, M_MONUMENT, .5f, .9f, 0), m.ball({x + i * .75f, y + (i ? 4.45f : 4.95f), z}, {.22f, .27f, .22f}, 8, 6); }
  solidRound({x, 0, z}, .36f, y - 1, y + 4.5f, SF_METAL, true);
}
void hoteldeville_square() {
  const Finish light = S(0xb8b2a6, M_PAVER, .8f, 0, 1), band = S(0x8b867e, M_PAVER, .85f, 0, 1);
  const float X = 57, Z0 = 46.5f, Z1 = 106;
  floor(-X, Z0, X, Z1, light, .05f, nr ? 7 : 20);
  for (int i = 0; i <= 8; i++) { const float x = lerp(-X, X, i / 8.f); floor(x - .45f, Z0, x + .45f, Z1, band, .065f, nr ? 7 : 20); }
  for (int i = 0; i <= 4; i++) { const float z = lerp(Z0, Z1, i / 4.f); floor(-X, z - .45f, X, z + .45f, band, .075f, nr ? 7 : 20); }
  if (nr) {  // the ship of the city's arms, laid in granite in the middle of the square
    const float cx = 0, cz = 76.25f, y = ground(cx, cz) + .10f;
    Turned t(*this, {cx, y, cz}, 0);
    auto flat_ = [&](std::vector<vec2> p, Finish f) { std::vector<vec3> q; for (auto it = p.rbegin(); it != p.rend(); ++it) q.push_back({it->x, 0, it->y}); if (cross(q[1] - q[0], q[2] - q[0]).y < 0) std::reverse(q.begin(), q.end()); m.st = f, sheet(q); };
    const Finish ink = S(0x5b5752, M_PAVER, .85f, 0, 1), pale = S(0xcfcabf, M_PAVER, .8f, 0, 1);
    for (int i = 0; i < 36; i++) { const float a = TAU * i / 36, b = TAU * (i + 1) / 36; flat_({{cosf(a) * 5.2f, sinf(a) * 5.2f}, {cosf(b) * 5.2f, sinf(b) * 5.2f}, {cosf(b) * 5.8f, sinf(b) * 5.8f}, {cosf(a) * 5.8f, sinf(a) * 5.8f}}, ink); }
    flat_({{-3.6f, .9f}, {3.6f, .9f}, {2.6f, 2.4f}, {-2.6f, 2.4f}}, ink), flat_({{-3.9f, .2f}, {-3.2f, .2f}, {-2.8f, .9f}, {-3.6f, .9f}}, ink), flat_({{3.2f, -.3f}, {4.2f, -.3f}, {3.6f, .9f}, {2.6f, .9f}}, ink);
    flat_({{-.1f, -4.0f}, {.1f, -4.0f}, {.1f, .9f}, {-.1f, .9f}}, ink), flat_({{-2.4f, -3.0f}, {-.2f, -3.3f}, {-.2f, .3f}, {-2.0f, .3f}}, pale), flat_({{.2f, -3.3f}, {2.4f, -3.0f}, {2.0f, .3f}, {.2f, .3f}}, pale);
    for (int i = 0; i < 4; i++) flat_({{-3.2f + i * 1.7f, 2.9f}, {-2.3f + i * 1.7f, 2.6f}, {-1.6f + i * 1.7f, 2.9f}, {-2.4f + i * 1.7f, 3.15f}}, ink);
  }
  for (float s_ : {-1.f, 1.f}) {  // the fountains: two long low basins before the wings, a row of jets in each
    const float x0 = s_ > 0 ? 17.5f : -44.5f, x1 = x0 + 27, z0 = 57, z1 = 63.4f, y = std::max(ground(x0, z1), ground(x1, z1)), t = .55f, h = .46f;
    m.st = S(0x6d6a66, M_STONE, .5f, 0, .3f);
    box({x0, y - .7f, z0}, {x1, y + h, z0 + t}, 4), box({x0, y - .7f, z1 - t}, {x1, y + h, z1}, 4), box({x0, y - .7f, z0 + t}, {x0 + t, y + h, z1 - t}, 4 | 16 | 32), box({x1 - t, y - .7f, z0 + t}, {x1, y + h, z1 - t}, 4 | 16 | 32);
    m.st = S(0x3d5f62, M_WATER, .05f, 0, .3f), m.quad({x0 + t, y + h - .10f, z1 - t}, {x1 - t, y + h - .10f, z1 - t}, {x1 - t, y + h - .10f, z0 + t}, {x0 + t, y + h - .10f, z0 + t});
    solid({x0, y - 1, z0}, {x1, y + h, z1});
    m.st = trocadero_water();
    for (int i = 0; i < 7; i++) {
      const float x = lerp(x0, x1, (i + .5f) / 7), H = i == 3 ? 3.4f : 2.5f, c = (z0 + z1) * .5f, b = y + h - .1f;
      if (!nr) { m.cyl({x, b, c}, {x, b + H * .9f, c}, .30f, .10f, 3, false); continue; }
      m.cyl({x, b, c}, {x, b + H, c}, .055f, .02f, 5, false);
      for (int j = 0; j < 9; j++) {  // it breaks into drops at the top and falls back
        const float a = TAU * j / 9 + i, w = .34f + .34f * (j * 5 % 9) / 9;
        auto at_ = [&](float v) { return vec3{x + cosf(a) * v * w, b + H + .30f * v - (H + .30f) * v * v, c + sinf(a) * v * w}; };
        for (int k_ = 0; k_ < 4; k_++) { const float v = (k_ + .25f + .5f * (j * 7 % 9) / 9) / 4; m.cyl(at_(v), at_(v + .06f), .012f + .010f * v, .022f, 3, false); }
      }
      m.ball({x, b, c}, {.42f, .04f, .42f}, 9, 3);
    }
  }
}
void hoteldeville() {
  const float F = 38.6f, G = 40.4f, C = 40.0f, W = 71.6f, D = 15, Y = 16.6f;
  const hoteldeville_Rows &wing = hoteldeville_rows(0), &side = hoteldeville_rows(1), &corner = hoteldeville_rows(2), &gate = hoteldeville_rows(3), &hall = hoteldeville_rows(4);
  if (part == 0) {
    hoteldeville_face({-22.4f, F}, {22.4f, F}, 7, wing, 3, 3), hoteldeville_bands({{-22.4f, F}, {22.4f, F}}, wing, .5f, false);
    for (float s_ : {-1.f, 1.f}) hoteldeville_pavilion(s_ > 0 ? 22.4f : -37, G - 15.4f, s_ > 0 ? 37 : -22.4f, G, gate, {1, 0, 0, 0}, true, s_ > 0 ? 71 : 31);
    // the roof of the middle, higher than the others, with three dormers on either side of the clock
    for (float s_ : {-1.f, 1.f}) hoteldeville_roof({s_ > 0 ? 7.8f : -22.4f, F}, {s_ > 0 ? 22.4f : -7.8f, F}, Y, 5.6f, 11.2f, D, 2, s_ > 0 ? -60 : -50, 0);
    m.st = slate(0x59626e);
    for (float s_ : {-1.f, 1.f}) { const vec2 a{s_ > 0 ? 4.0f : -8, F}, b{s_ > 0 ? 8 : -4.0f, F}; mould({a, b}, {{-.7f, Y}, {-.7f - 5.6f * .42f, Y + 11.2f * .56f}, {-6.3f, Y + 11.2f}}, false); }
    mould({{4.1f, F}, {-4.1f, F}}, {{D - .7f, Y}, {D - .7f - 5.6f * .42f, Y + 11.2f * .56f}, {D - 6.3f, Y + 11.2f}}, false), mould({{8, F}, {-8, F}}, {{D - .7f, Y}, {D - .7f - 5.6f * .42f, Y + 11.2f * .56f}, {D - 6.3f, Y + 11.2f}}, false);
    m.st = zinc(0x8f979d), m.quad({-8, Y + 11.2f, F - 6.3f}, {8, Y + 11.2f, F - 6.3f}, {8, Y + 11.2f, F - D + 6.3f}, {-8, Y + 11.2f, F - D + 6.3f});
    hoteldeville_clock(Y, F + .1f);
    hoteldeville_turret({0, Y + 11.2f, F - D * .5f}, 50);
    for (float s_ : {-1.f, 1.f}) hoteldeville_knights(s_ > 0 ? 4.6f : -21.5f, s_ > 0 ? 21.5f : -4.6f, Y + 11.5f, F - 6.6f, 5);
    // the stair to the main door, Art and Science of bronze on either side of it
    const Finish step = stone(0xb9b2a4, 0, .012f);
    steps(-3.2f, 3.2f, F + 2.4f, F + 4.9f, ground(0, F + 4.9f), 1.1f, 0, step);
    m.st = step, block({-3.2f, -2, F}, {3.2f, 1.1f, F + 2.4f}, 4 | 16);
    for (float s_ : {-1.f, 1.f}) {
      m.st = hoteldeville_trim(), box({s_ * 4.4f - 1.2f, -2, F}, {s_ * 4.4f + 1.2f, 1.9f, F + 4.4f}, 4 | 16), solid({s_ * 4.4f - 1.2f, -2, F}, {s_ * 4.4f + 1.2f, 5.6f, F + 4.5f}), box({s_ * 4.4f - 1.35f, 1.9f, F}, {s_ * 4.4f + 1.35f, 2.15f, F + 4.55f}, 16);
      m.st = bronze(0x35453a);
      if (nr) figure({s_ * 4.4f, 2.15f, F + 2.9f}, 3.6f, s_ * -.15f, SEATED), box({s_ * 4.4f - .6f, 2.15f, F + 1.9f}, {s_ * 4.4f + .6f, 3.25f, F + 2.6f}, 4);
      else box({s_ * 4.4f - .55f, 2.15f, F + 2}, {s_ * 4.4f + .55f, 4.6f, F + 3.2f}, 4 | 16);
    }
    solid({-22.4f, -3, F - D}, {22.4f, 28, F + .3f});
    for (float s_ : {-1.f, 1.f}) solid({s_ > 0 ? 22.4f : -37, -3, G - 15.4f}, {s_ > 0 ? 37 : -22.4f, 36, G + .1f});
    if (nr) for (float x : {-31.f, -12.f, 12.f, 31.f}) hoteldeville_lamppost(x, 46.2f);
    for (float x : {-30.f, 30.f}) lamp({x, 5.5f, 47.5f}, vec3{1, .76f, .46f} * 7, 26);
    lamp({0, 6, 47.5f}, vec3{1, .76f, .46f} * 7, 26);
  } else if (part == 1 || part == 2) {
    const bool r = part == 2;
    const float s_ = r ? 1.f : -1.f, I = 55.6f, V = W - .8f;
    auto both = [&](vec2 a, vec2 b) { return r ? std::array<vec2, 2>{a, b} : std::array<vec2, 2>{vec2{-b.x, b.y}, vec2{-a.x, a.y}}; };  // what is given for the right end, for the left one as in a mirror
    for (int e = 0; e < 2; e++) {
      const std::array<int, 4> n = e ? std::array<int, 4>{0, r ? 3 : 0, 3, r ? 0 : 3} : std::array<int, 4>{3, r ? 3 : 0, 0, r ? 0 : 3};
      hoteldeville_pavilion(r ? I : -W, e ? -C : C - 16, r ? W : -I, e ? -C + 16 : C, corner, n, !e, (r ? 200 : 300) + e * 40);
      const auto q = e ? both({I, -F}, {37, -F}) : both({37, F}, {I, F});
      hoteldeville_face(q[0], q[1], 3, wing, (r ? 211 : 311) + e * 60), hoteldeville_bands({q[0], q[1]}, wing, .5f, false);
      hoteldeville_roof(q[0], q[1], Y, 4.6f, 8.6f, D, 3, 90 + e * 20);
    }
    const auto q = both({V, 24}, {V, -24});
    hoteldeville_face(q[0], q[1], 8, side, r ? 400 : 440, 4), hoteldeville_bands({q[0], q[1]}, side, .5f, false);
    hoteldeville_roof(q[0], q[1], Y, 4.6f, 8.6f, 14, 8, 130);
    steps(r ? V : -V - 2.2f, r ? V + 2.2f : -V, r ? -5.f : 1.f, r ? -1.f : 5.f, ground(s_ * (V + 2.2f), 0), 1.1f, r ? 2 : 1, stone(0xb9b2a4, 0, .012f));
    solid({r ? 37 : -W + .6f, -3, -F}, {r ? W - .6f : -37, 25, F});
    for (int e = 0; e < 2; e++) solid({r ? I : -W, -3, e ? -C : C - 16}, {r ? W : -I, 36, e ? -C + 16 : C});
    lamp({s_ * (W + 7), 6, 14}, vec3{1, .76f, .46f} * 6, 26);
    if (r) {  // Etienne Marcel, provost of the merchants, on his horse in the garden by the river
      const float x = 84, y = ground(x, 0);
      m.st = hoteldeville_trim();
      box({x - 1.5f, y - 1, -2.9f}, {x + 1.5f, y + .5f, 2.9f}, 4), box({x - 1.1f, y + .5f, -2.4f}, {x + 1.1f, y + 3.6f, 2.4f}, 4), box({x - 1.3f, y + 3.6f, -2.6f}, {x + 1.3f, y + 3.95f, 2.6f});
      m.st = bronze(0x3a4a3e);
      if (nr) figure({x, y + 3.95f, 0}, 4.6f, PI / 2, RIDER);
      else box({x - 1.3f, y + 3.95f, -.5f}, {x + 1.3f, y + 7.2f, .5f}, 4);
      solid({x - 1.5f, y - 1, -2.9f}, {x + 1.5f, y + 8, 2.9f});
    }
  } else if (part == 3) {
    hoteldeville_face({22.4f, -F}, {-22.4f, -F}, 7, hall, 503), hoteldeville_bands({{22.4f, -F}, {-22.4f, -F}}, hall, .5f, false);
    hoteldeville_roof({22.4f, -F}, {-22.4f, -F}, Y, 4.9f, 9.6f, D, 7, 510);
    for (float s_ : {-1.f, 1.f}) hoteldeville_pavilion(s_ > 0 ? 22.4f : -37, -G, s_ > 0 ? 37 : -22.4f, -G + 15.4f, gate, {0, 0, 1, 0}, true, s_ > 0 ? 571 : 531);
    // the courts, closed with low roofs of glass that only the hills of the city look into
    const float h = 14.5f;
    m.st = zinc(), m.quad({-58, h, 27}, {58, h, 27}, {58, h, -27}, {-58, h, -27});
    m.st = garenord_glazing();
    hip(-16, -18, 16, 18, h + .1f, 16, 5, zinc());
    for (float s_ : {-1.f, 1.f}) hip(s_ > 0 ? 36.f : -54, -18, s_ > 0 ? 54 : -36.f, 18, h + .1f, 9, 3, zinc());
    m.st = hoteldeville_wall();
    for (float s_ : {-1.f, 1.f}) box({s_ > 0 ? 21.f : -32, h - .1f, -25}, {s_ > 0 ? 32 : -21.f, 18.6f, 26}, 4 | 8), m.st = slate(0x59626e), hip(s_ > 0 ? 21.f : -32, -25, s_ > 0 ? 32 : -21.f, 26, 18.6f, 5.5f, 5, zinc()), m.st = hoteldeville_wall();
    solid({-37, -3, -F}, {37, 25, -F + D});
    for (float s_ : {-1.f, 1.f}) solid({s_ > 0 ? 22.4f : -37, -3, -G}, {s_ > 0 ? 37 : -22.4f, 36, -G + 15.4f});
    solid({-60, -3, -24}, {60, 16, 24});
    lamp({0, 6, -47.5f}, vec3{1, .76f, .46f} * 7, 28);
  } else hoteldeville_square();
}
