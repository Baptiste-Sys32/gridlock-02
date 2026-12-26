// The Palais-Royal: the palace on its square, the theatre beside it, the court of honour with the striped columns, the long garden between three uniform galleries. z runs south, from the garden
// to the Place du Palais-Royal; the pavement of the court lies at y = 0, the garden rises by a metre and a half towards the north, and the galleries with it.
//   part 0 the court of the clock with its screen, its eastern wing and the main block; 1 the Comedie-Francaise and the western wing; 2 the court of honour, its side wings and the two colonnades; 3, 4, 5 the galleries
//   Montpensier (west), Beaujolais (north) and Valois (east); 6 the garden.
static constexpr float PR_P = 3.77f;                                                                                          // one arcade of the galleries
static constexpr float PR_G = 4.3f, PR_T = .85f, PR_AW = 2.5f, PR_AS = 3.75f;                                                 // how deep the walk is, its piers, an arch: width and where it springs
static constexpr float PR_Y1 = 6.0f, PR_Y2 = 12.4f, PR_Y3 = 14.0f, PR_Y4 = 15.2f, PR_Y5 = 17.8f;                              // storeys: over the arches, the great pilasters, the cornice, the balustrade, the attic
static constexpr vec2 PR_SW{-39.2f, -41}, PR_NW{-44.2f, -271}, PR_NE{53.1f, -271}, PR_SE{54.3f, -41};                         // the four corners of the garden front
static Finish palaisroyal_wall() { return stone(0xcbc0aa, .5f, .017f); }
static Finish palaisroyal_trim() { return carved(0xdad0bd, .019f); }
static Finish palaisroyal_shade() { return carved(0xa99f8b, .012f); }
// A frame with x along the ground from a to b, y up, z out to the side from which a is on the left; its floor climbs with the pavement. Returns the old one.
mat4 palaisroyal_lay(vec2 a, vec2 b) {
  const mat4 keep = m.X;
  const vec2 d = b - a;
  const float ga = ground(a.x, a.y), gb = ground(b.x, b.y);
  mat4 shear;
  shear.m[1] = (gb - ga) / len(d);
  m.X = m.X * mAt({a.x, ga, a.y}, atan2f(d.y, d.x)) * shear;
  return keep;
}
// A vase of stone on a balustrade
void palaisroyal_vase(vec3 p, float h) {
  lathe(p, {{h * .20f, 0}, {h * .10f, h * .22f}, {h * .30f, h * .62f}, {h * .22f, h * .80f}, {h * .30f, h}}, 6);
}
// The long fronts round the garden, n arcades from a to b (left to right as seen from the garden): the walk behind the arches with its shops, over it a noble floor and a low one between great
// fluted pilasters, a balustrade with vases, the slates of the attic. D: how deep the whole range is. shops: from which arcade to which there are shops, the rest is open at the back; way: these
// have a passage through to the street. back: draw the front to the street as well.
void palaisroyal_gallery(vec2 a, vec2 b, int n, float D, int id, int shop0, int shop1, const std::vector<int> &way, bool back) {
  static const unsigned WOOD[6] = {0x23382c, 0x4a2a1c, 0x1f2b3a, 0x5a4630, 0x3a2024, 0x2b2b28};
  const vec2 u = norm(b - a), out{-u.y, u.x};
  const float P = len(b - a) / n, w = PR_AW, h = P * .5f, turn = atan2f(u.y, u.x);
  const Finish wall = palaisroyal_wall(), trim = palaisroyal_trim(), shade = palaisroyal_shade(), glow = S(0xe6d9ba, M_MONUMENT, .5f, .30f, 0), pane = dark(0x20262b), lit = S(0x332c24, M_MONUMENT, .3f, .7f, 0);
  auto is = [&](int i) { return std::find(way.begin(), way.end(), i) != way.end(); };
  const int seg = 6, STEP = nr ? 6 : 10;
  for (int i0 = 0; i0 < n; i0 += STEP) {
    const int i1 = std::min(n, i0 + STEP);
    const float L = (i1 - i0) * P;
    const mat4 keep = palaisroyal_lay(a + u * (i0 * P), a + u * (i1 * P));
    const std::vector<vec2> line{{0, 0}, {L, 0}};
    m.st = wall;
    m.quad({0, nr ? PR_Y1 - .5f : -1.6f, 0}, {L, nr ? PR_Y1 - .5f : -1.6f, 0}, {L, PR_Y2 + .1f, 0}, {0, PR_Y2 + .1f, 0});
    m.st = trim;
    if (nr) {
      mould(line, {{0, 5.7f}, {.13f, 5.8f}, {.13f, 6.1f}, {0, 6.14f}}, false);
      mould(line, {{0, PR_Y2}, {.26f, PR_Y2}, {.26f, PR_Y2 + .38f}, {.12f, PR_Y2 + .42f}, {.12f, PR_Y2 + 1.0f}, {.30f, PR_Y2 + 1.05f}, {.85f, PR_Y2 + 1.2f}, {.90f, PR_Y3 - .06f}, {.9f, PR_Y3}, {-.3f, PR_Y3 + .03f}}, false);
      box({0, PR_Y3, -.14f}, {L, PR_Y3 + .2f, .22f}, 1 | 2 | 4), box({0, PR_Y4 - .22f, -.18f}, {L, PR_Y4, .26f}, 1 | 2);
    } else {
      mould(line, {{.1f, PR_Y2}, {.9f, PR_Y3 - .35f}, {.9f, PR_Y3}, {.1f, PR_Y3 + .02f}}, false);
      m.quad({0, PR_Y3, .1f}, {L, PR_Y3, .1f}, {L, PR_Y4, .1f}, {0, PR_Y4, .1f});
    }
    m.st = slate(0x5d6671), m.quad({0, PR_Y3, -1.1f}, {L, PR_Y3, -1.1f}, {L, PR_Y5, -2.7f}, {0, PR_Y5, -2.7f});
    m.st = zinc(0x9aa1a7), m.quad({0, PR_Y5, -2.7f}, {L, PR_Y5, -2.7f}, {L, PR_Y5 + .6f, -D * .5f}, {0, PR_Y5 + .6f, -D * .5f}), m.quad({0, PR_Y5 + .6f, -D * .5f}, {L, PR_Y5 + .6f, -D * .5f}, {L, PR_Y3 - .1f, -D}, {0, PR_Y3 - .1f, -D});
    if (nr) {
      m.st = shade;
      m.quad({0, 5.72f, 0}, {0, 5.72f, -PR_G - .1f}, {L, 5.72f, -PR_G - .1f}, {L, 5.72f, 0});  // the ceiling of the walk
      const int s0 = std::max(i0, shop0), s1 = std::min(i1, shop1);
      const float X1 = i1 == n && shop1 == n && id == 30 ? L + PR_G : (s1 - i0) * P;  // the back walls meet in the corners behind the northern range
      m.st = wall;
      float x = i0 == 0 && shop0 == 0 && id == 40 ? -PR_G : (s0 - i0) * P;
      for (int i = s0; i <= s1 && s0 < s1; i++) {  // the wall with the shops, with gaps for the passages
        const bool end = i == s1, gap = !end && is(i);
        const float c = (i - i0 + .5f) * P, to = end ? X1 : c - 1.55f;
        if (!end && !gap) continue;
        if (to > x + .05f) m.quad({x, -1.2f, -PR_G}, {to, -1.2f, -PR_G}, {to, 5.75f, -PR_G}, {x, 5.75f, -PR_G});
        if (gap) m.quad({c - 1.55f, 3.9f, -PR_G}, {c + 1.55f, 3.9f, -PR_G}, {c + 1.55f, 5.75f, -PR_G}, {c - 1.55f, 5.75f, -PR_G}), x = c + 1.55f;
      }
    }
    for (int i = i0; i < i1; i++) {
      const float c = (i - i0 + .5f) * P, l = c - w * .5f, r = c + w * .5f, xl = c - h, xr = c + h;
      Rng q(id * 977 + i * 31);
      if (!nr) {
        saintsulpice_pane(c, w, -1.5f, PR_AS, .15f, dark(0x2b2d2e));
        m.st = trim, m.quad({xl - .38f, 0, .22f}, {xl + .38f, 0, .22f}, {xl + .38f, PR_Y2, .22f}, {xl - .38f, PR_Y2, .22f});
        m.st = pane, m.quad({c - .72f, 7.0f, .15f}, {c + .72f, 7.0f, .15f}, {c + .72f, 9.9f, .15f}, {c - .72f, 9.9f, .15f}), m.quad({c - .62f, 10.65f, .15f}, {c + .62f, 10.65f, .15f}, {c + .62f, 11.9f, .15f}, {c - .62f, 11.9f, .15f});
        continue;
      }
      // the arch: its face, its inside, the side towards the walk
      m.st = wall;
      const float top = PR_Y1 - .5f, T = -PR_T;
      m.quad({xl, -1.5f, 0}, {l, -1.5f, 0}, {l, top, 0}, {xl, top, 0}), m.quad({r, -1.5f, 0}, {xr, -1.5f, 0}, {xr, top, 0}, {r, top, 0});
      m.quad({l, -1.5f, T}, {xl, -1.5f, T}, {xl, 5.75f, T}, {l, 5.75f, T}), m.quad({xr, -1.5f, T}, {r, -1.5f, T}, {r, 5.75f, T}, {xr, 5.75f, T});
      m.quad({l, -1.5f, 0}, {l, -1.5f, T}, {l, PR_AS, T}, {l, PR_AS, 0}), m.quad({r, -1.5f, T}, {r, -1.5f, 0}, {r, PR_AS, 0}, {r, PR_AS, T});
      for (int j = 0; j < seg; j++) {
        const vec2 p = arch((float)j / seg, w, false), o = arch((j + 1.f) / seg, w, false);
        m.quad({c + p.x, PR_AS + p.y, 0}, {c + o.x, PR_AS + o.y, 0}, {c + o.x, top, 0}, {c + p.x, top, 0}), m.quad({c + o.x, PR_AS + o.y, T}, {c + p.x, PR_AS + p.y, T}, {c + p.x, 5.75f, T}, {c + o.x, 5.75f, T});
        m.quad({c + p.x, PR_AS + p.y, T}, {c + o.x, PR_AS + o.y, T}, {c + o.x, PR_AS + o.y, 0}, {c + p.x, PR_AS + p.y, 0});
      }
      m.st = trim;
      for (int j = 0; j < seg; j++) { const vec2 p = arch((float)j / seg, w, false), o = arch((j + 1.f) / seg, w, false), P_ = p * 1.2f, O = o * 1.2f; m.quad({c + p.x, PR_AS + p.y, .07f}, {c + o.x, PR_AS + o.y, .07f}, {c + O.x, PR_AS + O.y, .07f}, {c + P_.x, PR_AS + P_.y, .07f}); }
      box({c - .2f, PR_AS + w * .5f - .05f, 0}, {c + .2f, 5.75f, .20f}, 16 | 8), box({l - .5f, PR_AS - .22f, 0}, {l + .04f, PR_AS, .14f}, 16), box({r - .04f, PR_AS - .22f, 0}, {r + .5f, PR_AS, .14f}, 16);
      // the great pilaster on the pier to the left
      auto pil = [&](float x) {
        m.st = trim;
        box({x - .50f, -1.5f, 0}, {x + .50f, .9f, .32f}, 16 | 4), box({x - .38f, .9f, 0}, {x + .38f, 11.2f, .20f}, 16 | 4 | 8);
        box({x - .44f, 11.2f, 0}, {x + .44f, 11.9f, .30f}, 16 | 8), box({x - .56f, 11.9f, 0}, {x + .56f, PR_Y2, .42f}, 16 | 8);
        m.st = shade;
        for (float e : {-.22f, 0.f, .22f}) m.quad({x + e - .045f, 1.3f, .235f}, {x + e + .045f, 1.3f, .235f}, {x + e + .045f, 10.9f, .235f}, {x + e - .045f, 10.9f, .235f});  // its flutes
        m.st = trim, box({x - .3f, PR_Y3, -.22f}, {x + .3f, PR_Y4 + .06f, .30f}, 4), palaisroyal_vase({x, PR_Y4 + .06f, .04f}, 1.15f);
      };
      pil(xl);
      if (i == n - 1) pil(xr);
      // the windows of the two floors
      louvre_pane(c, 7.0f, 1.44f, 2.9f, .04f, false, id + i * 5), louvre_pane(c, 10.65f, 1.24f, 1.25f, .04f, false, id + i * 7 + 3);
      m.st = trim;
      for (float e : {-1.f, 1.f}) box({c + e * .84f - .12f, 7.0f, 0}, {c + e * .84f + .12f, 9.9f, .12f}, 16 | 4 | 8), m.quad({c + e * .72f - .1f, 10.55f, .1f}, {c + e * .72f + .1f, 10.55f, .1f}, {c + e * .72f + .1f, 12.0f, .1f}, {c + e * .72f - .1f, 12.0f, .1f});
      box({c - 1.05f, 9.9f, 0}, {c + 1.05f, 10.2f, .26f}, 16), box({c - .98f, 6.14f, 0}, {c + .98f, 7.0f, .24f}, 16 | 4);
      m.quad({c - .82f, 11.9f, .1f}, {c + .82f, 11.9f, .1f}, {c + .82f, 12.1f, .1f}, {c - .82f, 12.1f, .1f}), m.quad({c - .82f, 10.45f, .1f}, {c + .82f, 10.45f, .1f}, {c + .82f, 10.65f, .1f}, {c - .82f, 10.65f, .1f});
      for (int j = 0; j < 3; j++) { const float x = c + (j - 1) * P / 3; box({x - .15f, PR_Y2 + .45f, .1f}, {x + .15f, PR_Y2 + 1.08f, .62f}, 16 | 8); }  // brackets under the cornice
      for (int j = 0; j < 6; j++) { const float x = xl + .3f + (j + .5f) * (P - .6f) / 6; m.quad({x - .13f, PR_Y3 + .2f, .1f}, {x + .13f, PR_Y3 + .2f, .1f}, {x + .13f, PR_Y4 - .22f, .1f}, {x - .13f, PR_Y4 - .22f, .1f}); }
      if (i & 1) {  // a window in the slates
        m.st = lead(0x87909a), box({c - .55f, PR_Y3 + 1.2f, -2.4f}, {c + .55f, PR_Y3 + 2.9f, -1.35f}, 4 | 16);
        m.st = pane, m.quad({c - .38f, PR_Y3 + 1.35f, -1.31f}, {c + .38f, PR_Y3 + 1.35f, -1.31f}, {c + .38f, PR_Y3 + 2.65f, -1.31f}, {c - .38f, PR_Y3 + 2.65f, -1.31f});
      }
      // the walk: paving, a rib across the ceiling, a lamp in every arch, the shop
      m.st = S(0xaaa394, M_SIDEWALK, .8f);
      m.quad({xl, .05f, .25f}, {xr, .05f, .25f}, {xr, .05f, -PR_G}, {xl, .05f, -PR_G});
      m.st = wall, box({xl - .3f, 5.35f, -PR_G}, {xl + .3f, 5.72f, T}, 8 | 16 | 32);
      m.st = iron(), m.quad({c - .02f, 4.3f, T * .5f}, {c + .02f, 4.3f, T * .5f}, {c + .02f, 5.0f, T * .5f}, {c - .02f, 5.0f, T * .5f}), m.quad({c + .02f, 4.3f, T * .5f}, {c - .02f, 4.3f, T * .5f}, {c - .02f, 5.0f, T * .5f}, {c + .02f, 5.0f, T * .5f}), box({c - .20f, 4.26f, T * .5f - .20f}, {c + .20f, 4.34f, T * .5f + .20f});
      m.st = glow, m.cyl({c, 3.72f, T * .5f}, {c, 4.27f, T * .5f}, .11f, .18f, 5);
      if (i < shop0 || i >= shop1 || is(i)) continue;
      const float Z = -PR_G;
      m.st = S(WOOD[q.i(6)], M_WOOD, .5f);
      box({c - 1.45f, -.2f, Z}, {c + 1.45f, .62f, Z + .14f}, 16 | 4), box({c - 1.45f, 3.3f, Z}, {c + 1.45f, 3.95f, Z + .18f}, 16);
      for (float e : {-1.f, 1.f}) box({c + e * 1.36f - .1f, .62f, Z}, {c + e * 1.36f + .1f, 3.3f, Z + .12f}, 16 | 4 | 8);
      box({c + .42f, .62f, Z}, {c + .52f, 3.3f, Z + .1f}, 16 | 4 | 8);
      m.st = q.chance(.45f) ? lit : pane, m.quad({c - 1.26f, .62f, Z + .05f}, {c + 1.26f, .62f, Z + .05f}, {c + 1.26f, 3.3f, Z + .05f}, {c - 1.26f, 3.3f, Z + .05f});
      m.st = pane, saintsulpice_pane(c, 1.9f, 4.2f, 4.45f, Z + .04f, pane);
    }
    if (back) {  // the front to the street, painted; passages leave a gap
      const mat4 K = m.X;
      m.X = m.X * mAt({L, 0, -D}, PI);
      float x = 0;
      for (int i = i1 - 1; i >= i0 - 1; i--) {
        const bool end = i < i0, gap = !end && is(i);
        if (!end && !gap) continue;
        const float c = L - (i - i0 + .5f) * P, to = end ? L : c - 1.6f;
        if (to > x + .3f) windows({x, 0, 0}, {to, 0, 0}, 0, PR_Y3 - .4f, 4, 2.9f, rgb(0xc9bea9), id + i0, HS_STONE), m.st = wall, m.quad({x, -1.8f, 0}, {to, -1.8f, 0}, {to, 0, 0}, {x, 0, 0});
        if (gap) m.st = wall, m.quad({c - 1.6f, 3.9f, 0}, {c + 1.6f, 3.9f, 0}, {c + 1.6f, PR_Y3 - .4f, 0}, {c - 1.6f, PR_Y3 - .4f, 0});
        if (!nr && gap) m.st = dark(0x2b2d2e), m.quad({c - 1.6f, -1, .0f}, {c + 1.6f, -1, .0f}, {c + 1.6f, 3.9f, .0f}, {c - 1.6f, 3.9f, .0f});
        x = c + 1.6f;
      }
      m.st = trim, mould({{0, 0}, {L, 0}}, nr ? std::vector<vec2>{{0, PR_Y3 - .8f}, {.12f, PR_Y3 - .7f}, {.5f, PR_Y3 - .3f}, {.5f, PR_Y3}, {-.2f, PR_Y3}} : std::vector<vec2>{{0, PR_Y3 - .7f}, {.5f, PR_Y3 - .3f}, {.5f, PR_Y3}, {-.2f, PR_Y3}}, false);
      m.X = K;
    }
    if (nr) for (int i = i0; i < i1; i++) if (is(i)) {  // the inside of a passage
      const float c = (i - i0 + .5f) * P, z0 = -D, z1 = -PR_G;
      m.st = shade, m.quad({c - 1.55f, -1.2f, z1}, {c - 1.55f, -1.2f, z0}, {c - 1.55f, 3.9f, z0}, {c - 1.55f, 3.9f, z1}), m.quad({c + 1.55f, -1.2f, z0}, {c + 1.55f, -1.2f, z1}, {c + 1.55f, 3.9f, z1}, {c + 1.55f, 3.9f, z0});
      m.quad({c - 1.55f, 3.9f, z1}, {c - 1.55f, 3.9f, z0}, {c + 1.55f, 3.9f, z0}, {c + 1.55f, 3.9f, z1});
      m.st = glow, box({c - .15f, 3.5f, (z0 + z1) * .5f - .15f}, {c + .15f, 3.85f, (z0 + z1) * .5f + .15f}, 8);
      m.st = S(0xaaa394, M_SIDEWALK, .8f), m.quad({c - 1.55f, .05f, z1}, {c + 1.55f, .05f, z1}, {c + 1.55f, .05f, z0}, {c - 1.55f, .05f, z0});
    }
    m.X = keep;
  }
  if (!nr) return;
  auto W = [&](float x, float z) { return a + u * x + out * z; };
  for (int i = 0; i <= n; i++) {  // piers
    const float x = i * P, l = i ? x - (P - w) * .5f : x, r = i < n ? x + (P - w) * .5f : x;
    const vec2 c = W((l + r) * .5f, -PR_T * .5f + .1f);
    solidTurned({c.x, 0, c.y}, (r - l) * .5f, PR_T * .5f + .1f, turn, ground(c.x, c.y) - 1.5f, ground(c.x, c.y) + PR_Y3);
  }
  float x = shop0 * P;  // the houses behind the walk
  for (int i = shop0; i <= shop1; i++) {
    const bool end = i == shop1;
    if (!end && !is(i) && (i + .5f) * P - 1.55f - x < 34) continue;
    const float to = end ? shop1 * P : (i + .5f) * P - 1.55f;
    const vec2 c = W((x + to) * .5f, -(PR_G + D) * .5f);
    const float g_ = ground(c.x, c.y);
    if (to > x + .1f) solidTurned({c.x, 0, c.y}, (to - x) * .5f, (D - PR_G) * .5f, turn, g_ - 2, g_ + PR_Y3);
    x = end || !is(i) ? to : to + 3.1f;
  }
}
// ---- the palace itself ----
static const louvre_Rows &palaisroyal_rows(int kind) {
  static const louvre_Rows T[] = {
    {{0, 6.4f, 2.5f, .5f, 5.2f, LV_ARCADE, 0, LV_PILASTER, .8f}, {6.4f, 12.8f, 1.6f, 7.4f, 10.8f, LV_RECT, LV_HOOD, LV_PILASTER, 1.2f}},                                                        // 0 the wings
    {{0, 6.4f, 2.5f, .5f, 5.2f, LV_ARCADE, 0, LV_PILASTER, .8f}, {6.4f, 12.8f, 1.6f, 7.4f, 10.8f, LV_RECT, LV_BOTH, LV_PILASTER, .9f}, {12.8f, 16.6f, 1.5f, 13.5f, 15.4f, LV_RECT, LV_FRAME, LV_PILASTER, 1.0f}},  // 1 the main block
    {{0, 6.4f, 2.7f, .1f, 5.3f, LV_ARCADE, 0, LV_COLUMNS, .8f}, {6.4f, 12.8f, 1.7f, 7.4f, 10.9f, LV_ROUND, LV_HOOD, LV_COLUMNS, .9f}, {12.8f, 16.6f, 1.5f, 13.5f, 15.4f, LV_RECT, LV_FRAME, LV_PILASTER, 1.0f}},   // 2 its middle
    {{0, 7.0f, 2.7f, .4f, 5.6f, LV_ARCADE, 0, LV_COLUMN, 1.0f}},                                                                                                                                // 3 the screen
    {{0, 6.4f, 2.5f, .5f, 5.2f, LV_ARCADE, 0, LV_PAIR, .8f}, {6.4f, 12.8f, 1.7f, 7.4f, 10.9f, LV_RECT, LV_POINTED, LV_COLUMN, 1.2f}},                                                          // 4 the ends of the wings
    {{0, 6.2f, 2.6f, .1f, 5.2f, LV_ARCADE, 0, LV_COLUMN, .8f}, {6.2f, 13.6f, 1.7f, 7.6f, 11.4f, LV_RECT, LV_BOTH, LV_PILASTER, .5f}, {13.6f, 18.4f, 1.4f, 14.5f, 16.6f, LV_RECT, LV_FRAME, LV_PILASTER, 1.3f}},    // 5 the theatre
    {{0, 6.2f, 2.4f, .5f, 5.0f, LV_ARCADE, 0, LV_PILASTER, .6f}, {6.2f, 13.6f, 1.7f, 7.6f, 11.4f, LV_RECT, LV_HOOD, 0, .5f}, {13.6f, 18.4f, 1.4f, 14.5f, 16.6f, LV_RECT, LV_FRAME, 0, 1.3f}},                       // 6 its other sides
    {{0, 7.0f, 2.7f, .4f, 5.6f, LV_ARCADE, 0, LV_PILASTER, 1.0f}}};  // 7 the back of the screen
  return T[kind];
}
// A balustrade from a to b, in few triangles: there are 800 metres of it. It is seen from the side from which a is on the left
void palaisroyal_rail(vec2 a, vec2 b, float y, float h) {
  const vec2 d = b - a;
  const float L = len(d);
  if (L < .3f) return;
  Turned t(*this, {a.x, y, a.y}, atan2f(d.y, d.x));
  m.st = palaisroyal_trim();
  if (!nr) { m.quad({0, 0, .1f}, {L, 0, .1f}, {L, h, .1f}, {0, h, .1f}), m.quad({0, h, .1f}, {L, h, .1f}, {L, h, -.2f}, {0, h, -.2f}); return; }
  box({0, 0, -.14f}, {L, h * .16f, .16f}, 4), box({0, h * .82f, -.18f}, {L, h, .20f});
  const int n = std::max(1, (int)(L / .58f)), q = std::max(1, (int)roundf(L / 4.6f));
  for (int i = 0; i < n; i++) { const float x = (i + .5f) * L / n; m.quad({x - .13f, h * .16f, .05f}, {x + .13f, h * .16f, .05f}, {x + .13f, h * .82f, .05f}, {x - .13f, h * .82f, .05f}); }
  for (int i = 0; i <= q; i++) { const float x = clampf(i * L / q, .26f, L - .26f); box({x - .26f, 0, -.2f}, {x + .26f, h * 1.06f, .24f}, 4 | 16); }
}
void palaisroyal_bands(vec2 a, vec2 b, const louvre_Rows &R) {  // the cornices of a front
  m.st = palaisroyal_trim();
  for (auto &r : R) if (r.band > 0) {
    const float o = &r == &R.back() ? .75f : .5f;
    if (nr) cornice({a, b}, r.y1, o, r.band, false);
    else mould({a, b}, {{0, r.y1 - r.band}, {o, r.y1 - r.band * .45f}, {o, r.y1}}, false);
  }
}
void palaisroyal_front(vec2 a, vec2 b, int kind, float bay, int id, bool rail = true, int open = -1) {
  const louvre_Rows &R = palaisroyal_rows(kind);
  louvre_face(a, b, R, 0, bay, id, open, -1.8f), palaisroyal_bands(a, b, R);
  const vec2 u = norm(b - a), o = vec2{-u.y, u.x} * .1f;
  if (rail) palaisroyal_rail(a + o, b + o, R.back().y1, 1.2f);
}
// The wings on both sides of the court of the clock, each with a gable to the street: e 0 the one on Place Colette, 1 that on Rue de Valois
void palaisroyal_wing(int e) {
  const Finish wall = palaisroyal_wall(), trim = palaisroyal_trim();
  const float S0 = 54.5f, F = 88.3f, E = 64.3f;
  const float x0 = e ? 45.7f : -15, x1 = e ? E : 7, xm = (x0 + x1) * .5f, h = 6.6f;
  if (e) palaisroyal_front({x0, S0}, {x0, F}, 0, 4.2f, 71);
  else palaisroyal_front({x1, F}, {x1, S0}, 0, 4.2f, 77), palaisroyal_front({x0, S0}, {x0, F}, 0, 4.2f, 83);
  const float side = (x1 - x0 - 2 * h) * .5f;
  palaisroyal_front({x0, F}, {xm - h, F}, 0, side, 91), palaisroyal_front({xm + h, F}, {x1, F}, 0, side, 93);
  palaisroyal_front({xm - h, F + .4f}, {xm + h, F + .4f}, 4, 4.4f, 95, false);
  m.st = wall; for (float s_ : {-1.f, 1.f}) { Turned t = saintsulpice_out({xm + s_ * h, 0, F + .2f}, {s_, 0}); m.quad({-.2f, -1.8f, 0}, {.2f, -1.8f, 0}, {.2f, 12.8f, 0}, {-.2f, 12.8f, 0}); }
  m.st = trim;
  { Turned t(*this, {xm, 12.8f, 0}); pediment(-h, h, 0, 2.6f, F - 3, F + 1.2f, nr ? .4f : .6f); if (nr) { m.st = carved(0xc6bca7, .02f); for (int i = -2; i <= 2; i++) if (i) louvre_man({i * 1.5f, .1f, F + .95f}, i & 1 ? 1.75f : 1.1f, i * -.2f, i + 2); m.cyl({0, 1.1f, F + .6f}, {0, 1.1f, F + 1.0f}, .8f, .7f, 12); } }
  m.st = zinc(), m.quad({x0, 12.85f, F}, {x1, 12.85f, F}, {x1, 12.85f, S0}, {x0, 12.85f, S0});
  }
void palaisroyal_entrance() {
  const Finish wall = palaisroyal_wall(), trim = palaisroyal_trim();
  const float S0 = 54.5f, N0 = 36, F = 88.3f, C = 26.35f, E = 64.3f;  // the main block between S0 and N0, the front, the axis of the court of the clock, the side to Rue de Valois
  // ---- the main block: its front to the court of the clock, and the one to the court of honour; the way through runs under its middle ----
  palaisroyal_front({7, S0}, {C - 6.45f, S0}, 1, 4.3f, 3), palaisroyal_front({C + 6.45f, S0}, {45.7f, S0}, 1, 4.3f, 9);
  palaisroyal_front({C - 6.45f, S0 + 1.2f}, {C + 6.45f, S0 + 1.2f}, 2, 4.3f, 14, false, nr ? 1 : -1);
  palaisroyal_front({41.5f, N0}, {-19, N0}, 1, nr ? 4.32f : 8.6f, 21, true, nr ? 3 : -1);
  palaisroyal_front({-25, S0}, {-19, S0}, 0, 6, 31, true, nr ? 0 : -1), palaisroyal_front({-19, S0}, {-15, S0}, 0, 4, 32), palaisroyal_front({-19, N0}, {-25, N0}, 0, 6, 33, true, nr ? 0 : -1);
  if (nr) louvre_way({C, S0 + 1.2f}, {C, N0}, 2.7f, 5.3f, 0, -1.6f), louvre_way({-22, S0}, {-22, N0}, 2.5f, 5.2f, 0, -1.6f);
  else for (float e : {0.f, 1.f}) { Turned t(*this, {e ? C : -22, 0, e ? S0 + 1.2f : S0}); m.st = dark(0x3a3832), m.quad({-1.3f, -1.6f, -1}, {1.3f, -1.6f, -1}, {1.3f, 5.4f, -1}, {-1.3f, 5.4f, -1}); }
  m.st = wall;
  for (float e : {-1.f, 1.f}) { Turned t = saintsulpice_out({C + e * 6.45f, 0, S0 + .6f}, {e, 0}); m.quad({-.6f, -1.8f, 0}, {.6f, -1.8f, 0}, {.6f, 16.6f, 0}, {-.6f, 16.6f, 0}); }
  m.st = trim;
  { Turned t(*this, {C, 16.6f, 0}); pediment(-6.5f, 6.5f, 0, 2.7f, S0 - 2, S0 + 1.9f, nr ? .4f : .6f);
    if (nr) {  // the clock in the gable, held by two reclining figures
      m.st = carved(0xc6bca7, .02f), m.cyl({0, 1.15f, S0 + 1.3f}, {0, 1.15f, S0 + 1.75f}, .85f, .80f, 18), m.st = S(0xf0ece0, M_MONUMENT, .5f, .2f, 0), m.cyl({0, 1.15f, S0 + 1.7f}, {0, 1.15f, S0 + 1.80f}, .62f, .62f, 18);
      m.st = iron(), box({-.03f, 1.12f, S0 + 1.8f}, {.03f, 1.6f, S0 + 1.84f}), box({-.03f, 1.12f, S0 + 1.8f}, {.38f, 1.18f, S0 + 1.84f});
      m.st = carved(0xc6bca7, .02f); for (float e : {-1.f, 1.f}) louvre_man({e * 2.1f, .1f, S0 + 1.6f}, 1.6f, -e * .8f, 1);
    } }
  if (nr) { m.st = trim; for (float x : {C - 6.4f, C + 6.4f}) louvre_man({x, 16.7f, S0 + 1.4f}, 2.6f, 0, 2); for (int i = 0; i < 4; i++) box({C - 9.5f + i * 6.3f - .5f, 16.6f, N0 - .5f}, {C - 9.5f + i * 6.3f + .5f, 17.9f, N0 + .5f}, 4), louvre_man({C - 9.5f + i * 6.3f, 17.9f, N0}, 2.5f, PI, i); }
  louvre_roof(Site::box(-14.6f, N0 + .7f, E - .6f, S0 - .6f), true, 16.6f, 3.4f, 4.6f);
  louvre_dormers({7, S0 - .6f}, {45.7f, S0 - .6f}, 16.6f, 4.3f, 3.4f, 2, 50);
  if (nr) louvre_dormers({41.5f, N0 + .7f}, {-14, N0 + .7f}, 16.6f, 4.3f, 3.4f, 4, 60);
  for (float x : {-8.f, 14.f, 39.f, 57.f}) louvre_stack(x, 45, 20, 23.6f, 1.6f, .6f);
  m.st = wall, m.quad({-14.6f, 12.8f, N0}, {-14.6f, 12.8f, S0}, {-14.6f, 17.8f, S0}, {-14.6f, 17.8f, N0});
  m.st = zinc(), m.quad({-25, 12.85f, S0}, {-14.6f, 12.85f, S0}, {-14.6f, 12.85f, N0}, {-25, 12.85f, N0});
  palaisroyal_wing(1);
  // the long side to Rue de Valois
  windows({E, 0, F}, {E, 0, N0 - .5f}, 0, 12.0f, 3, 3.4f, rgb(0xc9bea9), 17, HS_STONE), m.st = wall, m.quad({E, -2, F}, {E, -2, N0 - .5f}, {E, 0, N0 - .5f}, {E, 0, F});
  m.st = trim, cornice({{E, F}, {E, N0 - .5f}}, 12.8f, .6f, .9f, false);
  m.st = wall, m.quad({E, 12.8f, S0}, {E, 12.8f, N0}, {E, 17.0f, N0}, {E, 17.0f, S0});
  // ---- the screen towards the street: arches between columns, the three in the middle are open, a terrace over them ----
  const float s0 = 86.0f, s1 = 87.9f;
  palaisroyal_front({7, s1}, {19.9f, s1}, 3, 4.3f, 101), palaisroyal_front({32.8f, s1}, {45.7f, s1}, 3, 4.3f, 104);
  palaisroyal_front({19.9f, s0}, {7, s0}, 7, 4.3f, 111), palaisroyal_front({45.7f, s0}, {32.8f, s0}, 7, 4.3f, 114);
  m.st = wall;
  if (nr) arcade(19.9f, 32.8f, -1.6f, 7.0f, s0, s1 + .3f, 3, 2.9f, -1.6f, 4.3f, true, wall);
  else { m.quad({19.9f, -1.6f, s1 + .3f}, {32.8f, -1.6f, s1 + .3f}, {32.8f, 7, s1 + .3f}, {19.9f, 7, s1 + .3f}), m.quad({32.8f, -1.6f, s0}, {19.9f, -1.6f, s0}, {19.9f, 7, s0}, {32.8f, 7, s0}); for (int i = 0; i < 3; i++) saintsulpice_pane(22.05f + 4.3f * i, 2.9f, -1.6f, 4.3f, s1 + .46f, dark(0x4a463e)); }
  m.st = trim, cornice({{19.8f, s1 + .3f}, {32.9f, s1 + .3f}}, 7.0f, .8f, 1.0f, false), cornice({{32.9f, s0}, {19.8f, s0}}, 7.0f, .5f, 1.0f, false);
  palaisroyal_rail({19.9f, s1 + .4f}, {32.8f, s1 + .4f}, 7.0f, 1.2f), palaisroyal_rail({32.8f, s0 - .1f}, {19.9f, s0 - .1f}, 7.0f, 1.2f);
  m.st = zinc(), m.quad({7, 7.02f, s1 + .2f}, {45.7f, 7.02f, s1 + .2f}, {45.7f, 7.02f, s0}, {7, 7.02f, s0});
  for (float x : {20.2f, 24.2f, 28.5f, 32.5f}) {
    m.st = trim;
    if (nr) for (float e : {-.62f, .62f}) louvre_column({x + e, .5f, s1 + .85f}, .38f, 5.5f, true);
    if (nr) box({x - 1.1f, -1.6f, s1 + .3f}, {x + 1.1f, .5f, s1 + 1.4f}, 16 | 4), box({x - 1.2f, 6.0f, s1 + .3f}, {x + 1.2f, 7.0f, s1 + 1.4f}, 16);
    else box({x - .95f, -1.6f, s1 + .3f}, {x + .95f, 7.0f, s1 + 1.3f}, 16 | 4);
    solid({x - 1.1f, -1.6f, s0}, {x + 1.1f, 9, s1 + 1.4f});
    if (nr) m.st = carved(0xc6bca7, .02f), box({x - .75f, 7.0f, s1 + .1f}, {x + .75f, 8.6f, s1 + 1.3f}, 4), louvre_man({x - .35f, 8.6f, s1 + .7f}, 1.9f, -.4f, 0), louvre_man({x + .35f, 8.6f, s1 + .7f}, 2.1f, .4f, 1);
  }
  if (nr) {  // gates of gilded iron, standing open
    for (int i = 0; i < 3; i++) for (float e : {-1.f, 1.f}) {
      const float x = 22.05f + 4.3f * i + e * 1.42f;
      m.st = lattice(0x1e2622, .10f), panel({x, -.1f, s0 - 1.35f}, {x, -.1f, s0}, {x, 3.4f, s0}, {x, 3.4f, s0 - 1.35f}, 0, 0, 4, 10), panel({x, -.1f, s0}, {x, -.1f, s0 - 1.35f}, {x, 3.4f, s0 - 1.35f}, {x, 3.4f, s0}, 0, 0, 4, 10);
      m.st = gold(.02f); for (int j = 0; j < 4; j++) m.cyl({x, 3.4f, s0 - .2f - j * .32f}, {x, 3.72f, s0 - .2f - j * .32f}, .05f, .0f + .01f, 4, false);
    }
  }
  // ---- what one bumps into ----
  solid({7, -2, s0}, {19.2f, 9, s1 + .9f}), solid({33.5f, -2, s0}, {45.7f, 9, s1 + .9f});
  solid({45.7f, -2, S0}, {E, 14, F + 1.2f});
  solid({-25, -2, N0}, {-23.25f, 14, S0}), solid({-20.75f, -2, N0}, {C - 1.35f, 17, S0}), solid({C + 1.35f, -2, N0}, {E, 17, S0});
  for (float e : {-1.f, 1.f}) solid({e > 0 ? C + 1.35f : C - 6.45f, -2, S0}, {e > 0 ? C + 6.45f : C - 1.35f, 17, S0 + 2.2f});
  lamp({C, 6.5f, 81}, vec3{1.f, .78f, .5f} * 8.f, 18), lamp({26.35f, 5.5f, 93.5f}, vec3{1.f, .78f, .5f} * 7.f, 15);
}
// The house of Moliere, by the same Victor Louis: a walk behind columns on two sides, a floor of tall windows, a low one, and the great zinc roof over hall and stage
void palaisroyal_theatre() {
  const float X0 = -76.3f, X1 = -25, Z0 = 15.2f, Z1 = 63.6f, X2 = -33, Z2 = 54.5f, G = 3.9f;
  const Finish wall = palaisroyal_wall(), shade = palaisroyal_shade();
  const int nS = 10;
  palaisroyal_front({X0, Z1}, {X2, Z1}, 5, (X2 - X0) / nS, 120, true, nr ? -2 : -1);  // Place Colette
  palaisroyal_front({X0, Z0}, {X0, Z1}, 5, 4.45f, 140);                              // Rue de Richelieu
  palaisroyal_front({X2, Z1}, {X2, Z2}, 6, 4.5f, 160), palaisroyal_front({X2, Z2}, {X1, Z2}, 6, 4.0f, 165), palaisroyal_front({X1, 36}, {X1, Z0}, 6, 4.3f, 170), palaisroyal_front({X1, Z0}, {X0, Z0}, 6, 4.3f, 180);
  m.st = wall, m.quad({X1, 0, Z2}, {X1, 0, 36}, {X1, 18.4f, 36}, {X1, 18.4f, Z2});
  if (nr) {  // the walk behind the columns: paving, ceiling, five doors
    m.st = shade, m.quad({X0, -1.5f, Z1 - G}, {X2, -1.5f, Z1 - G}, {X2, 5.6f, Z1 - G}, {X0, 5.6f, Z1 - G}), m.quad({X0, 5.6f, Z1}, {X0, 5.6f, Z1 - G}, {X2, 5.6f, Z1 - G}, {X2, 5.6f, Z1});
    m.quad({X0 + .3f, -1.5f, Z1}, {X0 + .3f, -1.5f, Z1 - G}, {X0 + .3f, 5.6f, Z1 - G}, {X0 + .3f, 5.6f, Z1}), m.quad({X2 - .3f, -1.5f, Z1 - G}, {X2 - .3f, -1.5f, Z1}, {X2 - .3f, 5.6f, Z1}, {X2 - .3f, 5.6f, Z1 - G});
    floor(X0 + .3f, Z1 - G, X2 - .3f, Z1 + .3f, S(0xaaa394, M_SIDEWALK, .8f), .07f, 6);
    const float P = (X2 - X0) / nS, w = 2.6f, sp = 5.2f - w * .5f;
    m.st = wall;
    { Turned t(*this, {0, 0, Z1 - .8f}, PI); pierced(-X2, -X0, -1.5f, 5.6f, 0, nS, w, -1.5f, sp); }
    for (int i = 0; i < nS; i++) {
      const float c = X0 + (i + .5f) * P;
      m.st = wall, reveal(c, w, -1.5f, sp, Z1 - .8f, Z1);
      Turned t(*this, {c, ground(c, Z1 - G), Z1 - G});
      const bool door = i % 2 == 1;
      m.st = palaisroyal_trim(), opening({0, door ? 0 : .6f, 0}, 1.9f, door ? 3.6f : 3.0f, false, door ? S(0x5a4a34, M_MONUMENT, .3f, .5f, 0) : dark(0x3a2c28), .22f, .12f);
      m.st = wood(0x4a2a20); if (door) for (float x : {-.95f, 0.f, .95f}) box({x - .05f, 0, .03f}, {x + .05f, 3.6f, .10f}, 16);
      if (i & 1) m.st = S(0xe6d9ba, M_MONUMENT, .5f, .30f, 0), m.cyl({0, 4.1f, 1.9f}, {0, 4.7f, 1.9f}, .14f, .22f, 6), m.st = iron(), m.cyl({0, 4.7f, 1.9f}, {0, 5.6f, 1.9f}, .025f, .025f, 4, false);
    }
    for (int i = 0; i <= nS; i++) { const float x = X0 + i * P, l = i ? x - (P - w) * .5f : x, r = i < nS ? x + (P - w) * .5f : x; solid({l, -2, Z1 - .8f}, {r, 18, Z1 + .9f}); }
    solid({X0, -2, Z1 - G}, {X0 + .3f, 18, Z1}), solid({X2 - .3f, -2, Z1 - G}, {X2, 18, Z1});
  }
  solid({-15, -2, Z2}, {7, 14, 89.5f}), solid({X0 - .5f, -2, Z0}, {X2, 18, Z1 - G}), solid({X2 - 1, -2, Z0}, {X1, 18, Z2});
  // the roof: a steep foot all round, over the hall a long hump of zinc, over the stage a box
  const std::vector<vec2> ring{{X0 + .8f, Z0 + .8f}, {X1 - .8f, Z0 + .8f}, {X1 - .8f, Z2 - .8f}, {X2 - .8f, Z2 - .8f}, {X2 - .8f, Z1 - .8f}, {X0 + .8f, Z1 - .8f}};
  louvre_roof(ring, true, 18.4f, 3.2f, 3.6f);
  m.st = zinc(0xa3aab0);
  const float a = X0 + 7, b = X2 - 5, c = Z0 + 18, d = Z1 - 6;
  hip(a, c, b, d, 22.0f, 9, 5.2f, zinc(0xa9b0b5));
  m.st = wall, box({a + 6, 21.5f, Z0 + 5}, {b - 4, 28.5f, c - 1}, 4 | 8), m.st = zinc(0xa3aab0), hip(a + 5.6f, Z0 + 4.6f, b - 3.6f, c - .6f, 28.5f, 8, 2.4f, zinc());
  if (nr) { m.st = palaisroyal_trim(), cornice(Site::box(a + 6, Z0 + 5, b - 4, c - 1), 28.6f, .4f, .7f); for (float x : {X0 + 9, X2 - 8}) louvre_stack(x, Z1 - 5, 21, 25.2f, 1.2f, .5f); }
  palaisroyal_wing(0);
  lamp({-55, 5.0f, 66.5f}, vec3{1.f, .78f, .5f} * 8.f, 18);
}
// A row of plain Doric columns from a to b with their beam, seen from both sides
void palaisroyal_column(vec3 p, float r, float h) {
  if (!nr) { box({p.x - r, p.y, p.z - r}, {p.x + r, p.y + h, p.z + r}, 4 | 8); return; }
  lathe(p, {{r * 1.3f, -.8f}, {r * 1.3f, .14f}, {r * 1.0f, .30f}, {r * .85f, h - r * .9f}, {r * 1.25f, h - r * .4f}}, 7);
  box({p.x - r * 1.3f, p.y + h - r * .4f, p.z - r * 1.3f}, {p.x + r * 1.3f, p.y + h, p.z + r * 1.3f}, 8);
}
void palaisroyal_court() {
  const Finish wall = palaisroyal_wall(), trim = palaisroyal_trim(), shade = palaisroyal_shade(), pave = S(0xaaa394, M_SIDEWALK, .8f);
  const float XW = -25, XE = 41.5f, W0 = -49.0f, E0 = 64.3f, HW = -27.0f, HE = 42.4f, Z0 = -14, ZN = -41, E1 = 36, PW = -43.5f, PE = 58.5f;  // the court; the outer sides; the open halls at both ends of the colonnades and their back walls
  // ---- the two side wings of the court ----
  palaisroyal_front({XE, Z0}, {XE, E1}, 0, 4.2f, 210), palaisroyal_front({XW, 15.2f}, {XW, Z0}, 0, 4.1f, 220);
  palaisroyal_front({XW, Z0}, {HW, Z0}, 0, 2, 230), palaisroyal_front({HE, Z0}, {XE, Z0}, 0, 2, 231);
  m.st = zinc(), m.quad({W0, 12.85f, 15.2f}, {XW, 12.85f, 15.2f}, {XW, 12.85f, Z0}, {W0, 12.85f, Z0}), m.quad({XE, 12.85f, E1}, {E0, 12.85f, E1}, {E0, 12.85f, Z0}, {XE, 12.85f, Z0}), m.quad({W0, 12.85f, Z0}, {HW, 12.85f, Z0}, {HW, 12.85f, ZN}, {W0, 12.85f, ZN}), m.quad({HE, 12.85f, Z0}, {E0, 12.85f, Z0}, {E0, 12.85f, ZN}, {HE, 12.85f, ZN});
  solid({W0, -2, Z0}, {XW, 14, 14.5f}), solid({XE, -2, Z0}, {E0, 14, E1});
  // their sides to the streets, with a passage each into the halls
  for (int e = 0; e < 2; e++) {
    const float x = e ? E0 : W0, g0 = -31, g1 = -27, a = e ? E1 : ZN, b = e ? ZN   : 15.2f, p = e ? g1 : g0, q = e ? g0 : g1;
    windows({x, 0, a}, {x, 0, p}, 0, 12.0f, 3, 3.4f, rgb(0xc9bea9), 40 + e, HS_STONE), windows({x, 0, q}, {x, 0, b}, 0, 12.0f, 3, 3.4f, rgb(0xc9bea9), 42 + e, HS_STONE);
    m.st = wall, m.quad({x, -2, a}, {x, -2, p}, {x, 0, p}, {x, 0, a}), m.quad({x, -2, q}, {x, -2, b}, {x, 0, b}, {x, 0, q}), m.quad({x, 4.4f, p}, {x, 4.4f, q}, {x, 12.0f, q}, {x, 12.0f, p});
    m.st = trim, cornice({{x, a}, {x, b}}, 12.8f, .6f, .9f, false);
    if (!nr) { m.st = dark(0x3a3832), m.quad({x, -2, p}, {x, -2, q}, {x, 4.4f, q}, {x, 4.4f, p}); }
    const float hx = e ? PE : PW, l = std::min(x, hx), r = std::max(x, hx);  // between the street and the hall
    solid({l, -2, ZN}, {r, 14, g0}), solid({l, -2, g1}, {r, 14, Z0});
    if (nr) {
      m.st = shade, m.quad({l, -2, g0}, {r, -2, g0}, {r, 4.4f, g0}, {l, 4.4f, g0}), m.quad({r, -2, g1}, {l, -2, g1}, {l, 4.4f, g1}, {r, 4.4f, g1}), m.quad({l, 4.4f, g1}, {l, 4.4f, g0}, {r, 4.4f, g0}, {r, 4.4f, g1});
      // the hall: back wall, ceiling, columns
      const float o = e ? HE : HW, i0 = std::min(hx, o), i1 = std::max(hx, o);
      auto back = [&](float z1, float z0, float y) { if (e) m.quad({hx, y, z0}, {hx, y, z1}, {hx, 6.05f, z1}, {hx, 6.05f, z0}); else m.quad({hx, y, z1}, {hx, y, z0}, {hx, 6.05f, z0}, {hx, 6.05f, z1}); };
      m.st = wall, back(g0, ZN, -2), back(g1, g0, 4.4f), back(Z0, g1, -2);
      m.quad({i0, -2, Z0}, {i1, -2, Z0}, {i1, 6.05f, Z0}, {i0, 6.05f, Z0});
      m.st = shade, m.quad({i0, 6.05f, Z0}, {i0, 6.05f, ZN}, {i1, 6.05f, ZN}, {i1, 6.05f, Z0});
      floor(i0, ZN - .4f, i1, Z0, pave, .07f, 7), floor(l, g0, r, g1, pave, .07f, 7);
      m.st = trim;
      for (int j = 0; j < 7; j++) for (int k_ = 0; k_ < 3; k_++) {
        const vec2 c{lerp(o + (e ? .55f : -.55f), hx, k_ / 3.f), lerp(ZN + .75f, Z0 - .8f, j / 6.f)};
        if (j == 0 && k_ < 3 && e >= 0 && k_ > 0) continue;  // the north side has its own arches
        const float g_ = ground(c.x, c.y);
        palaisroyal_column({c.x, g_, c.y}, .42f, 6.05f - g_), solidRound({c.x, 0, c.y}, .5f, g_ - 1, 6);
      }
    }
    // the floors over the hall, on the side of the colonnades and on that of the garden
    const louvre_Rows up{palaisroyal_rows(0)[1]};
    const vec2 s0 = e ? vec2{HE, ZN} : vec2{HW, Z0}, s1 = e ? vec2{HE, Z0} : vec2{HW, ZN}, n0 = e ? vec2{E0, ZN} : vec2{HW, ZN}, n1 = e ? vec2{HE, ZN} : vec2{W0, ZN};
    louvre_face(s0, s1, up, 0, 4.5f, 240 + e), palaisroyal_bands(s0, s1, up), palaisroyal_rail(s0, s1, 12.8f, 1.2f);
    louvre_face(n0, n1, up, 0, 4.4f, 250 + e), palaisroyal_bands(n0, n1, up), palaisroyal_rail(n0, n1, 12.8f, 1.2f);
    m.st = trim;
    const vec2 d0 = norm(s1 - s0), d1 = norm(n1 - n0);
    mould({s0 - d0 * .01f, s1}, {{-.9f, 6.05f}, {.1f, 6.05f}, {.1f, 6.4f}, {0, 6.45f}}, false);
    m.st = wall;  // piers under the front to the garden
    const float W = fabsf(n1.x - n0.x);
    { Turned t(*this, {n0.x, 0, n0.y}, atan2f(d1.y, d1.x));
      const float sx = e ? E0 - PE : W - (HW - PW), sL = e ? sx : 0, sR = e ? W : W - (PW - W0);  // where it is open: from sL to sR
      const int n = 4;
      if (nr) {
        pierced(sL, sR, -2, 6.5f, 0, n, 3.0f, -2, 3.9f);
        for (int i = 0; i < n; i++) reveal(sL + (sR - sL) * (i + .5f) / n, 3.0f, -2, 3.9f, -.8f, 0);
        { Turned q(*this, {0, 0, -.8f}, PI); pierced(-sR, -sL, -2, 6.05f, 0, n, 3.0f, -2, 3.9f); }
      } else { m.quad({sL, -2, 0}, {sR, -2, 0}, {sR, 6.5f, 0}, {sL, 6.5f, 0}); for (int i = 0; i < n; i++) saintsulpice_pane(sL + (sR - sL) * (i + .5f) / n, 3.0f, -2, 3.9f, .15f, dark(0x4a463e)); }
      m.st = wall;
      if (e) m.quad({0, -2, 0}, {sL, -2, 0}, {sL, 6.5f, 0}, {0, 6.5f, 0}); else m.quad({sR, -2, 0}, {W, -2, 0}, {W, 6.5f, 0}, {sR, 6.5f, 0});
      m.st = trim, mould({{0, 0}, {W, 0}}, {{0, 5.9f}, {.15f, 6.0f}, {.15f, 6.35f}, {0, 6.4f}}, false);
      for (int i = 0; i <= n; i++) {
        const float w = (sR - sL) / n, c = sL + w * i, a_ = i ? c - (w - 3.0f) * .5f : c, b_ = i < n ? c + (w - 3.0f) * .5f : c;
        const float xa = n0.x + d1.x * a_, xb = n0.x + d1.x * b_;
        solid({std::min(xa, xb), -2, ZN}, {std::max(xa, xb), 14, ZN + .8f});
      } }
  }
  // ---- the two colonnades between court and garden with their terraces; two flat basins between them ----
  for (int e = 0; e < 2; e++) {
    const float z0 = e ? -20.0f : ZN, z1 = e ? Z0 : -35.0f, H = 5.0f;
    const int n = 17;
    m.st = trim;
    for (int j = 0; j < 2; j++) {
      const float z = j ? z1 - .6f : z0 + .6f;
      for (int i = 0; i <= n; i++) {
        const float x = lerp(HW + .7f, HE - .7f, (float)i / n), g_ = ground(x, z);
        if (nr || (i % 2 == 0 && j == e)) palaisroyal_column({x, g_, z}, .40f, H - g_);
        solidRound({x, 0, z}, .48f, g_ - 1, H);
      }
    }
    const std::vector<vec2> f0{{HW, z1}, {HE, z1}}, f1{{HE, z0}, {HW, z0}};
    const std::vector<vec2> prof = nr ? std::vector<vec2>{{-1.2f, H}, {0, H}, {0, H + .3f}, {.05f, H + .32f}, {.05f, H + .75f}, {.4f, H + .95f}, {.45f, H + 1.2f}, {-.2f, H + 1.22f}} : std::vector<vec2>{{-.8f, H}, {0, H}, {.35f, H + .9f}, {.35f, H + 1.2f}};
    mould(f0, prof, false), mould(f1, prof, false);
    if (nr) {
      m.st = shade, m.quad({HW, H + .25f, z1 - 1.1f}, {HW, H + .25f, z0 + 1.1f}, {HE, H + .25f, z0 + 1.1f}, {HE, H + .25f, z1 - 1.1f});
      m.st = trim, mould({{HE, z1 - 1.2f}, {HW, z1 - 1.2f}}, {{0, H}, {0, H + .26f}}, false), mould({{HW, z0 + 1.2f}, {HE, z0 + 1.2f}}, {{0, H}, {0, H + .26f}}, false);
      floor(HW, z0, HE, z1, pave, .07f, 9);
    }
    m.st = S(0xb5ad9c, M_SIDEWALK, .8f), m.quad({HW, H + 1.2f, z1}, {HE, H + 1.2f, z1}, {HE, H + 1.2f, z0}, {HW, H + 1.2f, z0});
    palaisroyal_rail({HW, z1 + .1f}, {HE, z1 + .1f}, H + 1.2f, 1.1f), palaisroyal_rail({HE, z0 - .1f}, {HW, z0 - .1f}, H + 1.2f, 1.1f);
  }
  if (nr) for (float x : {-9.f, 24.f}) {
    const float g_ = ground(x, -27.5f);
    m.st = S(0x6a6c6e, M_STONE, .5f, 0, .3f), box({x - 4, g_ - .6f, -31.5f}, {x + 4, g_ + .34f, -23.5f}, 4 | 8);
    m.quad({x - 4, g_ + .34f, -23.5f}, {x + 4, g_ + .34f, -23.5f}, {x + 3.6f, g_ + .34f, -23.9f}, {x - 3.6f, g_ + .34f, -23.9f}), m.quad({x + 4, g_ + .34f, -31.5f}, {x - 4, g_ + .34f, -31.5f}, {x - 3.6f, g_ + .34f, -31.1f}, {x + 3.6f, g_ + .34f, -31.1f});
    m.quad({x - 4, g_ + .34f, -31.5f}, {x - 4, g_ + .34f, -23.5f}, {x - 3.6f, g_ + .34f, -23.9f}, {x - 3.6f, g_ + .34f, -31.1f}), m.quad({x + 4, g_ + .34f, -23.5f}, {x + 4, g_ + .34f, -31.5f}, {x + 3.6f, g_ + .34f, -31.1f}, {x + 3.6f, g_ + .34f, -23.9f});
    m.st = S(0x2a5a60, M_WATER, .05f, 0, .3f), m.quad({x - 3.6f, g_ + .28f, -23.9f}, {x + 3.6f, g_ + .28f, -23.9f}, {x + 3.6f, g_ + .28f, -31.1f}, {x - 3.6f, g_ + .28f, -31.1f});
    solid({x - 4, g_ - 1, -31.5f}, {x + 4, g_ + .34f, -23.5f});
  }
  // ---- the field of columns in black and white, in the grid of the great pillars round it; their tops rise and fall in waves ----
  const Finish black = S(0x2a2b2d, M_STONE, .45f, 0, .2f), white = S(0xe4e2dc, M_STONE, .45f, 0, .2f);
  for (int j = 0; j < 13; j++)
    for (int i = 0; i < 19; i++) {
      const vec2 c{-20.5f + i * 3.19f, -8.6f + j * 3.19f};
      if (fabsf(c.x - 26.35f) < 1.9f || (c.x < -17 && c.y > 25)) continue;  // clear ways through
      const float g_ = ground(c.x, c.y), h = .45f + .30f * roundf((.5f + .5f * sinf(i * .52f + j * .31f)) * (.5f + .5f * cosf(j * .57f - i * .22f)) * 6.4f), r = .31f;
      if (!nr) { if (h > 1.2f && (i + j) % 2) m.st = S(0x8b8a87, M_STONE, .5f), box({c.x - .28f, g_ - .3f, c.y - .28f}, {c.x + .28f, g_ + h, c.y + .28f}, 4); continue; }
      std::vector<vec3> top;
      for (int q = 0; q < 10; q++) {
        const float a = TAU * q / 10, b = TAU * (q + 1) / 10;
        m.st = q & 1 ? black : white;
        m.quad({c.x + cosf(b) * r, g_ - .3f, c.y + sinf(b) * r}, {c.x + cosf(a) * r, g_ - .3f, c.y + sinf(a) * r}, {c.x + cosf(a) * r, g_ + h, c.y + sinf(a) * r}, {c.x + cosf(b) * r, g_ + h, c.y + sinf(b) * r});
        top.push_back({c.x + cosf(-a) * r, g_ + h, c.y + sinf(-a) * r});
      }
      m.st = white, sheet(top);
      solidRound({c.x, 0, c.y}, r + .02f, g_ - 1, g_ + h);
    }
  lamp({8, 4.5f, -17}, vec3{1.f, .78f, .5f} * 7.f, 18), lamp({8, 4.5f, -38}, vec3{1.f, .78f, .5f} * 7.f, 18);
}
// The range north of the garden, on Rue de Beaujolais: at both ends of its walk a hall of columns opens to the street
void palaisroyal_north() {
  const int n = 26;
  const float D = 16.5f, P = (PR_NE.x - PR_NW.x) / n, x0 = PR_NW.x - 10.3f, x1 = PR_NE.x + 11.0f, Z = PR_NW.y - D, zg = PR_NW.y - PR_G, top = PR_Y3 - .4f;
  const float a = PR_NW.x + 3 * P, b = PR_NW.x + 23 * P;  // between the two halls
  const Finish wall = palaisroyal_wall(), trim = palaisroyal_trim(), shade = palaisroyal_shade();
  palaisroyal_gallery(PR_NW, PR_NE, n, D, 60, 3, 23, {}, false);
  for (int e = 0; e < 2; e++) {
    const float l = e ? b : PR_NW.x, r = e ? PR_NE.x : a, o = e ? x1 : x0, in = e ? PR_NE.x + PR_G : PR_NW.x - PR_G, gl = ground((l + r) * .5f, Z + 6);
    // the outer end of the range, beyond the walk of the long side
    const mat4 keep = palaisroyal_lay(e ? vec2{r, Z} : vec2{l, Z}, e ? vec2{l, Z} : vec2{r, Z});  // keeps the slope of the street for what is painted on it
    m.X = keep;
    const float g_ = std::min(ground(o, Z), ground(l, Z)) - .1f;
    m.st = wall;
    if (e) windows({o, 0, PR_NW.y}, {o, 0, Z}, g_, g_ + top, 4, 2.9f, rgb(0xc9bea9), 66, HS_STONE), windows({o, 0, Z}, {r, 0, Z}, g_, g_ + top, 4, 2.9f, rgb(0xc9bea9), 67, HS_STONE);
    else windows({o, 0, Z}, {o, 0, PR_NW.y}, g_, g_ + top, 4, 2.9f, rgb(0xc9bea9), 68, HS_STONE), windows({l, 0, Z}, {o, 0, Z}, g_, g_ + top, 4, 2.9f, rgb(0xc9bea9), 69, HS_STONE);
    m.st = trim;
    if (e) cornice({{o, PR_NW.y}, {o, Z}, {r, Z}}, g_ + PR_Y3, .5f, .8f, false); else cornice({{l, Z}, {o, Z}, {o, PR_NW.y}}, g_ + PR_Y3, .5f, .8f, false);
    m.st = zinc(0x9aa1a7);
    const float X0 = std::min(o, e ? r : l), X1 = std::max(o, e ? r : l);
    m.quad({X0, g_ + PR_Y3, PR_NW.y + .02f}, {X1, g_ + PR_Y3, PR_NW.y + .02f}, {X1, g_ + PR_Y3, Z}, {X0, g_ + PR_Y3, Z});
    solid({std::min(o, in), g_ - 2, Z}, {std::max(o, in), g_ + PR_Y3, PR_NW.y});
    // over the opening to the street
    m.st = wall, windows({r, 0, Z}, {l, 0, Z}, gl + 5.9f, gl + top, 2, 2.9f, rgb(0xc9bea9), 70 + e, HS_STONE);
    m.st = trim, cornice({{r, Z}, {l, Z}}, gl + PR_Y3, .5f, .8f, false), mould({{r, Z}, {l, Z}}, {{-1.0f, gl + 5.3f}, {.12f, gl + 5.3f}, {.12f, gl + 5.8f}, {.3f, gl + 5.95f}, {0, gl + 6.0f}}, false);
    if (!nr) { m.st = dark(0x3a3832), m.quad({r, gl - 1.5f, Z}, {l, gl - 1.5f, Z}, {l, gl + 5.4f, Z}, {r, gl + 5.4f, Z}); m.st = trim; for (int i = 0; i < 4; i++) { const float x = lerp(l + .6f, r - .6f, i / 3.f); m.quad({x + .4f, gl - 1.5f, Z - .16f}, {x - .4f, gl - 1.5f, Z - .16f}, {x - .4f, gl + 5.4f, Z - .16f}, {x + .4f, gl + 5.4f, Z - .16f}); } continue; }
    m.st = wall;
    const float L = e ? l : in, R = e ? in : r;  // the hall: its two sides, the wall at the end of the long walk, ceiling, columns
    m.quad({l, gl - 2, zg}, {l, gl - 2, Z}, {l, gl + 5.8f, Z}, {l, gl + 5.8f, zg}), m.quad({r, gl - 2, Z}, {r, gl - 2, zg}, {r, gl + 5.8f, zg}, {r, gl + 5.8f, Z});
    if (e) m.quad({r, gl - 2, zg}, {R, gl - 2, zg}, {R, gl + 5.8f, zg}, {r, gl + 5.8f, zg}), m.quad({in, gl - 2, zg}, {in, gl - 2, PR_NW.y}, {in, gl + 5.8f, PR_NW.y}, {in, gl + 5.8f, zg});
    else m.quad({L, gl - 2, zg}, {l, gl - 2, zg}, {l, gl + 5.8f, zg}, {L, gl + 5.8f, zg}), m.quad({in, gl - 2, PR_NW.y}, {in, gl - 2, zg}, {in, gl + 5.8f, zg}, {in, gl + 5.8f, PR_NW.y});
    m.st = shade, m.quad({L, gl + 5.6f, PR_NW.y}, {L, gl + 5.6f, Z}, {R, gl + 5.6f, Z}, {R, gl + 5.6f, PR_NW.y});
    floor(l, Z, r, zg, S(0xaaa394, M_SIDEWALK, .8f), .06f, 6);
    m.st = trim;
    for (int j = 0; j < 4; j++) for (int i = 0; i < 4; i++) {
      const vec2 c{lerp(l + .6f, r - .6f, i / 3.f), lerp(Z + .6f, zg - .6f, j / 3.f)};
      const float q = ground(c.x, c.y);
      if ((i == 1 || i == 2) && (j == 1 || j == 2)) continue;
      palaisroyal_column({c.x, q, c.y}, .42f, gl + 5.6f - q), solidRound({c.x, 0, c.y}, .5f, q - 1, q + 5.5f);
    }
    if (e) solid({r, gl - 2, Z}, {in, gl + PR_Y3, zg}); else solid({in, gl - 2, Z}, {l, gl + PR_Y3, zg});
  }
  // the middle of the front to the street
  const int k_ = 3;
  for (int i = 0; i < k_; i++) {
    const vec2 p{lerp(b, a, (float)i / k_), Z}, q{lerp(b, a, (i + 1.f) / k_), Z};
    const mat4 keep = palaisroyal_lay(p, q);
    const float L = len(q - p);
    windows({0, 0, 0}, {L, 0, 0}, 0, top, 4, 2.9f, rgb(0xc9bea9), 60 + i, HS_STONE), m.st = wall, m.quad({0, -1.8f, 0}, {L, -1.8f, 0}, {L, 0, 0}, {0, 0, 0});
    m.st = trim, cornice({{0, 0}, {L, 0}}, PR_Y3, .5f, .8f, false);
    m.X = keep;
  }
  lamp({-38, 6.2f, -280}, vec3{1.f, .78f, .5f} * 6.f, 13);
}
// The garden: three rows of clipped limes along either side, a round basin in the middle, beds of flowers round the lawns, a few figures of marble, benches
void palaisroyal_garden() {
  const vec2 o{5.6f, -154};
  Rng r(34);
  // the double rows of trees come from the survey: about 300 of them, at x -34.5, -29.5, -15.8, -10.2, 20, 25.2, 38.8 and 43.9 in the middle
  // the basin with a sheaf of jets
  const float g = ground(o.x, o.y), R = 9.5f, W = g + .30f;
  const Finish rim = carved(0xbdb4a2, .008f), water = S(0x2a5a60, M_WATER, .05f, 0, .3f);
  const int n = nr ? 36 : 10;
  m.st = rim;
  if (nr) lathe({o.x, g, o.y}, {{R + .75f, -.8f}, {R + .75f, .34f}, {R + .68f, .42f}, {R + .05f, .42f}, {R, .36f}, {R, .1f}}, n);
  else lathe({o.x, g, o.y}, {{R + .75f, -.8f}, {R + .75f, .42f}, {R, .42f}}, n);
  m.st = water;
  std::vector<vec3> p;
  for (int i = 0; i < n; i++) p.push_back({o.x + cosf(-TAU * i / n) * (R + .1f), W, o.y + sinf(-TAU * i / n) * (R + .1f)});
  sheet(p);
  if (nr) {
    m.st = trocadero_water();
    for (int k_ = 0; k_ < 2; k_++) for (int i = 0; i < (k_ ? 14 : 8); i++) {
      const float a = TAU * i / (k_ ? 14 : 8), h = k_ ? 3.4f : 5.0f, run = k_ ? 3.4f : 1.5f;
      vec3 q{o.x + cosf(a) * .5f, W, o.y + sinf(a) * .5f};
      for (int j = 1; j <= 4; j++) { const float t = j / 4.f; const vec3 s_{o.x + cosf(a) * (.5f + run * t), W + h * 4 * t * (1 - t) * .9f + .02f, o.y + sinf(a) * (.5f + run * t)}; m.cyl(q, s_, .035f + .018f * (j - 1), .035f + .018f * j, 4, false), q = s_; }
    }
    m.cyl({o.x, W, o.y}, {o.x, W + 5.2f, o.y}, .09f, .04f, 6, false);
    for (int i = 0; i < 12; i++) { const float a = TAU * i / 12, a2 = a; solidTurned({o.x + cosf(a) * (R + .38f), 0, o.y + sinf(a) * (R + .38f)}, .38f, 2.7f, a2, g - 1, g + .42f); }
  }
  // the lawns with their beds: the grass of the map is only their middle
  static const unsigned BLOOM[5] = {0xb5333a, 0xe3b52c, 0xe6e0d2, 0x9b3f78, 0xd9713a};
  const Finish grass = S(0x5c6f35, M_GRASS, .95f);
  for (int e = 0; e < 2; e++) {
    const float z0 = e ? -124.5f : -246, z1 = e ? -58 : -183.5f, x0 = -5.5f, x1 = 17.0f;
    if (nr) floor(x0, z0, x1, z1, grass, .11f, 7.5f);
    else m.st = grass, m.quad({x0, ground(x0, z1) + .15f, z1}, {x1, ground(x1, z1) + .15f, z1}, {x1, ground(x1, z0) + .15f, z0}, {x0, ground(x0, z0) + .15f, z0});
    if (!nr) continue;
    auto fence = [&](vec2 a, vec2 b) {  // low hoops of iron round the grass
      const mat4 keep = palaisroyal_lay(a, b);
      const float L = len(b - a);
      const int c = std::max(1, (int)(L / 9));
      m.st = lattice(0x24382c, .09f);
      for (int i = 0; i < c; i++) { const float u0 = L * i / c, u1 = L * (i + 1) / c; panel({u0, .05f, 0}, {u1, .05f, 0}, {u1, .48f, 0}, {u0, .48f, 0}, 0, 0, (u1 - u0) / .3f, 1.5f), panel({u1, .05f, 0}, {u0, .05f, 0}, {u0, .48f, 0}, {u1, .48f, 0}, 0, 0, (u1 - u0) / .3f, 1.5f); }
      m.X = keep;
    };
    fence({x0, z1}, {x1, z1}), fence({x1, z1}, {x1, z0}), fence({x1, z0}, {x0, z0}), fence({x0, z0}, {x0, z1});
    auto bed = [&](vec2 a, vec2 b, int c) {  // a border of flowers from a to b
      const vec2 d = b - a;
      const int N = (int)(len(d) / 1.15f);
      for (int i = 0; i < N; i++) for (int j = 0; j < 2; j++) {
        const vec2 q = a + d * ((i + .5f) / N) + norm(vec2{-d.y, d.x}) * ((j - .5f) * 1.0f);
        const float h = r.r(.26f, .44f);
        m.crown({q.x, ground(q.x, q.y) + h * .8f, q.y}, {.62f, h, .62f}, rgb((i / 4 + j) % 3 ? BLOOM[(c + i / 6) % 5] : 0x4d6a2e), r.r(0, 3));
      }
    };
    bed({x0 + 2.0f, z0 + 2}, {x0 + 2.0f, z1 - 2}, e), bed({x1 - 2.0f, z0 + 2}, {x1 - 2.0f, z1 - 2}, e + 2);
    for (float z : {z0 + 8, z1 - 8}) {  // marble on plinths
      const float x = 5.7f, y = ground(x, z);
      Turned t(*this, {x, y, z});
      m.st = stone(0xc9c0ae, .6f, .01f), box({-.6f, -.4f, -.6f}, {.6f, 1.5f, .6f}, 4), box({-.72f, 1.5f, -.72f}, {.72f, 1.68f, .72f});
      m.st = carved(0xe2ded4, .016f), figure({0, 1.68f, 0}, 2.1f, z > -154 ? 0 : PI, z == z0 + 8 ? RAISE : STAND);
      solid({x - .7f, y - 1, z - .7f}, {x + .7f, y + 3.7f, z + .7f});
    }
  }
  if (!nr) return;
  for (int e = 0; e < 2; e++) for (int i = 0; i < 12; i++) {  // benches along both walks, with their backs to the inner trees
    const float z = -63.3f - i * 15.6f, x = (e ? 27.4f : -18.0f) + .01f * (z + 154);
    k.prop(PR_BENCH, at({x, ground(x, z), z}), yaw + (e ? 0 : PI) + PI / 2);
  }
  for (int i = 0; i < 34; i++) {  // green iron chairs round the water, left as people had them
    const float a = TAU * (i + r.r(-.3f, .3f)) / 34, d = i % 5 ? r.r(R + 1.7f, R + 2.3f) : r.r(R + 3.0f, R + 3.8f);
    const vec2 q{o.x + cosf(a) * d, o.y + sinf(a) * d};
    const float turn = a + PI * .5f + r.r(-.35f, .35f), y = ground(q.x, q.y);
    Turned t(*this, {q.x, y, q.y}, turn);
    m.st = iron(0x3c5a44);
    for (float s_ : {-1.f, 1.f}) m.cyl({s_ * .23f, 0, .22f}, {s_ * .21f, .43f, .20f}, .016f, .016f, 4, false), m.cyl({s_ * .23f, 0, -.26f}, {s_ * .21f, .86f, -.28f}, .016f, .016f, 4, false);
    box({-.23f, .42f, -.22f}, {.23f, .45f, .22f});
    box({-.21f, .60f, -.28f}, {.21f, .68f, -.255f}), box({-.21f, .76f, -.285f}, {.21f, .85f, -.26f});
    solidTurned({q.x, 0, q.y}, .24f, .24f, turn, y - .3f, y + .46f);
  }
}
void palaisroyal() {
  switch (part) {
    case 0: palaisroyal_entrance(); break;
    case 1: palaisroyal_theatre(); break;
    case 2: palaisroyal_court(); break;
    case 3: palaisroyal_gallery(PR_SW, PR_NW, 61, 10.3f, 30, 0, 61, {14, 45}, true); break;
    case 4: palaisroyal_north(); break;
    case 5: palaisroyal_gallery(PR_NE, PR_SE, 61, 11.0f, 40, 0, 61, {15, 46}, true); break;
    default: palaisroyal_garden(); break;
  }
}
