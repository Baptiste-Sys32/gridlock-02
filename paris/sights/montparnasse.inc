// The Tour Montparnasse: 209 m of brown glass, its long sides slightly bowed, its ends clipped and split by a dark slot; it stands on a paved square. Part 1 is the
// shopping centre towards the Boulevard du Montparnasse with an office block on its roof.
// Office floors in the look of the house shader: `floors` of them from y0 to y1, a window about every `bay` metres; no ground floor, unlike windows()
void montparnasse_glass(vec2 a, vec2 b, float y0, float y1, int floors, float bay, vec3 col, int seed) {
  const Facade &f = Facade::of(HS_STEPPED);
  const int n = std::max(1, (int)roundf(len(b - a) / bay));
  const float u = (float)((seed * 7 + 3) * 64);
  m.st = CityKit::front(col, HS_STEPPED, nr ? 0 : CityKit::AFAR, 15, 0, 64);
  m.quadUV({a.x, y0, a.y}, {b.x, y0, b.y}, {b.x, y1, b.y}, {a.x, y1, a.y}, {u + .0001f, .0001f, u + n * f.bay - .0001f, floors * f.F - .0001f});
}
void montparnasse_tower() {
  const float Y0 = 9, Y1 = 204.9f, TOP = 209, F = (Y1 - Y0) / 55;  // where the shaft begins, where its floors end; the height of a floor
  const vec3 brown = rgb(0x3a2c22);
  const Finish frame = S(0x2a211a, M_METAL, .38f, 0, .55f), slot = S(0x15110e, M_METAL, .5f, 0, .3f), silver = S(0x8a8378, M_METAL, .35f, 0, .8f);
  auto bow = [](float x) { return 13 + 5.5f * (1 - x * x / (27.5f * 27.5f)); };
  std::vector<vec2> p;  // its outline, from left to right as seen from outside: a long side in eight, an end with its slot, and the same again
  for (int e = 0; e < 2; e++) {
    const float s = e ? -1.f : 1.f;
    for (int i = 0; i <= 8; i++) { const float x = -27.5f + 55 * i / 8.f; p.push_back(vec2{x, bow(x)} * s); }
    for (vec2 q : {vec2{31, 9.5f}, vec2{31, 2.6f}, vec2{28.2f, 2.6f}, vec2{28.2f, -2.6f}, vec2{31, -2.6f}, vec2{31, -9.5f}}) p.push_back(q * s);
  }
  const int n = (int)p.size(), half = n / 2;
  auto inSlot = [&](int i) { return i % half >= 10 && i % half <= 12; };
  auto v3 = [](vec2 q, float y) { return vec3{q.x, y, q.y}; };
  // ---- the walls: windows from the house shader, whose ground floor lies hidden below the shaft
  for (int i = 0; i < n; i++) {
    const vec2 a = p[i], b = p[(i + 1) % n], u = norm(b - a), o{-u.y, u.x};
    const float L = len(b - a);
    if (inSlot(i)) {
      m.st = slot, m.quad(v3(a, Y0), v3(b, Y0), v3(b, TOP), v3(a, TOP));
      continue;
    }
    montparnasse_glass(a, b, Y0, Y1, 55, 1.75f, brown, i);
    if (nr) g.st = S(0x3a2618, M_PANE, .1f, 0, .42f), g.quad(v3(a + o * .09f, Y0), v3(b + o * .09f, Y0), v3(b + o * .09f, Y1), v3(a + o * .09f, Y1));  // brown glass over all of it
    m.st = frame;
    const int k_ = std::max(1, (int)roundf(L / 1.75f));
    const float w = nr ? .15f : .25f, out = nr ? .30f : .25f;
    for (int j = 0; j < k_; j++) {  // the upright bars that run its whole height
      const vec2 c = a + (b - a) * ((float)j / k_), l = c - u * w, r = c + u * w;
      m.quad(v3(l + o * out, Y0), v3(r + o * out, Y0), v3(r + o * out, TOP - .4f), v3(l + o * out, TOP - .4f)), m.quad(v3(l, Y0), v3(l + o * out, Y0), v3(l + o * out, TOP - .4f), v3(l, TOP - .4f)), m.quad(v3(r + o * out, Y0), v3(r, Y0), v3(r, TOP - .4f), v3(r + o * out, TOP - .4f));
    }
    auto band = [&](float y0, float y1, float d) {
      const vec2 A = a + o * d, B = b + o * d;
      m.quad(v3(A, y0), v3(B, y0), v3(B, y1), v3(A, y1)), m.quad(v3(A, y1), v3(B, y1), v3(b, y1), v3(a, y1)), m.quad(v3(a, y0), v3(b, y0), v3(B, y0), v3(A, y0));
    };
    if (nr) {
      m.st = silver;
      for (int j = 1; j < 55; j++) band(Y0 + j * F + .16f, Y0 + j * F + .30f, .12f);
    }
    m.st = slot;
    for (int f : {13, 38}) band(Y0 + f * F, Y0 + (f + 1) * F, nr ? .24f : .2f);  // floors of machines behind louvres
    m.st = frame, band(Y1, TOP, nr ? .36f : .3f), band(Y0 - .4f, Y0 + .9f, nr ? .36f : .3f);
    m.st = stone(0x4a4640, 0, .30f);  // the floor with the view, lit until late
    const vec2 A = a + o * (nr ? .14f : .2f), B = b + o * (nr ? .14f : .2f);
    m.quad(v3(A, Y1 - F * 1.75f), v3(B, Y1 - F * 1.75f), v3(B, Y1 - F * 1.1f), v3(A, Y1 - F * 1.1f));
  }
  {  // where people work late or clean: runs of windows with their light on, dark by day
    Rng r(23);
    for (int f = 1; f < 52; f++) {
      if (f == 13 || f == 38 || !r.chance(.42f)) continue;
      const int from = r.i(n), run = 1 + r.i(5);
      m.st = S(r.chance(.5f) ? 0x3c3a36 : 0x34363a, M_MONUMENT, .86f, r.r(.35f, .8f), 0);
      for (int j = 0; j < run; j++) {
        const int i = (from + j) % n;
        if (inSlot(i)) continue;
        const vec2 a = p[i], b = p[(i + 1) % n], u = norm(b - a), o = vec2{-u.y, u.x} * (nr ? .05f : .15f);
        m.quad(v3(a + o, Y0 + f * F + F * .21f), v3(b + o, Y0 + f * F + F * .21f), v3(b + o, Y0 + f * F + F * .79f), v3(a + o, Y0 + f * F + F * .79f));
      }
    }
  }
  // ---- the roof
  std::vector<vec3> up, down;
  for (int i = 0; i < n; i++)
    if (i % half != 11 && i % half != 12) up.push_back(v3(p[i], TOP - 1.4f));
  for (size_t i = up.size(); i-- > 0;) down.push_back({up[i].x, Y0 - .4f, up[i].z});
  m.st = S(0x5c5954, M_ROOF, .9f), sheet(up);
  m.st = frame, sheet(down);
  for (int i = 0; i < n; i++) m.quad(v3(p[(i + 1) % n], TOP - 1.4f), v3(p[i], TOP - 1.4f), v3(p[i], TOP), v3(p[(i + 1) % n], TOP));  // the parapet from behind
  m.st = S(0x6a665e, M_METAL, .6f, 0, .3f);
  box({-17, TOP - 1.4f, -6.5f}, {-5, TOP + 1.9f, 6.5f}, 4), box({5, TOP - 1.4f, -5}, {15, TOP + 1.2f, 6}, 4), box({-1.6f, TOP - 1.4f, -3}, {1.8f, TOP + 2.8f, 2.5f}, 4);
  if (nr) {
    m.st = silver;
    for (vec2 q : {vec2{-14, 3}, vec2{-9, -4}, vec2{12, 1}, vec2{0, 0}}) m.cyl({q.x, TOP, q.y}, {q.x, TOP + 9 + q.x * .2f, q.y}, .12f, .05f, 5, false);
  }
  m.st = S(0xff3020, M_GLOW, .4f, .25f);
  for (float s : {-1.f, 1.f}) m.ball({s * 29.5f, TOP + .3f, 0}, {.4f, .4f, .4f}, 6, 4), m.ball({s * -11.f, TOP + 2.3f, 0}, {.35f, .4f, .35f}, 6, 4);
  // ---- the hall at its foot, set back behind steel pillars
  const std::vector<vec2> hall{{-27.5f, 10.5f}, {-16, 14.5f}, {16, 14.5f}, {27.5f, 10.5f}, {27.5f, -10.5f}, {16, -14.5f}, {-16, -14.5f}, {-27.5f, -10.5f}};
  m.st = stone(0x38342e, 0, .28f), prism(hall, -3, Y0, false);
  if (nr) {
    for (int i = 0; i < 8; i++) {
      const vec2 a = hall[i], b = hall[(i + 1) % 8], u = norm(b - a), o{-u.y, u.x};
      g.st = S(0x2c2620, M_PANE, .1f, 0, .25f), g.quad(v3(a + o * .05f, -3), v3(b + o * .05f, -3), v3(b + o * .05f, Y0 - .4f), v3(a + o * .05f, Y0 - .4f));
      const int c = std::max(1, (int)(len(b - a) / 2.6f));
      m.st = silver;
      for (int j = 0; j <= c; j++) {
        const vec2 q = a + (b - a) * ((float)j / c);
        const mat4 keep = m.X;
        m.X = m.X * mAt({q.x, 0, q.y}, atan2f(u.y, u.x)), box({-.06f, -3, 0}, {.06f, Y0 - .4f, .14f}, 16 | 4 | 8), m.X = keep;
      }
      for (float y : {2.7f, 5.6f}) {
        const vec2 A = a + o * .10f, B = b + o * .10f;
        m.quad(v3(A, y), v3(B, y), v3(B, y + .16f), v3(A, y + .16f)), m.quad(v3(A, y + .16f), v3(B, y + .16f), v3(b, y + .16f), v3(a, y + .16f)), m.quad(v3(a, y), v3(b, y), v3(B, y), v3(A, y));
      }
    }
    m.st = frame;  // porches over the doors in the middle of both long sides
    for (float s : {-1.f, 1.f}) box({-6, 3.1f, s > 0 ? 14.4f : -21.5f}, {6, 3.5f, s > 0 ? 21.5f : -14.4f}), solid({-6, 3.1f, s > 0 ? 14.4f : -21.5f}, {6, 3.5f, s > 0 ? 21.5f : -14.4f});
  }
  for (int i = 0; i < n; i++) {
    if (inSlot(i) || (i % half) % 2 || (i % half) == 10) continue;
    const vec2 q = p[i] * .985f;
    m.st = frame, box({q.x - .5f, -3, q.y - .5f}, {q.x + .5f, Y0 - .3f, q.y + .5f}, 4 | 8), solid({q.x - .5f, -3, q.y - .5f}, {q.x + .5f, Y0, q.y + .5f});
  }
  solid({-16, -3, -14.5f}, {16, Y0, 14.5f}), solid({-31, Y0, -18.5f}, {31, TOP, 18.5f});
  for (float s : {-1.f, 1.f}) solidPrism({{s * 16, 14.5f}, {s * 27.5f, 10.5f}, {s * 27.5f, -10.5f}, {s * 16, -14.5f}}, -3, Y0);
  // ---- the square: slabs with darker lines, planters of concrete, lamps
  const Finish slab = S(0x8c877e, M_SIDEWALK, .9f), dark_ = S(0x5c5854, M_SIDEWALK, .9f);
  floor(-38, -54, 52, 24, slab, .09f, nr ? 5 : 23);
  if (!nr) return;
  for (int i = 0; i < 9; i++) { const float x = -36 + i * 10; floor(x, -54, x + .5f, 24, dark_, .115f, 6); }
  for (int i = 0; i < 7; i++) { const float z = -48 + i * 11.5f; floor(-38, z, 52, z + .5f, dark_, .12f, 6); }
  for (vec2 q : {vec2{-22, -34}, vec2{-8, -34}, vec2{8, -34}, vec2{22, -34}, vec2{40, -26}, vec2{40, -8}, vec2{40, 8}}) {
    const float g = ground(q.x, q.y);
    m.st = stone(0xa39c90, 0, 0), lathe({q.x, g, q.y}, {{1.1f, -.5f}, {1.1f, .1f}, {1.6f, .62f}, {1.6f, .75f}, {1.4f, .76f}, {1.35f, .6f}}, 16);
    m.st = S(0x3a4a26, M_CLOTH, .95f), m.ball({q.x, g + .62f, q.y}, {1.35f, .65f, 1.35f}, 12, 6);
    solidRound({q.x, 0, q.y}, 1.5f, g - 1, g + .8f);
  }
  for (vec2 q : {vec2{-34, -26}, vec2{-34, 21}, vec2{36, 21}, vec2{36, -40}, vec2{0, -42}}) {
    const float g = ground(q.x, q.y);
    m.st = frame, m.cyl({q.x, g - .3f, q.y}, {q.x, g + 6.0f, q.y}, .09f, .06f, 8, false), box({q.x - .16f, g, q.y - .16f}, {q.x + .16f, g + .6f, q.y + .16f}, 4);
    m.st = S(0xffe2b0, M_GLOW, .4f, .25f), m.ball({q.x, g + 6.2f, q.y}, {.32f, .32f, .32f}, 10, 7);
    solidRound({q.x, 0, q.y}, .16f, g - 1, g + 6, SF_CONCRETE, true);
  }
  lamp({0, 7.5f, 19}, vec3{1, .80f, .52f} * 6, 22), lamp({0, 7.5f, -19}, vec3{1, .80f, .52f} * 6, 22);
  lamp({-34, 6.4f, -26}, vec3{1, .76f, .44f} * 5, 17), lamp({36, 6.2f, -38}, vec3{1, .76f, .44f} * 5, 17);
}
void montparnasse_centre() {
  const float X0 = 52, X1 = 183, Z0 = -52, Z1 = 27, YC = 3.3f, TOP = 15.2f;  // the canopy, the roof
  const std::vector<vec2> o{{X0, Z1}, {X1 - 14, Z1}, {X1, Z1 - 14}, {X1, Z0 + 10}, {X1 - 10, Z0}, {X0, Z0}};  // from left to right as seen from outside
  const Finish panel = stone(0xa29a8b, .95f, .006f), trim = stone(0x7c766c, 0, .004f), glass = S(0x2a2a2c, M_METAL, .14f, 0, .85f), metal = S(0x3a3632, M_METAL, .4f, 0, .5f);
  Rng r(11);
  const int n = (int)o.size();
  auto v3 = [](vec2 q, float y) { return vec3{q.x, y, q.y}; };
  m.st = panel, prism(o, YC, TOP, false);
  m.st = metal, prism(o, -6, YC, false);
  m.st = S(0x6a675f, M_ROOF, .95f);
  {
    std::vector<vec3> t;
    for (vec2 q : o) t.push_back(v3(q, TOP - .9f));
    sheet(t);
  }
  for (int i = 0; i < n; i++) {
    const vec2 a = o[i], b = o[(i + 1) % n], u = norm(b - a), w{-u.y, u.x};
    const float L = len(b - a);
    auto strip = [&](float s0, float s1, float y0, float y1, float d, bool lips) {  // a plate on the wall from s0 to s1 metres along it, d thick
      const vec2 A = a + u * s0 + w * d, B = a + u * s1 + w * d, A_ = a + u * s0, B_ = a + u * s1;
      m.quad(v3(A, y0), v3(B, y0), v3(B, y1), v3(A, y1));
      if (lips) m.quad(v3(A, y1), v3(B, y1), v3(B_, y1), v3(A_, y1)), m.quad(v3(A_, y0), v3(B_, y0), v3(B, y0), v3(A, y0)), m.quad(v3(A_, y0), v3(A, y0), v3(A, y1), v3(A_, y1)), m.quad(v3(B, y0), v3(B_, y0), v3(B_, y1), v3(B, y1));
    };
    m.st = trim, strip(-.4f, L + .4f, TOP - 1.3f, TOP, .35f, true), strip(-1, L + 1, YC, YC + .55f, 1.7f, true);
    m.quad(v3(b, TOP - .9f), v3(a, TOP - .9f), v3(a, TOP), v3(b, TOP));
    const int c = std::max(1, (int)roundf(L / 7.5f));
    for (int j = 0; j < c; j++) {
      const float s0 = L * j / c, s1 = L * (j + 1) / c;
      const bool blank = c > 6 && r.chance(.22f);
      for (int f = 0; f < 2; f++) {
        if (blank) continue;
        const float y = 5.6f + f * 4.3f;
        m.st = r.chance(.45f) ? S(0x3a3a3c, M_MONUMENT, .86f, .45f, 0) : glass, strip(s0 + .55f, s1 - .55f, y, y + 2.1f, nr ? .04f : .15f, false);
        if (nr) {
          m.st = metal, strip(s0 + .4f, s1 - .4f, y - .15f, y, .16f, true);
          for (int q = 1; q < 4; q++) { const float s = lerp(s0 + .55f, s1 - .55f, q / 4.f); strip(s - .05f, s + .05f, y, y + 2.1f, .10f, true); }
        }
      }
      m.st = r.chance(.7f) ? S(0x3c3934, M_MONUMENT, .86f, .8f, 0) : glass, strip(s0 + .5f, s1 - .5f, -5, YC - .6f, nr ? .06f : .15f, false);  // the shop windows
      if (nr) {
        g.st = S(0x2a2c2c, M_PANE, .1f, 0, .1f);
        const vec2 e0 = a + u * (s0 + .5f) + w * .10f, e1 = a + u * (s1 - .5f) + w * .10f;
        g.quad(v3(e0, -5), v3(e1, -5), v3(e1, YC - .6f), v3(e0, YC - .6f));
        m.st = trim, strip(s0 - .35f, s0 + .35f, -6, YC, .3f, true);
        m.st = metal, strip(lerp(s0, s1, .5f) - .05f, lerp(s0, s1, .5f) + .05f, -5, YC - .6f, .12f, true);
      }
    }
  }
  solid({X0, -7, Z0 + 10}, {X1, TOP, Z1 - 14}), solidPrism({{X0, Z1}, {X1 - 14, Z1}, {X1, Z1 - 14}, {X0, Z1 - 14}}, -7, TOP), solidPrism({{X0, Z0}, {X1 - 10, Z0}, {X1, Z0 + 10}, {X0, Z0 + 10}}, -7, TOP);
  // ---- machines and skylights on the roof
  m.st = S(0x7a766e, M_METAL, .6f, 0, .3f);
  box({62, TOP - 1, -14}, {74, TOP + 2.4f, -2}, 4), box({96, TOP - 1, -8}, {104, TOP + 2, 6}, 4), box({150, TOP - 1, 0}, {162, TOP + 2.6f, 12}, 4);
  m.st = S(0x5a6a70, M_METAL, .2f, 0, .7f), gable(78, -6, 92, 8, TOP - .4f, 2.4f, true, trim), gable(112, -6, 140, 6, TOP - .4f, 2.2f, true, trim);
  // ---- the office block over it, towards the Rue de l'Arrivee
  const float A = 126, B = 172, C = -50, D = -34, H = 50;
  const vec3 col = rgb(0x4a4038);
  const std::vector<vec2> q{{A, D}, {B, D}, {B, C}, {A, C}};
  m.st = metal;
  for (int i = 0; i < 4; i++) {
    const vec2 a = q[i], b = q[(i + 1) % 4], u = norm(b - a), w{-u.y, u.x};
    montparnasse_glass(a, b, TOP - 1, H - 1.4f, 10, 2.1f, col, i + 40);
    if (nr) g.st = S(0x3a2a1e, M_PANE, .1f, 0, .4f), g.quad(v3(a + w * .08f, TOP - 1), v3(b + w * .08f, TOP - 1), v3(b + w * .08f, H - 1.4f), v3(a + w * .08f, H - 1.4f));
    const int c = (int)roundf(len(b - a) / 2.1f), e = nr ? 1 : 2;
    m.st = metal;
    for (int j = 0; j <= c; j += e) {
      const vec2 l = a + (b - a) * ((float)j / c) - u * (nr ? .1f : .25f), r_ = l + u * (nr ? .2f : .5f);
      m.quad(v3(l + w * .22f, TOP - 1), v3(r_ + w * .22f, TOP - 1), v3(r_ + w * .22f, H - 1.4f), v3(l + w * .22f, H - 1.4f)), m.quad(v3(l, TOP - 1), v3(l + w * .22f, TOP - 1), v3(l + w * .22f, H - 1.4f), v3(l, H - 1.4f)), m.quad(v3(r_ + w * .22f, TOP - 1), v3(r_, TOP - 1), v3(r_, H - 1.4f), v3(r_ + w * .22f, H - 1.4f));
    }
  }
  m.st = metal, mould(q, {{0, H - 1.6f}, {.35f, H - 1.5f}, {.35f, H}, {0, H}}), prism(q, H - 1, H - .3f), box({140, H - .4f, -47}, {156, H + 2.6f, -38}, 4);
  if (nr) for (float x : {86.f, 142.f}) lamp({x, 2.6f + ground(x, 30), 30}, vec3{1, .82f, .56f} * 5, 18);
}
void montparnasse() { part ? montparnasse_centre() : montparnasse_tower(); }
