// The Montmartre funicular: two tracks on concrete beds beside the stairs of Rue Foyatier, a glass station at either end. The cabins are in paris/funicular.inc.
void funicular() {
  typedef Funicular U;
  typedef BoatHull B;
  const float C = U::TRACK, HW = 1.55f, BED = .17f, W = 5.15f, PIT = U::Y0 - .85f, IN = B::CABIN_W + .05f;
  const float low = U::Z0 - (PIT + BED - U::railAt(U::Z0)) / ((U::Y1 - U::Y0) / (U::Z0 - U::Z1)), high = U::Z1 - 3.2f;  // where the slope begins in the floor of the lower pit, and ends
  auto top = [&](float z) { return U::railAt(z) - BED; };
  const Finish concrete = stone(0xb4aea2, 1.2f, 0), pale = stone(0xcfc8ba, .6f, .008f), frame = S(0xdde1e0, M_PLAIN, .45f), rail = S(0x8c8a88, M_METAL, .35f, 0, .8f), deck = S(0x9a968e, M_PAVER, .8f);
  // ---- the two beds ----
  const int N = nr ? 17 : 5;
  for (float c : {-C, C}) {
    for (int i = 0; i < N; i++) {
      const float a = lerp(low, high, (float)i / N), b = lerp(low, high, (i + 1.f) / N), l = c - HW, r = c + HW, ya = top(a), yb = top(b);
      m.st = concrete;
      m.quad({l, ya, a}, {r, ya, a}, {r, yb, b}, {l, yb, b});
      auto side = [&](float x, bool right) {
        const float ga = std::min(ground(x, a), ya) - .8f, gb = std::min(ground(x, b), yb) - .8f;
        right ? m.quad({x, ga, a}, {x, gb, b}, {x, yb, b}, {x, ya, a}) : m.quad({x, gb, b}, {x, ga, a}, {x, ya, a}, {x, yb, b});
      };
      side(l, false), side(r, true);
      if (!nr) continue;
      const float o = c < 0 ? l : r;  // a kerb and a rail along the outer edge
      m.st = pale;
      const float t = .14f, h = .22f, x0 = o - t, x1 = o + t;
      m.quad({x0, ya + h, a}, {x1, ya + h, a}, {x1, yb + h, b}, {x0, yb + h, b});
      m.quad({x1, ya - .05f, a}, {x1, yb - .05f, b}, {x1, yb + h, b}, {x1, ya + h, a}), m.quad({x0, yb - .05f, b}, {x0, ya - .05f, a}, {x0, ya + h, a}, {x0, yb + h, b});
      m.st = iron(0x2c4a40);
      for (int j = 0; j < 3; j++) { const float z = lerp(a, b, j / 3.f), y = lerp(ya, yb, j / 3.f) + h; m.cyl({o, y, z}, {o, y + 1.0f, z}, .025f, .025f, 5, false); }
      for (float y : {.35f, .68f, 1.f}) m.cyl({o, ya + h + y, a}, {o, yb + h + y, b}, .02f, .02f, 5, false);
    }
    if (!nr) continue;
    m.st = rail;
    for (float x : {c - .72f, c + .72f})
      for (int i = 0; i < 6; i++) {
        const float a = lerp(low, high, i / 6.f), b = lerp(low, high, (i + 1) / 6.f), w = .035f, ya = U::railAt(a), yb = U::railAt(b);
        m.quad({x - w, ya, a}, {x + w, ya, a}, {x + w, yb, b}, {x - w, yb, b});
        m.quad({x + w, ya - BED, a}, {x + w, yb - BED, b}, {x + w, yb, b}, {x + w, ya, a}), m.quad({x - w, yb - BED, b}, {x - w, ya - BED, a}, {x - w, ya, a}, {x - w, yb, b});
      }
    m.st = S(0x6e6860, M_PLAIN, .9f);
    for (float z = low - .4f; z > high; z -= 1.1f) {
      const float y = top(z), d = (U::Y1 - U::Y0) / (U::Z0 - U::Z1) * .11f;
      m.quad({c - 1.1f, y - d + .05f, z + .11f}, {c + 1.1f, y - d + .05f, z + .11f}, {c + 1.1f, y + d + .05f, z - .11f}, {c - 1.1f, y + d + .05f, z - .11f});
      m.quad({c - 1.1f, y - d - .02f, z + .11f}, {c + 1.1f, y - d - .02f, z + .11f}, {c + 1.1f, y - d + .05f, z + .11f}, {c - 1.1f, y - d + .05f, z + .11f});
    }
    m.st = S(0x3a3a38, M_METAL, .6f, 0, .5f);
    m.cyl({c, top(low) + .12f, low}, {c, top(high) + .12f, high}, .025f, .025f, 5, false);  // the rope, on rollers
    for (float z = low - 3; z > high; z -= 7) m.cyl({c - .16f, top(z) + .05f, z}, {c + .16f, top(z) + .05f, z}, .07f, .07f, 8);
    // to bump into and to stand on: the bed, the rail along it
    const float mid = (low + high) * .5f, o = c + (c < 0 ? -HW : HW);
    for (int e = 0; e < 2; e++) {
      const vec3 w = at({e ? o : c, 0, mid});
      k.solid(SOL_WEDGE, {w.x, 0, w.z}, {(low - high) * .5f, 0, e ? .12f : HW}, yaw - PI / 2, base - 14, base + top(low) + e * 1.25f, base + top(high) + e * 1.25f, e ? SF_METAL : SF_CONCRETE, e);
    }
  }
  // ---- the stations. e = 0 the lower one, open to the south; 1 the upper one, open to the north ----
  for (int e = 0; e < 2; e++) {
    const float F = e ? U::Y1 : U::Y0, mid = e ? U::Z1 : U::Z0, s = e ? -1.f : 1.f;  // s: the way out
    const float end = mid + s * (B::CABIN_L * .5f + .06f), out = mid + s * 7.8f, in = mid - s * 4.2f, bottom = (e ? 8.5f : -13.f);
    auto slab = [&](float x0, float x1, float a, float b) { m.st = pale; box({x0, bottom, std::min(a, b)}, {x1, F, std::max(a, b)}, 4 | 8); m.st = deck; m.quad({x0, F, std::max(a, b)}, {x1, F, std::max(a, b)}, {x1, F, std::min(a, b)}, {x0, F, std::min(a, b)}); solid({x0, bottom, std::min(a, b)}, {x1, F, std::max(a, b)}); };
    slab(-W, W, end, out);
    slab(-C + IN, C - IN, in, end);
    for (float x : {-1.f, 1.f}) slab(x > 0 ? C + IN : -W, x > 0 ? W : -C - IN, in, end);
    if (!e) {  // the floor of the lower pit
      m.st = concrete;
      for (float c : {-C, C}) m.quad({c - IN, PIT, end}, {c + IN, PIT, end}, {c + IN, PIT, low - .2f}, {c - IN, PIT, low - .2f}), solid({c - IN, bottom, low - .2f}, {c + IN, PIT, end});
    }
    if (nr) {
      m.st = S(0xe8c030, M_PLAIN, .8f);  // a yellow line along the edge of the platform
      for (float x : {-1.f, 1.f}) { const float a = x * (C - IN - .22f), z0 = std::min(in, end), z1 = std::max(in, end); m.quad({a - .05f, F + .015f, z1}, {a + .05f, F + .015f, z1}, {a + .05f, F + .015f, z0}, {a - .05f, F + .015f, z0}); }
      m.st = iron(0x303438);
      for (float c : {-C, C}) m.cyl({c, F - .30f, end - s * .02f}, {c, F - .30f, end - s * .30f}, .14f, .14f, 10);
    }
    // the hall: frames of white steel, glass between them, a round glass roof
    const float eave = F + 3.8f, rise = 1.35f, z0 = std::min(in - s * -.6f, out), z1 = std::max(in - s * -.6f, out);
    const int n = 5, seg = nr ? 10 : 6;
    auto arc = [&](int i, float d) { const float x = lerp(-W, W, (float)i / seg); return vec2{x, eave + d + rise * (1 - x * x / (W * W))}; };
    for (int f = 0; f <= n; f++) {
      const float z = lerp(z0 + .1f, z1 - .1f, (float)f / n);
      m.st = frame;
      const float t = nr ? .09f : .2f;
      for (float x : {-W, W}) m.bbox({x - t, F, z - t}, {x + t, eave, z + t}, 4);
      for (int i = 0; i < seg; i++) {
        const vec2 a = arc(i, 0), b = arc(i + 1, 0);
        m.quad({a.x, a.y - t, z + t}, {b.x, b.y - t, z + t}, {b.x, b.y + t, z + t}, {a.x, a.y + t, z + t}), m.quad({b.x, b.y - t, z - t}, {a.x, a.y - t, z - t}, {a.x, a.y + t, z - t}, {b.x, b.y + t, z - t});
        m.quad({a.x, a.y + t, z + t}, {b.x, b.y + t, z + t}, {b.x, b.y + t, z - t}, {a.x, a.y + t, z - t}), m.quad({b.x, b.y - t, z + t}, {a.x, a.y - t, z + t}, {a.x, a.y - t, z - t}, {b.x, b.y - t, z - t});
      }
    }
    m.st = frame;
    for (float x : {-W, W}) m.bbox({x - .11f, eave - .16f, z0}, {x + .11f, eave + .02f, z1}), m.bbox({x - .05f, F + 1.0f, z0}, {x + .05f, F + 1.08f, z1});
    MB &q = nr ? g : m;
    q.st = nr ? S(0xa8bcc0, M_PANE, .06f, 0, .16f) : S(0x9ab0b8, M_METAL, .2f, 0, .6f);
    for (int i = 0; i < seg; i++) {
      const vec2 a = arc(i, .1f), b = arc(i + 1, .1f);
      q.quad({a.x, a.y, z1}, {b.x, b.y, z1}, {b.x, b.y, z0}, {a.x, a.y, z0});
      if (!nr) q.quad({b.x, b.y, z1}, {a.x, a.y, z1}, {a.x, a.y, z0}, {b.x, b.y, z0});
    }
    q.quad({W, F, z1}, {W, F, z0}, {W, eave, z0}, {W, eave, z1}), q.quad({-W, F, z0}, {-W, F, z1}, {-W, eave, z1}, {-W, eave, z0});
    for (float x : {-1.f, 1.f}) solid({x * W - .1f, bottom, z0}, {x * W + .1f, eave, z1}, SF_METAL, true);
    // the front: a doorway four metres wide, the name over it, glass at its sides
    Turned t(*this, {0, F, out - s * .1f}, e ? PI : 0);
    const float D = 2.2f, H = 2.7f;
    m.st = frame;
    for (float x : {-D, D}) m.bbox({x - .08f, 0, -.08f}, {x + .08f, eave - F + .9f, .08f}, 4);
    m.st = S(0x2f9a84, M_PLAIN, .4f);
    m.bbox({-D - .3f, H, -.10f}, {D + .3f, H + .72f, .14f});
    if (nr) {
      m.st = S(0xffffff, M_SIGN, .4f, .35f, 0);
      m.quadUV({-2.3f, H + .08f, .155f}, {2.3f, H + .08f, .155f}, {2.3f, H + .64f, .155f}, {-2.3f, H + .64f, .155f}, ParisSigns::funicular);
      const mat4 keep = g.X;
      g.X = m.X;
      g.st = S(0xa8bcc0, M_PANE, .06f, 0, .16f);
      for (float x : {-1.f, 1.f}) { const float a = x > 0 ? D : -W, b = x > 0 ? W : -D; g.quad({a, 0, 0}, {b, 0, 0}, {b, eave - F, 0}, {a, eave - F, 0}); }
      g.X = keep;
      m.st = frame;
      for (float x : {-1.f, 1.f}) m.bbox({x > 0 ? D : -W, 1.0f, -.05f}, {x > 0 ? W : -D, 1.08f, .05f});
      // a bench and two ticket gates' worth of furniture against the glass
      m.st = wood(0x8a5c38);
      for (float x : {-4.6f, 4.6f}) m.bbox({x - .22f, .40f, -3.6f}, {x + .22f, .47f, -1.2f}), m.bbox({x - .18f, 0, -3.3f}, {x + .18f, .40f, -3.2f}, 4), m.bbox({x - .18f, 0, -1.6f}, {x + .18f, .40f, -1.5f}, 4);
    }
    for (float x : {-1.f, 1.f}) solid({x > 0 ? D : -W, bottom, out - s * .1f - .08f}, {x > 0 ? W : -D, eave, out - s * .1f + .08f}, SF_METAL, true), solid({x * 4.6f - .22f, F, std::min(out - s * 1.3f, out - s * 3.7f)}, {x * 4.6f + .22f, F + .47f, std::max(out - s * 1.3f, out - s * 3.7f)}, SF_WOOD);
    lamp({0, F + 3.6f, mid + s * 5}, vec3{1.f, .92f, .78f} * 5.f, 13), lamp({0, F + 3.4f, mid - s * 1}, vec3{1.f, .92f, .78f} * 3.f, 9);
    if (nr) m.st = S(0xfff2dc, M_GLOW, .5f, .35f), m.bbox({-.9f, 3.55f, -2.6f}, {.9f, 3.62f, -2.45f});
  }
  // broad steps down to the square, and one step up from the street above
  const float foot = 62.3f, z0 = U::Z0 + 7.8f;
  steps(-3.6f, 3.6f, z0, foot, std::min(ground(-3.6f, foot), ground(3.6f, foot)), U::Y0, 0, stone(0xc8c0b0, 0, 0));
  m.st = pale;
  for (float x : {-3.8f, 3.8f}) {  // a cheek beside them, sloping with them
    const float a = x - .2f, b = x + .2f, y0 = U::Y0 + .25f, y1 = ground(x, foot) + .35f, d = -13;
    m.quad({a, y1, foot}, {b, y1, foot}, {b, y0, z0}, {a, y0, z0}), m.quad({b, d, foot}, {b, d, z0}, {b, y0, z0}, {b, y1, foot}), m.quad({a, d, z0}, {a, d, foot}, {a, y1, foot}, {a, y0, z0}), m.quad({a, d, foot}, {b, d, foot}, {b, y1, foot}, {a, y1, foot});
    const vec3 w = at({x, 0, (z0 + foot) * .5f});
    if (nr) k.solid(SOL_WEDGE, {w.x, 0, w.z}, {(foot - z0) * .5f, 0, .2f}, yaw - PI / 2, base - 14, base + y1, base + y0, SF_CONCRETE, true);
  }
  const float up = U::Z1 - 7.8f;
  steps(-4.4f, 4.4f, up - 1.2f, up, std::min(ground(-4.4f, up - 1.2f), ground(4.4f, up - 1.2f)), U::Y1, 3, stone(0xc8c0b0, 0, 0));
  if (nr)  // lamps between the track and the stairs, as in the old photographs
    for (float z = 40; z > -52; z -= 15) { const vec2 w = s.world({-7.4f, z}); k.prop(PR_OLDLAMP, {w.x, paris().land(w.x, w.y) + CURB, w.y}, yaw); }
}
