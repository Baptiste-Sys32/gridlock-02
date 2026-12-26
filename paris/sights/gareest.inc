// The Gare de l'Est: the hall of 1849 on the left with its great half rose under the statue of Strasbourg, its twin of 1931 on the right under Verdun, a long lower building with
// arcades between them, a wing at either end. One walks under the arcades. Part 0: its left half and the middle; part 1:
// the right half; part 2: the hall across the heads of the tracks and the roofs over the platforms.
// An open gallery: n arches in a wall 1 m thick at z = 26, a wall with doors 4.6 m behind them, a ceiling.
void gareest_gallery(float x0, float x1, int n, int seed) {
  const float P = (x1 - x0) / n, w = P - 1.0f, B = -3, T = 7.0f, SP = 4.3f;
  const int seg = 10;
  const Finish wall = m.st;
  auto top = [&](float) { return T; };
  if (!nr) {  // from afar: the shade behind the arches
    m.quad({x0, B, 26}, {x1, B, 26}, {x1, T, 26}, {x0, T, 26});
    m.st = stone(0x6f675a, 0, .045f);
    for (int i = 0; i < n; i++) sheet(garenord_shape(x0 + P * (i + .5f), w, B, SP, 26.15f, 4));
    m.st = wall;
    return;
  }
  for (int i = 0; i < n; i++) garenord_wall(x0 + P * i, x0 + P * (i + 1), B, top, 26, x0 + P * (i + .5f), w, B, SP, 1, seg);
  garenord_row(x0, x1, B, T, 20.4f, n, 2.6f, B, 3.6f, false, .4f, seed, .6f, 1);
  m.st = wall;
  m.quad({x0, T - .6f, 20.4f}, {x1, T - .6f, 20.4f}, {x1, T - .6f, 25}, {x0, T - .6f, 25});
  {
    Turned t(*this, {0, 0, 0}, PI);
    for (int i = 0; i < n; i++) garenord_wall(-x0 - P * (i + 1), -x0 - P * i, B, top, -25, -x0 - P * (i + .5f), w, B, SP, 0, seg);
    m.st = S(0xefe8d6, M_MONUMENT, .86f, .30f, 0);  // round lamps under the ceiling
    for (int i = 0; i < n; i += 2) m.ball({-x0 - P * (i + .5f), 5.6f, -22.7f}, {.26f, .26f, .26f}, 7, 4);
  }
  for (int i = 0; i <= n; i++) solid({x0 + P * i - .5f, B, 25}, {x0 + P * i + .5f, T, 26});
  solid({x0, B, 14}, {x1, T, 20.4f});
  solid({x0, SP + w * .35f, 20}, {x1, T + .8f, 26});
}
// The half rose: glass of radius R over (cx, y), its face at z, in a net of stone: spokes, a round head between each two of them, a ring of eyes outside.
void gareest_rose(float cx, float y, float z, float R) {
  const Finish trim = m.st;
  const int n = nr ? 24 : 12, k_ = nr ? 14 : 7;
  std::vector<vec3> p;
  for (int i = 0; i <= n; i++) p.push_back({cx + cosf(PI * i / n) * R, y + sinf(PI * i / n) * R, z});
  garenord_pane(p, .40f);
  const float r0 = R * .24f, r1 = R * .68f, d = nr ? .45f : .2f, w = nr ? .26f : .5f;
  auto at_ = [&](float a, float r) { return vec2{cx + cosf(a) * r, y + sinf(a) * r}; };
  garenord_ring(cx, y, r0 - .35f, r0 + .2f, z, z + d, nr ? 12 : 5, 0, PI, nr);
  garenord_bar({cx - R, y + .2f}, {cx + R, y + .2f}, .55f, z, z + d + .1f);
  if (nr) {
    garenord_ring(cx, y, R * .93f, R, z, z + d + .1f, n, 0, PI, true);
    for (int i = 1; i < 8; i++) garenord_bar(at_(PI * i / 8, .3f), at_(PI * i / 8, r0 - .3f), .12f, z, z + .2f);
  } else garenord_ring(cx, y, r1 + .3f, r1 + .9f, z, z + d, 9);
  for (int i = 0; i <= k_; i++) garenord_bar(at_(PI * i / k_, r0), at_(PI * i / k_, r1 + (nr ? 0 : .4f)), w, z, z + d);
  if (!nr) return;
  for (int i = 0; i < k_; i++) {
    const float a = PI * (i + .5f) / k_, q = r1 * sinf(PI * .5f / k_), M = r1 * cosf(PI * .5f / k_);  // the round head between two spokes
    const vec2 c = at_(a, M);
    garenord_ring(c.x, c.y, q - .13f, q + .13f, z, z + d, 6, a - PI / 2, a + PI / 2, true);
  }
  for (int i = 1; i < k_; i++) { const vec2 c = at_(PI * i / k_, R * .825f); garenord_ring(c.x, c.y, R * .058f, R * .058f + .2f, z, z + d, 8, 0, TAU, true); }
  for (int i = 0; i < k_; i++) { const float a = PI * (i + .5f) / k_; garenord_bar(at_(a, r1 * 1.2f), at_(a, R * .94f), .16f, z, z + d * .8f); }
  m.st = trim;
}
void gareest_front() {
  const float fl = .020f, B = -3, F = 26, T = 7.0f, K = -31;
  const Finish wall = stone(0xcdc3af, .5f, fl), trim = carved(0xd9d0bd, fl * 1.1f), statue = carved(0xd6cebd, .026f), roof = zinc(0x8f979c), low = zinc(0x9aa1a6);
  // a storey of windows between two string courses
  auto storey = [&](float x0, float x1, float y0, float y1, float z, int n, float w, float sill, float top, bool arched, int seed) {
    m.st = wall, garenord_row(x0, x1, y0, y1, z, n, w, sill, top, arched, .4f, seed, .45f, 1);
    if (!nr) return;
    const float P = (x1 - x0) / n;
    m.st = trim;
    for (int i = 0; i < n; i++) {
      const float c = x0 + P * (i + .5f);
      box({c - w * .5f - .35f, sill - .28f, z}, {c + w * .5f + .35f, sill, z + .30f}, 16);
      if (arched) garenord_ring(c, top, w * .5f, w * .5f + .30f, z, z + .16f, 8);
      else box({c - w * .5f - .30f, top + .12f, z}, {c + w * .5f + .30f, top + .42f, z + .32f}, 16), garenord_bar({c - w * .5f - .13f, sill}, {c - w * .5f - .13f, top + .12f}, .26f, z, z + .1f), garenord_bar({c + w * .5f + .13f, sill}, {c + w * .5f + .13f, top + .12f}, .26f, z, z + .1f);
    }
  };
  if (part == 0) {
    // ---- the building in the middle: arcades, and two storeys over them
    m.st = wall, gareest_gallery(-24.7f, 24.7f, 13, 3);
    m.st = trim, cornice({{-24.7f, F}, {24.7f, F}}, 7.8f, .55f, .8f, false);
    storey(-24.7f, 24.7f, T, 12.6f, F, 13, 1.6f, 8.8f, 11.5f, true, 4), storey(-24.7f, 24.7f, 12.6f, 17.0f, F, 13, 1.5f, 13.5f, 15.9f, false, 5);
    m.st = trim, box({-24.7f, 12.5f, F}, {24.7f, 12.85f, F + .25f}, 16), cornice({{-24.7f, F}, {24.7f, F}}, 17.6f, .8f, 1.0f, false), balustrade({-24.7f, 17.6f, F - .2f}, {24.7f, 17.6f, F - .2f}, 1.0f, .85f);
    m.st = low, m.quad({-24.7f, 17.6f, F}, {24.7f, 17.6f, F}, {24.7f, 17.6f, K}, {-24.7f, 17.6f, K});
    m.st = roof, hip(-24, K + 3, 24, F - 8, 17.6f, 9, 4.0f, garenord_glazing());
    solid({-24.7f, B, K}, {24.7f, 18, 14}), solid({-24.7f, 7, 14}, {24.7f, 18, F});
    lamp({0, 4.8f, 23}, vec3{1, .76f, .46f} * 5, 24);
  }
  {
    const float e = part ? 1.f : -1.f;
    auto lo = [&](float a, float b) { return e > 0 ? a : -b; };
    auto hi = [&](float a, float b) { return e > 0 ? b : -a; };
    const int s_ = e > 0 ? 40 : 60;
    // ---- a pavilion of three storeys on either side of the hall
    for (int q = 0; q < 2; q++) {
      const float a = q ? 75.0f : 24.7f, b = q ? 89.2f : 39.8f, x0 = lo(a, b), x1 = hi(a, b), z = 30.7f, back = 12, P = (x1 - x0) / 3;
      m.st = wall, garenord_row(x0, x1, B, T, z, 3, 3.0f, B, 4.3f, true, 1.1f, s_ + q, .6f, 2);
      storey(x0, x1, T, 13.0f, z, 3, 2.2f, 8.7f, 11.2f, true, s_ + q + 2), storey(x0, x1, 13.0f, 18.6f, z, 3, 1.7f, 14.2f, 17.0f, false, s_ + q + 4);
      m.st = trim;
      const std::vector<vec2> way{{x0, back}, {x0, z}, {x1, z}, {x1, back}};
      cornice(way, 7.8f, .55f, .8f, false), cornice(way, 19.2f, .95f, 1.3f, false);
      if (nr) mould(way, {{0, 12.8f}, {.2f, 12.85f}, {.2f, 13.15f}, {0, 13.2f}}, false);
      balustrade({x0, 19.2f, z - .1f}, {x1, 19.2f, z - .1f}, 1.0f, .85f);
      for (int i = 0; i <= 3; i++) {
        const float x = clampf(x0 + P * i, x0 + .6f, x1 - .6f);
        m.st = trim;
        if (nr) pilaster({x, 7.8f, z}, .9f, 10.2f, .28f), m.cyl({x, B, z + .1f}, {x, 6.2f, z + .1f}, .42f, .37f, 10, false), box({x - .55f, 6.1f, z}, {x + .55f, 7.0f, z + .62f}, 16), box({x - .5f, 19.2f, z - .5f}, {x + .5f, 20.6f, z + .5f}, 4);
        else box({x - .5f, B, z}, {x + .5f, 18.0f, z + .3f}, 16 | 4 | 8);
      }
      if (nr) for (int i = 0; i <= 3; i++) lathe({clampf(x0 + P * i, x0 + .6f, x1 - .6f), 20.6f, z}, {{.2f, 0}, {.42f, .5f}, {.38f, .8f}, {.14f, 1.0f}, {0, 1.35f}}, 8);
      for (float f : {-1.f, 1.f}) {  // its two sides
        const float X = f > 0 ? x1 : -x0;
        Turned t(*this, {0, 0, 0}, f > 0 ? -PI / 2 : PI / 2);
        const bool free_ = (f * e > 0) != (q == 1);  // the side towards the hall; the other one is hidden but for its first metres
        const float S0 = free_ ? 13.5f : F, A0 = f > 0 ? -z : S0, B0 = f > 0 ? -S0 : z;
        const float end = free_ || q ? S0 : 20;  // down to the back of the gallery it closes
        m.st = wall, m.quad({f > 0 ? -z : end, B, X}, {f > 0 ? -end : z, B, X}, {f > 0 ? -end : z, 7, X}, {f > 0 ? -z : end, 7, X});
        storey(A0, B0, 7, 13.0f, X, free_ ? 4 : 1, 1.8f, 8.7f, 11.6f, true, s_ + 9), storey(A0, B0, 13.0f, 18.6f, X, free_ ? 4 : 1, 1.6f, 14.2f, 17.0f, false, s_ + 10);
        if (!free_) m.quad({f > 0 ? -F : back, 17, X}, {f > 0 ? -back : F, 17, X}, {f > 0 ? -back : F, 18.6f, X}, {f > 0 ? -F : back, 18.6f, X});
      }
      {
        Turned t(*this, {0, 0, 0}, PI);
        m.st = wall, m.quad({-x1, 7, -back}, {-x0, 7, -back}, {-x0, 19.2f, -back}, {-x1, 19.2f, -back});
      }
      m.st = low, m.quad({x0, 19.2f, z}, {x1, 19.2f, z}, {x1, 19.2f, back}, {x0, 19.2f, back});
      m.st = roof, hip(x0 + 1.2f, back + .8f, x1 - 1.2f, z - 1.6f, 19.2f, 4.5f, 3.4f, low);
      solid({x0, B, 12}, {x1, 19, z + .5f});
    }
    m.st = low, m.quad({lo(24.7f, 39.8f), 17.6f, 12}, {hi(24.7f, 39.8f), 17.6f, 12}, {hi(24.7f, 39.8f), 17.6f, K}, {lo(24.7f, 39.8f), 17.6f, K});
    // ---- the hall: an arcade with a terrace on it, the half rose behind it under a gable
    const float C = e * 57.4f, G = 14, x0 = lo(39.8f, 75), x1 = hi(39.8f, 75), ry = 10.9f, R = 9.2f;
    m.st = wall, gareest_gallery(x0, x1, 9, s_ + 12);
    m.st = trim, cornice({{x0, F}, {x1, F}}, 7.8f, .55f, .8f, false);
    for (float f : {-1.f, 1.f}) balustrade({f < 0 ? x0 : C + 2.6f, 7.8f, F - .1f}, {f < 0 ? C - 2.6f : x1, 7.8f, F - .1f}, .9f, .85f);
    if (nr) for (int i = 1; i < 9; i++) { const float x = lerp(x0, x1, i / 9.f); box({x - .4f, 5.0f, F}, {x + .4f, 6.9f, F + .22f}, 16); }
    m.st = low, m.quad({x0, 7.7f, F - .2f}, {x1, 7.7f, F - .2f}, {x1, 7.7f, G}, {x0, 7.7f, G});
    auto top = [&](float x) { return 24.0f - fabsf(x - C) * .36f; };
    m.st = wall, garenord_wall(C - 16, C + 16, 7, top, G, C, R * 2, ry, ry, 1.2f, nr ? 24 : 12);
    m.quad({x0, 7, G - .5f}, {C - 16, 7, G - .5f}, {C - 16, 17.6f, G - .5f}, {x0, 17.6f, G - .5f}), m.quad({C + 16, 7, G - .5f}, {x1, 7, G - .5f}, {x1, 17.6f, G - .5f}, {C + 16, 17.6f, G - .5f});
    garenord_return(C + 16, G - .5f, G, 7, 18.2f, 1), garenord_return(C - 16, G - .5f, G, 7, 18.2f, -1);
    m.st = trim, gareest_rose(C, ry, G - 1.2f, R);
    m.st = trim, garenord_ring(C, ry, R, R + 1.1f, G, G + .3f, nr ? 26 : 12), garenord_ring(C, ry, R + .8f, R + 1.3f, G, G + .5f, nr ? 26 : 12);
    box({C - .6f, ry + R - .3f, G - .4f}, {C + .6f, ry + R + 1.8f, G + .8f}, 16), box({C - 16, 9.7f, G}, {C + 16, 10.4f, G + .4f}, 16);
    for (float f : {-1.f, 1.f}) {
      m.st = trim, pilaster({C + f * 14.4f, 7.8f, G}, 1.9f, 10.1f, .5f);
      const vec2 a{C + (f < 0 ? -16.6f : 0), f < 0 ? 17.95f : 23.9f}, b{C + (f < 0 ? 0 : 16.6f), f < 0 ? 23.9f : 17.95f};
      garenord_beam({a.x, a.y - .7f}, {b.x, b.y - .7f}, G - 1, G + .5f, .75f), garenord_beam({a.x, a.y - .05f}, {b.x, b.y - .05f}, G - 1, G + 1.0f, .55f);
      box({C + f * 14.4f - 1.1f, 17.4f, G - .9f}, {C + f * 14.4f + 1.1f, 20.2f, G + .9f}, 4);
      if (nr) lathe({C + f * 14.4f, 20.2f, G}, {{.5f, 0}, {.3f, .25f}, {.75f, .9f}, {.7f, 1.3f}, {.25f, 1.7f}, {0, 2.3f}}, 9);
      if (nr) m.st = statue, garenord_ring(C + f * 11.6f, 15.8f, .55f, .85f, G, G + .3f, 14, 0, TAU), m.ball({C + f * 11.6f, 15.8f, G}, {.55f, .55f, .25f}, 8, 5);
    }
    m.st = trim, box({C - 1.7f, 23.2f, G - 1.6f}, {C + 1.7f, 25.6f, G + 1.0f}, 4), box({C - 2.0f, 25.6f, G - 1.8f}, {C + 2.0f, 25.95f, G + 1.3f});
    m.st = statue, garenord_statue({C, 25.95f, G - .4f}, 4.6f, 0, SEATED);  // Strasbourg on the left, Verdun on the right
    if (nr) figure({C - 1.5f, 25.95f, G - .2f}, 2.2f, -.5f), figure({C + 1.5f, 25.95f, G - .2f}, 2.2f, .5f);
    // the clock over the arcade, a river at either side of it
    m.st = trim, box({C - 1.4f, 7.8f, F - 1.0f}, {C + 1.4f, 10.4f, F + .3f}, 4), box({C - 2.4f, 7.8f, F - 1.1f}, {C + 2.4f, 8.3f, F + .45f}, 4);
    garenord_beam({C - 1.7f, 10.35f}, {C, 11.05f}, F - 1.1f, F + .5f, .3f, true), garenord_beam({C, 11.05f}, {C + 1.7f, 10.35f}, F - 1.1f, F + .5f, .3f, true);
    sheet({{C - 1.5f, 10.38f, F + .3f}, {C + 1.5f, 10.38f, F + .3f}, {C, 11.08f, F + .3f}});
    garenord_ring(C, 9.35f, .95f, 1.15f, F + .3f, F + .42f, nr ? 24 : 8, 0, TAU);
    garenord_clock(C, 9.35f, F + .34f, .95f, 10.15f);
    m.st = statue;
    for (float f : {-1.f, 1.f})
      if (nr) figure({C + f * 2.4f, 7.9f, F - .4f}, 2.6f, f * .8f, SEATED), m.cyl({C + f * 2.2f, 8.4f, F - .2f}, {C + f * 4.2f, 8.2f, F}, .38f, .2f, 8);
      else box({C + f * 2.6f - 1.0f, 7.8f, F - .9f}, {C + f * 2.6f + 1.0f, 9.5f, F}, 4);
    // the roof of the hall, its walls over the neighbours
    m.st = roof, gable(C - 15.6f, K, C + 15.6f, G - .9f, 18.0f, 5.6f, false, wall);
    for (float f : {-1.f, 1.f}) {
      Turned t(*this, {0, 0, 0}, f > 0 ? -PI / 2 : PI / 2);
      const float X = f > 0 ? C + 15.6f : 15.6f - C, a = f > 0 ? -G + .9f : K, b = f > 0 ? -K : G - .9f;
      m.st = wall, m.quad({a, 7, X}, {b, 7, X}, {b, 18.0f, X}, {a, 18.0f, X});
      m.st = trim, cornice({{a, X}, {b, X}}, 18.1f, .5f, .7f, false);
    }
    m.st = trim;  // the back of the gable
    {
      Turned t(*this, {0, 0, 0}, PI);
      const float D = -G + 1;
      sheet({{-C - 16, 17, D}, {-C + 16, 17, D}, {-C + 16, 18.2f, D}, {-C, 24.0f, D}, {-C - 16, 18.2f, D}});
    }
    m.st = low, m.quad({lo(39.8f, 41.8f), 17.6f, G}, {hi(39.8f, 41.8f), 17.6f, G}, {hi(39.8f, 41.8f), 17.6f, K}, {lo(39.8f, 41.8f), 17.6f, K}), m.quad({lo(73, 75), 17.6f, G}, {hi(73, 75), 17.6f, G}, {hi(73, 75), 17.6f, K}, {lo(73, 75), 17.6f, K});
    // ---- the wing at the end, and its long side towards the street
    const float w0 = lo(89.2f, 103), w1 = hi(89.2f, 103);
    m.st = wall, garenord_row(w0, w1, B, T, F, 3, 2.7f, B, 4.0f, true, .7f, s_ + 14, .55f, 1);
    storey(w0, w1, T, 12.6f, F, 3, 1.7f, 8.6f, 11.4f, false, s_ + 15), storey(w0, w1, 12.6f, 17.0f, F, 3, 1.6f, 13.5f, 15.9f, false, s_ + 16);
    m.st = trim;
    const std::vector<vec2> way = e > 0 ? std::vector<vec2>{{w0, F}, {w1, F}, {w1, K}} : std::vector<vec2>{{w0, K}, {w0, F}, {w1, F}};
    cornice(way, 7.8f, .45f, .7f, false), cornice(way, 17.8f, .8f, 1.1f, false);
    {
      Turned t(*this, {0, 0, 0}, e > 0 ? -PI / 2 : PI / 2);
      const float a = e > 0 ? -F : K, b = e > 0 ? -K : F;
      m.st = wall, garenord_row(a, b, B, T, 103, 12, 2.4f, B, 3.9f, true, .5f, s_ + 17, .5f, 1);
      m.st = wall, garenord_row(a, b, T, 12.6f, 103, 12, 1.7f, 8.6f, 11.4f, false, .35f, s_ + 18, .45f, 1), m.st = wall, garenord_row(a, b, 12.6f, 17.0f, 103, 12, 1.6f, 13.5f, 15.9f, false, .35f, s_ + 19, .45f, 1);
      if (nr) m.st = trim, box({a, 12.5f, 103}, {b, 12.85f, 103.25f}, 16), box({a, 8.2f, 103}, {b, 8.55f, 103.22f}, 16);
    }
    m.st = low, m.quad({lo(75, 103), 17.8f, F}, {hi(75, 103), 17.8f, F}, {hi(75, 103), 17.8f, K}, {lo(75, 103), 17.8f, K});
    m.st = roof, hip(lo(77, 102.2f), K + 1, hi(77, 102.2f), F - 1, 17.8f, 5, 3.6f, low);
    solid({lo(89.2f, 103), B, K}, {hi(89.2f, 103), 18, F + .1f}), solid({lo(24.7f, 89.2f), B, K}, {hi(24.7f, 89.2f), 18, 14});
  }
  {  // the back, over the hall behind it
    Turned t(*this, {0, 0, 0}, PI);
    m.st = wall, m.quad({part ? -103.f : -24.7f, 7, -K}, {part ? -24.7f : 103.f, 7, -K}, {part ? -24.7f : 103.f, 17.7f, -K}, {part ? -103.f : -24.7f, 17.7f, -K});
  }
  lamp({part ? 57.4f : -57.4f, 4.8f, 23}, vec3{1, .76f, .46f} * 5, 22), lamp({part ? 32.f : -32.f, 5.5f, 34}, vec3{1, .76f, .46f} * 4, 22);
}
void gareest_halls() {
  const float B = -3, K0 = -31, K1 = -71, K2 = -185, H = 9.4f;
  const Finish wall = stone(0xb9ad98, .5f, .010f), trim = carved(0xc6bca8, .010f), low = zinc(0x9aa1a6), iron_ = S(0x87949a, M_METAL, .6f, 0, .5f);
  // ---- the hall across the heads of the tracks
  m.st = low;
  {
    Turned t(*this, {0, 0, 0}, -PI / 2);
    for (int i = 0; i < 2; i++) garenord_roof(-K0 + 20 * i, -K0 + 20 * (i + 1), -102, 102, 9.8f, 2.6f, 8.5f, low, false);  // two long roofs, their ridges along the front
  }
  for (float e : {-1.f, 1.f}) {
    Turned t(*this, {0, 0, 0}, e > 0 ? -PI / 2 : PI / 2);
    const float a = e > 0 ? -K0 : K1, b = e > 0 ? -K1 : K0;
    m.st = wall, garenord_row(a, b, B, 9.4f, 102, 8, 3.2f, B, 5.2f, true, .6f, 5, .5f, 2);
    m.st = trim, cornice({{a, 102}, {b, 102}}, 9.9f, .5f, .8f, false);
  }
  solid({-102, B, K1}, {102, 9.8f, K0});
  // ---- six roofs side by side over the platforms, closed with glass at the end
  const float X = 97, W = X * 2 / 6;
  for (int i = 0; i < 6; i++) garenord_roof(-X + W * i, -X + W * (i + 1), K2, K1, H, 2.7f, 6, low, false);
  for (float e : {-1.f, 1.f}) {
    Turned t(*this, {0, 0, 0}, e > 0 ? -PI / 2 : PI / 2);
    const float a = e > 0 ? -K1 : K2, b = e > 0 ? -K2 : K1;
    m.st = wall, garenord_row(a, b, B, H, X, nr ? 19 : 14, 3.4f, 4.6f, 6.2f, true, .5f, 9, .4f, 2);
    m.st = trim, cornice({{a, X}, {b, X}}, H + .1f, .45f, .7f, false);
    if (nr) for (int i = 0; i <= 19; i++) { const float x = lerp(a + .5f, b - .5f, i / 19.f); box({x - .45f, B, X}, {x + .45f, H - .7f, X + .2f}, 16 | 4 | 8); }
  }
  {
    Turned t(*this, {0, 0, 0}, PI);
    for (int i = 0; i < 6; i++) garenord_end(-X + W * i, -X + W * (i + 1), B, H, 2.7f, -K2, 2.1f, iron_);
    m.st = wall, m.quad({-102, B, -K1}, {-X, B, -K1}, {-X, 9.9f, -K1}, {-102, 9.9f, -K1}), m.quad({X, B, -K1}, {102, B, -K1}, {102, 9.9f, -K1}, {X, 9.9f, -K1});
  }
  solid({-X, B, K2}, {X, H, K1});
}
void gareest() { part == 2 ? gareest_halls() : gareest_front(); }
