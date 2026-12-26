// Notre-Dame, as it stood in 2002 with the spire of Viollet-le-Duc. x = 0 is the axis of the nave; the west front lies at z = 62, the round apse ends at z = -63. Most of it is drawn in
// frames that look straight out of a wall: there x runs along the wall and z out of it, counted from the axis of the church. Part 0: the west front, the towers and the square; part 1: all the rest.
void notredame() {
  const float ZF = 62, ZB = 47.5f, HW = 20.9f, TX = 13.65f, TH = 7.25f;               // the west front, the back of the towers, half its width; middle and half width of a tower
  const float CZ = -6, CW = 7.3f, AZ = -42, RO = 21, RT = 13, RC = 7;                  // the crossing, half the width of the transept; middle of the apse; chapels, galleries, clerestory from the axis
  const float Y1 = 16.2f, Y2 = 21.0f, Y3 = 34.4f, Y4 = 44.4f, Y5 = 66.6f, RIDGE = 44;  // floors of the west front; the ridge of the roofs
  const Finish west = stone(0xd2c8b3, .42f, .024f), westTrim = carved(0xded6c5, .027f), statue = carved(0xc2b7a2, .026f), deep = carved(0xa2977f, .020f);
  const Finish wall = stone(0xbdb29d, .40f, .014f), trim = carved(0xcac0ab, .015f), shade = stone(0xa89d87, .42f, .012f);
  const Finish belfry = dark(nr ? 0x17191c : 0x2a2c2f);
  const Finish roof = zinc(0x737b82), flat_ = lead(0x7c8389), glass = S(nr ? 0x272a30 : 0x3a3b3c, M_METAL, .34f, 0, .55f), needle = S(0x757c80, M_METAL, .62f, .012f, .15f), door = wood(0x5b3a28), green = copper(0x6b9c86);
  const float w0 = ground(0, ZF + 2), low = std::min(ground(0, -62), ground(24, -40)) - 1.6f;
  const int A = nr ? 8 : 4, a_ = nr ? 6 : 2;  // parts of a great arch, of a small one

  // ---- pointed openings: all of these look along +z ----
  auto cut = [&](float x0, float x1, float y0, float y1, float z, float c, float w, float sill, float sp, int n) {  // a wall with one hole
    const float l = c - w * .5f, r = c + w * .5f;
    if (l > x0 + .01f) m.quad({x0, y0, z}, {l, y0, z}, {l, y1, z}, {x0, y1, z});
    if (r < x1 - .01f) m.quad({r, y0, z}, {x1, y0, z}, {x1, y1, z}, {r, y1, z});
    if (sill > y0 + .01f) m.quad({l, y0, z}, {r, y0, z}, {r, sill, z}, {l, sill, z});
    for (int j = 0; j < n; j++) { const vec2 u = arch((float)j / n, w, true), v = arch((j + 1.f) / n, w, true); m.quad({c + u.x, sp + u.y, z}, {c + v.x, sp + v.y, z}, {c + v.x, y1, z}, {c + u.x, y1, z}); }
  };
  auto jamb = [&](float c, float w, float sill, float sp, float z0, float z1, int n) {  // the inside of it, from z1 back to z0
    const float l = c - w * .5f, r = c + w * .5f;
    m.quad({l, sill, z1}, {l, sill, z0}, {l, sp, z0}, {l, sp, z1}), m.quad({r, sill, z0}, {r, sill, z1}, {r, sp, z1}, {r, sp, z0}), m.quad({l, sill, z1}, {r, sill, z1}, {r, sill, z0}, {l, sill, z0});
    for (int j = 0; j < n; j++) { const vec2 u = arch((float)j / n, w, true), v = arch((j + 1.f) / n, w, true); m.quad({c + u.x, sp + u.y, z0}, {c + v.x, sp + v.y, z0}, {c + v.x, sp + v.y, z1}, {c + u.x, sp + u.y, z1}); }
  };
  auto fill = [&](float c, float w, float sill, float sp, float z, int n) {  // what closes it
    std::vector<vec3> p{{c - w * .5f, sill, z}, {c + w * .5f, sill, z}};
    for (int j = n; j >= 0; j--) { const vec2 u = arch((float)j / n, w, true); p.push_back({c + u.x, sp + u.y, z}); }
    sheet(p);
  };
  auto step = [&](float c, float wa, float wb, float y0, float sp, float z, int n) {  // the face of an order: between an arch wa wide and a narrower one
    for (float e : {-1.f, 1.f}) { const float a = c + e * (e < 0 ? wa : wb) * .5f, b = c + e * (e < 0 ? wb : wa) * .5f; m.quad({a, y0, z}, {b, y0, z}, {b, sp, z}, {a, sp, z}); }
    for (int j = 0; j < n; j++) { const vec2 u = arch((float)j / n, wa, true), v = arch((j + 1.f) / n, wa, true), U = arch((float)j / n, wb, true), V = arch((j + 1.f) / n, wb, true); m.quad({c + U.x, sp + U.y, z}, {c + V.x, sp + V.y, z}, {c + v.x, sp + v.y, z}, {c + u.x, sp + u.y, z}); }
  };
  auto rib = [&](const std::vector<vec2> &p, float w, float z, float d, bool ring = false) {  // a flat band w wide along a line in the wall, its face at z, d thick (0: only its face)
    const int n = (int)p.size(), N = ring ? n : n - 1;
    auto off = [&](int i) {
      const vec2 a = ring || i > 0 ? norm(p[i % n] - p[(i + n - 1) % n]) : norm(p[1] - p[0]), b = ring || i + 1 < n ? norm(p[(i + 1) % n] - p[i % n]) : a, na{-a.y, a.x}, nb{-b.y, b.x}, q = na + nb;
      return q * (w * .5f / std::max(.4f, dot(q, na)));
    };
    for (int i = 0; i < N; i++) {
      const vec2 a = p[i], b = p[(i + 1) % n], oa = off(i), ob = off(ring ? (i + 1) % n : i + 1), A_ = a - oa, B_ = b - ob, C_ = b + ob, D_ = a + oa;
      m.quad({A_.x, A_.y, z}, {B_.x, B_.y, z}, {C_.x, C_.y, z}, {D_.x, D_.y, z});
      if (d > 0) m.quad({D_.x, D_.y, z}, {C_.x, C_.y, z}, {C_.x, C_.y, z - d}, {D_.x, D_.y, z - d}), m.quad({A_.x, A_.y, z - d}, {B_.x, B_.y, z - d}, {B_.x, B_.y, z}, {A_.x, A_.y, z});
    }
  };
  auto bow = [&](float c, float w, float sill, float sp, int n) {  // the line round an opening, from its left foot over the top to its right one
    std::vector<vec2> p;
    if (sill < sp - .05f) p.push_back({c - w * .5f, sill});
    for (int j = 0; j <= n; j++) p.push_back(vec2{c, sp} + arch((float)j / n, w, true));
    if (sill < sp - .05f) p.push_back({c + w * .5f, sill});
    return p;
  };
  auto round_ = [&](vec2 c, float r, int n, float a0 = 0) {
    std::vector<vec2> p;
    for (int i = 0; i < n; i++) p.push_back(c + vec2{cosf(a0 + TAU * i / n), sinf(a0 + TAU * i / n)} * r);
    return p;
  };
  auto disc = [&](vec2 c, float r, float z, int n, float a0 = 0) {
    std::vector<vec3> p;
    for (vec2 q : round_(c, r, n, a0)) p.push_back({q.x, q.y, z});
    sheet(p);
  };
  // ---- small ornaments ----
  auto bud = [&](vec3 p, float r) {  // a crocket, a knob of leaves
    const vec3 e[5] = {{r, 0, r * .6f}, {-r, 0, r * .6f}, {0, 0, -r * 1.1f}, {0, r * 1.2f, 0}, {0, -r, 0}};
    for (int i = 0; i < 3; i++) { const vec3 a = p + e[i], b = p + e[(i + 1) % 3]; sheet({a, p + e[3], b}), sheet({b, p + e[4], a}); }
  };
  auto spike = [&](vec3 p, float w, float h) {  // a pyramid w wide, h high
    const float r = w * .5f;
    const vec3 c[4] = {{-r, 0, r}, {r, 0, r}, {r, 0, -r}, {-r, 0, -r}};
    for (int i = 0; i < 4; i++) sheet({p + c[i], p + c[(i + 1) % 4], p + vec3{0, h, 0}});
  };
  auto pinnacle = [&](vec3 p, float w, float h) {  // a little tower with a pointed roof
    box({p.x - w * .5f, p.y, p.z - w * .5f}, {p.x + w * .5f, p.y + h * .42f, p.z + w * .5f}, 4 | 8);
    spike({p.x, p.y + h * .42f, p.z}, w * 1.35f, h * .58f);
    if (!nr) return;
    m.quad({p.x - w * .675f, p.y + h * .42f, p.z - w * .675f}, {p.x + w * .675f, p.y + h * .42f, p.z - w * .675f}, {p.x + w * .675f, p.y + h * .42f, p.z + w * .675f}, {p.x - w * .675f, p.y + h * .42f, p.z + w * .675f});
    if (w > .7f) bud({p.x, p.y + h * .97f, p.z}, w * .24f);
  };
  auto saint = [&](vec3 p, float h, float turn, int n) {  // a standing figure in a long robe
    const mat4 keep = m.X;
    m.X = m.X * mAt(p, -turn) * mStretch({h, h, h});
    if (!nr) m.cyl({0, 0, 0}, {0, 1, 0}, .17f, .07f, 4, false);
    else lathe({0, 0, 0}, {{.16f, 0}, {.12f, .45f}, {.14f, .72f}, {.045f, .835f}}, n), lathe({0, 0, .01f}, {{.045f, .83f}, {.072f, .91f}, {.004f, 1}}, n);
    if (nr && n > 5) m.cyl({.13f, .72f, 0}, {.02f, .52f, .15f}, .04f, .03f, 4, false), m.cyl({-.13f, .72f, 0}, {-.10f, .48f, .12f}, .04f, .03f, 4, false);
    m.X = keep;
  };
  auto angel = [&](vec3 p, float h, float turn) {
    saint(p, h, turn, 6);
    const mat4 keep = m.X;
    m.X = m.X * mAt(p, -turn) * mStretch({h, h, h});
    for (float x : {-1.f, 1.f}) { const vec3 a{x * .04f, .80f, -.08f}, b{x * .30f, 1.02f, -.20f}, c{x * .34f, .62f, -.22f}, d{x * .12f, .30f, -.12f}; m.quad(a, b, c, d), m.quad(d, c, b, a); }
    m.X = keep;
  };
  auto throned = [&](vec3 p, float h) {
    box({p.x - h * .24f, p.y, p.z - .1f}, {p.x + h * .24f, p.y + h * .34f, p.z + h * .16f}, 4 | 16), box({p.x - h * .15f, p.y, p.z}, {p.x + h * .15f, p.y + h * .42f, p.z + h * .26f}, 4 | 16);
    const mat4 keep = m.X;
    m.X = m.X * mAt(p) * mStretch({h, h, h});
    lathe({0, .30f, .02f}, {{.15f, 0}, {.16f, .30f}, {.13f, .44f}, {.05f, .50f}}, 6), lathe({0, .30f, .03f}, {{.05f, .49f}, {.08f, .57f}, {.05f, .66f}, {.004f, .70f}}, 6);
    m.X = keep;
  };
  auto beast = [&](vec3 p, float turn) {  // one of the chimeras that crouch on the balustrades
    const mat4 keep = m.X;
    m.X = m.X * mAt(p, -turn);
    m.cyl({0, 0, -.25f}, {0, 1.0f, .10f}, .42f, .22f, 6, false), m.cyl({0, .9f, .0f}, {0, 1.25f, .55f}, .26f, .06f, 5, false);
    for (float x : {-1.f, 1.f}) sheet({{x * .15f, .5f, -.2f}, {x * .55f, 1.5f, -.45f}, {x * .2f, 1.1f, -.1f}}), sheet({{x * .2f, 1.1f, -.1f}, {x * .55f, 1.5f, -.45f}, {x * .15f, .5f, -.2f}}), m.cyl({x * .2f, .5f, .15f}, {x * .2f, 0, .35f}, .10f, .08f, 4, false);
    m.X = keep;
  };
  auto parapet = [&](float x0, float x1, float y, float h, float z, float every = .72f) {  // an openwork balustrade on the edge of a roof
    if (!nr) { box({x0, y, z - .3f}, {x1, y + h * .9f, z}, 1 | 2 | 4 | 8 | 16); return; }
    box({x0, y, z - .22f}, {x1, y + .2f, z}, 1 | 2 | 4 | 8 | 16), box({x0, y + h - .24f, z - .28f}, {x1, y + h, z + .06f}, 1 | 2 | 8 | 16);
    const int n = std::max(1, (int)roundf((x1 - x0) / every));
    for (int i = 0; i < n; i++) { const float x = x0 + (x1 - x0) * (i + .5f) / n; m.quad({x - .16f, y + .2f, z - .06f}, {x + .16f, y + .2f, z - .06f}, {x + .16f, y + h - .24f, z - .06f}, {x - .16f, y + h - .24f, z - .06f}); }
  };
  auto crest = [&](float c, float w, float y, float rise, float z, float bar, int buds) {  // a steep openwork gable over an arch, with crockets
    const Finish keep = m.st;
    sheet({{c - w * .5f, y, z}, {c + w * .5f, y, z}, {c, y + rise, z}});
    m.st = keep.param > 0 && nr ? trim : keep;
    rib({{c - w * .5f, y}, {c, y + rise}, {c + w * .5f, y}}, bar, z + (nr ? .22f : .2f), nr ? .22f : 0);
    if (nr) {
      for (int i = 0; i < buds; i++) for (float e : {-1.f, 1.f}) { const float t = (i + .6f) / buds; bud({c + e * (w * .5f * (1 - t) + bar * .55f), y + rise * t, z + .1f}, .17f); }
      box({c - .1f, y + rise, z}, {c + .1f, y + rise + .8f, z + .2f}, 4), bud({c, y + rise + 1.0f, z + .1f}, .28f);
    }
    m.st = keep;
  };
  // A wall with one pointed window: near, it lies `deep` in the wall and has bars of stone; far, it is a dark shape on it.
  auto window = [&](float x0, float x1, float y0, float y1, float z, float c, float w, float sill, float sp, float deep, int lights, bool hood = true) {
    const Finish keep = m.st;
    if (!nr) {
      m.quad({x0, y0, z}, {x1, y0, z}, {x1, y1, z}, {x0, y1, z});
      m.st = glass, fill(c, w, sill, sp, z + .16f, 2), m.st = keep;
      return;
    }
    const int q_ = w < 2.5f ? 4 : 6;
    cut(x0, x1, y0, y1, z, c, w, sill, sp, q_), jamb(c, w, sill, sp, z - deep, z, q_);
    m.st = glass, fill(c, w, sill, sp, z - deep, q_);
    m.st = trim;
    const float f = z - deep + .16f, q = w / lights;
    if (lights > 1) {
      for (int i = 1; i < lights; i++) { const float x = c - w * .5f + q * i; box({x - .08f, sill, f - .16f}, {x + .08f, sp + (lights == 2 ? 0 : .3f), f}, 4 | 8 | 16); }
      for (int i = 0; i < lights; i++) rib(bow(c - w * .5f + q * (i + .5f), q, sp, sp, w < 2.5f ? 2 : 4), .15f, f, 0);
      if (w > 2.5f) rib(round_({c, sp + w * .50f}, w * .19f, 6, PI / 6), .15f, f, 0, true);
    }
    if (hood) rib(bow(c, w + .5f, sp - .5f, sp, 6), .26f, z + .06f, 0);
    m.st = keep;
  };
  // A rose window of radius R in a wall whose face is at z: rings of petals round an eye.
  auto rose = [&](vec2 c, float R, float z, int petals) {
    const Finish keep = m.st;
    const int n = nr ? 32 : 12;
    if (!nr) {
      m.st = glass, disc(c, R, z + .16f, n);
      m.st = keep, rib(round_(c, R, n), .8f, z + .32f, 0, true), rib(round_(c, R * .55f, 8), .5f, z + .3f, 0, true);
      for (int i = 0; i < 10; i++) { const vec2 d{cosf(TAU * i / 10), sinf(TAU * i / 10)}; rib({c + d * (R * .12f), c + d * (R * .94f)}, .5f, z + .3f, 0); }
      return;
    }
    m.st = glass, disc(c, R, z - .8f, n);
    m.st = westTrim;
    const auto p = round_(c, R, n);
    for (int i = 0; i < n; i++) { const vec2 a = p[i], b = p[(i + 1) % n]; m.quad({a.x, a.y, z - .8f}, {a.x, a.y, z}, {b.x, b.y, z}, {b.x, b.y, z - .8f}); }
    rib(round_(c, R + .22f, n), .5f, z + .25f, .25f, true), rib(round_(c, R - .24f, n), .4f, z - .35f, 0, true);
    const float f = z - .5f;
    auto petal = [&](int k, float r0, float r1, float bar) {  // k petals between two radii, each with a pointed head
      for (int i = 0; i < k; i++) {
        auto P = [&](float t, float r) { return c + vec2{cosf(TAU * (i + t) / k), sinf(TAU * (i + t) / k)} * r; };
        const float h = std::min((r1 - r0) * .5f, PI * r1 / k * 1.1f);
        rib({P(0, r0), P(0, r1 - h)}, bar, f, 0), rib({P(0, r1 - h), P(.18f, r1 - h * .42f), P(.5f, r1), P(.82f, r1 - h * .42f), P(1, r1 - h)}, bar, f, 0);
      }
    };
    rib(round_(c, R * .13f, 12), .18f, f, 0, true), petal(petals, R * .15f, R * .54f, .15f), rib(round_(c, R * .565f, 24), .19f, f + .03f, 0, true), petal(petals * 2, R * .58f, R * .93f, .13f);
    m.st = keep;
  };
  auto holed = [&](vec2 c, float R, float S_, float z) {  // a square of wall with a round hole
    const int n = nr ? 32 : 16;
    if (!nr) { m.quad({c.x - S_, c.y - S_, z}, {c.x + S_, c.y - S_, z}, {c.x + S_, c.y + S_, z}, {c.x - S_, c.y + S_, z}); return; }
    auto P = [&](int i, bool out) { const float a = TAU * i / n, x = cosf(a), y = sinf(a), r = out ? S_ / std::max(fabsf(x), fabsf(y)) : R; return vec3{c.x + x * r, c.y + y * r, z}; };
    for (int i = 0; i < n; i++) m.quad(P(i, false), P(i, true), P(i + 1, true), P(i + 1, false));
  };
  // Two lancets and a round window under one great blind arch, as on every side of the towers.
  auto twin = [&](float x0, float x1, float y0, float y1, float z, float c, float w, float sill, float sp, Finish st, Finish edge) {
    const float top = sp + w * .866f + .1f, d = .8f;
    m.st = st, cut(x0, x1, y0, y1, z, c, w, sill, sp, A), jamb(c, w, sill, sp, z - d, z, A);
    for (float e : {-1.f, 1.f}) {
      const float x = c + e * w * .235f, W = w * .34f;
      m.st = st;
      if (nr) cut(e < 0 ? c - w * .5f : c, e < 0 ? c : c + w * .5f, sill, top, z - d, x, W, sill + .5f, sp + .1f, a_), jamb(x, W, sill + .5f, sp + .1f, z - d - .5f, z - d, a_);
      else if (e < 0) m.quad({c - w * .5f, sill, z - d}, {c + w * .5f, sill, z - d}, {c + w * .5f, top, z - d}, {c - w * .5f, top, z - d});
      m.st = glass, fill(x, W, sill + .5f, sp + .1f, nr ? z - d - .5f : z - d + .16f, a_);
      m.st = edge;
      if (nr) rib(bow(x, W + .3f, sill + .5f, sp + .1f, 6), .24f, z - d + .06f, 0), m.cyl({c + e * (w * .5f - .16f), sill, z - .2f}, {c + e * (w * .5f - .16f), sp, z - .2f}, .13f, .13f, 6, false);
    }
    const vec2 o{c, sp + w * .47f};
    m.st = nr ? shade : deep, disc(o, w * .12f, z - d + (nr ? .05f : .16f), 8);
    if (!nr) return;
    m.st = edge, rib(round_(o, w * .135f, 10), .30f, z - d + .12f, .1f, true), rib(bow(c, w + .45f, sp - .4f, sp, A), .34f, z + .20f, .2f);
    m.cyl({c, sill, z - d + .14f}, {c, sp + .4f, z - d + .14f}, .13f, .13f, 6, false);
  };
  // An open arcade on thin shafts, with what lies over its arches.
  auto shafts = [&](float x0, float x1, float y, float sp, float top, float z, int n, float r, bool back, float deep = .5f) {
    const float P = (x1 - x0) / n, w = P - r * 2.2f;
    if (!nr) {
      m.quad({x0, sp + .5f, z}, {x1, sp + .5f, z}, {x1, top, z}, {x0, top, z}), m.quad({x0, sp + .5f, z - deep}, {x1, sp + .5f, z - deep}, {x1, sp + .5f, z}, {x0, sp + .5f, z});
      if (back) m.quad({x1, sp + .5f, z - deep}, {x0, sp + .5f, z - deep}, {x0, top, z - deep}, {x1, top, z - deep});
      for (int i = 0; i <= n; i++) { const float x = x0 + P * i; box({x - .25f, y, z - .5f}, {x + .25f, sp + .5f, z}, back ? 1 | 2 | 4 | 8 : 1 | 2 | 4 | 8 | 16); }
      return;
    }
    for (int i = 0; i < n; i++) {
      const float c = x0 + P * (i + .5f);
      cut(c - P * .5f, c + P * .5f, sp, top, z, c, w, sp, sp, 4);
      for (int j = 0; j < 4; j++) {
        const vec2 u = arch(j / 4.f, w, true), v = arch((j + 1) / 4.f, w, true);
        m.quad({c + u.x, sp + u.y, z - deep}, {c + v.x, sp + v.y, z - deep}, {c + v.x, sp + v.y, z}, {c + u.x, sp + u.y, z});
        if (back) m.quad({c + v.x, sp + v.y, z - deep}, {c + u.x, sp + u.y, z - deep}, {c + u.x, top, z - deep}, {c + v.x, top, z - deep});
      }
      if (back) m.quad({c - w * .5f, sp, z - deep}, {c - P * .5f, sp, z - deep}, {c - P * .5f, top, z - deep}, {c - w * .5f, top, z - deep}), m.quad({c + P * .5f, sp, z - deep}, {c + w * .5f, sp, z - deep}, {c + w * .5f, top, z - deep}, {c + P * .5f, top, z - deep});
    }
    for (int i = 0; i <= n; i++) {
      const float x = x0 + P * i, b = r * 1.7f;
      m.cyl({x, y, z - deep * .5f}, {x, sp - r * 1.6f, z - deep * .5f}, r, r, 6, false), box({x - b, sp - r * 1.6f, z - deep}, {x + b, sp, z}, 8);
    }
  };

  // ==== the west front ====
  if (!part) {
  auto line = [&](float bay, float pier) {  // its plan from left to right: walls and buttresses stand out from ZF by so much
    std::vector<vec2> p{{-21.75f, ZF - .6f}};
    for (float c : {-20.4f, -7.7f, 7.7f, 20.4f}) {
      const float a = c < -20 ? c - 1.35f : c - 1.3f, b = c > 20 ? c + 1.35f : c + 1.3f;
      if (c > -20) p.push_back({a, ZF + bay});
      p.push_back({a, ZF + pier}), p.push_back({b, ZF + pier});
      if (c < 20) p.push_back({b, ZF + bay});
    }
    p.push_back({21.75f, ZF - .6f});
    return p;
  };
  auto band = [&](float bay, float pier, float y, float h, float out) {
    m.st = westTrim;
    if (nr) mould(line(bay, pier), {{0, y - h}, {out * .3f, y - h * .8f}, {out * .45f, y - h * .45f}, {out, y - h * .25f}, {out, y}, {0, y + .04f}}, false);
    else mould(line(bay, pier), {{0, y - h}, {out, y - h * .3f}, {out, y}}, false);
  };
  const float B[3][2] = {{-19.05f, -9.0f}, {-6.4f, 6.4f}, {9.0f, 19.05f}};  // the bays between the buttresses
  for (int i = 0; i < 3; i++) {
    const bool mid = i == 1;
    const float c = (B[i][0] + B[i][1]) * .5f, W0 = mid ? 10.6f : 8.4f, W1 = mid ? 5.9f : 4.9f, sp = mid ? 6.6f : 5.9f, y0 = w0 - 1.6f, zd = ZF - 3.2f, door_ = w0 + (mid ? 5.7f : 4.9f);
    const int K = nr ? (mid ? 5 : 4) : 1;
    m.st = west, cut(B[i][0], B[i][1], y0, Y1, ZF, c, W0, y0, sp, A);
    auto wide = [&](int k) { return lerp(W0, W1, (float)k / K); };
    auto dep = [&](int k) { return ZF - 3.0f * k / K; };
    for (int k = 0; k < K; k++) {  // the orders of the arch, each a step further in
      m.st = k & 1 ? westTrim : west;
      jamb(c, wide(k), y0, sp, dep(k + 1), dep(k), A), step(c, wide(k), wide(k + 1), y0, sp, dep(k + 1), A);
      if (!nr) continue;
      m.st = statue;
      for (int j = 0; j < 10 && k; j++) { const vec2 u = arch((j + .5f) / 10, wide(k) - .42f, true); bud({c + u.x, sp + u.y, dep(k + 1) + .16f}, .24f); }  // angels and prophets in the arch
      for (float e : {-1.f, 1.f}) {
        const float x = c + e * (wide(k) * .5f - .36f), z = dep(k + 1) + .34f;
        m.st = westTrim, box({x - .30f, y0, z - .3f}, {x + .30f, w0 + 2.3f, z + .30f}, 4 | 16), box({x - .34f, w0 + 5.35f, z - .3f}, {x + .34f, w0 + 5.8f, z + .34f}, 16);
        m.st = statue, saint({x, w0 + 2.3f, z}, 2.95f, e * -.9f, 5);
      }
    }
    if (nr) m.st = shade, jamb(c, W1, y0, sp, zd, ZF - 3.0f, A);
    m.st = deep, fill(c, W1, door_, sp, zd, A);
    m.st = door, m.quad({c - W1 * .5f, y0, zd}, {c + W1 * .5f, y0, zd}, {c + W1 * .5f, door_, zd}, {c - W1 * .5f, door_, zd});
    m.st = westTrim;
    if (nr) {
      box({c - .38f, y0, zd}, {c + .38f, door_, zd + .5f}, 4 | 16), box({c - W1 * .5f, door_ - .1f, zd}, {c + W1 * .5f, door_ + .35f, zd + .35f}, 16);
      m.st = statue, saint({c, w0 + 1.7f, zd + .72f}, 2.6f, 0, 6);
      m.st = westTrim, box({c - .36f, y0, zd + .5f}, {c + .36f, w0 + 1.7f, zd + 1.0f}, 4 | 16);
      for (float e : {-1.f, 1.f}) {  // the leaves of the doors with their iron hinges
        const float a = e < 0 ? c - W1 * .5f + .1f : c + .4f, b = e < 0 ? c - .4f : c + W1 * .5f - .1f;
        m.st = wood(0x6a4430), box({(a + b) * .5f - .05f, w0, zd}, {(a + b) * .5f + .05f, door_ - .1f, zd + .12f}, 4 | 16);
        m.st = iron();
        for (float y : {.9f, 2.4f, 3.9f}) for (float o : {-1.f, 1.f}) { const float M = (a + b) * .5f, q = (b - a) * .25f; rib({{M + o * q * 1.9f, w0 + y}, {M + o * q * .3f, w0 + y}}, .11f, zd + .06f, 0), rib({{M + o * q * .9f, w0 + y - .55f}, {M + o * q * .5f, w0 + y}, {M + o * q * .9f, w0 + y + .55f}}, .08f, zd + .07f, 0); }
      }
      m.st = statue;  // the field over the doors: rows of small figures, a great one on a throne at the top
      const float r1 = door_ + .4f, H1 = 1.05f, half = W1 * .5f;
      const int n1 = mid ? 9 : 7;
      for (int j = 0; j < n1; j++) saint({c + ((j + .5f) / n1 * 2 - 1) * (half - .25f), r1, zd + .12f}, H1 + .1f * (j & 1), 0, 4);
      m.st = westTrim, box({c - half + .08f, r1 + H1 + .16f, zd}, {c + half - .08f, r1 + H1 + .3f, zd + .28f}, 16);
      m.st = statue;
      const float r2 = r1 + H1 + .3f;
      throned({c, r2, zd + .1f}, mid ? 2.5f : 2.0f);
      for (float e : {-1.f, 1.f}) saint({c + e * (mid ? 1.15f : .95f), r2, zd + .12f}, mid ? 1.7f : 1.4f, 0, 4), saint({c + e * (mid ? 1.85f : 1.5f), r2, zd + .12f}, mid ? 1.1f : .9f, 0, 4);
    } else m.quad({c - .4f, y0, ZF - 2.9f}, {c + .4f, y0, ZF - 2.9f}, {c + .4f, door_, ZF - 2.9f}, {c - .4f, door_, ZF - 2.9f}), box({c - W1 * .5f, door_ - .1f, zd}, {c + W1 * .5f, door_ + .5f, zd + .4f}, 1 | 2 | 16);
    if (nr) m.st = westTrim, rib(bow(c, W0 + .6f, sp - .3f, sp, A), .42f, ZF + .24f, .24f);
    m.st = westTrim;
    if (i == 0) rib({{B[0][0] + .2f, sp + 1.6f}, {c, Y1 - 1.1f}, {B[0][1] - .2f, sp + 1.6f}}, nr ? .5f : .6f, ZF + .34f, .34f);  // the portal of the Virgin has a gable over it
    // the wall between this one and the next floor
    m.st = west;
    m.quad({B[i][0], Y1, ZF}, {B[i][1], Y1, ZF}, {B[i][1], Y2, ZF}, {B[i][0], Y2, ZF});
    if (nr) {
      for (float e : {-1.f, 1.f}) solidPrism({{c + e * W0 * .5f, ZF}, {c + e * W0 * .5f, zd}, {c + e * W1 * .5f, zd}}, -2, 12);
      solid({B[i][0] - .1f, -2, zd}, {c - W0 * .5f, 14, ZF}), solid({c + W0 * .5f, -2, zd}, {B[i][1] + .1f, 14, ZF});
    }
    // the floor with the great rose
    if (!mid) twin(B[i][0], B[i][1], Y2, Y3, ZF, c, 8.2f, Y2 + 1.3f, 26.0f, west, westTrim);
    else {
      const vec2 o{0, 27.75f};
      m.st = west, holed(o, 4.85f, 6.4f, ZF), m.quad({-6.4f, Y2, ZF}, {6.4f, Y2, ZF}, {6.4f, o.y - 6.4f, ZF}, {-6.4f, o.y - 6.4f, ZF}), m.quad({-6.4f, o.y + 6.4f, ZF}, {6.4f, o.y + 6.4f, ZF}, {6.4f, Y3, ZF}, {-6.4f, Y3, ZF});
      m.st = westTrim, rose(o, 4.85f, ZF, 12);
      if (nr) for (float e : {-1.f, 1.f}) m.cyl({e * 5.95f, Y2, ZF + .2f}, {e * 5.95f, o.y + 1, ZF + .2f}, .2f, .2f, 6, false), rib(round_({e * 4.95f, o.y + 5.0f}, .75f, 10), .2f, ZF + .15f, .15f, true), rib(round_({e * 4.95f, o.y - 5.0f}, .75f, 10), .2f, ZF + .15f, .15f, true);
    }
  }
  for (float c : {-20.4f, -7.7f, 7.7f, 20.4f}) {  // the four buttresses
    const float h = fabsf(c) > 20 ? 1.35f : 1.3f;
    m.st = west;
    box({c - h, w0 - 1.6f, ZF - .6f}, {c + h, Y1, ZF + 1.55f}, 4 | 8 | 16), box({c - h, Y1, ZF - .6f}, {c + h, Y2, ZF + 1.0f}, 4 | 8 | 16), box({c - h, Y2, ZF - .6f}, {c + h, Y3, ZF + 1.1f}, 4 | 8 | 16);
    solid({c - h, -2, ZF - 3.2f}, {c + h, Y3, ZF + 1.55f});
    if (!nr) { m.st = shade, box({c - .7f, 6.8f, ZF + 1.55f}, {c + .7f, 11.4f, ZF + 1.75f}, 16); continue; }
    m.st = westTrim, box({c - h - .12f, w0 - 1.6f, ZF - .1f}, {c + h + .12f, w0 + 1.1f, ZF + 1.72f}, 4 | 16), box({c - h - .06f, w0 + 5.9f, ZF}, {c + h + .06f, w0 + 6.3f, ZF + 1.75f}, 16);  // a statue under a canopy on each
    m.st = shade, fill(c, 1.7f, w0 + 6.3f, 10.2f, ZF + 1.60f, 6);
    m.st = statue, saint({c, w0 + 6.3f, ZF + 1.95f}, 3.4f, 0, 7);
    m.st = westTrim, rib(bow(c, 1.9f, w0 + 6.3f, 10.2f, 6), .24f, ZF + 1.95f, .4f), crest(c, 2.5f, 10.9f, 2.9f, ZF + 1.72f, .24f, 3);
    m.st = westTrim;
    rib(bow(c, 1.7f, Y2 + 1.2f, 30.4f, 6), .24f, ZF + 1.15f, 0), rib({{c, Y2 + 1.2f}, {c, 31.0f}}, .2f, ZF + 1.15f, 0);  // blind panels higher up
  }
  // the gallery of the kings: 28 of them behind an arcade
  band(0, 1.55f, Y1 + .5f, .95f, .75f);
  {
    const float k0 = Y1 + .5f;
    int no = 0;
    auto row = [&](float x0, float x1, float z, int n) {
      m.st = nr ? deep : shade;
      m.quad({x0, k0, z + (nr ? .04f : .16f)}, {x1, k0, z + (nr ? .04f : .16f)}, {x1, Y2, z + (nr ? .04f : .16f)}, {x0, Y2, z + (nr ? .04f : .16f)});
      for (int i = 0; i < n; i++, no++) {
        const float x = x0 + (x1 - x0) * (i + .5f) / n;
        m.st = statue;
        if (nr) saint({x, k0, z + .34f}, 3.15f + .12f * (no * 7 % 3), (no * 5 % 7 - 3) * .08f, 5);
        else m.st = westTrim, m.quad({x - .38f, k0, z + .4f}, {x + .38f, k0, z + .4f}, {x + .30f, k0 + 3.2f, z + .4f}, {x - .30f, k0 + 3.2f, z + .4f});
      }
      m.st = westTrim;
      if (nr) shafts(x0, x1, k0, k0 + 2.95f, Y2 - .1f, z + .78f, n, .085f, false, .22f), m.quad({x0, Y2 - .1f, z}, {x1, Y2 - .1f, z}, {x1, Y2 - .1f, z + .78f}, {x0, Y2 - .1f, z + .78f});
      else box({x0, Y2 - .9f, z}, {x1, Y2, z + .7f}, 1 | 2 | 8 | 16);
      for (int e = 0; e < 2 && nr; e++) box({(e ? x1 : x0) - .02f, k0 + 2.9f, z}, {(e ? x1 : x0) + .02f, Y2 - .1f, z + .78f}, 4 | 8 | 16 | 32);
    };
    row(-21.75f, -19.05f, ZF + 1.0f, 2), row(-19.05f, -9, ZF, 6), row(-9, -6.4f, ZF + 1.0f, 2), row(-6.4f, 6.4f, ZF, 8), row(6.4f, 9, ZF + 1.0f, 2), row(9, 19.05f, ZF, 6), row(19.05f, 21.75f, ZF + 1.0f, 2);
  }
  band(.72f, 1.72f, Y2 + .15f, .5f, .4f);
  for (int i = 0; i < 3; i++) m.st = westTrim, parapet(B[i][0], B[i][1], Y2 + .15f, 1.15f, ZF + .95f);
  for (float c : {-20.4f, -7.7f, 7.7f, 20.4f}) m.st = westTrim, parapet(c - 1.35f, c + 1.35f, Y2 + .15f, 1.15f, ZF + 1.95f);
  m.st = statue;  // the Virgin between two angels before the rose, Adam and Eve before the side windows
  if (nr) saint({0, Y2 + 1.3f, ZF + .85f}, 3.5f, 0, 8), angel({-2.1f, Y2 + 1.3f, ZF + .85f}, 2.9f, .3f), angel({2.1f, Y2 + 1.3f, ZF + .85f}, 2.9f, -.3f), saint({-14.0f, Y2 + 1.3f, ZF + .85f}, 3.0f, 0, 6), saint({14.0f, Y2 + 1.3f, ZF + .85f}, 3.0f, 0, 6);
  else for (float x : {-14.0f, 0.f, 14.0f}) saint({x, Y2 + 1.2f, ZF + .85f}, 3.3f, 0, 5);
  band(0, 1.1f, Y3 + .1f, .8f, .55f);
  solid({-HW, 12, ZB}, {HW, Y4, ZF}), solid({-HW, -2, ZB}, {HW, 12, ZF - 3.2f});

  // the gallery between the towers, open to the sky behind it; the gable of the nave with an angel on it
  m.st = westTrim, shafts(-6.4f, 6.4f, Y3 + .1f, 40.4f, 43.3f, ZF - .1f, nr ? 8 : 6, .16f, true), box({-6.4f, 43.3f, ZF - .75f}, {6.4f, Y4, ZF + .1f}, 1 | 2);
  parapet(-6.4f, 6.4f, Y4, 1.25f, ZF + .15f);
  m.st = flat_, m.quad({-6.4f, Y3 + .02f, ZF}, {6.4f, Y3 + .02f, ZF}, {6.4f, Y3 + .02f, ZB}, {-6.4f, Y3 + .02f, ZB});
  m.st = west, sheet({{-7.9f, Y3, ZB + .1f}, {7.9f, Y3, ZB + .1f}, {0, RIDGE + .7f, ZB + .1f}});
  m.st = westTrim, saint({0, RIDGE + .6f, ZB - .2f}, 3.2f, 0, 6);

  // ==== the towers ====
  for (float s_ : {-1.f, 1.f}) {
    const float cx = s_ * TX, cz = (ZF + ZB) * .5f;
    const std::vector<vec2> q = Site::box(cx - TH, cz - TH, cx + TH, cz + TH), q2 = Site::box(cx - 6.95f, cz - 6.95f, cx + 6.95f, cz + 6.95f);
    for (int e = 0; e < 4; e++) {  // its front, its left side, its back, its right side
      Turned t(*this, {cx, 0, cz}, e * PI / 2);
      const bool rear = e == 2, inner = s_ < 0 ? e == 3 : e == 1;
      // the great gallery: thin shafts before a dark wall
      m.st = shade, m.quad({-TH, Y3, 5.7f}, {TH, Y3, 5.7f}, {TH, 43.3f, 5.7f}, {-TH, 43.3f, 5.7f});
      m.st = westTrim;
      if (rear || inner) {
        m.st = west, m.quad({-TH, Y3, TH - .3f}, {TH, Y3, TH - .3f}, {TH, 43.3f, TH - .3f}, {-TH, 43.3f, TH - .3f});
        m.st = westTrim;
        for (int i = 0; i < 5 && nr && inner; i++) rib(bow(-5.0f + i * 2.5f, 1.9f, 35.2f, 39.6f, 4), .24f, TH - .22f, 0);
      }
      else shafts(-TH + 1.1f, TH - 1.1f, Y3 + .1f, 40.4f, 43.3f, TH - .1f, nr ? 8 : 6, .16f, false);
      m.st = westTrim;
      m.quad({-TH, 43.3f, 5.7f}, {TH, 43.3f, 5.7f}, {TH, 43.3f, TH}, {-TH, 43.3f, TH});
      m.st = west, box({-TH, 43.3f, TH - .6f}, {TH, Y4, TH}, 4 | 8 | 16);
      if (nr && !rear) { m.st = shade; for (int i = 0; i < 7; i++) disc({(i - 3) * 1.54f, 42.4f}, .27f, TH - .06f, 6); }
      for (float x : {-1.f, 1.f}) { m.st = west, box({x * (TH - .55f) - .55f, Y3, TH - 1.1f}, {x * (TH - .55f) + .55f, 43.4f, TH}, 4 | 8 | 16 | (x < 0 ? 1 : 2)); }
      
      m.st = westTrim, parapet(-TH - .3f, TH + .3f, Y4, 1.25f, TH + .4f);
      if (nr && !rear) { m.st = statue, beast({-TH, Y4 + 1.25f, TH + .2f}, -.6f); if (!inner) beast({-3.6f, Y4 + 1.25f, TH + .25f}, 0), beast({3.7f, Y4 + 1.25f, TH + .25f}, .2f); }
      // the bell chamber: two tall openings with slats between buttresses
      for (float x : {-2.85f, 2.85f}) {
        const float a = x < 0 ? -6.9f : 0, b = x < 0 ? 0 : 6.9f, z = 6.9f, sp = 59.2f, sill = 46.6f;
        const bool rich = nr && !rear && !inner;  // the two sides that one sees from the square and the street
        const int q_ = rich ? A : nr ? 6 : 4;
        m.st = west;
        if (!nr) {
          if (rear || inner) m.quad({a, Y4, z}, {b, Y4, z}, {b, Y5 - .6f, z}, {a, Y5 - .6f, z}), m.st = belfry, fill(x, 3.2f, sill, sp, z + .16f, 2);
          else cut(a, b, Y4, Y5 - .6f, z, x, 3.6f, sill, sp, q_), m.st = westTrim, jamb(x, 3.6f, sill, sp, z - 1.2f, z, q_), m.st = belfry, fill(x, 3.6f, sill, sp, z - 1.2f, q_);
          continue;
        }
        cut(a, b, Y4, Y5 - .6f, z, x, 4.3f, sill, sp, q_);
        m.st = westTrim, jamb(x, 4.3f, sill, sp, z - .6f, z, q_), step(x, 4.3f, rich ? 3.4f : 2.8f, sill, sp, z - .6f, q_);
        if (rich) jamb(x, 3.4f, sill, sp, z - 1.2f, z - .6f, q_), step(x, 3.4f, 2.8f, sill, sp, z - 1.2f, q_);
        m.st = belfry, fill(x, 2.8f, sill, sp, z - 1.9f, q_);
        {
          m.st = slate(0x5d6166);
          for (int i = 0; i < 12; i++) { const float y = sill + .5f + i * 1.12f; m.quad({x - 1.4f, y, z - 1.25f}, {x + 1.4f, y, z - 1.25f}, {x + 1.4f, y + .75f, z - 1.8f}, {x - 1.4f, y + .75f, z - 1.8f}); }
          m.st = westTrim;
          for (float o : {-1.f, 1.f}) if (rich) m.cyl({x + o * 2.0f, sill, z - .42f}, {x + o * 2.0f, sp, z - .42f}, .13f, .13f, 6, false), m.cyl({x + o * 1.55f, sill, z - 1.0f}, {x + o * 1.55f, sp, z - 1.0f}, .13f, .13f, 5, false);
        }
        m.st = westTrim, rib(bow(x, 4.8f, sp - .4f, sp, q_), .34f, z + (rich ? .22f : .06f), rich ? .22f : 0);
      }
      if (nr) m.st = westTrim, m.cyl({0, Y4, 7.0f}, {0, 63.6f, 7.0f}, .3f, .3f, 6, false);
      m.st = westTrim;
      for (float o : {-1.f, 1.f}) {  // the buttresses at the corners, in three steps, with crockets up their edges
        const float x = o * 6.2f;
        if (!nr) { box({x - 1.15f, Y4, 6.0f}, {x + 1.15f, 63.5f, 7.65f}, 4 | 16); continue; }
        box({x - 1.25f, Y4, 6.0f}, {x + 1.25f, 54.0f, 7.85f}, 4 | 16), box({x - 1.05f, 54.0f, 6.0f}, {x + 1.05f, 61.0f, 7.60f}, 4 | 16), box({x - .85f, 61.0f, 6.0f}, {x + .85f, 64.6f, 7.35f}, 4 | 16);
        if (!rear && !inner) for (int i = 0; i < 9; i++) bud({x - o * (i < 4 ? 1.25f : 1.05f), 46.6f + i * 1.75f + (i > 3 ? .5f : 0), i < 4 ? 7.85f : 7.6f}, .17f);
      }
    }
    m.st = westTrim;
    if (nr) cornice(q, Y4, .55f, .9f), cornice(q2, Y5, .95f, 1.5f);
    else mould(q, {{0, Y4 - .9f}, {.55f, Y4 - .3f}, {.55f, Y4}}), mould(q2, {{0, Y5 - 1.5f}, {.95f, Y5 - .4f}, {.95f, Y5}});
    if (nr) mould(q2, {{0, 64.0f}, {.25f, 64.1f}, {.25f, 64.4f}, {0, 64.5f}});
    m.st = flat_, m.quad({cx - 7.5f, Y5, cz + 7.5f}, {cx + 7.5f, Y5, cz + 7.5f}, {cx + 7.5f, Y5, cz - 7.5f}, {cx - 7.5f, Y5, cz - 7.5f});
    for (int e = 0; e < 4; e++) {
      Turned t(*this, {cx, 0, cz}, e * PI / 2);
      m.st = westTrim, parapet(-7.6f, 7.6f, Y5, 1.7f, 7.7f, .7f), box({6.7f, Y5, 6.7f}, {7.85f, 68.9f, 7.85f}, 4);
      if (nr) box({-.35f, Y5, 7.3f}, {.35f, Y5 + 1.95f, 7.85f}, 4 | 16);
    }
    // their outer side and their back below the gallery
    {
      Turned t(*this, {0, 0, 0}, -s_ * PI / 2);
      const float u = -s_ * cz;
      const float a = u - TH, b = u + TH;
      if (nr) twin(a, b, low, Y1, HW, u, 8.6f, 2.6f, 7.0f, west, westTrim);
      else { m.st = west, m.quad({a, low, HW}, {b, low, HW}, {b, Y1, HW}, {a, Y1, HW}), m.st = glass, fill(u - 2.0f, 2.9f, 3.1f, 7.1f, HW + .16f, 2), fill(u + 2.0f, 2.9f, 3.1f, 7.1f, HW + .16f, 2); }
      twin(a, b, Y1, Y3, HW, u, 8.2f, Y2 + 1.3f, 26.0f, west, westTrim);
      m.st = westTrim, box({a, Y1 - .3f, HW}, {b, Y1 + .4f, HW + .45f}, 16), box({a, Y2 - .2f, HW}, {b, Y2 + .3f, HW + .35f}, 16), box({a, Y3 - .5f, HW}, {b, Y3 + .1f, HW + .45f}, 16);
      const float f = -s_ * 48.9f;
      m.st = west, box({f - 1.4f, low, HW - .5f}, {f + 1.4f, Y1, HW + 1.3f}, 4 | 16), box({f - 1.3f, Y1, HW - .5f}, {f + 1.3f, Y3, HW + .85f}, 4 | 16);
      const float g_ = -s_ * 61.2f;
      box({g_ - .8f, low, HW - .5f}, {g_ + .8f, Y3, HW + .85f}, 4 | 16);
    }
    solid({s_ > 0 ? HW - 1 : -HW - 1.3f, -2, 47.5f}, {s_ > 0 ? HW + 1.3f : -HW + 1, Y3, 50.3f});
    solid({cx - TH, Y3, cz - TH}, {cx + TH, 68.9f, cz + TH});
    {
      Turned t(*this, {0, 0, 0}, PI);
      const float a = s_ > 0 ? -HW : 6, b = s_ > 0 ? -6 : HW;
      m.st = west, window(a, b, low, Y3, -ZB, -s_ * 14.2f, 2.8f, 23.4f, 28, .6f, 2);
      if (nr) m.st = westTrim, box({a, Y3 - .5f, -ZB}, {b, Y3 + .1f, -ZB + .4f}, 16);
    }
  }

  // ==== on the square ====
  {
    const float x = 35, z = 81, g_ = ground(x, z);  // Charlemagne on horseback between two of his men
    m.st = stone(0xc2b8a4, .6f, .01f);
    box({x - 2.6f, g_ - 1, z - 3.8f}, {x + 2.6f, g_ + .5f, z + 3.8f}, 4), box({x - 1.9f, g_ + .5f, z - 3.0f}, {x + 1.9f, g_ + 3.3f, z + 3.0f}, 4);
    m.st = trim, box({x - 2.1f, g_ + 3.3f, z - 3.2f}, {x + 2.1f, g_ + 3.6f, z + 3.2f});
    m.st = S(0x4d6a5c, M_METAL, .6f, 0, .25f);
    if (nr) figure({x, g_ + 3.6f, z}, 5.0f, 0, RIDER), saint({x - 1.45f, g_ + 3.6f, z + 1.4f}, 3.0f, .2f, 7), saint({x + 1.45f, g_ + 3.6f, z + 1.4f}, 3.0f, -.2f, 7);
    else m.cyl({x, g_ + 3.6f, z}, {x, g_ + 8.0f, z}, 1.5f, .5f, 5, false);
    solid({x - 2.6f, g_ - 1, z - 3.8f}, {x + 2.6f, g_ + 7, z + 3.8f});
  }
  if (nr) {  // the stone from which the roads of France are measured
    const float z = 106, y = ground(0, z) + .05f;
    m.st = stone(0xbdb4a4, 0, 0), m.cyl({0, y - .3f, z}, {0, y, z}, .62f, .62f, 16);
    m.st = gold();
    for (int i = 0; i < 8; i++) { const float a = TAU * i / 8, b = .06f; sheet({{sinf(a) * .33f, y + .012f, z + cosf(a) * .33f}, {cosf(a) * b, y + .012f, z - sinf(a) * b}, {-cosf(a) * b, y + .012f, z + sinf(a) * b}}); }
    const vec3 warm = vec3{1, .72f, .40f} * 9;
    lamp({-14, 5, ZF + 7}, warm, 26), lamp({0, 5.5f, ZF + 7.5f}, warm, 28), lamp({14, 5, ZF + 7}, warm, 26);
  }
  } else {
  // ==== the long sides ====
  // Three walls, one behind and above the other: the chapels, the galleries over the aisles, and the tall windows of the nave. u: middle of a bay, h: half its length.
  auto chapel = [&](float u, float h, float o, bool gabled) {
    m.st = wall, window(u - h, u + h, low, 11.2f, o, u, 3.3f, 3.1f, 6.7f, .55f, 3);
    m.st = trim;
    if (!nr) box({u - h, 10.8f, o}, {u + h, 12.1f, o + .35f}, 1 | 2 | 8 | 16);
    else box({u - h, 10.8f, o}, {u + h, 11.25f, o + .4f}, 1 | 2 | 16), box({u - h, 2.3f, o}, {u + h, 2.55f, o + .22f}, 1 | 2 | 4 | 16), parapet(u - h, u + h, 11.25f, 1.05f, o + .2f);
    if (gabled) m.st = nr ? wall : trim, crest(u, 4.4f, 9.3f, 4.6f, o + .42f, nr ? .30f : .5f, 3);
    if (gabled && nr) m.st = glass, disc({u, 10.9f}, .42f, o + .47f, 6), m.st = trim, rib(round_({u, 10.9f}, .52f, 6), .16f, o + .50f, 0, true);
  };
  auto gallery = [&](float u, float h, float o) {
    m.st = wall, window(u - h, u + h, 11.8f, 19.6f, o, u, 2.2f, 13.7f, 16.1f, .45f, 2, false);
    if (nr) m.st = trim, box({u - h, 19.2f, o}, {u + h, 19.65f, o + .35f}, 1 | 2 | 16);
  };
  auto high = [&](float u, float h, float o, float y0 = 22.2f) {
    m.st = wall, window(u - h, u + h, y0, Y3, o, u, 3.4f, 23.7f, 28.5f, .6f, 2, false);
    m.st = trim;
    if (!nr) { box({u - h, 33.8f, o}, {u + h, Y3 + 1.0f, o + .45f}, 1 | 2 | 8 | 16); return; }
    box({u - h, 33.8f, o}, {u + h, Y3 + .05f, o + .5f}, 1 | 2 | 16);
    parapet(u - h, u + h, Y3 + .05f, 1.1f, o + .4f);
  };
  auto slope = [&](float u, float h0, float o0, float y0, float h1, float o1, float y1) { m.quad({u - h0, y0, o0}, {u + h0, y0, o0}, {u + h1, y1, o1}, {u - h1, y1, o1}); };
  // A pier at the outer wall and the arch that flies from it over both aisles to the wall of the nave.
  auto flyer = [&](float u, bool rich) {
    const float in = rich ? 18.7f : 18.0f, mid = (in + RO + .75f) * .5f;  // the pier stands between here and the outer wall
    m.st = wall;
    if (!nr) box({u - .8f, low, in}, {u + .8f, 20.4f, RO + .75f}, 4 | 8 | 16);
    else box({u - .85f, low, RO - 1.5f}, {u + .85f, 11.4f, RO + .95f}, 4 | 16), box({u - .75f, 11.4f, in}, {u + .75f, 20.4f, RO + .65f}, 4 | 8), sheet({{u + .75f, 20.4f, RO + .65f}, {u + .75f, 20.4f, in}, {u + .75f, 22.2f, mid}}), sheet({{u - .75f, 20.4f, in}, {u - .75f, 20.4f, RO + .65f}, {u - .75f, 22.2f, mid}});
    m.st = trim;
    m.quad({u - .85f, 20.3f, RO + .75f}, {u + .85f, 20.3f, RO + .75f}, {u + .85f, 22.3f, mid}, {u - .85f, 22.3f, mid});  // its ridged top
    if (nr) {
      m.quad({u + .85f, 20.3f, in - .1f}, {u - .85f, 20.3f, in - .1f}, {u - .85f, 22.3f, mid}, {u + .85f, 22.3f, mid});
      pinnacle({u, 20.6f, RO - .1f}, rich ? 1.15f : .95f, rich ? 8.6f : 6.4f);
      box({u - .98f, low, RO}, {u + .98f, 1.0f, RO + 1.1f}, 4 | 16), box({u - .92f, 11.2f, RO - .2f}, {u + .92f, 11.6f, RO + 1.05f}, 4 | 16);
      box({u - .13f, 19.6f, RO + .6f}, {u + .13f, 19.9f, RO + 2.0f}, 16), bud({u, 19.8f, RO + 2.0f}, .24f);  // a gargoyle
      if (rich) crest(u, 1.5f, 16.4f, 2.6f, RO + .70f, .2f, 0);
    } else spike({u, 21.4f, RO - .1f}, 1.5f, rich ? 7.4f : 5.2f);
    const int n = nr ? 6 : 2;
    const float w = nr ? .34f : .4f;
    auto P = [&](int i) { const float t = (float)i / n; return vec3{lerp(in + .2f, 7.0f, t), 14.6f + 14.4f * sinf(t * PI * .5f) + .4f * t, lerp(20.4f, 30.9f, t)}; };  // out, underside, top
    for (int i = 0; i < n; i++) {
      const vec3 a = P(i), b = P(i + 1);
      m.st = wall;
      m.quad({u + w, a.y, a.x}, {u + w, b.y, b.x}, {u + w, b.z, b.x}, {u + w, a.z, a.x}), m.quad({u - w, b.y, b.x}, {u - w, a.y, a.x}, {u - w, a.z, a.x}, {u - w, b.z, b.x});
      if (nr) m.quad({u - w, b.y, b.x}, {u + w, b.y, b.x}, {u + w, a.y, a.x}, {u - w, a.y, a.x});
    }
    const vec3 a = P(0), b = P(n);
    m.st = trim;
    if (nr) m.quad({u - .46f, a.z + .22f, a.x}, {u + .46f, a.z + .22f, a.x}, {u + .46f, b.z + .22f, b.x}, {u - .46f, b.z + .22f, b.x}), m.quad({u + .46f, a.z - .06f, a.x}, {u + .46f, b.z - .06f, b.x}, {u + .46f, b.z + .22f, b.x}, {u + .46f, a.z + .22f, a.x}), m.quad({u - .46f, b.z - .06f, b.x}, {u - .46f, a.z - .06f, a.x}, {u - .46f, a.z + .22f, a.x}, {u - .46f, b.z + .22f, b.x});  // the coping, a gutter for the rain
    else m.quad({u - w, a.z, a.x}, {u + w, a.z, a.x}, {u + w, b.z, b.x}, {u - w, b.z, b.x});
    if (nr) box({u - .55f, 22.4f, RC}, {u + .55f, 33.9f, RC + .7f}, 4 | 16), pinnacle({u, Y3 + .1f, RC + .45f}, .6f, 3.4f);  // the shaft on the wall where it lands
  };
  for (float s_ : {-1.f, 1.f}) {
    Turned t(*this, {0, 0, 0}, -s_ * PI / 2);
    for (int part_ = 0; part_ < 2; part_++) {
      const float z1 = part_ ? CZ - CW : ZB, z0 = part_ ? AZ : CZ + CW;
      const int n = part_ ? 5 : 8;
      const float P = (z1 - z0) / n;
      for (int i = 0; i < n; i++) {
        const float u = -s_ * (z1 - P * (i + .5f)), h = P * .5f;
        chapel(u, h, RO, part_), gallery(u, h, RT), high(u, h, RC);
        if (i) flyer(-s_ * (z1 - P * i), part_), solid({s_ > 0 ? RO - 1 : -RO - 1, -2, z1 - P * i - .9f}, {s_ > 0 ? RO + 1 : -RO + 1, 21, z1 - P * i + .9f});
      }
      const float u = -s_ * (z0 + z1) * .5f, h = (z1 - z0) * .5f;
      m.st = flat_, slope(u, h, RO, 11.4f, h, RT, 12.6f), m.st = roof, slope(u, h, RT + .4f, 19.65f, h, RC - .2f, 22.9f);
      m.st = roof, slope(u, h + .6f, 7.55f, Y3 + .1f, h + .6f, 0, RIDGE);
    }
    m.st = roof, slope(-s_ * CZ, CW + .8f, 7.55f, Y3 + .1f, CW + .8f, 0, RIDGE);
  }
  solid({-RO, -2, CZ}, {RO, 13, ZB}), solid({-RO, -2, AZ}, {RO, 13, CZ}), solid({-RC, 13, AZ}, {RC, RIDGE, ZB});

  // ==== the apse: the same three walls bent round, the arches spread like a fan ====
  for (int i = 0; i < 10; i++) {
    const float a = (9 + 18 * i) * PI / 180, c = cosf(9 * PI / 180), s_ = sinf(9 * PI / 180);
    Turned t(*this, {0, 0, AZ}, -(PI / 2 + a));
    chapel(0, RO * s_, RO * c, true), gallery(0, RT * s_, RT * c);
    m.st = flat_, slope(0, RO * s_, RO * c, 11.4f, RT * s_, RT * c, 12.6f), m.st = roof, slope(0, (RT + .4f) * s_, (RT + .4f) * c, 19.65f, 6.4f * s_, 6.4f * c, 23.0f);
  }
  for (int i = 0; i < 5; i++) {
    const float a = (18 + 36 * i) * PI / 180, c = cosf(PI / 10), s_ = sinf(PI / 10);
    {
      Turned t(*this, {0, 0, AZ}, -(PI / 2 + a));
      high(0, RC * s_, RC * c);
      m.st = roof, sheet({{-7.55f * s_, Y3 + .1f, 7.55f * c}, {7.55f * s_, Y3 + .1f, 7.55f * c}, {0, RIDGE, 0}});
      m.st = wall, box({-.7f, low, RO - 1.2f}, {.7f, 12.6f, RO + .7f}, 4 | 16);  // a lower pier between two arches
      m.st = trim;
      if (nr) box({-.8f, 12.6f, RO - 1.2f}, {.8f, 13.0f, RO + .8f}, 16), pinnacle({0, 13.0f, RO}, .95f, 5.4f);
      else spike({0, 12.6f, RO}, 1.3f, 5.8f);
    }
    const vec2 q{cosf(a), -sinf(a)};
    solidTurned({q.x * (RO - .2f), 0, AZ + q.y * (RO - .2f)}, 1.0f, .8f, atan2f(q.y, q.x), -2, 13);
  }
  for (int i = 0; i < 6; i++) {
    const float a = 36 * i * PI / 180;
    { Turned t(*this, {0, 0, AZ}, -(PI / 2 + a)); flyer(0, true); }
    solidTurned({cosf(a) * RO, 0, AZ - sinf(a) * RO}, 1.0f, .9f, atan2f(-sinf(a), cosf(a)), -2, 21);
  }
  if (nr) {
    std::vector<vec2> p, q;
    for (int i = 0; i <= 5; i++) { const float a = i * PI / 10; p.push_back({RO * cosf(a), AZ - RO * sinf(a)}), q.push_back({-RO * cosf(a), AZ - RO * sinf(a)}); }
    solidPrism(p, -2, 13), solidPrism(q, -2, 13), solidPrism({{-RO, AZ}, {RO, AZ}, {0, AZ - RO}}, -2, 13);
  }

  // ==== the transept ====
  for (int e = 0; e < 2; e++) {  // its flanks over the aisles
    Turned t(*this, {0, 0, CZ}, e * PI);
    for (float o : {-1.f, 1.f}) {
      const float a = o < 0 ? -22.6f : 6.8f, b = o < 0 ? -6.8f : 22.6f;
      m.st = wall, m.quad({a, low, CW}, {b, low, CW}, {b, 22.2f, CW}, {a, 22.2f, CW});
      high(o * 10.75f, 3.95f, CW), high(o * 18.65f, 3.95f, CW);
      m.st = trim, box({o * 14.7f - .6f, 12, CW}, {o * 14.7f + .6f, 33.9f, CW + .9f}, 4 | 16);
      if (nr) pinnacle({o * 14.7f, Y3 + .1f, CW + .45f}, .6f, 3.4f);
    }
  }
  for (float s_ : {-1.f, 1.f}) {
    {
      Turned t(*this, {0, 0, CZ}, -s_ * PI / 2);
      m.st = roof;
      m.quad({-7.55f, Y3 + .1f, 22.4f}, {-7.55f, Y3 + .1f, 0}, {0, RIDGE, 0}, {0, RIDGE, 22.4f}), m.quad({7.55f, Y3 + .1f, 0}, {7.55f, Y3 + .1f, 22.4f}, {0, RIDGE, 22.4f}, {0, RIDGE, 0});
      const float o = 23.2f, W = 6.5f;
      // the door under a tall gable, two narrower gables beside it
      m.st = wall, cut(-W, W, low, 16.8f, o, 0, 4.8f, low, 5.4f, A);
      m.st = trim, jamb(0, 4.8f, low, 5.4f, nr ? o - .7f : o - 1.2f, o, A);
      if (nr) step(0, 4.8f, 3.8f, low, 5.4f, o - .7f, A), jamb(0, 3.8f, low, 5.4f, o - 1.4f, o - .7f, A), step(0, 3.8f, 3.0f, low, 5.4f, o - 1.4f, A);
      const float in = nr ? 3.0f : 4.8f, zd = o - (nr ? 1.8f : 1.2f), gr = ground(s_ * 24, CZ);
      if (nr) m.st = trim, jamb(0, in, low, 5.4f, zd, o - 1.4f, A);
      m.st = deep, fill(0, in, 4.5f, 5.4f, zd, A);
      m.st = door, m.quad({-in * .5f, low, zd}, {in * .5f, low, zd}, {in * .5f, 4.5f, zd}, {-in * .5f, 4.5f, zd});
      if (nr) {
        m.st = trim, box({-.22f, low, zd}, {.22f, 4.5f, zd + .35f}, 4 | 16), box({-1.5f, 4.35f, zd}, {1.5f, 4.65f, zd + .25f}, 16);
        m.st = statue, saint({0, gr + 1.3f, zd + .5f}, 2.1f, 0, 6);
        for (int j = 0; j < 5; j++) saint({(j - 2) * .52f, 4.7f, zd + .1f}, j == 2 ? 1.8f : 1.35f - .16f * abs(j - 2), 0, 4);
        for (float x : {-1.f, 1.f}) for (int j = 0; j < 2; j++) { const float X_ = x * (j ? 1.72f : 2.12f), Z_ = o - (j ? 1.12f : .42f); m.st = trim, box({X_ - .22f, low, Z_ - .25f}, {X_ + .22f, gr + 1.7f, Z_ + .22f}, 4 | 16), m.st = statue, saint({X_, gr + 1.7f, Z_}, 2.3f, x * -.7f, 5); }
      }
      m.st = nr ? wall : trim, crest(0, 6.0f, 8.4f, 7.6f, o + .30f, nr ? .36f : .6f, 6);
      if (nr) m.st = trim, rib(round_({0, 11.3f}, .85f, 10), .2f, o + .52f, .22f, true), m.st = glass, disc({0, 11.3f}, .75f, o + .36f, 10);
      for (float x : {-4.6f, 4.6f}) {
        m.st = shade, fill(x, 1.9f, 3.0f, 6.0f, o + (nr ? .05f : .16f), a_);
        m.st = trim;
        if (nr) rib(bow(x, 2.1f, 3.0f, 6.0f, 6), .24f, o + .28f, .28f);
        m.st = nr ? wall : trim, crest(x, 2.9f, 7.0f, 5.2f, o + .30f, nr ? .28f : .5f, 4);
        if (nr) m.st = trim, box({x - .4f, gr + 2.2f, o}, {x + .4f, 3.0f, o + .75f}, 16), m.st = statue, saint({x, 3.0f, o + .42f}, 2.7f, 0, 6);
      }
      m.st = trim, box({-W, 16.4f, o}, {W, 16.95f, o + .45f}, 1 | 2 | 16);
      // a row of lancets, and the great rose over it
      m.st = wall, m.quad({-W, 16.8f, o}, {W, 16.8f, o}, {W, 21.6f, o}, {-W, 21.6f, o});
      {
        const int n = nr ? 9 : 5;
        const float P = 12.6f / n;
        for (int i = 0; i < n; i++) {
          const float x = -6.3f + P * (i + .5f), w = P * .74f;
          m.st = glass, fill(x, w, 17.4f, 20.0f, o + (nr ? .05f : .16f), nr ? 4 : 2);
          if (nr) m.st = trim, rib(bow(x, w + .14f, 17.4f, 20.0f, 4), .16f, o + .13f, 0);
        }
      }
      const vec2 c{0, 28.1f};
      m.st = wall, holed(c, 6.15f, 6.5f, o), m.quad({-W, c.y - 6.5f, o}, {W, c.y - 6.5f, o}, {W, 21.6f, o}, {-W, 21.6f, o}), m.quad({-W, c.y + 6.5f, o}, {W, c.y + 6.5f, o}, {W, Y3 + .4f, o}, {-W, Y3 + .4f, o});
      m.st = trim, rose(c, 6.15f, o, 16);
      for (float x : {-1.f, 1.f}) for (float y : {-1.f, 1.f}) m.st = glass, disc({x * 5.4f, c.y + y * 5.4f}, .62f, o + (nr ? .05f : .16f), nr ? 8 : 4);
      m.st = trim, box({-W, Y3 + .1f, o - .4f}, {W, Y3 + .7f, o + .55f}, 1 | 2), parapet(-W, W, Y3 + .7f, 1.1f, o + .45f);
      // the gable
      const float gy = Y3 + .7f, gt = 48.0f, gz = o - .5f;
      m.st = wall, sheet({{-W, gy, gz}, {W, gy, gz}, {0, gt, gz}}), sheet({{W, gy, gz - .9f}, {-W, gy, gz - .9f}, {0, gt, gz - .9f}});
      m.st = trim;
      rib({{-W, gy}, {0, gt}, {W, gy}}, nr ? .5f : .7f, gz + .25f, 1.3f);
      if (nr) for (int i = 0; i < 7; i++) for (float x : {-1.f, 1.f}) { const float t_ = (i + .5f) / 7; bud({x * (W * (1 - t_) + .3f), lerp(gy, gt, t_) + .15f, gz - .1f}, .24f); }
      if (nr) m.st = trim, rib(round_({0, 39.6f}, 1.95f, 16), .4f, gz + .22f, .22f, true);
      m.st = glass, disc({0, 39.6f}, nr ? 1.8f : 1.5f, gz + (nr ? .04f : .16f), nr ? 16 : 8);
      if (nr) {
        m.st = trim;
        for (int i = 0; i < 6; i++) { const vec2 d{cosf(TAU * i / 6), sinf(TAU * i / 6)}; rib({vec2{0, 39.6f} + d * .5f, vec2{0, 39.6f} + d * 1.8f}, .16f, gz + .16f, 0); }
        rib(round_({0, 39.6f}, .5f, 8), .16f, gz + .16f, 0, true);
        m.st = glass, disc({0, 43.6f}, .5f, gz + .04f, 6), disc({-3.3f, 37.0f}, .5f, gz + .04f, 6), disc({3.3f, 37.0f}, .5f, gz + .04f, 6), m.st = trim, rib({{-4.9f, 35.75f}, {0, 46.0f}, {4.9f, 35.75f}}, .2f, gz + .12f, .12f);
      }
      if (nr) m.st = statue, saint({0, gt + .1f, gz - .4f}, 2.6f, 0, 6);
      for (float x : {-7.6f, 7.6f}) {  // a turret on each side
        m.st = wall;
        if (nr) box({x - 1.2f, low, 21.4f}, {x + 1.2f, 17.0f, 24.3f}, 4), box({x - 1.1f, 17.0f, 21.4f}, {x + 1.1f, Y3 + .4f, 24.0f}, 4);
        else box({x - 1.2f, low, 21.4f}, {x + 1.2f, Y3 + .8f, 24.1f}, 4);
        if (nr) m.st = trim, box({x - 1.3f, Y3 + .1f, 21.3f}, {x + 1.3f, Y3 + .8f, 24.2f});
        if (nr) box({x - 1.3f, 16.8f, 21.3f}, {x + 1.3f, 17.3f, 24.4f});
        if (nr) rib(bow(x, 1.3f, 19.0f, 30.5f, 6), .22f, 24.05f, 0), crest(x, 2.2f, 12.4f, 3.2f, 24.36f, .24f, 0), rib(bow(x, 1.4f, 3.4f, 10.4f, 6), .22f, 24.35f, 0);
        m.st = wall, m.cyl({x, Y3 + .8f, 22.8f}, {x, 41.2f, 22.8f}, 1.05f, 1.0f, nr ? 8 : 6, false);
        m.st = trim, m.cyl({x, 41.6f, 22.8f}, {x, 47.6f, 22.8f}, 1.12f, .06f, nr ? 8 : 6, false);
        if (nr) m.cyl({x, 41.2f, 22.8f}, {x, 41.6f, 22.8f}, 1.3f, 1.3f, 8);
        if (nr) {
          m.st = glass;
          for (int i = 0; i < 8; i++) { Turned q(*this, {x, 0, 22.8f}, i * PI / 4 + PI / 8); fill(0, .42f, 36.6f, 40.0f, 1.02f, 4); }
          m.st = trim, bud({x, 47.7f, 22.8f}, .3f);
        }
      }
    }
    solid({s_ > 0 ? 7 : -22.0f, -2, CZ - CW}, {s_ > 0 ? 22.0f : -7, RIDGE, CZ + CW});
    for (float x : {-1.f, 1.f}) solid({std::min(s_ * 21.4f, s_ * 24.3f), -2, CZ + x * 7.6f - 1.2f}, {std::max(s_ * 21.4f, s_ * 24.3f), Y3, CZ + x * 7.6f + 1.2f}), solid({std::min(s_ * 21.4f, s_ * 23.2f), -2, std::min(CZ + x * 2.3f, CZ + x * 6.5f)}, {std::max(s_ * 21.4f, s_ * 23.2f), Y3, std::max(CZ + x * 2.3f, CZ + x * 6.5f)});
  }

  // ==== the spire over the crossing, of oak and lead ====
  {
    Turned t0(*this, {0, 0, CZ});
    auto ring = [&](float r0, float y0_, float r1, float y1_) {  // eight flat sides
      for (int i = 0; i < 8; i++) { const float a = TAU * (i - .5f) / 8, b = TAU * (i + .5f) / 8; m.quad({r0 * sinf(a), y0_, r0 * cosf(a)}, {r0 * sinf(b), y0_, r0 * cosf(b)}, {r1 * sinf(b), y1_, r1 * cosf(b)}, {r1 * sinf(a), y1_, r1 * cosf(a)}); }
    };
    m.st = needle;
    ring(3.5f, 38, 3.2f, 45.0f), ring(3.5f, 45.0f, 3.5f, 45.4f), ring(3.5f, 45.4f, 0, 45.5f);
    auto tier = [&](float r, float y, float sp, float top) {  // an open floor: a post at each corner, a pointed arch and a gable on each side
      for (int i = 0; i < 8; i++) {
        const float a = TAU * (i + .5f) / 8, w = 2 * r * sinf(PI / 8), z = r * cosf(PI / 8);
        m.cyl({r * sinf(a), y, r * cosf(a)}, {r * sinf(a), top, r * cosf(a)}, nr ? .20f : .30f, nr ? .20f : .30f, nr ? 5 : 3, false);
        Turned t(*this, {0, 0, 0}, i * PI / 4);
        if (nr) cut(-w * .5f, w * .5f, sp, top, z, 0, w - .3f, sp, sp, 6);
        else m.quad({-w * .5f, sp + .7f, z}, {w * .5f, sp + .7f, z}, {w * .5f, top, z}, {-w * .5f, top, z});
        if (nr) box({-w * .5f, y, z - .06f}, {w * .5f, y + .9f, z + .06f}, 1 | 2 | 4), sheet({{-w * .5f, top - .5f, z + .08f}, {w * .5f, top - .5f, z + .08f}, {0, top - .5f + w * 1.15f, z + .08f}}), rib({{-w * .5f, top - .5f}, {0, top - .5f + w * 1.15f}, {w * .5f, top - .5f}}, .18f, z + .16f, 0), bud({0, top - .2f + w * 1.15f, z + .1f}, .2f), m.cyl({0, y, z}, {0, sp + .7f, z}, .07f, .07f, 4, false);
        else sheet({{-w * .5f, top - .3f, z}, {w * .5f, top - .3f, z}, {0, top + w, z}});
      }
      m.cyl({0, y, 0}, {0, top, 0}, r * .22f, r * .22f, nr ? 6 : 4, false);
      if (nr) ring(r, top - .1f, .2f, top + .1f);
    };
    tier(3.0f, 45.4f, 50.2f, 53.0f), ring(2.9f, 53.0f, 2.45f, 54.2f), tier(2.35f, 54.2f, 58.6f, 61.0f), ring(2.2f, 61.0f, 1.75f, 63.4f);
    for (int i = 0; i < 8; i++) { const float a = TAU * (i + .5f) / 8; if (nr) pinnacle({2.75f * sinf(a), 53.0f, 2.75f * cosf(a)}, .34f, 4.2f), pinnacle({2.15f * sinf(a), 61.0f, 2.15f * cosf(a)}, .30f, 4.4f); else spike({2.6f * sinf(a), 53.0f, 2.6f * cosf(a)}, .8f, 3.8f), spike({2.0f * sinf(a), 61.0f, 2.0f * cosf(a)}, .8f, 4.0f); }
    ring(1.75f, 63.4f, .10f, 92.6f);
    if (nr)
      for (int i = 0; i < 8; i++)
        for (int j = 0; j < 8; j++) { const float a = TAU * (i + .5f) / 8, h = 65 + j * 3.2f + (i & 1) * 1.6f, r = lerp(1.75f, .10f, (h - 63.4f) / 29.2f) + .10f; bud({r * sinf(a), h, r * cosf(a)}, .17f); }
    m.cyl({0, 92, 0}, {0, 95.2f, 0}, nr ? .09f : .2f, nr ? .06f : .15f, 5, false);
    if (nr) {
      m.ball({0, 92.6f, 0}, {.32f, .3f, .32f}, 8, 5), box({-.75f, 93.9f, -.07f}, {.75f, 94.1f, .07f}), box({-.07f, 93.9f, -.75f}, {.07f, 94.1f, .75f});
      m.st = bronze(0x6a5a34), m.ball({0, 95.5f, 0}, {.16f, .18f, .34f}, 7, 5), m.cyl({0, 95.6f, .25f}, {0, 95.95f, .38f}, .09f, .05f, 5), m.cyl({0, 95.55f, -.25f}, {0, 96.0f, -.55f}, .14f, .05f, 5);
    }
    for (int i = 0; i < 4; i++) {  // the apostles, copper gone green, go down the valleys between the roofs, three by three; a beast of the Gospels below them
      Turned t(*this, {0, 0, 0}, PI / 4 + i * PI / 2);
      for (int j = 0; j < 3; j++) {
        const float d = 4.3f + j * 1.75f, y = RIDGE - (d / 1.4142f) * (RIDGE - Y3) / 7.55f;
        if (nr) m.st = needle, box({-.45f, y - .6f, d - .5f}, {.45f, y + .75f, d + .5f}, 4);
        m.st = green, saint({0, y + (nr ? .75f : 0), d}, nr ? 3.1f : 3.8f, 0, 5);
      }
      m.st = needle;
      if (nr) { const float d = 9.4f, y = RIDGE - (d / 1.4142f) * (RIDGE - Y3) / 7.55f; box({-.4f, y - .6f, d - .5f}, {.4f, y + .5f, d + .4f}, 4), m.st = green, beast({0, y + .5f, d}, 0); }
    }
  }

  const vec3 warm = vec3{1, .72f, .40f} * 6;
  lamp({29, 6, CZ}, warm, 24), lamp({-29, 6, CZ}, warm, 24), lamp({0, 5, -70}, warm, 26);

  // ==== the sacristy in the garden on the river side, joined to the choir by two passages ====
  {
    const float x0 = 32, x1 = 43, z0 = -39, z1 = -16, y = 11.0f;
    for (int e = 0; e < 4; e++) {
      const bool longer = e & 1;
      const float hx = longer ? (z1 - z0) * .5f : (x1 - x0) * .5f, o = longer ? (x1 - x0) * .5f : (z1 - z0) * .5f;
      Turned t(*this, {(x0 + x1) * .5f, 0, (z0 + z1) * .5f}, e * PI / 2);
      const int n = longer ? 4 : 2;
      for (int i = 0; i < n; i++) {
        const float P = 2 * hx / n, u = -hx + P * (i + .5f);
        m.st = wall, window(u - P * .5f, u + P * .5f, low, y, o, u, 2.6f, 3.4f, 6.6f, .4f, 2, false);
        if (i && nr) box({u - P * .5f - .45f, low, o}, {u - P * .5f + .45f, y - 1.2f, o + .8f}, 4 | 16);
      }
      for (float x : {-1.f, 1.f}) if (nr) box({x * hx - .5f, low, o - .5f}, {x * hx + .5f, y - .6f, o + .7f}, 4 | 16);
      m.st = trim;
      if (nr) box({-hx - .3f, y - .4f, o}, {hx + .3f, y, o + .35f}, 16);
      if (longer) parapet(-hx, hx, y, .9f, o + .3f);
      else m.st = wall, sheet({{-hx, y, o}, {hx, y, o}, {0, y + 7.2f, o}}), m.st = trim, rib({{-hx - .2f, y}, {0, y + 7.4f}, {hx + .2f, y}}, .5f, o + .2f, .7f), m.st = glass, disc({0, y + 2.6f}, .9f, o + (nr ? .05f : .16f), 8);
    }
    m.st = roof, gable(x0 + .3f, z0 + .3f, x1 - .3f, z1 - .3f, y, 7.0f, false, roof);
    solid({x0 - .8f, -2, z0 - .8f}, {x1 + .8f, 17, z1 + .8f});
    for (float z : {-36.0f, -19.0f}) {
      for (int e = 0; e < 2; e++) {
        Turned t(*this, {26.5f, 0, z}, e * PI);
        for (int i = 0; i < 2; i++) { const float u = -5.6f + 5.6f * i; m.st = wall, window(u, u + 5.6f, low, 5.6f, 1.7f, u + 2.8f, 2.4f, 1.6f, 2.8f, .3f, 1, false); }
        if (nr) m.st = trim, box({-5.6f, 5.4f, 1.7f}, {5.6f, 5.75f, 1.95f}, 1 | 2 | 16);
      }
      m.st = roof, gable(20.8f, z - 1.8f, 32.2f, z + 1.8f, 5.75f, 2.2f, true, roof);
      solid({20, -2, z - 1.8f}, {33, 6, z + 1.8f});
    }
  }

  }
}
