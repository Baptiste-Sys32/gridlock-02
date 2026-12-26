// The Gare de Lyon of 1900: a front with seven great arched windows over a glass canopy, a steep slate roof with round dormers, and at its right end the clock tower, 67 m high.
// Part 0: the front; part 1: the tower; part 2: the two halls behind and the buildings along their sides.
void garelyon_tower() {
  const float X = 39.55f, C = 5.85f, B = -5, fl = .022f;  // its middle
  const Finish wall = stone(0xd2c9b6, .55f, fl), trim = carved(0xded6c5, fl * 1.1f), statue = carved(0xd9d1c1, .028f), zinc_ = zinc(0x9ba3a8), rib = S(0x8d959a, M_METAL, .6f, 0, .4f);
  const auto ring = [&](float h) { return Site::box(X - h, C - h, X + h, C + h); };
  const float b = 5.15f, s_ = 4.25f, h = 5.0f, Y1 = 19.4f, Y2 = 44.0f, Y3 = 55.2f, MID = 50.3f;  // half its width at the foot, in the shaft, at the clocks; where these begin; the middle of the clocks
  for (int q = 0; q < 4; q++) {
    Turned t(*this, {X, 0, C}, q * PI / 2);
    // the foot, as high as the front beside it
    m.st = wall, garenord_wall(-b, b, B, [&](float) { return Y1; }, b, 0, 3.4f, B, 3.6f, .9f, nr ? 10 : 5);
    garenord_pane(garenord_shape(0, 3.4f, B, 3.6f, b - .9f, nr ? 10 : 5), .5f);
    m.st = trim, garenord_ring(0, 3.6f, 1.7f, 2.3f, b, b + .25f, nr ? 10 : 5), box({-.35f, 5.0f, b}, {.35f, 6.2f, b + .5f}, 16);
    if (nr) {
      opening({0, 9.0f, b}, 2.6f, 6.4f, true, garenord_lit(.5f), .45f, .22f), box({-2.1f, 8.6f, b}, {2.1f, 9.0f, b + .7f}, 16), balustrade({-1.9f, 9.0f, b + .5f}, {1.9f, 9.0f, b + .5f}, 1.0f, .4f);
      m.st = garenord_lit(0), garenord_bar({0, 9}, {0, 15.3f}, .14f, b + .03f, b + .12f), garenord_bar({-1.3f, 12.8f}, {1.3f, 12.8f}, .14f, b + .03f, b + .13f), garenord_bar({0, B}, {0, 5.2f}, .14f, b - .9f, b - .78f);
      m.st = trim;
      for (float x : {-1.f, 1.f}) pilaster({x * 3.9f, 7.9f, b}, 1.5f, 9.3f, .3f);
      for (float y = -1; y < 6.8f; y += 1.3f) for (float x : {-1.f, 1.f}) box({x * 3.8f - 1.3f, y + .08f, b}, {x * 3.8f + 1.3f, y + 1.16f, b + .16f}, 16);  // rough blocks
    } else m.st = garenord_lit(.4f), sheet({{-1.3f, 9, b + .15f}, {1.3f, 9, b + .15f}, {1.3f, 14.4f, b + .15f}, {0, 15.6f, b + .15f}, {-1.3f, 14.4f, b + .15f}});
    // the shaft: stout corners, a tall sunk field between them with narrow windows one over the other
    m.st = wall;
    const float in = s_ - .45f, e0 = 2.2f;
    for (float x : {-1.f, 1.f}) m.quad({x < 0 ? -s_ : e0, Y1, s_}, {x < 0 ? -e0 : s_, Y1, s_}, {x < 0 ? -e0 : s_, Y2, s_}, {x < 0 ? -s_ : e0, Y2, s_});
    m.quad({-e0, Y1, in}, {e0, Y1, in}, {e0, 41.4f, in}, {-e0, 41.4f, in}), m.quad({-e0, Y1, s_}, {-e0, Y1, in}, {-e0, 41.4f, in}, {-e0, 41.4f, s_}), m.quad({e0, Y1, in}, {e0, Y1, s_}, {e0, 41.4f, s_}, {e0, 41.4f, in});
    m.quad({-e0, 41.4f, s_}, {e0, 41.4f, s_}, {e0, Y2, s_}, {-e0, Y2, s_}), m.quad({-e0, 41.4f, in}, {e0, 41.4f, in}, {e0, 41.4f, s_}, {-e0, 41.4f, s_});
    for (int i = 0; i < 5; i++) {
      const float y = 21.4f + i * 4.0f;
      if (nr) for (float x : {-.95f, .95f}) m.st = trim, opening({x, y, in}, .95f, 2.9f, i == 4, garenord_lit(i % 2 ? .02f : .4f), .2f, .14f);
      else m.st = garenord_lit(.3f), m.quad({-1.5f, y, in + .15f}, {1.5f, y, in + .15f}, {1.5f, y + 2.7f, in + .15f}, {-1.5f, y + 2.7f, in + .15f});
    }
    m.st = trim;
    if (nr) for (float x : {-1.f, 1.f}) for (int i = 0; i < 9; i++) box({x * 3.22f - .8f, 20.7f + i * 2.35f, s_}, {x * 3.22f + .8f, 22.75f + i * 2.35f, s_ + .14f}, 16);
    if (nr) for (int i = 0; i < 6; i++) box({-3.9f + i * 1.44f, 42.2f, s_}, {-3.3f + i * 1.44f, 44.2f, s_ + .75f}, 16), box({-3.8f + i * 1.44f, 41.4f, s_}, {-3.4f + i * 1.44f, 42.2f, s_ + .4f}, 16);  // the stones that carry the clocks
    // the clock
    m.st = wall, m.quad({-h, Y2, h}, {h, Y2, h}, {h, Y3, h}, {-h, Y3, h});
    m.st = trim, garenord_ring(0, MID, 3.2f, 3.75f, h, h + .45f, nr ? 36 : 14, 0, TAU, nr);
    if (nr) garenord_ring(0, MID, 3.65f, 4.05f, h, h + .22f, 36, 0, TAU);
    garenord_clock(0, MID, h + (nr ? .12f : .2f), 3.2f, 3.42f);
    m.st = trim;
    for (float x : {-1.f, 1.f}) {
      if (nr) pilaster({x * 4.45f, 45.4f, h}, .8f, 8.4f, .28f), m.st = statue, m.ball({x * 3.55f, 47.0f, h}, {.55f, .5f, .25f}, 7, 5), m.ball({x * 3.55f, 53.3f, h}, {.55f, .5f, .25f}, 7, 5), m.st = trim;
      else box({x * 4.5f - .5f, 45, h}, {x * 4.5f + .5f, 55, h + .3f}, 16 | 4 | 8);
      box({x * 5.35f - .75f, Y3, 5.35f - .75f}, {x * 5.35f + .75f, Y3 + 1.5f, 5.35f + .75f}, 4);
    }
    // over it a dormer with a round eye in the zinc of the dome
    m.st = trim, box({-1.35f, 56.2f, 2.0f}, {1.35f, 58.6f, 5.25f}, 4 | 16);
    if (nr) m.cyl({0, 58.6f, 2.0f}, {0, 58.6f, 5.25f}, 1.35f, 1.35f, 14), garenord_ring(0, 58.2f, .75f, 1.1f, 5.25f, 5.45f, 16, 0, TAU, true), m.st = garenord_lit(.4f), m.cyl({0, 58.2f, 5.2f}, {0, 58.2f, 5.29f}, .75f, .75f, 14);
    else m.st = garenord_lit(.4f), sheet({{-.6f, 57.6f, 5.45f}, {.6f, 57.6f, 5.45f}, {.6f, 58.8f, 5.45f}, {-.6f, 58.8f, 5.45f}});
  }
  m.st = trim;
  cornice(ring(b), Y1 + .1f, .95f, 1.7f), cornice(ring(h), 45.2f, .55f, 1.1f), cornice(ring(h), Y3 + .1f, .95f, 1.5f);
  mould(ring(s_), {{0, Y2 - .3f}, {h - s_, Y2 + .02f}});  // the underside of what stands out
  if (nr) mould(ring(b), {{0, 6.9f}, {.3f, 7.0f}, {.3f, 7.5f}, {.15f, 7.8f}, {0, 7.9f}}), mould(ring(s_), {{0, 40.9f}, {.3f, 41.0f}, {.3f, 41.4f}, {0, 41.5f}}), mould(ring(s_), {{.35f, Y1}, {.35f, 20.4f}, {0, 20.6f}});
  m.st = zinc_, prism(ring(b), Y1, Y1 + .1f, true, false), prism(ring(h), Y3, Y3 + .1f, true, false);
  // the zinc dome, a lantern on it, a spike on that
  const std::vector<vec2> dome{{5.0f, 0}, {5.2f, .7f}, {5.05f, 2.2f}, {4.65f, 3.8f}, {3.85f, 5.4f}, {2.7f, 6.7f}, {1.6f, 7.4f}};
  const vec3 foot{X, Y3 + .1f, C};
  m.st = zinc_, lathe(foot, dome, nr ? 28 : 10);
  m.st = rib;
  if (nr) ribs(foot, dome, 16, .28f, .09f, PI / 16);
  lathe({X, 62.6f, C}, {{1.85f, 0}, {1.85f, .3f}, {1.2f, .35f}, {1.15f, 2.0f}, {1.75f, 2.1f}, {1.6f, 2.5f}, {.8f, 3.2f}, {.28f, 3.6f}, {.12f, 4.0f}, {.06f, 6.0f}}, nr ? 14 : 6);
  if (nr) {
    for (int i = 0; i < 8; i++) { const float a = TAU * i / 8; m.cyl({X + cosf(a) * 1.45f, 62.9f, C + sinf(a) * 1.45f}, {X + cosf(a) * 1.45f, 64.7f, C + sinf(a) * 1.35f}, .12f, .12f, 6, false); }
    m.ball({X, 66.7f, C}, {.24f, .24f, .24f}, 9, 6);
    m.st = trim;
    for (float x : {-1.f, 1.f}) for (float z : {-1.f, 1.f}) lathe({X + x * 5.35f, Y3 + 1.5f, C + z * 5.35f}, {{.45f, 0}, {.25f, .25f}, {.62f, .9f}, {.55f, 1.3f}, {.2f, 1.6f}, {.12f, 2.4f}, {0, 2.9f}}, 9);
  } else {
    m.st = trim;
    for (float x : {-1.f, 1.f}) for (float z : {-1.f, 1.f}) lathe({X + x * 5.35f, Y3 + 1.5f, C + z * 5.35f}, {{.55f, 0}, {.5f, 1.2f}, {0, 2.8f}}, 4);
  }
  solid({X - b, B, C - b}, {X + b, 60, C + b});
  lamp({X, 4, 14}, vec3{1, .78f, .5f} * 4, 16);
}
void garelyon_front() {
  const float B = -5, F = 7.5f, K = -9.5f, L = -34.8f, R = 34.4f, fl = .020f, P = (R - L) / 7;
  const Finish wall = stone(0xd0c7b3, .5f, fl), trim = carved(0xdcd3c1, fl * 1.1f), statue = carved(0xd8d0bf, .026f), roof = slate(0x5d6268), zinc_ = zinc(0x98a0a6), iron_ = S(0x34423f, M_METAL, .5f, 0, .75f);
  const int A = nr ? 14 : 6;
  // ---- the ground floor: seven round doors in rough stone, a glass canopy over them
  m.st = wall, garenord_row(L, R, B, 7.4f, F, 7, 5.6f, B, 2.7f, true, 1.0f, 7, .6f, 3);
  if (nr) {
    m.st = trim;
    for (int i = 0; i <= 7; i++) { const float x0 = std::max(L + .1f, L + P * i - 1.75f), x1 = std::min(R - .1f, L + P * i + 1.75f); for (float y = -2.2f; y < 5.0f; y += 1.2f) box({x0, y + .07f, F}, {x1, y + 1.08f, F + .18f}, 16); }
    for (int i = 0; i < 7; i++) garenord_ring(L + P * (i + .5f), 2.7f, 2.8f, 3.35f, F, F + .25f, 12);
  }
  m.st = trim, cornice({{L, F}, {R, F}}, 7.9f, .6f, .9f, false);
  {  // the canopy
    const float x0 = L + 1.2f, x1 = R - 1.2f, z1 = F + 4.6f, y0 = 6.5f, y1 = 5.9f;
    m.st = garenord_glazing(), m.quad({x0, y1, z1}, {x1, y1, z1}, {x1, y0, F}, {x0, y0, F}), m.quad({x0, y0 - .05f, F}, {x1, y0 - .05f, F}, {x1, y1 - .05f, z1}, {x0, y1 - .05f, z1});
    m.st = iron_, box({x0, y1 - .55f, z1}, {x1, y1 + .12f, z1 + (nr ? .12f : .2f)});
    if (nr) {
      for (int i = 0; i <= 42; i++) { const float x = lerp(x0, x1, i / 42.f); garenord_beam({x - .04f, y1}, {x + .04f, y1}, z1, z1 + .1f, .1f); m.cyl({x, y0 + .04f, F}, {x, y1 + .04f, z1}, .05f, .05f, 4, false); }
      for (int i = 0; i <= 7; i++) { const float x = clampf(L + P * i, x0 + .1f, x1 - .1f); m.cyl({x, 5.7f, F + .1f}, {x, y1 - .3f, z1}, .09f, .07f, 6, false), m.cyl({x, 3.6f, F + .2f}, {x, y1 - .25f, F + 3.0f}, .08f, .07f, 6, false), m.cyl({x, 9.2f, F + .1f}, {x, y1 + .1f, z1 - .3f}, .04f, .04f, 5, false); }
      for (int i = 0; i < 84; i++) { const float x = lerp(x0, x1, (i + .5f) / 84); m.st = iron_, sheet({{x - .4f, y1 - .5f, z1 + .06f}, {x, y1 - .72f, z1 + .06f}, {x + .4f, y1 - .5f, z1 + .06f}}), sheet({{x + .4f, y1 - .5f, z1 + .05f}, {x, y1 - .72f, z1 + .05f}, {x - .4f, y1 - .5f, z1 + .05f}}); }  // the fringe of its edge
    }
  }
  // ---- the great windows of the restaurant on the first floor
  for (int i = 0; i < 7; i++) {
    const float c = L + P * (i + .5f), w = 6.3f, sill = 8.8f, sp = 12.5f, d = nr ? 1.1f : -.15f;
    m.st = wall;
    if (nr) garenord_wall(c - P * .5f, c + P * .5f, 7.4f, [](float) { return 17.0f; }, F, c, w, sill, sp, d, A);
    else m.quad({c - P * .5f, 7.4f, F}, {c + P * .5f, 7.4f, F}, {c + P * .5f, 18.2f, F}, {c - P * .5f, 18.2f, F});
    garenord_pane(garenord_shape(c, w, sill, sp, F - d, A), .5f + .12f * (i % 3));
    m.st = trim, garenord_ring(c, sp, w * .5f, w * .5f + .7f, F, F + .28f, A), box({c - .5f, 15.2f, F - .3f}, {c + .5f, 16.9f, F + .65f}, 16);
    garenord_bar({c - w * .5f, sp}, {c + w * .5f, sp}, .4f, F - d, F - d + .5f);
    for (float e : {-1.f, 1.f}) garenord_bar({c + e * 1.15f, sill}, {c + e * 1.15f, sp + sqrtf(9.92f - 1.32f)}, nr ? .3f : .5f, F - d, F - d + .4f);
    if (!nr) continue;
    m.st = iron_;
    for (float x : {-2.2f, 0.f, 2.2f}) garenord_bar({c + x, sill}, {c + x, sp + sqrtf(9.92f - x * x)}, .09f, F - d, F - d + .15f);
    garenord_bar({c - w * .5f, 10.7f}, {c + w * .5f, 10.7f}, .1f, F - d, F - d + .17f), garenord_bar({c - 2.75f, 14.1f}, {c + 2.75f, 14.1f}, .1f, F - d, F - d + .17f);
    m.st = trim, balustrade({c - 3.1f, 7.9f, F + .3f}, {c + 3.1f, 7.9f, F + .3f}, 1.05f, .42f);
    m.st = statue, m.ball({c, 16.2f, F + .75f}, {.42f, .55f, .3f}, 8, 5);  // a head on the keystone
    for (float e : {-1.f, 1.f}) m.ball({c + e * 1.35f, 16.2f, F + .1f}, {.8f, .28f, .2f}, 7, 4);
  }
  for (int i = 0; i <= 7; i++) {  // the piers between them: pilasters, and on the four in the middle a group of statues each
    const float x = clampf(L + P * i, L + .85f, R - .85f);
    m.st = trim, pilaster({x, 7.9f, F}, 1.7f, 8.9f, .4f);
    if (i > 1 && i < 6) {
      box({x - 1.35f, 7.9f, F}, {x + 1.35f, 9.3f, F + 1.25f}, 16 | 4);
      m.st = statue;
      if (nr) figure({x - .55f, 9.3f, F + .75f}, 3.6f, -.35f, i & 1 ? RAISE : STAND), figure({x + .62f, 9.3f, F + .85f}, 2.9f, .4f, SEATED);
      else box({x - .8f, 9.3f, F}, {x + .8f, 12.4f, F + .8f}, 16 | 4);
    } else if (nr) m.st = statue, garenord_ring(x, 13.2f, .4f, .68f, F + .4f, F + .6f, 12, 0, TAU), m.ball({x, 13.2f, F + .42f}, {.4f, .5f, .15f}, 7, 5), m.ball({x, 11.9f, F + .42f}, {.22f, .8f, .14f}, 6, 5);
  }
  m.st = trim;
  if (nr) mould({{L, F}, {R, F}}, {{0, 16.8f}, {.15f, 16.85f}, {.15f, 17.2f}, {.05f, 17.25f}, {.05f, 18.0f}, {.35f, 18.1f}, {.95f, 18.5f}, {1.0f, 18.95f}, {0, 19.0f}}, false);
  else mould({{L, F}, {R, F}}, {{0, 17.8f}, {.95f, 18.5f}, {.95f, 18.95f}, {0, 19.0f}}, false);
  if (nr) for (float x = L + .4f; x < R - .3f; x += .85f) box({x, 18.05f, F}, {x + .38f, 18.4f, F + .72f}, 16 | 8);
  balustrade({L, 19.0f, F - .1f}, {R, 19.0f, F - .1f}, 1.0f, .5f);
  // ---- the slate roof with a round dormer over each window
  const float z0 = F - .8f, z1 = K + .4f, S_ = 3.6f, Y = 19.0f, T = 26.6f;
  m.st = roof;
  m.quad({L, Y, z0}, {R + .5f, Y, z0}, {R + .5f, T, z0 - S_}, {L, T, z0 - S_}), m.quad({R + .5f, Y, z1}, {L, Y, z1}, {L, T, z1 + S_}, {R + .5f, T, z1 + S_});
  m.quad({R + .5f, Y, z0}, {R + .5f, Y, z1}, {R + .5f, T, z1 + S_}, {R + .5f, T, z0 - S_});
  m.st = zinc_, m.quad({L, Y, F}, {R, Y, F}, {R, Y, z0}, {L, Y, z0});
  {
    const float a = z0 - S_, b = z1 + S_, c = (a + b) * .5f;
    m.quad({L, T, a}, {R + .5f, T, a}, {R + .5f, T + 1.6f, c}, {L, T + 1.6f, c}), m.quad({R + .5f, T, b}, {L, T, b}, {L, T + 1.6f, c}, {R + .5f, T + 1.6f, c}), sheet({{R + .5f, T, a}, {R + .5f, T, b}, {R + .5f, T + 1.6f, c}});
    box({L, T - .15f, a - .1f}, {R + .5f, T + .15f, a + .22f}, 16);
  }
  for (int i = 0; i < 7; i++) {
    const float c = L + P * (i + .5f), f = z0 - .1f;
    m.st = trim, box({c - 1.6f, 19.0f, f - 2.2f}, {c + 1.6f, 21.6f, f}, 4 | 8 | 16);
    if (nr) {
      m.st = trim, garenord_ring(c, 21.4f, 1.0f, 1.75f, f - .05f, f + .3f, 20, 0, TAU, true);
      m.st = zinc_, m.cyl({c, 21.4f, f - 2.9f}, {c, 21.4f, f - .02f}, 1.72f, 1.72f, 18);
      m.st = garenord_lit(i % 2 ? .5f : .05f), m.cyl({c, 21.4f, f - .1f}, {c, 21.4f, f + .05f}, 1.0f, 1.0f, 18);
      m.st = statue, m.ball({c, 23.3f, f}, {.4f, .5f, .4f}, 7, 5);
      for (float e : {-1.f, 1.f}) m.st = trim, box({c + e * 2.1f - .5f, 19.0f, f - .8f}, {c + e * 2.1f + .5f, 20.0f, f + .1f}, 4), m.ball({c + e * 1.9f, 20.1f, f - .2f}, {.42f, .42f, .35f}, 7, 5);
    } else {
      m.st = zinc_, m.cyl({c, 21.4f, f - 2.6f}, {c, 21.4f, f}, 1.7f, 1.7f, 7);
      m.st = garenord_lit(.3f), sheet({{c - .7f, 20.7f, f + .15f}, {c + .7f, 20.7f, f + .15f}, {c + .7f, 22.1f, f + .15f}, {c - .7f, 22.1f, f + .15f}});
    }
  }
  // ---- the pavilion at the left end, with a tall roof of its own
  {
    const float x0 = -43.4f, x1 = L, c = (x0 + x1) * .5f, z = 8.4f;
    m.st = wall, garenord_row(x0, x1, B, 7.4f, z, 1, 3.8f, B, 3.0f, true, .9f, 3, .6f, 2);
    m.st = wall, garenord_wall(x0, x1, 7.4f, [](float) { return 19.4f; }, z, c, 4.6f, 9.0f, 13.0f, .9f, A);
    garenord_pane(garenord_shape(c, 4.6f, 9.0f, 13.0f, z - .9f, A), .55f);
    m.st = trim, garenord_ring(c, 13.0f, 2.3f, 2.95f, z, z + .28f, A), box({c - .45f, 14.9f, z}, {c + .45f, 16.6f, z + .6f}, 16);
    garenord_bar({c, 9}, {c, 15.2f}, nr ? .22f : .5f, z - .9f, z - .6f), garenord_bar({c - 2.3f, 13}, {c + 2.3f, 13}, .35f, z - .9f, z - .5f);
    for (float e : {-1.f, 1.f}) pilaster({c + e * 3.45f, 7.9f, z}, 1.4f, 9.2f, .4f);
    const std::vector<vec2> way{{x0, K}, {x0, z}, {x1, z}, {x1, F}};
    cornice(way, 7.9f, .6f, .9f, false), cornice(way, 19.4f, 1.0f, 2.0f, false);
    if (nr) balustrade({c - 2.4f, 7.9f, z + .35f}, {c + 2.4f, 7.9f, z + .35f}, 1.05f, .42f);
    m.st = wall, garenord_return(x1, F, z, B, 19.4f, 1);
    {
      Turned t(*this, {0, 0, 0}, PI / 2);
      m.st = wall, m.quad({K, B, 43.4f}, {z, B, 43.4f}, {z, 19.4f, 43.4f}, {K, 19.4f, 43.4f});
      for (int i = 0; i < 3; i++) if (nr) m.st = trim, opening({-4.5f + i * 4.6f, 9.4f, 43.4f}, 1.9f, 5.4f, true, garenord_lit(i == 1 ? .5f : .02f), .35f, .16f);
      else m.st = garenord_lit(.3f), m.quad({-5.4f + i * 4.6f, 9.4f, 43.55f}, {-3.6f + i * 4.6f, 9.4f, 43.55f}, {-3.6f + i * 4.6f, 14.6f, 43.55f}, {-5.4f + i * 4.6f, 14.6f, 43.55f});
    }
    m.st = roof;
    const float zb = K + .3f;
    const vec3 a{x0 + .4f, 19.4f, z - .4f}, b{x1 - .1f, 19.4f, z - .4f}, d{x1 - .1f, 19.4f, zb}, e{x0 + .4f, 19.4f, zb}, a1{x0 + 2.5f, 30.5f, z - 4.2f}, b1{x1 - 2.1f, 30.5f, z - 4.2f}, d1{x1 - 2.1f, 30.5f, zb + 3.8f}, e1{x0 + 2.5f, 30.5f, zb + 3.8f};
    m.quad(a, b, b1, a1), m.quad(b, d, d1, b1), m.quad(d, e, e1, d1), m.quad(e, a, a1, e1);
    m.st = zinc_, box({a1.x - .3f, 30.3f, d1.z - .3f}, {b1.x + .3f, 31.0f, a1.z + .3f}), m.quad({x0, 19.4f, z}, {x1, 19.4f, z}, {x1, 19.4f, K}, {x0, 19.4f, K});
    if (nr) for (float u : {a1.x, b1.x}) lathe({u, 31, a1.z}, {{.25f, 0}, {.12f, .4f}, {.3f, .9f}, {.06f, 1.4f}, {.02f, 3.0f}}, 8);
    m.st = trim, box({c - 1.3f, 19.4f, z - 2.4f}, {c + 1.3f, 23.0f, z - .2f}, 4 | 16);
    garenord_beam({c - 1.7f, 23.0f}, {c, 24.2f}, z - 3.2f, z, .35f), garenord_beam({c, 24.2f}, {c + 1.7f, 23.0f}, z - 3.2f, z, .35f), sheet({{c - 1.5f, 23, z - .2f}, {c + 1.5f, 23, z - .2f}, {c, 24.2f, z - .2f}});
    m.st = garenord_lit(.4f), m.quad({c - .75f, 20.2f, z - .2f + (nr ? .04f : .15f)}, {c + .75f, 20.2f, z - .2f + (nr ? .04f : .15f)}, {c + .75f, 22.6f, z - .2f + (nr ? .04f : .15f)}, {c - .75f, 22.6f, z - .2f + (nr ? .04f : .15f)});
    solid({x0, B, K}, {x1, 19, z + .4f});
  }
  {  // the back, over the halls
    Turned t(*this, {0, 0, 0}, PI);
    m.st = wall, m.quad({-R, 9, -K}, {43.4f, 9, -K}, {43.4f, 19.2f, -K}, {-R, 19.2f, -K});
  }
  m.st = wall, garenord_return(R + .4f, K, .8f, 9, 19.2f, 1);
  solid({L, B, K}, {R, 19, F + .4f});
  lamp({-24, 5, F + 2.6f}, vec3{1, .78f, .5f} * 5, 20), lamp({0, 5, F + 2.6f}, vec3{1, .78f, .5f} * 5, 20), lamp({24, 5, F + 2.6f}, vec3{1, .78f, .5f} * 5, 20);
}
void garelyon_halls() {
  const float B = -5, K0 = -9.5f, K1 = -211, X0 = -43.4f, X1 = 44.7f, M_ = (X0 + X1) * .5f;
  const Finish wall = stone(0xc6bca8, .5f, .012f), trim = carved(0xd0c7b4, .012f), low = zinc(0x98a0a6), roof = slate(0x5f646a), iron_ = S(0x87949a, M_METAL, .6f, 0, .5f);
  // ---- two halls side by side
  garenord_roof(X0, M_, K1, K0, 11.5f, 7.0f, 7, low), garenord_roof(M_, X1, K1, K0, 11.5f, 7.0f, 7, low);
  {
    Turned t(*this, {0, 0, 0}, PI);
    for (int i = 0; i < 2; i++) garenord_end(i ? -M_ : -X1, i ? -X0 : -M_, B, 11.5f, 7.0f, -K1, 2.2f, iron_);
    m.st = wall, m.quad({43.4f, B, 133}, {71.8f, B, 133}, {71.8f, 14.5f, 133}, {43.4f, 14.5f, 133}), m.quad({-70.5f, B, -K1}, {-X1, B, -K1}, {-X1, 13.6f, -K1}, {-70.5f, 13.6f, -K1});
    sheet({{-70.5f, 13.5f, -K1}, {-X1, 13.5f, -K1}, {-X1, 18, -K1}, {-67.3f, 18, -K1}}), sheet({{43.4f, 14.4f, 133}, {71.8f, 14.4f, 133}, {68.6f, 18.9f, 133}, {43.4f, 18.9f, 133}});
  }
  {  // the left hall stands free behind the building at its side
    Turned t(*this, {0, 0, 0}, PI / 2);
    m.st = wall, garenord_row(K1, -133, B, 11.0f, -X0, 12, 4.2f, 2.4f, 5.6f, true, .5f, 8, .4f, 2);
    m.st = trim, cornice({{K1, -X0}, {-133, -X0}}, 11.6f, .5f, .9f, false);
    if (nr) for (int i = 0; i <= 12; i++) { const float z = lerp(K1 + .5f, -133.5f, i / 12.f); box({z - .5f, B, -X0}, {z + .5f, 10.7f, -X0 + .22f}, 16 | 4 | 8); }
  }
  solid({X0, B, K1}, {X1, 11.5f, K0});
  // the small yard behind the tower, roofed over
  m.st = low, m.quad({34.4f, 11.2f, .8f}, {X1, 11.2f, .8f}, {X1, 11.2f, K0}, {34.4f, 11.2f, K0});
  m.st = trim, sheet({{34.4f, 11.2f, K0}, {X1, 11.2f, K0}, {X1, 11.5f, K0}, {34.4f, 14.8f, K0}});
  garenord_return(X1, K1, 3.6f, 11, 18, -1), garenord_return(X0, -133, 5.8f, 11, 18.9f, 1);  // what the buildings at the sides show over the halls
  // ---- a building of three storeys along either side; way: its walls from left to right as seen from outside
  auto side = [&](const std::vector<vec2> &way, const std::vector<vec2> &top, float H, int seed) {
    for (size_t i = 0; i + 1 < way.size(); i++) {
      const vec2 a = way[i], d = way[i + 1] - a;
      const float L = len(d);
      const int n = std::max(1, (int)roundf(L / 5.2f)), s_ = seed + (int)i * 3;
      Turned t(*this, {a.x, 0, a.y}, atan2f(d.y, d.x));
      m.st = wall, garenord_row(0, L, B, 4.6f, 0, n, 2.4f, B, 2.4f, true, .5f, s_, .5f, 1);
      m.st = wall, garenord_row(0, L, 4.6f, 9.2f, 0, n, 1.8f, 5.6f, 8.4f, false, .35f, s_ + 1, .45f, 1);
      m.st = wall, garenord_row(0, L, 9.2f, H - .8f, 0, n, 1.6f, 9.9f, 12.0f, false, .35f, s_ + 2, .45f, 1);
      m.st = trim;
      if (nr) for (int j = 0; j < n; j++) { const float c = L * (j + .5f) / n; box({c - 1.2f, 5.3f, 0}, {c + 1.2f, 5.6f, .25f}, 16), box({c - 1.2f, 8.6f, 0}, {c + 1.2f, 8.95f, .28f}, 16); }
    }
    m.st = trim, cornice(way, H, .8f, 1.1f, false);
    if (nr) mould(way, {{0, 4.35f}, {.3f, 4.45f}, {.3f, 4.8f}, {0, 4.9f}}, false);
    m.st = roof, mould(way, {{0, H + .02f}, {-3.2f, H + 4.4f}}, false);
    m.st = low, prism(top, H + 2, H + 4.4f, true, false);
  };
  side({{-71.8f, -133}, {-71.8f, -20.7f}, {-50.7f, 4.4f}, {-43.5f, 5.8f}}, {{-68.6f, -133}, {-68.6f, -21.9f}, {-49.1f, 1.5f}, {-43.3f, 2.5f}, {-43.3f, -133}}, 14.5f, 50);
  side({{44.7f, 3.6f}, {48.8f, 3.6f}, {51, 8.4f}, {67.2f, 8.4f}, {70.5f, 5}, {70.5f, K1}}, {{44.7f, .4f}, {50.8f, .4f}, {53.1f, 5.2f}, {65.9f, 5.2f}, {67.3f, 3.7f}, {67.3f, K1}, {44.7f, K1}}, 13.6f, 60);
  solidPrism({{-71.8f, -133}, {-71.8f, -20.7f}, {-50.7f, 4.4f}, {-43.4f, 5.8f}, {-43.4f, -133}}, B, 14), solidPrism({{44.7f, 3.6f}, {48.8f, 3.6f}, {51, 8.4f}, {67.2f, 8.4f}, {70.5f, 5}, {70.5f, -20}}, B, 13), solid({44.7f, B, K1}, {70.5f, 13, 0});
}
void garelyon() { part == 0 ? garelyon_front() : part == 1 ? garelyon_tower() : garelyon_halls(); }
