// The Centre Pompidou: six floors of glass, 166 by 48 m, hung in a skeleton of white steel tubes that stands 6 m outside them. The moving stairs climb over the front in a clear
// tube with a red belly; the back, towards the Rue Beaubourg, is hung with pipes: blue for air, green for water, yellow for electricity, red for lifts.
// Simplified: the piazza is level here and has no sunken forum. Part 0 is the northern half (the left one), part 1 the southern half.

// A round tube along a way in the plane of the front (z constant): a clear shell, a belly in `under`, a floor, white hoops. r: its radius
void pompidou_tube(const std::vector<vec3> &p, float r, Finish under, Finish white) {
  const int n = (int)p.size();
  std::vector<vec3> up(n);
  for (int i = 0; i < n; i++) {
    const vec3 a = i ? norm(p[i] - p[i - 1]) : norm(p[1] - p[0]), b = i + 1 < n ? norm(p[i + 1] - p[i]) : a, na{-a.y, a.x, 0}, nb{-b.y, b.x, 0};
    up[i] = (na + nb) * (1 / (1 + dot(na, nb)));
  }
  auto P = [&](int i, float deg, float q) { const float a = deg * PI / 180; return p[i] + up[i] * (sinf(a) * q) + vec3{0, 0, cosf(a) * q}; };
  auto strip = [&](MB &o, int i, float a0, float a1, int k, float q) {
    for (int j = 0; j < k; j++) { const float a = lerp(a0, a1, (float)j / k), b = lerp(a0, a1, (j + 1.f) / k); o.quad(P(i, b, q), P(i + 1, b, q), P(i + 1, a, q), P(i, a, q)); }
  };
  for (int i = 0; i + 1 < n; i++) {
    const vec3 d = p[i + 1] - p[i];
    const float L = len(d);
    if (!nr) {
      m.st = S(0x82979a, M_METAL, .25f, .012f, .25f), strip(m, i, -20, 200, 4, r);
      m.st = under, strip(m, i, 200, 340, 2, r);
      continue;
    }
    m.st = under, strip(m, i, 204, 336, 4, r);
    m.st = S(0x34383a, M_PLAIN, .6f), m.quad(P(i, 208, r * .97f), P(i, 332, r * .97f), P(i + 1, 332, r * .97f), P(i + 1, 208, r * .97f));
    g.st = S(0xa8c4c6, M_PANE, .06f, 0, .10f), strip(g, i, -24, 204, 7, r);
    m.st = white;
    for (float a : {-24.f, 204.f}) m.cyl(P(i, a, r), P(i + 1, a, r), .10f, .10f, 5, false);
    m.st = S(0x1a1c1d, M_RUBBER, .7f);
    for (float a : {4.f, 176.f}) m.cyl(P(i, a, r * .86f), P(i + 1, a, r * .86f), .05f, .05f, 4, false);
    m.st = S(0xfff2d8, M_GLOW, .4f, .015f);
    m.cyl(P(i, 90, r * .93f), P(i + 1, 90, r * .93f), .05f, .05f, 4, false);
    m.st = white;
    const int h = std::max(1, (int)roundf(L / 2.13f));
    for (int j = i ? 0 : -1; j < h + (i + 2 == n); j++) {  // one in the middle of every pane, one round each end
      const vec3 c = lerp(p[i], p[i + 1], clampf((j + .5f) / h, .07f / L, 1 - .07f / L)), u = norm(d), v{-u.y, u.x, 0};
      auto q = [&](float a, float w) { return c + v * (sinf(a) * (r + .04f)) + vec3{0, 0, cosf(a) * (r + .04f)} + u * w; };
      for (int k_ = 0; k_ < 11; k_++) { auto turn = [](int j) { return (j < 7 ? -24 + j * 228 / 7.f : 204 + (j - 7) * 33.f) * PI / 180; }; const float a = turn(k_), b = turn(k_ + 1); m.quad(q(a, -.07f), q(a, .07f), q(b, .07f), q(b, -.07f)); }
    }
  }
}
// One of the big white ventilators on the square: an upright pipe that bends over into a flared mouth
void pompidou_funnel(vec3 p, float turn, float h, Finish white) {
  Turned t(*this, p, turn);
  const float r = .82f;
  m.st = white;
  m.cyl({0, -.6f, 0}, {0, h, 0}, r, r, nr ? 14 : 6, false);
  if (nr) m.cyl({0, -.6f, 0}, {0, .35f, 0}, r + .22f, r + .16f, 14), m.cyl({0, h - .1f, 0}, {0, h + .1f, 0}, r + .08f, r + .08f, 14);
  const int n = nr ? 6 : 2, s = nr ? 14 : 6;
  auto at_ = [&](int i, float a) {  // round the bend, wider towards the mouth
    const float b = PI / 2 * i / n, R = r * (1 + .55f * powf((float)i / n, 2.f)), k_ = 1.35f;
    const vec3 c{k_ - k_ * cosf(b), h + k_ * sinf(b), 0}, u{cosf(b), -sinf(b), 0};
    return c + u * (cosf(a) * R) + vec3{0, 0, sinf(a) * R} + vec3{i == n ? .5f : 0, 0, 0};
  };
  for (int i = 0; i < n; i++)
    for (int j = 0; j < s; j++) m.quad(at_(i, TAU * j / s), at_(i, TAU * (j + 1) / s), at_(i + 1, TAU * (j + 1) / s), at_(i + 1, TAU * j / s));
  m.st = S(0x33383b, M_PLAIN, .9f);
  std::vector<vec3> o;
  for (int j = 0; j < s; j++) o.push_back(at_(n, -TAU * j / s) - vec3{nr ? .55f : .05f, 0, 0});
  sheet(o);
  if (nr) {
    m.st = white;
    for (int j = 0; j < s; j++) { const vec3 a = at_(n, TAU * j / s), b = at_(n, TAU * (j + 1) / s), c = at_(n, 0), mid{c.x, h + 1.35f, 0}; m.quad(a, b, b + (b - mid) * .07f + vec3{-.12f, 0, 0}, a + (a - mid) * .07f + vec3{-.12f, 0, 0}); }
  }
}
void pompidou() {
  const float B = 12.8f, X0 = -83.2f, F = 7, H = 42, ZC = 24, ZG = 22.4f, ZT = 30;  // a bay; the first portico; a floor; the roof; how far out columns, glass and tie rods stand
  const int b0 = part ? 7 : 0, b1 = part ? 13 : 7, p0 = part ? 8 : 0, p1 = b1;          // bays and porticos of this part
  const float xa = X0 + b0 * B, xb = X0 + b1 * B;
  const Finish white = S(0xe3e3dd, M_PLAIN, .42f, .006f), grey = S(0xa8abab, M_PLAIN, .6f), red = S(0xb62c20, M_PLAIN, .45f, .010f), blue = S(0x2d64a2, M_PLAIN, .45f, .005f), green = S(0x347f50, M_PLAIN, .45f, .005f), yellow = S(0xdcae22, M_PLAIN, .5f, .005f);
  const Finish glass = S(0x48473f, M_PLAIN, .35f, .20f), frame = S(0x8f9698, M_PLAIN, .5f);
  auto X = [&](int j) { return X0 + j * B; };
  auto rod = [&](vec3 a, vec3 b, float r, int seg) { m.cyl(a, b, r, r, seg, false); };

  // ---- the skeleton ----
  for (float s_ : {1.f, -1.f}) {
    for (int j = p0; j <= p1; j++) {
      const float x = X(j);
      m.st = white;
      m.cyl({x, -1.5f, s_ * ZC}, {x, H + .3f, s_ * ZC}, .45f, nr ? .40f : .45f, nr ? 12 : 5, false);
      solidRound({x, 0, s_ * ZC}, .5f, -1, H, SF_METAL);
      if (!nr) continue;
      rod({x, -1.2f, s_ * ZT}, {x, H + .5f, s_ * ZT}, .12f, 7);
      m.cyl({x, -.6f, s_ * ZT}, {x, .30f, s_ * ZT}, .34f, .26f, 8), m.cyl({x, -.6f, s_ * ZC}, {x, .12f, s_ * ZC}, .75f, .70f, 12);
      solidRound({x, 0, s_ * ZT}, .3f, -1, H, SF_METAL, true);
      for (int f = 1; f <= 6; f++) {  // the cast arms that carry the floors on the inside and are held down by the rod on the outside
        const float y = f * F - .35f, z[3] = {s_ * (ZC - 1.6f), s_ * ZC, s_ * (ZT + .15f)}, h[3] = {.34f, .62f, .20f}, w[3] = {.16f, .34f, .13f};
        m.cyl({x, y - .62f, s_ * ZC}, {x, y + .62f, s_ * ZC}, .60f, .60f, 9);
        for (int e = 0; e < 2; e++) {
          auto c = [&](int i, int a, int b) { return vec3{x + a * w[i], y + b * h[i], z[i]}; };
          m.quad(c(e, 1, -1), c(e + 1, 1, -1), c(e + 1, 1, 1), c(e, 1, 1)), m.quad(c(e, -1, -1), c(e + 1, -1, -1), c(e + 1, -1, 1), c(e, -1, 1));
          m.quad(c(e, -1, 1), c(e + 1, -1, 1), c(e + 1, 1, 1), c(e, 1, 1)), m.quad(c(e, -1, -1), c(e + 1, -1, -1), c(e + 1, 1, -1), c(e, 1, -1));
        }
        box({x - .24f, y - .26f, s_ * ZT - .24f}, {x + .24f, y + .26f, s_ * ZT + .24f});
      }
    }
    if (nr) {
      for (int i = b0; i < b1; i++) {
        const float a = X(i), b = X(i + 1), c = (a + b) * .5f;
        m.st = white;
        for (int f = 1; f <= 6; f++) rod({a, f * F - .35f, s_ * ZT}, {b, f * F - .35f, s_ * ZT}, .15f, 7);
        for (int f = 0; f < 6; f += 2) {  // the crosses span one bay and two floors
          const float y0 = f ? f * F - .35f : .2f, y1 = (f + 2) * F - .35f, z = s_ * (ZT - .02f);
          rod({a, y0, z}, {b, y1, z}, .06f, 5), rod({b, y0, z}, {a, y1, z}, .06f, 5);
          const float y = (y0 + y1) * .5f, h = z + s_ * .09f;  // the plate where they meet
          m.quad({c - s_ * .42f, y, h}, {c, y - .42f, h}, {c + s_ * .42f, y, h}, {c, y + .42f, h});
        }
      }
    } else {
      m.st = lattice(0xe3e3dd, .009f, .012f);
      panel({s_ > 0 ? xa : xb, 0, s_ * ZT}, {s_ > 0 ? xb : xa, 0, s_ * ZT}, {s_ > 0 ? xb : xa, H - .35f, s_ * ZT}, {s_ > 0 ? xa : xb, H - .35f, s_ * ZT}, 0, 0, (float)(b1 - b0), 3);
      m.st = white;
      for (int f = 1; f <= 6; f++) box({xa, f * F - .62f, s_ * ZT - .25f}, {xb, f * F - .08f, s_ * ZT + .25f}, 1 | 2);
    }
  }

  // ---- the floors, and the glass round them ----
  const float ea = part ? xa : xa + 1.2f, eb = part ? xb - 1.2f : xb;  // the glass of the two ends stands a little inside the last portico
  if (nr) {
    Rng r(31 + part);
    for (int f = 0; f <= 6; f++) {
      const float y = f * F;
      m.st = f == 6 ? S(0x9b9d9c, M_PLAIN, .9f) : S(0x8d8a84, M_PLAIN, .7f);
      if (f) m.quad({ea, y, ZG}, {eb, y, ZG}, {eb, y, -ZG}, {ea, y, -ZG});
      if (!f) continue;
      m.st = white;
      box({ea, y - .55f, -ZG - .02f}, {eb, y, ZG + .02f}, 4 | 8);
      m.st = S(0x9a9282, M_PLAIN, .8f, .30f);  // the ceiling, lit in the evening
      m.quad({ea, y - .55f, -ZG}, {eb, y - .55f, -ZG}, {eb, y - .55f, ZG}, {ea, y - .55f, ZG});
      for (int j = std::max(p0, 1); j <= std::min(p1, 12); j++) m.st = lattice(0xd8d8d2, .05f, .09f), panel({X(j), y - 3.0f, -ZG + .3f}, {X(j), y - 3.0f, ZG - .3f}, {X(j), y - .6f, ZG - .3f}, {X(j), y - .6f, -ZG + .3f}, 0, 0, 14, 1);
      static const unsigned duct[3] = {0x2a68b0, 0xdedcd4, 0x2c8a50};
      for (float z : {-15.f, 13.5f}) m.st = S(duct[(f + (z > 0)) % 3], M_PLAIN, .5f, .02f), rod({ea, y - 1.7f, z}, {eb, y - 1.7f, z}, .55f, 7);
    }
    static const unsigned paint_[7] = {0xc3271c, 0x2a4f9a, 0xe0b020, 0x20201e, 0xd87a2a, 0x3a8a6a, 0xe8e4da};
    for (int f = 0; f < 6; f++)  // white walls inside with pictures on them
      for (int i = b0; i < b1; i++)
        for (float s_ : {1.f, -1.f}) {
          if (!r.chance(.80f)) continue;
          const float a = std::max(X(i) + r.r(.3f, 2.5f), ea + .4f), b = std::min(X(i + 1) - r.r(.3f, 2.5f), eb - .4f), z = s_ * r.r(9, 15), y = f * F;
          m.st = S(0xaaa08c, M_PLAIN, .9f, .15f);
          box({a, y, z - .15f}, {b, y + 4.4f, z + .15f}, 4);
          for (float x = a + 1; x < b - 2; x += r.r(2.6f, 4.2f)) {
            const float w = r.r(.9f, 1.9f), h = r.r(.9f, 1.8f), zz = z + s_ * .19f;
            m.st = S(paint_[r.i(7)], M_PLAIN, .7f, .03f);
            box({x, y + 1.2f, std::min(z, zz)}, {std::min(x + w, b - .2f), y + 1.2f + h, std::max(z, zz)}, 4 | 8 | 1 | 2);
          }
        }
    for (float s_ : {1.f, -1.f}) {
      g.st = S(0x2e4450, M_PANE, .05f, 0, .64f);
      for (int f = 0; f < 6; f++) g.quad({s_ > 0 ? ea : eb, f * F, s_ * ZG}, {s_ > 0 ? eb : ea, f * F, s_ * ZG}, {s_ > 0 ? eb : ea, f * F + F - .55f, s_ * ZG}, {s_ > 0 ? ea : eb, f * F + F - .55f, s_ * ZG});
      m.st = frame;
      for (int i = b0 * 6; i <= b1 * 6; i++) {
        const float x = clampf(X0 + i * B / 6, ea + .06f, eb - .06f);
        if (i == b0 * 6 && part) continue;
        box({x - .05f, 0, std::min(s_ * ZG, s_ * (ZG + .16f))}, {x + .05f, H, std::max(s_ * ZG, s_ * (ZG + .16f))}, 4 | 8 | (s_ > 0 ? 16 : 32));
      }
      for (int f = 0; f < 6; f++)
        for (float h : {.12f, 2.35f, 4.55f}) box({ea, f * F + h, std::min(s_ * ZG, s_ * (ZG + .10f))}, {eb, f * F + h + .09f, std::max(s_ * ZG, s_ * (ZG + .10f))}, 1 | 2 | (s_ > 0 ? 16 : 32));
    }
  } else {
    for (float s_ : {1.f, -1.f})
      for (int f = 0; f < 6; f++) {
        const float a = s_ > 0 ? ea : eb, b = s_ > 0 ? eb : ea, z = s_ * ZG;
        m.st = glass, m.quad({a, f * F, z}, {b, f * F, z}, {b, f * F + F - .9f, z}, {a, f * F + F - .9f, z});
        m.st = white, m.quad({a, f * F + F - .9f, z}, {b, f * F + F - .9f, z}, {b, f * F + F, z}, {a, f * F + F, z});
      }
    m.st = S(0x9b9d9c, M_PLAIN, .9f), m.quad({ea, H, ZG}, {eb, H, ZG}, {eb, H, -ZG}, {ea, H, -ZG});
  }
  // the two short ends: the last portico stands free before the glass, with its girders in the open
  {
    const float o = part ? 1.f : -1.f, xp = o * 83.2f, xg = o * 82.0f, d = o * .10f;
    for (int f = 0; f < 6; f++) {
      const vec3 a{xg, f * F, o * ZG}, b{xg, f * F, -o * ZG}, U{0, F - .55f, 0};
      if (nr) g.st = S(0x2e4450, M_PANE, .05f, 0, .64f), g.quad(a, b, b + U, a + U);
      else m.st = glass, m.quad(a, b, b + U, a + U), m.st = white, m.quad(a + U, b + U, b + vec3{0, F, 0}, a + vec3{0, F, 0});
      const float t = f * F + F - .1f, l = t - 2.75f;
      if (nr) {
        m.st = white;
        rod({xp, t, -ZC}, {xp, t, ZC}, .24f, 8), rod({xp, l, -ZC + 1.6f}, {xp, l, ZC - 1.6f}, .20f, 7);
        for (int i = 0; i < 14; i++) { const float z0 = -ZC + 1.6f + i * 44.8f / 14, z1 = z0 + 44.8f / 14; rod({xp, i & 1 ? t : l, z0}, {xp, i & 1 ? l : t, z1}, .12f, 5); }
      } else m.st = lattice(0xe3e3dd, .10f, .012f), panel({xp, l, o * ZC}, {xp, l, -o * ZC}, {xp, t, -o * ZC}, {xp, t, o * ZC}, 0, 0, 14, 1);
    }
    if (nr) {
      m.st = frame;
      for (int i = 0; i <= 20; i++) { const float z = -ZG + i * 2 * ZG / 20; box({std::min(xg, xg + d), 0, z - .05f}, {std::max(xg, xg + d), H, z + .05f}, 4 | 8 | (o > 0 ? 1 : 2)); }
      for (int f = 0; f < 6; f++)
        for (float h : {.12f, 2.35f}) box({std::min(xg, xg + d), f * F + h, -ZG}, {std::max(xg, xg + d), f * F + h + .09f, ZG}, 16 | 32 | (o > 0 ? 1 : 2));
      m.st = white;
      box({std::min(xg, xg - o * .4f), H - .55f, -ZG}, {std::max(xg, xg - o * .4f), H + .01f, ZG}, 4 | 8);
    }
  }
  solid({part ? xa : xa + .8f, -2, -ZG - .3f}, {part ? xb - .8f : xb, H, ZG + .3f}, SF_METAL);

  // ---- the moving stairs over the front: up a floor in one bay, along a landing in the next ----
  {
    const float z = 32.0f, r = 1.55f, up = 1.05f;
    std::vector<vec3> way;
    way.push_back({X(0) + 5.5f, up, z});
    for (int i = 0; i < 5; i++) way.push_back({X(1 + 2 * i), up + i * F, z}), way.push_back({X(2 + 2 * i), up + (i + 1) * F, z});
    way.push_back({X(13) - 1.2f, up + 5 * F, z});
    std::vector<vec3> mine;  // the piece of it before this half
    for (size_t i = 0; i < way.size(); i++) {
      const bool in_ = part ? way[i].x > xa - .01f : way[i].x < xb + .01f;
      if (i && (part ? way[i - 1].x < xa - .01f && way[i].x > xa + .01f : way[i - 1].x < xb - .01f && way[i].x > xb + .01f)) mine.push_back(lerp(way[i - 1], way[i], ((part ? xa : xb) - way[i - 1].x) / (way[i].x - way[i - 1].x)));
      if (in_) mine.push_back(way[i]);
    }
    pompidou_tube(mine, r, red, white);
    // galleries that lead from the landings back along the front
    const Finish pale = S(0xcfd2d0, M_PLAIN, .5f, .006f);
    if (!part) {
      pompidou_tube({{X(0) + 1.2f, up + 5 * F, z}, {X(7), up + 5 * F, z}}, r, pale, white);
      pompidou_tube({{X(0) + 1.2f, up + 3 * F, z}, {X(6) + .1f, up + 3 * F, z}}, r, pale, white);
    } else pompidou_tube({{X(7), up + 5 * F, z}, {X(10) - .2f, up + 5 * F, z}}, r, pale, white);
    if (nr) {
      m.st = white;
      for (int j = p0; j <= p1; j++)  // arms that hold it
        for (size_t i = 0; i + 1 < way.size(); i++)
          if (X(j) >= way[i].x && X(j) < way[i + 1].x) { const float y = lerp(way[i].y, way[i + 1].y, (X(j) - way[i].x) / (way[i + 1].x - way[i].x)) - r - .15f; box({X(j) - .12f, y - .15f, ZT}, {X(j) + .12f, y + .12f, z + 1.1f}); break; }
      for (int j = p0; j <= std::min(p1, 9); j++) box({X(j) - .12f, up + 5 * F - r - .3f, ZT}, {X(j) + .12f, up + 5 * F - r, z + 1.1f});
      if (!part) for (int j = p0; j <= 5; j++) box({X(j) - .12f, up + 3 * F - r - .3f, ZT}, {X(j) + .12f, up + 3 * F - r, z + 1.1f});
    }
    if (!part) solid({X(0) + 5.0f, -1, z - 1.6f}, {X(1) + 5.0f, 4, z + 1.6f}, SF_METAL);
  }

  // ---- the way in, in the middle ----
  if (part == 0) {
    m.st = white;
    box({-9, 4.3f, ZG}, {5.8f, 4.75f, 34}, 16);
    m.st = red, box({-9, 4.22f, ZG}, {5.8f, 4.3f, 33.9f}, 16 | 8);
    if (nr) {
      m.st = white;
      for (float x : {-8.4f, -1.6f, 5.2f}) rod({x, -.5f, 33.4f}, {x, 4.3f, 33.4f}, .10f, 7), solidRound({x, 0, 33.4f}, .2f, -1, 4.3f, SF_METAL, true);
      m.st = S(0x2a2f32, M_METAL, .4f, 0, .5f);
      for (int i = 0; i < 9; i++) { const float x = -8.8f + i * 1.8f; box({x - .06f, 0, ZG + .1f}, {x + .06f, 3.1f, ZG + .3f}, 4 | 16); }
      box({-8.9f, 3.0f, ZG + .1f}, {5.7f, 3.25f, ZG + .32f}, 16);
      m.st = S(0xfff0d0, M_GLOW, .4f, .02f);
      for (int i = 0; i < 4; i++) box({-7.8f + i * 3.7f, 4.17f, 26}, {-7.5f + i * 3.7f, 4.22f, 32}, 8);
    }
  }
  if (part) {  // a sheet with a pattern that announces what is on
    const float a = X(10) + .8f, w = 11.2f, y0 = 14.4f, h = 12.2f, z = ZT - .5f;
    static const unsigned C[5] = {0xd8a828, 0x1d1d1c, 0xe4dfd2, 0xb62c20, 0x2d64a2};
    const float e = nr ? .04f : .16f;
    auto patch = [&](int c, float x0, float y, float x1, float y1, int k_) { m.st = S(C[c], M_CLOTH, .8f, .010f); m.quad({a + x0 * w, y0 + y * h, z + e * k_}, {a + x1 * w, y0 + y * h, z + e * k_}, {a + x1 * w, y0 + y1 * h, z + e * k_}, {a + x0 * w, y0 + y1 * h, z + e * k_}); };
    patch(0, 0, 0, 1, 1, 0), patch(1, .10f, .12f, .46f, .58f, 1), patch(2, .52f, .12f, .60f, .90f, 1), patch(3, .66f, .52f, .92f, .90f, 1), patch(4, .30f, .40f, .84f, .48f, 2);
  }

  // ---- the back: what other houses hide. z runs away from it ----
  {
    static const char kind[] = "SBGRBYbGRBYbS";
    const float zp = -27.2f, y0 = 3.2f, T = H + 1.9f;
    const int seg = nr ? 9 : 5;
    m.st = S(0xb4b8b9, M_PLAIN, .6f, .004f);
    box({xa, -2, -28.8f}, {xb, y0, -ZG}, 32 | (part ? 1 : 2));
    solid({xa, -2, -28.8f}, {xb, y0, -ZG}, SF_METAL);
    if (nr)
      for (int i = b0; i < b1; i++) {  // louvres and doors in it
        for (int j = 0; j < 3; j++) {
          const float x = X(i) + 1.3f + j * 3.7f;
          m.st = (i + j) % 4 == 3 ? S(0x35506a, M_PLAIN, .5f) : S(0x6c7274, M_METAL, .5f, 0, .3f);
          box({x, .15f, -28.86f}, {x + 2.8f, 2.55f, -28.8f}, 32);
          if ((i + j) % 4 != 3) { m.st = S(0x50565a, M_METAL, .5f, 0, .3f); for (int q = 0; q < 4; q++) box({x + .08f, .40f + q * .55f, -28.94f}, {x + 2.72f, .62f + q * .55f, -28.84f}, 32); }
        }
      }
    for (int i = b0; i < b1; i++) {
      const float c = X(i) + B * .5f;
      auto pipe = [&](Finish st, float x, float r, float z, bool over) {  // up the wall, and over the edge of the roof
        m.st = st;
        rod({x, y0 - .3f, z}, {x, T, z}, r, seg);
        if (nr) {
          for (int f = 1; f <= 6; f++) {  // a collar at every floor
            m.cyl({x, f * F - .5f, z}, {x, f * F - .3f, z}, r + .01f, r + .12f, seg, false);
            if (r > .6f) m.cyl({x, f * F - .3f, z}, {x, f * F - .1f, z}, r + .12f, r + .01f, seg, false);
          }
          m.cyl({x, y0, z}, {x, y0 + .3f, z}, r + .12f, r + .12f, seg);
        }
        if (!over) return;
        m.ball({x, T, z}, {r, r, r}, seg, nr ? 5 : 3);
        rod({x, T, z}, {x, T, -14}, r, seg);
      };
      switch (kind[i]) {
        case 'B':
          for (int j = -1; j <= 1; j++) pipe(blue, c + j * 3.3f, 1.05f, zp, true);
          if (nr) for (int f = 1; f < 6; f++) m.st = blue, rod({c - 3.3f + (f % 3) * 3.3f, f * F + 2.6f, zp}, {c - 3.3f + (f % 3) * 3.3f, f * F + 2.6f, -ZG}, .6f, 8);
          break;
        case 'b':
          for (int j = -1; j <= 1; j += 2) pipe(blue, c + j * 2.5f, 1.45f, zp, true);
          if (nr) for (int j = -1; j <= 1; j++) pipe(green, c + j * .55f, .20f, zp - .4f, false);
          break;
        case 'G':
          for (int j = 0; j < 4; j++) pipe(green, c - 4.6f + j * 1.25f, j == 3 ? .5f : .34f, zp + .2f, false);
          pipe(blue, c + 2.4f, 1.15f, zp, true);
          if (nr) for (int f = 1; f < 6; f++) m.st = green, rod({c - 4.6f, f * F + 1.2f + f % 2, zp + .2f}, {c + 5.6f, f * F + 1.2f + f % 2, zp + .2f}, .16f, 6);
          break;
        case 'Y':
          for (int j = 0; j < 3; j++) {
            const float x = c - 4.4f + j * 1.9f;
            m.st = yellow;
            box({x - .55f, y0, zp - .25f}, {x + .55f, H + 1.2f, zp + .15f}, 4);
            if (nr) { for (int q = 0; q < 26; q++) box({x - .62f, y0 + .8f + q * 1.5f, zp - .34f}, {x + .62f, y0 + .95f + q * 1.5f, zp + .2f}, 32); }
          }
          m.st = yellow;
          for (int f = 1; f < 6; f++) box({c - 5.0f, f * F + .6f, zp - .1f}, {c + 5.4f, f * F + 1.15f, zp + .1f});
          pipe(blue, c + 3.6f, 1.05f, zp, true);
          break;
        case 'R': {
          m.st = red;  // a goods lift: its shaft, the machine room on top
          box({c - 2.5f, y0, -29.2f}, {c + 2.5f, H + 5.2f, -ZG - .6f}, 4);
          const Finish deep = S(0x8e1a12, M_PLAIN, .5f, .006f);
          for (int f = 0; f < 6; f++) {
            m.st = deep, box({c - 1.9f, f * F + (f ? .5f : 3.7f), -29.2f - (nr ? .06f : .15f)}, {c + 1.9f, f * F + 5.7f, -29.2f}, 32 | 4);
            m.st = red;
            if (nr) box({c - 2.7f, f * F + 6.2f, -29.45f}, {c + 2.7f, f * F + 6.7f, -ZG - .6f}), box({c - .08f, f * F + (f ? .5f : 3.7f), -29.36f}, {c + .08f, f * F + 5.7f, -29.2f}, 32);
          }
          if (nr) for (int j = 0; j < 2; j++) pipe(green, c + 3.6f + j * .9f, .26f, zp, false), pipe(green, c - 3.6f - j * .9f, .26f, zp, false);
          else pipe(green, c + 4.0f, .45f, zp, false);
          break;
        }
        default: {  // stairs in the open
          m.st = grey;
          for (int f = 0; f < 6; f++) {
            const float a = c - 4.6f, b = c + 4.6f, y = std::max(y0, f * F), h = f * F + F - y;
            for (int e = 0; e < 2; e++) {
              const float x0 = e ? b : a, x1 = e ? a : b, z = e ? -26.2f : -27.8f, l = y + e * h * .5f, u = l + h * .5f;
              m.quad({x0, l, z - .6f}, {x1, u, z - .6f}, {x1, u, z + .6f}, {x0, l, z + .6f}), m.quad({x0, l - .22f, z - .6f}, {x1, u - .22f, z - .6f}, {x1, u, z - .6f}, {x0, l, z - .6f});
              if (nr) rod({x0, l + 1.0f, z - .6f}, {x1, u + 1.0f, z - .6f}, .04f, 4), rod({x0, l + 1.0f, z + .6f}, {x1, u + 1.0f, z + .6f}, .04f, 4), m.quad({x0, l - .22f, z + .6f}, {x1, u - .22f, z + .6f}, {x1, u, z + .6f}, {x0, l, z + .6f});
            }
            if (nr) box({b, y + h * .5f - .22f, -28.4f}, {b + 1.1f, y + h * .5f, -25.6f}), box({a - 1.1f, y + h - .22f, -28.4f}, {a, y + h, -25.6f});
          }
          if (nr) for (float x : {c - 5.6f, c + 5.6f}) rod({x, y0, -28.4f}, {x, H, -28.4f}, .10f, 6);
          break;
        }
      }
    }
  }

  // ---- the roof: machines for the air, all in blue and white ----
  m.st = white;
  for (float s_ : {1.f, -1.f}) box({ea, H, std::min(s_ * ZG, s_ * (ZG - .3f))}, {eb, H + .9f, std::max(s_ * ZG, s_ * (ZG - .3f))}, 4 | (part ? 1 : 2));
  box({part ? eb - .3f : ea, H, -ZG + .3f}, {part ? eb : ea + .3f, H + .9f, ZG - .3f}, 4 | 16 | 32);
  for (int i = b0; i < b1; i++) {
    const float c = X(i) + B * .5f;
    if (i % 4 == 1) {
      m.st = blue, box({c - 4.8f, H, -13}, {c + 4.8f, H + 5.4f, -3}, 4);
      m.st = S(0x1d4a80, M_PLAIN, .5f);
      for (int j = 0; j < 3; j++) { m.st = white; m.cyl({c - 3.2f + j * 3.2f, H + 5.4f, -8}, {c - 3.2f + j * 3.2f, H + 6.6f, -8}, 1.25f, 1.45f, nr ? 12 : 6); }
      if (nr) { m.st = S(0x1d4a80, M_PLAIN, .5f); for (int j = 0; j < 7; j++) box({c - 4.86f, H + 1.0f + j * .6f, -13.06f}, {c + 4.86f, H + 1.25f + j * .6f, -2.94f}, 4 | 8); }
    } else if (i % 4 == 3) {
      m.st = S(0xc9cccb, M_PLAIN, .6f), box({c - 5.2f, H, -12}, {c + 5.2f, H + 3.4f, 4}, 4);
      m.st = blue, m.cyl({c - 5.2f, H + 4.3f, -9}, {c + 5.2f, H + 4.3f, -9}, .95f, .95f, nr ? 10 : 5);
      if (nr) { m.st = S(0x6c7274, M_METAL, .5f, 0, .3f); for (int j = 0; j < 4; j++) box({c - 4.6f + j * 2.4f, H + .8f, 4}, {c - 2.8f + j * 2.4f, H + 2.7f, 4.06f}, 16); }
    } else {
      m.st = blue, rod({X(i), H + 1.6f, -14}, {X(i + 1), H + 1.6f, -14}, 1.05f, nr ? 10 : 5);
      if (nr) m.st = white, box({c - 2.2f, H, 6}, {c + 2.2f, H + 1.6f, 12}, 4);
    }
  }

  // ---- the square before it ----
  if (part) {
    const Finish fun = S(0xe6e6e1, M_PLAIN, .45f, .004f);
    static const vec3 at_[5] = {{63.5f, 0, 47}, {66, 0, 54}, {68.5f, 0, 61}, {71, 0, 68}, {73.5f, 0, 75}};
    for (int i = 0; i < 5; i++) {
      const float y = ground(at_[i].x, at_[i].z), h = 3.6f + (i % 2) * .9f;
      pompidou_funnel({at_[i].x, y, at_[i].z}, 2.75f + (i % 3) * .2f, h, fun);
      solidRound(at_[i], 1.05f, y - 1, y + h);
    }
  }
  if (nr) {
    if (!part) floor(-64, 35.5f, 6.4f, 87, S(0x9c968b, M_PAVER, .8f, 0, 1), .05f, 7);
    else floor(6.4f, 35.5f, 57, 87, S(0x9c968b, M_PAVER, .8f, 0, 1), .05f, 7);
  }
  if (!part) {  // the rebuilt studio of a sculptor: four rooms with skylights, low, behind a blind wall
    const float x0 = -91, x1 = -66, z0 = 44, z1 = 74, y = 4.4f;
    m.st = stone(0xc4bba8, .5f, .010f);
    box({x0, -1.5f, z0}, {x1, y, z1}, 4);
    solid({x0, -1.5f, z0}, {x1, y, z1});
    m.st = stone(0xd2cab8, 0, .010f), mould(Site::box(x0, z0, x1, z1), {{0, y - .35f}, {.15f, y - .3f}, {.15f, y + .12f}, {-.5f, y + .12f}});
    const Finish pane = S(0x5a6c74, M_METAL, .12f, .05f, .8f), zinc_ = S(0xa9afb4, M_METAL, .5f, 0, .3f);
    for (int i = 0; i < 4; i++) {
      const float X_ = i & 1 ? x1 - 11.6f : x0 + 1.6f, Z_ = i & 2 ? z1 - 14 : z0 + 2;
      m.st = S(0xb9bcbc, M_PLAIN, .7f), box({X_, y, Z_}, {X_ + 10, y + 1.0f, Z_ + 12}, 4 | 8);
      gable(X_, Z_, X_ + 10, Z_ + 12, y + 1.0f, 2.2f, false, zinc_);
      m.st = pane;
      const vec3 a{X_, y + 1.0f, Z_ + 1}, b{X_, y + 1.0f, Z_ + 11}, t{5, 2.2f, 0}, o{-.03f, .07f, 0};
      m.quad(a + o, b + o, b + t + o, a + t + o), m.quad(vec3{X_ + 10, y + 1, Z_ + 11} - vec3{o.x, -o.y, 0}, vec3{X_ + 10, y + 1, Z_ + 1} - vec3{o.x, -o.y, 0}, vec3{X_ + 5, y + 3.2f, Z_ + 1} - vec3{o.x, -o.y, 0}, vec3{X_ + 5, y + 3.2f, Z_ + 11} - vec3{o.x, -o.y, 0});
    }
    m.st = stone(0xc4bba8, .5f, .010f);
    if (nr) opening({-78.5f, 0, z1}, 3.0f, 3.0f, false, dark(), .25f, .08f);
    {
      Turned t(*this, {x1, 0, 59}, -PI / 2);
      if (nr) for (int i = 0; i < 3; i++) opening({-9 + i * 9.f, .6f, 0}, 4.4f, 2.6f, false, S(0x39464c, M_METAL, .12f, .04f, .85f), .18f, .08f);
    }
  }
  if (part) lamp({30, 6, 33}, vec3{1, .92f, .8f} * 5, 26), lamp({60, 6, 33}, vec3{1, .92f, .8f} * 5, 26);
  else lamp({-1.6f, 3.9f, 30}, vec3{1, .86f, .66f} * 6, 20), lamp({-40, 6, 33}, vec3{1, .92f, .8f} * 5, 26);
}
