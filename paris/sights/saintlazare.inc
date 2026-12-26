// The Gare Saint-Lazare as Juste Lisch rebuilt it for 1889: two fronts of pale stone at the back of two courts, the Cour de Rome on the left and the Cour du Havre on the right,
// each with three great arched windows, a clock under a gable and steep slate roofs; between the courts the Hotel Terminus, tied to the station by a covered bridge; behind,
// the long hall across the heads of the tracks and the glass roofs that Monet painted. Parts 0 and 2: the two fronts; 1: the gallery between them and the hotel; 3: the roofs over the
// platforms and the buildings along Rue de Rome and Rue d'Amsterdam.
static constexpr float SL_B = -4, SL_1 = 6.9f, SL_2 = 16.2f, SL_3 = 18.6f, SL_H = 15.0f;  // how far down the walls go; top of the ground floor, of the great windows, of the main cornice; the eaves of the long hall
static Finish saintlazare_wall(float flood = .019f) { return stone(0xcbc0aa, .5f, flood); }
static Finish saintlazare_trim(float flood = .021f) { return carved(0xdad0bc, flood); }
static Finish saintlazare_iron() { return S(0x3a4644, M_METAL, .5f, 0, .6f); }
// An entablature along a line: beam, frieze and cornice from y0 to y1; blocks: small ones under the cornice of the pieces that look to the front.
void saintlazare_band(const std::vector<vec2> &way, float y0, float y1, float out, bool blocks = true) {
  const float h = y1 - y0;
  if (nr) mould(way, {{0, y0}, {.12f, y0 + .02f}, {.12f, y0 + h * .20f}, {.20f, y0 + h * .24f}, {.05f, y0 + h * .30f}, {.05f, y0 + h * .60f}, {out * .35f, y0 + h * .67f}, {out * .9f, y0 + h * .80f}, {out, y0 + h * .96f}, {out, y1}, {0, y1 + .05f}}, false);
  else mould(way, {{.05f, y0 + h * .5f}, {out, y0 + h * .8f}, {out, y1}, {0, y1 + .05f}}, false);
  if (!nr || !blocks) return;
  for (size_t i = 0; i + 1 < way.size(); i++)
    if (fabsf(way[i + 1].y - way[i].y) < .01f && way[i + 1].x > way[i].x)
      for (float x = way[i].x + .25f; x < way[i + 1].x - .3f; x += .85f) box({x, y0 + h * .64f, way[i].y}, {x + .38f, y0 + h * .77f, way[i].y + out * .62f}, 16 | 8);
}
// A row of openings like garenord_row, but from afar the round heads stay round and the panes one colour, as they look close by.
void saintlazare_row(float x0, float x1, float y0, float y1, float z, int n, float w, float sill, float top, bool arched, float deep, int seed, float e = .5f, int bars = 1) {
  if (nr) { garenord_row(x0, x1, y0, y1, z, n, w, sill, top, arched, deep, seed, e, bars); return; }
  const float P = (x1 - x0) / n;
  const Finish wall = m.st;
  Rng r(seed);
  m.quad({x0, y0, z}, {x1, y0, z}, {x1, y1, z}, {x0, y1, z});
  for (int i = 0; i < n; i++) m.st = S(0x2a3035, M_MONUMENT, .86f, r.chance(.65f) ? e : .02f, 0), sheet(garenord_shape(x0 + P * (i + .5f), w, std::max(sill, y0), top + (arched && w < 2 ? w * .4f : 0), z + .15f, !arched || w < 2 ? 0 : w > 3.4f ? 6 : w > 2.4f ? 3 : 2));
  m.st = wall;
}
// A window of stone before a steep roof: c the middle of its foot, its face at z; its sides run back `deep` metres into the slates.
void saintlazare_dormer(float c, float y, float z, float w, float h, float deep, bool rich, float e = .3f) {
  const Finish keep = m.st;
  m.st = saintlazare_trim(), box({c - w * .5f, y, z - deep}, {c + w * .5f, y + h, z}, 16 | 4);
  m.st = zinc(0x8f979c);
  m.quad({c - w * .6f, y + h, z + .15f}, {c + w * .6f, y + h, z + .15f}, {c + w * .6f, y + h + .05f, z - deep}, {c - w * .6f, y + h + .05f, z - deep});
  garenord_pane(garenord_shape(c, w * .5f, y + h * .16f, y + h * (rich ? .62f : .66f), z + (nr ? .04f : .15f), nr ? 6 : 2), e);
  if (rich) {  // a round gable over it
    m.st = saintlazare_trim();
    const float R = w * .62f;
    std::vector<vec3> p;
    for (int i = 0; i <= (nr ? 8 : 4); i++) { const float a = PI * i / (nr ? 8 : 4); p.push_back({c + cosf(a) * R, y + h + sinf(a) * R * .75f, z + .12f}); }
    sheet(p);
    for (size_t i = 0; i + 1 < p.size(); i++) m.quad(p[i], p[i] - vec3{0, 0, .8f}, p[i + 1] - vec3{0, 0, .8f}, p[i + 1]);
    if (nr) box({c - w * .62f, y + h - .12f, z - .4f}, {c + w * .62f, y + h + .18f, z + .28f}), m.ball({c, y + h + R * .34f, z + .14f}, {R * .28f, R * .28f, .16f}, 8, 5);
  } else if (nr) box({c - w * .6f, y + h - .16f, z - .4f}, {c + w * .6f, y + h + .06f, z + .18f});
  if (nr) {  // the bars of the window
    m.st = S(0xb9b4a6, M_MONUMENT, .86f);
    garenord_bar({c, y + h * .16f}, {c, y + h * .85f}, .07f, z + .04f, z + .10f), garenord_bar({c - w * .25f, y + h * .5f}, {c + w * .25f, y + h * .5f}, .06f, z + .04f, z + .10f);
  }
  m.st = keep;
}
// The roof of the long hall from x = a to b: slates, glass, a raised vent; it lies across the heads of the tracks.
void saintlazare_long(float a, float b) {
  Turned t(*this, {0, 0, 0}, PI / 2);
  garenord_roof(-30, 0, -b, -a, SL_H, 5.6f, 5.8f, slate(0x5d6670));
}
// One of the two fronts, its middle at x = c; e: the side on which its street lies.
void saintlazare_front(float c, float e) {
  const float B = SL_B, Zc = 6.5f, Zs = 5.0f, W = 13.5f, S_ = 24;  // the faces of its middle and of the pavilions on either side; where they end
  const Finish wall = saintlazare_wall(), trim = saintlazare_trim(), statue = carved(0xd8d0be, .026f), roof = slate(0x59626d), zinc_ = zinc(0x98a0a5), iron_ = saintlazare_iron();
  const int A = nr ? 12 : 4, seed = e > 0 ? 60 : 20;
  Turned t(*this, {c, 0, 0});
  // ---- the middle: three doors, three great windows between columns
  m.st = wall, saintlazare_row(-W, W, B, SL_1, Zc, 3, 5.0f, B, 3.7f, true, 1.1f, seed, .7f, 3);
  m.st = wall, saintlazare_row(-W, W, SL_1, SL_2, Zc, 3, 5.7f, 8.1f, 12.0f, true, .9f, seed + 1, .6f, 2);
  m.st = trim;
  for (int i = -1; i <= 1; i++) {
    garenord_ring(i * 9.f, 12.0f, 2.85f, 3.45f, Zc, Zc + .25f, A), box({i * 9.f - .42f, 14.6f, Zc}, {i * 9.f + .42f, 16.1f, Zc + .6f}, 16);
    if (!nr) continue;
    garenord_ring(i * 9.f, 3.7f, 2.5f, 3.0f, Zc, Zc + .22f, A);
    for (float o : {-1.f, 1.f}) box({i * 9.f + o * 3.1f - .4f, 11.7f, Zc}, {i * 9.f + o * 3.1f + .4f, 12.0f, Zc + .35f}, 16);  // where the arch starts
    balustrade({i * 9.f - 2.85f, 7.35f, Zc - .25f}, {i * 9.f + 2.85f, 7.35f, Zc - .25f}, .95f, .45f);
  }
  for (float o : {-1.f, 1.f}) {
    for (float x : {3.72f, 5.28f, 12.75f}) {
      m.st = trim;
      if (nr) column({o * x, 7.4f, Zc + .75f}, .44f, 8.6f); else box({o * x - .42f, 7.4f, Zc}, {o * x + .42f, SL_2, Zc + 1.1f}, 16 | 4 | 8);
    }
    m.st = wall;  // the piers they stand on, in rough blocks
    const float ground_ = -2.4f;
    for (vec2 q : {vec2{3.05f, 5.95f}, vec2{12.05f, 13.6f}}) {
      box({o > 0 ? q.x : -q.y, B, Zc}, {o > 0 ? q.y : -q.x, SL_1, Zc + 1.35f}, 16 | 4 | 8);
      if (nr) for (float y = ground_; y < 6.2f; y += 1.16f) box({(o > 0 ? q.x : -q.y) - .1f, y + .07f, Zc}, {(o > 0 ? q.y : -q.x) + .1f, y + 1.09f, Zc + 1.46f}, 16);
    }
  }
  const std::vector<vec2> mid{{-W - .1f, Zs}, {-W - .1f, Zc + 1.2f}, {W + .1f, Zc + 1.2f}, {W + .1f, Zs}};
  m.st = trim, box({-W - .1f, SL_1, Zc}, {W + .1f, 7.4f, Zc + 1.35f}, 16), cornice({{-W - .1f, Zc}, {-W - .1f, Zc + 1.35f}, {W + .1f, Zc + 1.35f}, {W + .1f, Zc}}, 7.42f, .3f, .45f, false);
  box({-W - .1f, SL_2 - .2f, Zc}, {W + .1f, SL_3, Zc + 1.2f}, 16), saintlazare_band(mid, SL_2 - .2f, SL_3, .85f);
  // the clock under its gable
  const float Za = Zc + 1.1f;
  box({-3.7f, SL_3, Zc - 2.2f}, {3.7f, 25.3f, Za}, 4);
  if (nr) for (float o : {-1.f, 1.f}) pilaster({o * 2.95f, 19.5f, Za}, .9f, 5.4f, .3f), box({o * 2.95f - .6f, SL_3, Za}, {o * 2.95f + .6f, 19.5f, Za + .45f}, 16);
  box({-4.1f, 24.9f, Zc - 2.4f}, {4.1f, 25.35f, Za + .55f}), pediment(-4.0f, 4.0f, 25.35f, 2.2f, Zc - 2.4f, Za + .75f, .42f);
  m.st = S(0x2b3134, M_METAL, .5f, 0, .4f), m.cyl({0, 22.1f, Za - .3f}, {0, 22.1f, Za + .22f}, 1.95f, 1.95f, nr ? 28 : 10);
  garenord_clock(0, 22.1f, Za + .25f + (nr ? 0 : .08f), 1.7f, e > 0 ? 10.12f : 10.13f);
  m.st = trim, garenord_ring(0, 22.1f, 1.9f, 2.3f, Za, Za + .34f, nr ? 24 : 8, 0, TAU);
  if (nr) m.st = statue, lathe({0, 27.8f, Za - .3f}, {{.55f, 0}, {.3f, .3f}, {.62f, .9f}, {.55f, 1.2f}, {.2f, 1.5f}, {0, 2.1f}}, 10);
  for (float o : {-1.f, 1.f}) {  // a scroll and a seated figure on either side of it
    m.st = trim, box({o * 5.7f - 1.05f, SL_3, Zc - 1.2f}, {o * 5.7f + 1.05f, 20.1f, Za}, 4);
    m.st = statue;
    if (nr) figure({o * 5.7f, 20.1f, Za - 1.1f}, 3.9f, o * -.25f, SEATED), garenord_ring(o * 4.2f, 20.4f, .35f, .8f, Zc - .6f, Za - .2f, 10, o > 0 ? 0.f : PI / 2, o > 0 ? PI / 2 : PI);
    else box({o * 5.7f - .75f, 20.1f, Zc - 1}, {o * 5.7f + .75f, 22.4f, Za - .2f}, 4);
    m.st = trim, balustrade({o > 0 ? 6.8f : -W, SL_3, Zc + .95f}, {o > 0 ? W : -6.8f, SL_3, Zc + .95f}, 1.15f, .5f);
    if (nr) box({o * 13.1f - .55f, SL_3, Zc + .4f}, {o * 13.1f + .55f, 20.2f, Zc + 1.5f}, 4), lathe({o * 13.1f, 20.2f, Zc + .95f}, {{.3f, 0}, {.22f, .3f}, {.5f, .75f}, {.45f, 1.0f}, {.15f, 1.3f}, {0, 1.6f}}, 9);
  }
  // its roof, which reaches back over the long hall
  m.st = wall, box({-W, 13.5f, -23}, {W, SL_3, Zc - .1f}, 32 | 4 | 8);
  m.st = zinc_, m.quad({-W, SL_3, Zc + 1}, {W, SL_3, Zc + 1}, {W, SL_3, Zc - 1.2f}, {-W, SL_3, Zc - 1.2f});
  m.st = roof, hip(-W, -23, W, Zc - 1.2f, SL_3, 7.5f, 8.6f, zinc_);
  m.st = zinc_, box({-6.2f, 27.1f, -15.7f}, {6.2f, 27.5f, Zc - 8.5f}, 4);
  for (float o : {-1.f, 1.f}) saintlazare_dormer(o * 9.6f, SL_3 + .3f, Zc - 1.4f, 2.5f, 3.3f, 3.2f, true, .4f);
  // ---- the pavilions
  for (float o : {-1.f, 1.f}) {
    const float x0 = o > 0 ? W : -S_, x1 = o > 0 ? S_ : -W, M = o * 18.75f;
    m.st = wall, saintlazare_row(x0, x1, B, SL_1, Zs, 1, 3.8f, B, 3.9f, true, .9f, seed + 5 + (int)o, .6f, 2);
    m.st = wall, saintlazare_row(x0, x1, SL_1, SL_2, Zs, 1, 4.6f, 8.1f, 12.2f, true, .8f, seed + 8 + (int)o, .5f, 2);
    m.st = trim, garenord_ring(M, 12.2f, 2.3f, 2.85f, Zs, Zs + .25f, A), box({M - .38f, 14.3f, Zs}, {M + .38f, 15.8f, Zs + .55f}, 16);
    for (float x : {-4.45f, 4.45f}) pilaster({M + x, 7.4f, Zs}, 1.25f, 8.6f, .38f);
    if (nr) {
      garenord_ring(M, 3.9f, 1.9f, 2.4f, Zs, Zs + .22f, A), balustrade({M - 2.3f, 7.35f, Zs + .1f}, {M + 2.3f, 7.35f, Zs + .1f}, .95f, .45f);
      m.st = wall;
      for (float x : {-4.1f, 4.1f}) for (float y = -2.4f; y < 6.2f; y += 1.16f) box({M + x - 1.12f, y + .07f, Zs}, {M + x + 1.12f, y + 1.09f, Zs + .16f}, 16);
    }
    const std::vector<vec2> way = o > 0 ? std::vector<vec2>{{x0, Zs}, {x1, Zs}, {x1, -8}} : std::vector<vec2>{{x0, -8}, {x0, Zs}, {x1, Zs}};
    m.st = trim, cornice(o > 0 ? std::vector<vec2>{{x0, Zs}, {x1, Zs}, {x1, 0}} : std::vector<vec2>{{x0, 0}, {x0, Zs}, {x1, Zs}}, 7.42f, .4f, .6f, false);
    m.st = trim, box({x0, SL_2, Zs - .5f}, {x1, SL_3, Zs}, 16 | 8 | 4), saintlazare_band(way, SL_2 - .2f, SL_3, .85f);
    m.st = wall, garenord_return(o * W, Zs, Zc, B, SL_3, o), garenord_return(o * S_, -8, Zs, B, SL_3, o), garenord_return(o * W, -8, Zs, SL_2, SL_3 + .5f, -o);
    {
      Turned b(*this, {0, 0, 0}, PI);
      m.quad({-x1, 13, 8}, {-x0, 13, 8}, {-x0, SL_3, 8}, {-x1, SL_3, 8});
    }
    // a steep roof with a crest, and one rich window in it
    m.st = trim, box({x0 + .1f, SL_3, -7.9f}, {x1 - .1f, 19.3f, Zs + .5f}, 4);
    m.st = roof, hip(x0 + .3f, -7.7f, x1 - .3f, Zs - .2f, 19.3f, 2.9f, 9.4f, zinc_);
    m.st = zinc_, box({x0 + 3.0f, 28.5f, -5.0f}, {x1 - 3.0f, 29.1f, Zs - 2.9f}, 4), box({x0 + 2.8f, 29.1f, -5.2f}, {x1 - 2.8f, 29.35f, Zs - 2.7f});
    if (nr) {
      m.st = lattice(0x3b4347, .10f);
      const float X0 = x0 + 3.0f, X1 = x1 - 3.0f, Z0 = -5.0f, Z1 = Zs - 2.9f, y = 29.35f, h = .95f;
      for (int s_ = 0; s_ < 2; s_++) m.quadUV({X0, y, s_ ? Z0 : Z1}, {X1, y, s_ ? Z0 : Z1}, {X1, y + h, s_ ? Z0 : Z1}, {X0, y + h, s_ ? Z0 : Z1}, {0, 0, roundf((X1 - X0) / h), 1}), m.quadUV({s_ ? X0 : X1, y, Z1}, {s_ ? X0 : X1, y, Z0}, {s_ ? X0 : X1, y + h, Z0}, {s_ ? X0 : X1, y + h, Z1}, {0, 0, roundf((Z1 - Z0) / h), 1});
      m.st = S(0x3b4347, M_METAL, .5f, 0, .3f);
      for (float x : {X0, X1}) m.cyl({x, y, Z1}, {x, y + 2.6f, Z1}, .07f, .02f, 6, false), m.ball({x, y + 1.5f, Z1}, {.17f, .17f, .17f}, 7, 5);
    }
    saintlazare_dormer(M, 19.3f, Zs - .1f, 3.1f, 4.3f, 2.4f, true, .5f);
  }
  // ---- the wing towards the street, and the long hall behind it all
  const float w0 = e > 0 ? S_ : -36.f, w1 = e > 0 ? 36.f : -S_;
  m.st = wall, saintlazare_row(w0, w1, B, SL_1, 0, 3, 2.5f, B, 3.9f, true, .6f, seed + 11, .5f, 1), m.st = wall, saintlazare_row(w0, w1, SL_1, 13.4f, 0, 3, 2.3f, 8.1f, 11.2f, true, .5f, seed + 12, .45f, 1);
  const std::vector<vec2> round_ = e > 0 ? std::vector<vec2>{{w0, 0}, {w1, 0}, {w1 + .22f, -.976f}} : std::vector<vec2>{{w0 - .121f, -.993f}, {w0, 0}, {w1, 0}};  // a metre round the corner of the street
  m.st = trim, cornice(round_, 7.42f, .35f, .5f, false), box({w0, 13.4f, -.4f}, {w1, SL_H, 0}, 16 | 4), saintlazare_band(round_, 13.4f, SL_H, .6f);
  if (nr) for (int i = 0; i <= 3; i++) pilaster({clampf(w0 + i * 4.f, w0 + .5f, w1 - .5f), 7.4f, 0}, .9f, 6.0f, .28f);
  // ---- glass canopies over the doors
  {
    const float x0 = -W - .4f, x1 = W + .4f, z0 = Zc + 1.3f, z1 = Zc + 5.0f, y0 = 5.75f, y1 = 5.25f;
    m.st = garenord_glazing(), m.quad({x0, y1, z1}, {x1, y1, z1}, {x1, y0, z0}, {x0, y0, z0}), m.quad({x0, y0 - .05f, z0}, {x1, y0 - .05f, z0}, {x1, y1 - .05f, z1}, {x0, y1 - .05f, z1});
    m.st = iron_, box({x0, y1 - .4f, z1}, {x1, y1 + .14f, z1 + (nr ? .12f : .25f)});
    if (nr) {
      for (int i = 0; i <= 24; i++) { const float x = lerp(x0, x1, i / 24.f); m.cyl({x, y0 + .04f, z0}, {x, y1 + .04f, z1}, .05f, .05f, 4, false); }
      for (float x : {-13.0f, -4.5f, 4.5f, 13.0f}) m.cyl({x, 6.7f, z0}, {x, y1 + .1f, z1 - .2f}, .04f, .04f, 5, false), m.cyl({x, 3.9f, z0}, {x, y1 - .2f, z1 - .6f}, .08f, .06f, 5, false);
      for (int i = 0; i < 54; i++) { const float x = lerp(x0, x1, (i + .5f) / 54); sheet({{x - .25f, y1 - .4f, z1 + .06f}, {x, y1 - .62f, z1 + .06f}, {x + .25f, y1 - .4f, z1 + .06f}}); }
    }
    solid({c + x0, y1 - .5f, Zc}, {c + x1, y0 + .1f, z1}, SF_METAL);
  }
  // ---- what one bumps into
  solid({c - S_, B, -30}, {c + S_, 26, Zs - .8f}), solid({c - W, B, 0}, {c + W, 26, Zc - .9f}), solid({c + w0, B, -30}, {c + w1, 15, 0});
  for (float x : {-4.5f, 4.5f}) solid({c + x - 1.5f, B, Zs}, {c + x + 1.5f, 18, Zc + 1.45f});
  for (float x : {-12.8f, 12.8f}) solid({c + x - .85f, B, Zs - 1}, {c + x + .85f, 18, Zc + 1.45f});
  for (float x : {-22.3f, -15.1f, 15.1f, 22.3f}) solid({c + x - 1.65f, B, 3}, {c + x + 1.65f, 18, Zs + .16f});
  lamp({c, 4.6f, Zc + 5}, vec3{1, .78f, .48f} * 7, 30);
}
// A clock on an iron post in the middle of a court.
void saintlazare_post(float x, float z) {
  if (!nr) return;
  const float y = ground(x, z);
  m.st = stone(0xbdb29d, 0, 0), lathe({x, y, z}, {{.75f, -.6f}, {.75f, .3f}, {.6f, .38f}, {.55f, .45f}, {0, .46f}}, 12);
  m.st = S(0x26332c, M_METAL, .5f, 0, .5f), lathe({x, y + .4f, z}, {{.34f, 0}, {.3f, .5f}, {.16f, .7f}, {.13f, 1.0f}, {.10f, 3.6f}, {.2f, 3.75f}, {.12f, 3.95f}, {.12f, 4.3f}}, 10);
  m.cyl({x, y + 5.2f, z - .16f}, {x, y + 5.2f, z + .16f}, .68f, .68f, 20), m.ball({x, y + 6.0f, z}, {.14f, .2f, .14f}, 8, 5);
  garenord_clock(x, y + 5.2f, z + .18f, .58f, 10.12f);
  Turned t(*this, {x, 0, z}, PI);
  garenord_clock(0, y + 5.2f, .18f, .58f, 10.12f);
  solidRound({x, 0, z}, .45f, y - 1, y + 6, SF_METAL);
}
// The hotel: a ground floor and a low one in rough stone, four floors with balconies, two under the slates.
void saintlazare_hotel() {
  const float B = -5, X = 38, Z0 = 15, Z1 = 50, C = 5, Y1 = 7.0f, Y2 = 22.4f, Y3 = 23.7f;
  const std::vector<vec2> p{{-X, Z1 - C}, {-X + C, Z1}, {X - C, Z1}, {X, Z1 - C}, {X, Z0 + C}, {X - C, Z0}, {-X + C, Z0}, {-X, Z0 + C}};  // from left to right as seen from outside
  const Finish wall = saintlazare_wall(.016f), trim = saintlazare_trim(.018f), roof = slate(0x57606a), zinc_ = zinc(0x98a0a5), iron_ = S(0x22282a, M_METAL, .5f, 0, .3f);
  const vec3 col = rgb(0xcbc0aa);
  auto v3 = [](vec2 q, float y) { return vec3{q.x, y, q.y}; };
  for (int i = 0; i < 8; i++) {
    const vec2 a = p[i], b = p[(i + 1) % 8], u = norm(b - a);
    const float L = len(b - a);
    const int n = i % 2 ? (i % 4 == 1 ? 16 : 6) : 1;
    Turned t(*this, {a.x, 0, a.y}, atan2f(u.y, u.x));
    m.st = wall, saintlazare_row(0, L, B, Y1, 0, n, n > 1 ? 2.6f : 2.8f, B, 4.2f, true, .5f, 70 + i, .8f, 1);
    {
      const Facade &f = Facade::of(HS_HAUSSMANN);
      const float U = (float)((i * 7 + 45) * 64);
      m.st = CityKit::front(col, HS_HAUSSMANN, nr ? 0 : CityKit::AFAR, 4, nr ? 0 : 6, 64);  // four floors above the ground
      m.quadUV({0, Y1, 0}, {L, Y1, 0}, {L, Y2, 0}, {0, Y2, 0}, {U + .0001f, .0001f, U + n * f.bay * (n > 1 ? 1 : 2) - .0001f, 4 * f.F - .0001f});
    }
    const float P = L / n;
    if (nr) {
      m.st = trim;
      if (n == 1) for (float x : {.55f, L - .55f}) garenord_pilaster(x, 0, 1.0f, Y1 + .4f, Y2, .35f);
      for (int j = 0; j <= n; j++) for (float y = -2.2f; y < 6.0f; y += 1.2f) { const float x = clampf(j * P, .45f, L - .45f); box({x - .45f, y + .06f, 0}, {x + .45f, y + 1.14f, .14f}, 16); }
      for (int f = 0; f < 4; f += 3) {  // balconies all along the first and the last floor
        const float y = Y1 + (Y2 - Y1) * f / 4;
        m.st = trim, box({0, y - .05f, 0}, {L, y + .17f, .95f}, 16);
        m.st = iron_, box({0, y + 1.13f, .84f}, {L, y + 1.20f, .92f});
        m.st = lattice(0x22282a, .055f), m.quadUV({0, y + .17f, .88f}, {L, y + .17f, .88f}, {L, y + 1.14f, .88f}, {0, y + 1.14f, .88f}, {0, 0, roundf(L / .5f), 2});
        m.st = trim;
        for (int j = 0; j <= n; j++) { const float x = clampf(j * P, .3f, L - .3f); box({x - .16f, y - .75f, 0}, {x + .16f, y - .05f, .7f}, 16 | 8); }
      }
    }
    for (int j = 0; j < (n > 1 ? n : 1); j++) if (nr || j % 2 == 0) saintlazare_dormer((j + .5f) * P, Y3 + .25f, -.55f, 1.75f, 2.5f, 1.8f, n == 1 || (i == 1 && (j == 7 || j == 8)), .3f);
  }
  auto inner = [&](float d) { const float X_ = X - d, a = Z0 + d, b = Z1 - d, c = C - d * .586f; return std::vector<vec2>{{-X_, b - c}, {-X_ + c, b}, {X_ - c, b}, {X_, b - c}, {X_, a + c}, {X_ - c, a}, {-X_ + c, a}, {-X_, a + c}}; };
  m.st = trim, cornice(p, Y1 + .05f, .4f, .6f);
  if (nr) mould(p, {{0, Y2 - .4f}, {.12f, Y2 - .36f}, {.12f, Y2}, {.3f, Y2 + .2f}, {.95f, Y2 + .75f}, {1.0f, Y2 + 1.2f}, {.95f, Y3}, {-.3f, Y3 + .05f}}); else mould(p, {{0, Y2 - .2f}, {.95f, Y2 + .7f}, {.95f, Y3}, {-.3f, Y3 + .05f}});
  m.st = trim, prism(p, Y2 - .05f, Y3 + .1f, false);
  const std::vector<vec2> q0 = inner(.3f), q1 = inner(2.0f), q2 = inner(5.4f);
  for (int i = 0; i < 8; i++) {
    const int j = (i + 1) % 8;
    m.st = roof, m.quad(v3(q0[i], Y3), v3(q0[j], Y3), v3(q1[j], Y3 + 4.6f), v3(q1[i], Y3 + 4.6f));
    m.st = zinc_, m.quad(v3(q1[i], Y3 + 4.6f), v3(q1[j], Y3 + 4.6f), v3(q2[j], Y3 + 6.2f), v3(q2[i], Y3 + 6.2f));
  }
  std::vector<vec3> top;
  for (vec2 q : q2) top.push_back(v3(q, Y3 + 6.2f));
  sheet(top);
  for (float x : {-26.f, -13.f, 13.f, 26.f}) {  // chimneys
    m.st = wall, box({x - .5f, Y3 + 4, 22}, {x + .5f, Y3 + 8.6f, 26}, 4), box({x - .5f, Y3 + 4, 39}, {x + .5f, Y3 + 8.6f, 43}, 4);
    if (nr) { m.st = tiles(0xa0614a); for (float z : {22.f, 39.f}) for (int i = 0; i < 6; i++) m.cyl({x, Y3 + 8.6f, z + .4f + i * .64f}, {x, Y3 + 9.3f, z + .4f + i * .64f}, .15f, .13f, 6, false); }
  }
  // the entrance in the middle of the street front, under a canopy
  m.st = iron_, box({-6, 4.9f, Z1}, {6, 5.25f, Z1 + 3.2f}, 16);
  m.st = S(0xffe6b8, M_MONUMENT, .86f, .5f, 0), box({-5.9f, 4.86f, Z1 + .1f}, {5.9f, 4.9f, Z1 + 3.1f}, 8 | 1 | 2 | 16 | 32);
  solid({-6, 4.8f, Z1}, {6, 5.3f, Z1 + 3.2f}, SF_METAL);
  solidPrism({{-X, Z1 - C}, {-X + C, Z1}, {X - C, Z1}, {X, Z1 - C}}, B, Y3), solid({-X, B, Z0 + C}, {X, Y3, Z1 - C}), solidPrism({{-X, Z0 + C}, {-X + C, Z0}, {X - C, Z0}, {X, Z0 + C}}, B, Y3);
  lamp({0, 4.0f, Z1 + 2.5f}, vec3{1, .80f, .52f} * 5, 18);
}
// The gallery behind the hotel and the bridge across the lane.
void saintlazare_gallery() {
  const float B = SL_B;
  const Finish wall = saintlazare_wall(.014f), trim = saintlazare_trim(.015f), iron_ = saintlazare_iron();
  m.st = wall, saintlazare_row(-44, 44, B, SL_1, 0, 11, 3.8f, B, 3.6f, true, .6f, 31, .5f, 2), m.st = wall, saintlazare_row(-44, 44, SL_1, 13.4f, 0, 11, 4.4f, 8.1f, 10.6f, true, .6f, 32, .5f, 2);
  m.st = trim, cornice({{-44, 0}, {44, 0}}, 7.42f, .35f, .5f, false), box({-44, 13.4f, -.4f}, {44, SL_H, 0}, 16 | 4), saintlazare_band({{-44, 0}, {44, 0}}, 13.4f, SL_H, .6f, false);
  if (nr) for (int i = 0; i <= 11; i++) pilaster({clampf(-44 + i * 8.f, -43.4f, 43.4f), 7.4f, 0}, 1.1f, 6.0f, .3f);
  solid({-44, B, -30}, {44, 15, 0});
  // the bridge
  const float x = 2.4f, y0 = 7.6f, y1 = 11.0f, z0 = .2f, z1 = 15.0f;
  m.st = iron_, box({-x, y0 - .7f, z0}, {x, y0, z1}, 16 | 32), box({-x - .15f, y1, z0}, {x + .15f, y1 + .25f, z1}, 16 | 32);
  m.st = zinc(0x98a0a5), gable(-x - .3f, z0, x + .3f, z1, y1 + .25f, 1.0f, false, iron_);
  for (float e : {-1.f, 1.f}) {
    Turned t(*this, {0, 0, 0}, e > 0 ? -PI / 2 : PI / 2);
    const float a = e > 0 ? -z1 : z0, b = e > 0 ? -z0 : z1;
    garenord_pane({{a, y0, x - .1f}, {b, y0, x - .1f}, {b, y1, x - .1f}, {a, y1, x - .1f}}, .5f);
    m.st = iron_;
    const int n = nr ? 12 : 4;
    for (int i = 0; i <= n; i++) { const float q = clampf(lerp(a, b, (float)i / n), a + .1f, b - .1f); garenord_bar({q, y0}, {q, y1}, nr ? .12f : .5f, x - .1f, x + .04f); }
    if (nr) garenord_bar({a, y0 + 1}, {b, y0 + 1}, .1f, x - .1f, x + .02f);
  }
  solid({-x, y0 - .7f, 0}, {x, y1, z1}, SF_METAL);
}
// The six roofs over the platforms and the buildings along the two streets.
void saintlazare_sheds() {
  const float Z1 = -30, Z0 = -175, B = SL_B, E = 13.4f;  // their eaves; the ground climbs by 7 m from the street to their far end
  const Finish wall = stone(0xc2b7a2, .5f, .012f), trim = carved(0xcfc5b1, .013f), low = zinc(0x98a0a5), iron_ = S(0x6f7c80, M_METAL, .6f, 0, .5f);
  static const float X[7] = {-98, -70, -30, -2, 26, 54, 98};
  for (int i = 0; i < 6; i++) {
    const bool big = X[i + 1] - X[i] > 30;
    garenord_roof(X[i], X[i + 1], Z0, Z1, E, big ? 8.0f : 5.8f, 6, low);
    Turned t(*this, {0, 0, 0}, PI);
    garenord_end(-X[i + 1], -X[i], B, E, big ? 8.0f : 5.8f, -Z0, 2.4f, iron_);
  }
  for (float e : {-1.f, 1.f}) {  // their outer sides
    Turned t(*this, {0, 0, 0}, e > 0 ? -PI / 2 : PI / 2);
    const float a = e > 0 ? -Z1 : Z0, b = e > 0 ? -Z0 : Z1;
    for (int i = 0; i < 6; i++) {  // the windows rise with the ground
      const float q0 = lerp(a, b, i / 6.f), q1 = lerp(a, b, (i + 1) / 6.f), y = std::max(garenord_land({q0, 0, 98}), garenord_land({q1, 0, 98}));
      m.st = wall, saintlazare_row(q0, q1, B, E, 98, 3, 4.2f, y + 1.3f, clampf(y + 4.6f, 7.2f, 11.0f), true, .4f, 50 + i, .3f, 2);
    }
  }
  solid({-98, B, Z0}, {98, 18, Z1});
  // the wall of the long hall over them
  {
    Turned t(*this, {0, 0, 0}, PI);
    m.st = wall, m.quad({-104, 9, 30}, {104, 9, 30}, {104, SL_H, 30}, {-104, SL_H, 30});
    m.st = trim, cornice({{-104, 30}, {104, 30}}, SL_H + .05f, .5f, .7f, false);
  }
  // Rue de Rome on the left, Rue d'Amsterdam on the right
  for (float e : {-1.f, 1.f}) {
    const vec2 a = e > 0 ? vec2{104, 0} : vec2{-117.2f, -108}, b = e > 0 ? vec2{126.6f, -100} : vec2{-104, 0}, u = norm(b - a);
    const float L = len(b - a), D = 13, turn = atan2f(u.y, u.x);
    const int n = 26;
    Turned t(*this, {a.x, 0, a.y}, turn);
    for (int i = 0; i < 13; i++) {  // the street climbs, so the doors do
      const float q0 = L * i / 13, q1 = L * (i + 1) / 13, y = std::max(garenord_land({q0, 0, 0}), garenord_land({q1, 0, 0}));
      m.st = wall, saintlazare_row(q0, q1, B, SL_1, 0, 2, 2.3f, B, clampf(y + 2.3f, 3.7f, 5.6f), true, .5f, 80 + i + (int)e * 14, .5f, 1);
    }
    m.st = wall, saintlazare_row(0, L, SL_1, 13.4f, 0, n, 1.7f, 8.0f, 11.4f, false, .4f, 84 + (int)e, .4f, 1);
    const std::vector<vec2> way = e > 0 ? std::vector<vec2>{{1, 0}, {L, 0}, {L, -D}} : std::vector<vec2>{{0, -D}, {0, 0}, {L - 1, 0}};
    m.st = trim, cornice(way, 7.42f, .35f, .5f, false), box({0, 13.4f, -.4f}, {L, SL_H, 0}, 16 | 4), saintlazare_band(way, 13.4f, SL_H, .6f, false);
    if (nr) for (int i = 0; i < n; i++) { const float x = (i + .5f) * L / n; box({x - 1.15f, 11.5f, 0}, {x + 1.15f, 11.85f, .3f}, 16), box({x - 1.1f, 7.7f, 0}, {x + 1.1f, 8.0f, .2f}, 16); }
    m.st = wall, box({0, B, -D}, {L, SL_H, 0}, 32 | 4 | 8 | (e > 0 ? 1 : 2));
    m.st = slate(0x5a636d), hip(.2f, -D + .2f, L - .2f, -.2f, SL_H, 2.4f, 3.6f, low);
    for (int i = 1; i < n - 1; i += nr ? 1 : 2) saintlazare_dormer((i + .5f) * L / n, SL_H + .1f, -.5f, 1.5f, 2.2f, 1.5f, false, .3f);
    const vec2 c = (a + b) * .5f - vec2{-u.y, u.x} * (D * .5f);
    solidTurned({c.x, 0, c.y}, L * .5f, D * .5f, turn, B, 18);
  }
  // the gables of the long hall over the two streets
  for (float e : {-1.f, 1.f}) { m.st = wall; if (e > 0) sheet({{104, SL_H, 0}, {104, SL_H, -30}, {104, SL_H + 5.6f, -15}}); else sheet({{-104, SL_H, -30}, {-104, SL_H, 0}, {-104, SL_H + 5.6f, -15}}); }
  lamp({-108, 4.5f, -50}, vec3{1, .78f, .48f} * 3, 14), lamp({120, 5.5f, -50}, vec3{1, .78f, .48f} * 3, 14);
}
void saintlazare() {
  if (part == 0) saintlazare_front(-68, -1), saintlazare_long(-104, -44), saintlazare_post(-66, 33), austerlitz_posts({{-86, 20}, {-50, 20}, {-82, 42}, {-46, 42}});
  if (part == 1) saintlazare_hotel(), saintlazare_gallery(), saintlazare_long(-44, 44);
  if (part == 2) saintlazare_front(68, 1), saintlazare_long(44, 104), saintlazare_post(64, 33), austerlitz_posts({{86, 20}, {50, 20}, {82, 42}, {46, 42}});
  if (part == 3) saintlazare_sheds();
}
