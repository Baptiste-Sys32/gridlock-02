// The Arc de Triomphe on the Etoile: one block 44.8 by 22.2 by 49.5 m with a great arch through it and a smaller one across.
void arc() {
  const float W = 22.41f, D = 11.10f, H = 49.54f, w = 14.62f, sp = 21.88f, w2 = 8.44f, sp2 = 14.46f;
  const float fl = .020f;
  const Finish wall = stone(0xd0c6b2, .62f, fl), trim = carved(0xdad1bf, fl), relief = carved(0xcbc1ac, fl * 1.1f);
  m.st = wall;
  for (int e = 0; e < 2; e++) {
    {
      Turned t(*this, {0, 0, 0}, e * PI);
      pierced(-W, W, 0, H, D, 1, w, 0, sp);
    }
    Turned t(*this, {0, 0, 0}, PI / 2 + e * PI);
    pierced(-D, D, 0, H, W, 1, w2, 0, sp2);
    pierced(-D, D, 0, sp, -w * .5f, 1, w2, 0, sp2);  // the wall inside the great arch
    reveal(0, w2, 0, sp2, w * .5f, W);
  }
  reveal(0, w, 0, sp, -D, D, false, false);
  m.st = trim;
  if (nr)  // bands across the vault
    for (int i = 0; i < 5; i++) {
      const float z = -D + 2.2f + i * (2 * D - 4.4f) / 4;
      for (int j = 0; j < 14; j++) { const vec2 a = arch(j / 14.f, w - .5f, false), b = arch((j + 1) / 14.f, w - .5f, false); m.quad({a.x, sp + a.y, z - .45f}, {b.x, sp + b.y, z - .45f}, {b.x, sp + b.y, z + .45f}, {a.x, sp + a.y, z + .45f}); }
    }
  const std::vector<vec2> ring = Site::box(-W, -D, W, D);
  mould(ring, {{0, 0}, {.9f, 0}, {.9f, 1.5f}, {.45f, 2.1f}, {0, 2.2f}});           // the foot; the arches cut it below
  cornice(ring, 36.4f, 1.9f, 2.6f), mould(ring, {{0, 33.0f}, {.35f, 33.1f}, {.35f, 33.5f}, {0, 33.6f}});
  cornice(ring, 47.4f, 1.1f, 1.3f);
  mould(ring, {{.1f, 47.4f}, {.1f, 49.4f}, {.35f, 49.45f}, {.35f, 49.8f}, {0, 49.82f}});
  m.st = stone(0xb9b0a0, 1.2f, 0);
  m.quad({-W, H, D}, {W, H, D}, {W, H, -D}, {-W, H, -D});
  for (int e = 0; e < 2; e++)
    for (float s_ : {-1.f, 1.f}) {
      Turned t(*this, {0, 0, 0}, e * PI);
      const float c = s_ * (w * .5f + W) * .5f;
      m.st = trim;  // the string course at the spring of the great arch, the archivolt round it
      box({c - 7.54f, 20.9f, D}, {c + 7.54f, 21.9f, D + .55f}, 16);
      box({c - 5.4f, 23.4f, D}, {c + 5.4f, 24.0f, D + .3f}, 16), box({c - 5.4f, 30.2f, D}, {c + 5.4f, 30.8f, D + .3f}, 16);
      m.st = relief;  // the sculpture groups on the piers, taller than a house: a pedestal, a crowd, and a winged figure over it
      box({c - 4.2f, 2.0f, D}, {c + 4.2f, 7.4f, D + 1.9f}, 16 | 4);
      m.st = trim;
      box({c - 4.5f, 7.4f, D}, {c + 4.5f, 7.9f, D + 2.2f}, 16);
      m.st = relief;
      if (nr) {
        box({c - 3.7f, 7.9f, D}, {c + 3.7f, 16.4f, D + .35f}, 16 | 4);
        for (int i = 0; i < 6; i++) figure({c - 3.0f + i * 1.2f, 7.9f + (i & 1) * .5f, D + (i & 1 ? .8f : 1.45f)}, 5.2f + (i * 7 % 3) * .5f, (i - 2.5f) * -.25f, i % 3 == 2 ? RAISE : STAND);
        figure({c, 12.6f, D + .7f}, 6.2f, 0, WINGS);
        for (int i = 0; i < 9; i++) figure({c - 4.4f + i * 1.1f, 24.0f, D + .1f}, 5.0f + (i * 5 % 3) * .35f, (i - 4) * -.15f, i % 4 == 1 ? RAISE : STAND);  // the panel above
        figure({s_ * 7.9f, 25.6f, D - .1f}, 6.4f, s_ * -.7f, WINGS);  // a Victory in each corner over the arch
        m.st = trim;
        for (int i = 0; i < 4; i++) { const float x = s_ * (4.4f + i * 5.1f); box({x - .9f, 38.0f, D}, {x + .9f, 45.6f, D + .4f}, 16); m.cyl({x, 41.8f, D + .3f}, {x, 41.8f, D + .75f}, 1.35f, 1.2f, 12); }
      } else {
        box({c - 3.4f, 7.9f, D}, {c + 3.4f, 14.6f, D + 1.5f}, 16 | 4), box({c - 1.6f, 14.6f, D}, {c + 1.6f, 18.6f, D + 1.1f}, 16 | 4), box({c - 5.0f, 24.2f, D}, {c + 5.0f, 29.6f, D + .25f}, 16);
        m.st = trim;
        for (int i = 0; i < 4; i++) { const float x = s_ * (4.4f + i * 5.1f); box({x - 1.0f, 38.2f, D}, {x + 1.0f, 45.4f, D + .5f}, 16); }
      }
    }
  m.st = trim;
  for (int e = 0; e < 2; e++) {  // the archivolts of the two great fronts
    Turned t(*this, {0, 0, 0}, e * PI);
    const int n = nr ? 20 : 10;
    for (int j = 0; j < n; j++) {
      const vec2 a = arch((float)j / n, w, false), b = arch((j + 1.f) / n, w, false), A = a * 1.16f, B = b * 1.16f;
      m.quad({a.x, sp + a.y, D + .3f}, {b.x, sp + b.y, D + .3f}, {B.x, sp + B.y, D + .3f}, {A.x, sp + A.y, D + .3f}), m.quad({A.x, sp + A.y, D + .3f}, {B.x, sp + B.y, D + .3f}, {B.x, sp + B.y, D}, {A.x, sp + A.y, D});
    }
  }
  for (float x : {-1.f, 1.f})
    for (float z : {-1.f, 1.f}) {
      const float a = x * w * .5f, b = x * W, c = z * w2 * .5f, d = z * D;
      solid({std::min(a, b), -1, std::min(c, d)}, {std::max(a, b), H, std::max(c, d)});
    }
  solid({-W, sp + w * .5f, -D}, {W, H, D});
  for (float x : {-1.f, 1.f}) solid({x > 0 ? w * .5f : -W, sp2 + w2 * .5f, -w2 * .5f}, {x > 0 ? W : -w * .5f, H, w2 * .5f});
  // the grave of the Unknown Soldier with its flame, under the arch on the side of the Champs-Elysees
  if (nr) {
    m.st = S(0x55585c, M_PLAIN, .5f);
    box({-1.2f, 0, 4.2f}, {1.2f, .12f, 6.8f}, 4);
    m.st = S(0x6a5a30, M_METAL, .4f, 0, .6f);
    m.cyl({0, .10f, 6.2f}, {0, .22f, 6.2f}, .55f, .40f, 14);
    m.st = S(0xffa040, M_GLOW, .4f, .10f);
    m.cyl({0, .2f, 6.2f}, {.04f, .72f, 6.2f}, .11f, .01f, 6, false);
    lamp({0, 1.0f, 6.2f}, vec3{1, .55f, .2f} * 3, 9), lamp({0, 12, 0}, vec3{1, .74f, .42f} * 7, 30);
  }
}
