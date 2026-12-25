// ============================================================================
//  PARIS: WHAT STANDS ON THE PAVEMENTS
//     Part of struct Kit. Each stands on y = 0; +x is the way to the road, +z along the kerb. Sizes after the city's own drawings.
// ============================================================================
struct StreetArt {  // painted once, by ParisSigns
  vec4 press, menu, mail, phone, toilet, news, glass, show[4], grid;
};
inline static StreetArt sa;
static void paintStreet() {
  auto &A = gAtlas;
  sa.press = A.add(512, 256, [](Paint &p) {  // magazines on a rack
    static const unsigned C[] = {0xc8322a, 0xe8c23a, 0x2a5aa8, 0xf0ece0, 0x3a8a5a, 0xd86aa0, 0x20242a, 0xe07a2a, 0x7ab8d8};
    static const char *const T[] = {"LUTECE", "MODE", "AUTO", "CINE", "LE GRAND JOUR", "SPORT", "TELE", "JAZZ", "CUISINE", "VOYAGES"};
    p.all(0x2a2c2a);
    int k = 0;
    for (int y = 0; y < 4; y++)
      for (int x = 0; x < 11; x++, k++) {
        const float a = 6 + x * 46.f, b = 6 + y * 63.f;
        const unsigned c = C[(k * 5 + y * 3) % 9];
        p.fill(c, a, b, 41, 54);
        p.fill(C[(k * 7 + 4) % 9], a + 5, b + 6, 31, 27);
        p.text(T[(k * 3 + y) % 10], F_HELV, 11, a + 20, b + 45, c == 0xf0ece0 || c == 0xe8c23a ? 0xb02020 : 0xffffff, 37);
      }
  });
  sa.menu = A.add(160, 240, [](Paint &p) {
    p.all(0x6a4a2c);
    p.fill(0x20262a, 8, 8, 144, 224);
    p.text("TODAY", F_BRUSH, 34, 80, 206, 0xf4ecd0, 130);
    static const char *const L[] = {"ONION SOUP   4", "STEAK & CHIPS   9", "SOLE   11", "APPLE TART   4", "GLASS OF RED   2"};
    for (int i = 0; i < 5; i++) p.text(L[i], F_HELV, 15, 80, 166 - i * 32.f, i == 3 ? 0xf0c8a0 : 0xf4f0e4, 134);
  });
  sa.mail = A.add(200, 60, [](Paint &p) { p.all(0xf2c21a), p.text("LETTERS", F_HELV, 34, 100, 30, 0x1c3a7a, 184); });
  sa.phone = A.add(256, 48, [](Paint &p) { p.all(0x1f3f86), p.text("TELEPHONE", F_HELV, 32, 128, 24, 0xffffff, 236); });
  sa.toilet = A.add(256, 48, [](Paint &p) { p.all(0x3a4448), p.text("TOILETS", F_HELV, 32, 128, 24, 0xffffff, 220); });
  sa.news = A.add(384, 48, [](Paint &p) { p.all(0x17382a), p.text("NEWS  *  MAGAZINES", F_COPPER, 32, 192, 24, 0xe6c98a, 364); });
  sa.glass = A.add(160, 48, [](Paint &p) { p.all(0x1f6a44), p.text("BOTTLES", F_HELV, 32, 80, 24, 0xffffff, 146); });
  struct Show {
    unsigned back, ink, mark;
    const char *a, *b, *c;
  };
  static const Show S_[4] = {{0x7a1620, 0xf2dca0, 0xd8a83a, "GRAND CIRQUE", "LUTECE", "EVERY NIGHT AT 8"}, {0x16305a, 0xffffff, 0xe8c23a, "JAZZ", "A LA CAVE", "RUE DES TROIS CLEFS"},
                             {0xe8ddc2, 0x20242a, 0xb8302a, "LE MALADE", "IMPATIENT", "THEATRE DU MARAIS NOIR"}, {0x1c4a38, 0xf6ecc8, 0xe0702a, "AUTUMN", "SALON 2002", "PAINTERS OF TODAY"}};
  for (int i = 0; i < 4; i++)
    sa.show[i] = A.add(240, 360, [&](Paint &p) {
      const Show &s = S_[i];
      p.all(s.back);
      for (int k = 0; k < 9; k++) p.fill(k % 2 ? s.mark : s.ink, 24 + k * 21.f, 150 + 28 * sinf(k * 1.3f + i), 16, 44 + 22 * cosf(k * 2.1f + i * 2));
      p.fill(s.mark, 14, 108, 212, 5), p.fill(s.mark, 14, 252, 212, 5);
      p.text(s.a, F_FUTURA, 44, 120, 318, s.ink, 212), p.text(s.b, F_FUTURA, 44, 120, 276, s.ink, 212);
      p.text("OCTOBER 2002", F_HELV, 26, 120, 74, s.mark, 206), p.text(s.c, F_HELV, 18, 120, 36, s.ink, 212);
    });
}
static Finish iron(unsigned c = 0x1d3a2c) { return S(c, M_METAL, .5f, 0, .2f); }

void doubleBench() {  // green slats back to back on cast iron legs
  MB m = mb();
  m.st = S(0x2f5a40, M_WOOD, .55f);
  for (float s : {-1.f, 1.f}) {
    for (int i = 0; i < 4; i++) m.box({s * (.115f + i * .085f), .45f - i * .004f, 0}, {.036f, .016f, 1.12f});
    for (int i = 0; i < 3; i++) m.box({s * (.052f - i * .008f), .62f + i * .15f, 0}, {.014f, .055f, 1.12f});
  }
  m.st = iron(0x1c2e26);
  for (float z : {-.95f, .95f}) {
    m.box({0, .49f, z}, {.026f, .49f, .026f}, 4);
    m.box({0, .42f, z}, {.38f, .018f, .022f});
    for (float s : {-1.f, 1.f}) m.quad({s * .10f, .06f, z - .02f}, {s * .10f, .06f, z + .02f}, {s * .35f, .42f, z + .02f}, {s * .35f, .42f, z - .02f}), m.box({s * .20f, .03f, z}, {.18f, .03f, .03f}, 4);
  }
  solid(SOL_BOX, {0, 0, 0}, {.40f, 0, 1.12f}, 0, 0, .46f, .46f, SF_WOOD, true);
  rail({{.39f, .47f, -1.12f}, {.39f, .47f, 1.12f}}, SF_WOOD, "Park Bench");
  rail({{-.39f, .47f, 1.12f}, {-.39f, .47f, -1.12f}}, SF_WOOD, "Park Bench");
}
void bagBin() {  // the bin of 2002: nothing but a hoop and a see-through bag, so that everybody sees what is in it
  MB m = mb(), g(&glass);
  m.st = iron(0x2c4a3a);
  m.cyl({-.27f, 0, 0}, {-.27f, 1.02f, 0}, .032f, .032f, 8);
  m.cyl({-.27f, 0, 0}, {-.27f, .05f, 0}, .10f, .06f, 8);
  std::vector<vec3> h;
  for (int i = 0; i <= 12; i++) h.push_back({cosf(i * TAU / 12) * .235f, .88f, sinf(i * TAU / 12) * .235f});
  m.tube(h, .016f, 5);
  m.box({-.25f, .88f, 0}, {.03f, .02f, .05f});
  g.st = S(0x4a9a5c, M_PANE, .35f);
  g.cyl({0, .16f, 0}, {.0f, .30f, 0}, .12f, .20f, 9, false), g.cyl({0, .30f, 0}, {0, .87f, 0}, .20f, .225f, 9, false);
  Rng r(5);
  static const unsigned C[] = {0xe8e4d8, 0xc83a2a, 0x3a6ab0, 0xd8b84a, 0xb8a888};
  for (int i = 0; i < 7; i++) {
    m.st = S(C[i % 5], M_PLAIN, .8f);
    m.box({r.r(-.09f, .09f), .24f + i * .035f, r.r(-.09f, .09f)}, {r.r(.03f, .08f), r.r(.02f, .06f), r.r(.03f, .08f)});
  }
  solid(SOL_CYL, {-.04f, 0, 0}, {.25f, 0, .25f}, 0, 0, .95f, .95f, SF_METAL, true);
}
void cabinet() {  // electricity
  MB m = mb();
  m.st = S(0xa8a49a, M_PLAIN, .9f);
  m.box({0, .05f, 0}, {.21f, .05f, .64f}, 4);
  m.st = S(0x7d8c80, M_METAL, .55f, 0, .1f);
  m.roundBox({0, .69f, 0}, {.18f, .59f, .60f}, .02f);
  m.st = S(0x6f7e73, M_METAL, .55f, 0, .1f);
  m.box({0, 1.295f, 0}, {.21f, .02f, .63f});
  for (float x : {-.184f, .184f}) {
    m.st = S(0x3c4640, M_METAL, .6f);
    m.box({x, .68f, 0}, {.002f, .54f, .006f}), m.box({x, .74f, .07f}, {.012f, .07f, .014f});
    for (float z : {-.31f, .31f})
      for (int i = 0; i < 4; i++) m.box({x, 1.04f + i * .035f, z}, {.004f, .008f, .17f});
    m.st = S(0xe8c81a, M_PLAIN, .6f);
    const float o = x > 0 ? .006f : -.006f;
    m.quad({x + o, .84f, -.42f}, {x + o, .84f, -.22f}, {x + o, 1.0f, -.32f}, {x + o, 1.0f, -.32f});
  }
  solid(SOL_BOX, {0, 0, 0}, {.21f, 0, .63f}, 0, 0, 1.31f, 1.31f, SF_METAL, true);
}
static constexpr float ARM = 2.42f, BULB = 8.36f, OLD_BULB = 4.12f;
void parisLamp() {  // brown, with a curved arm: the usual one since about 1970
  MB m = mb();
  m.st = S(0x33291f, M_METAL, .5f, 0, .2f);
  m.cyl({0, 0, 0}, {0, .9f, 0}, .135f, .125f, 10), m.cyl({0, .9f, 0}, {0, 1.0f, 0}, .125f, .085f, 10);
  m.cyl({0, 1.0f, 0}, {0, 7.5f, 0}, .085f, .055f, 9, false);
  std::vector<vec3> a;
  for (int i = 0; i <= 8; i++) a.push_back({(1 - cosf(i * PI / 16)) * 2.2f, 7.5f + sinf(i * PI / 16) * 1.05f, 0});
  m.tube(a, .042f, 7);
  m.ball({ARM, 8.52f, 0}, {.40f, .10f, .17f}, 12, 6);
  m.st = S(0xffe6bc, M_GLOW, .5f, .5f);
  m.ball({ARM, 8.47f, 0}, {.30f, .09f, .125f}, 10, 5);
  solid(SOL_CYL, {0, 0, 0}, {.13f, 0, .13f}, 0, 0, 7.4f, 7.4f, SF_METAL, true);
}
void oldLamp() {  // cast iron, with a glass lantern
  MB m = mb();
  m.st = iron(0x20382e);
  m.cyl({0, 0, 0}, {0, .16f, 0}, .24f, .22f, 8), m.cyl({0, .16f, 0}, {0, .62f, 0}, .17f, .12f, 8), m.cyl({0, .62f, 0}, {0, .72f, 0}, .15f, .13f, 10);
  m.cyl({0, .72f, 0}, {0, 1.25f, 0}, .10f, .075f, 10, false), m.cyl({0, 1.25f, 0}, {0, 1.33f, 0}, .10f, .10f, 10), m.cyl({0, 1.33f, 0}, {0, 3.42f, 0}, .062f, .045f, 9, false);
  m.cyl({0, 3.42f, 0}, {0, 3.55f, 0}, .09f, .06f, 10), m.cyl({0, 3.55f, 0}, {0, 3.72f, 0}, .04f, .10f, 8);
  m.box({0, 3.30f, 0}, {.018f, .018f, .34f});  // the bar for the lamplighter's ladder
  auto ring = [&](float y, float h, float w) {
    m.box({0, y, w}, {w + h, h, h}), m.box({0, y, -w}, {w + h, h, h}), m.box({w, y, 0}, {h, h, w - h}), m.box({-w, y, 0}, {h, h, w - h});
  };
  ring(3.74f, .016f, .135f), ring(4.36f, .02f, .225f);
  for (float x : {-1.f, 1.f})
    for (float z : {-1.f, 1.f}) m.cyl({x * .135f, 3.74f, z * .135f}, {x * .225f, 4.36f, z * .225f}, .012f, .012f, 4, false);
  m.cyl({0, 4.36f, 0}, {0, 4.58f, 0}, .345f, .10f, 4, false), m.cyl({0, 4.58f, 0}, {0, 4.70f, 0}, .10f, .11f, 8), m.ball({0, 4.77f, 0}, {.045f, .08f, .045f}, 6, 4);
  m.st = S(0xffe2b4, M_GLOW, .5f, .42f);
  m.cyl({0, 3.76f, 0}, {0, 4.35f, 0}, .165f, .285f, 4, false);
  solid(SOL_CYL, {0, 0, 0}, {.17f, 0, .17f}, 0, 0, 4.6f, 4.6f, SF_METAL, true);
}
void bollards() {  // three of the brown posts that keep cars off the pavement
  MB m = mb();
  m.st = S(0x3a2c24, M_METAL, .5f, 0, .15f);
  for (float z : {-1.5f, 0.f, 1.5f}) {
    m.cyl({0, 0, z}, {0, .70f, z}, .038f, .038f, 7, false), m.cyl({0, 0, z}, {0, .04f, z}, .075f, .05f, 7);
    m.ball({0, .75f, z}, {.052f, .052f, .052f}, 8, 5);
    solid(SOL_CYL, {0, 0, z}, {.05f, 0, .05f}, 0, 0, .80f, .80f, SF_METAL, true);
  }
}
void postBox() {
  MB m = mb();
  m.st = S(0x3c4044, M_METAL, .6f);
  m.box({0, .13f, 0}, {.14f, .13f, .20f}, 4);
  m.st = S(0xf2c21a, M_METAL, .45f, 0, .1f);
  m.roundBox({0, .80f, 0}, {.21f, .54f, .29f}, .035f);
  m.box({-.02f, 1.35f, 0}, {.25f, .025f, .32f});
  for (float s : {-1.f, 1.f}) {
    m.st = S(0x20242a, M_PLAIN, .6f);
    for (float z : {-.135f, .135f}) m.box({s * .211f, 1.12f, z}, {.004f, .016f, .095f});
    decal(m, {s * .216f, 1.17f, s * .20f}, {0, 0, -s * .40f}, {0, .12f, 0}, sa.mail);
    m.st = S(0xffffff, M_PLAIN, .6f);
    m.box({s * .212f, .84f, 0}, {.003f, .09f, .13f});
    m.st = S(0x1c3a7a, M_PLAIN, .6f);
    m.box({s * .212f, .52f, 0}, {.003f, .02f, .24f});
  }
  solid(SOL_BOX, {0, 0, 0}, {.22f, 0, .30f}, 0, 0, 1.37f, 1.37f, SF_METAL, true);
}
void phoneBox() {
  MB m = mb(), g(&glass);
  m.st = S(0xa9aeb0, M_METAL, .4f, 0, .5f);
  for (float x : {-.43f, .43f})
    for (float z : {-.43f, .43f}) m.box({x, 1.08f, z}, {.022f, 1.08f, .022f}, 4 | 8);
  m.box({0, .02f, 0}, {.45f, .02f, .45f}, 4), m.roundBox({0, 2.24f, 0}, {.47f, .10f, .47f}, .03f);
  for (float y : {.16f, 1.12f}) m.box({0, y, .43f}, {.41f, .015f, .012f}), m.box({0, y, -.43f}, {.41f, .015f, .012f}), m.box({-.43f, y, 0}, {.012f, .015f, .41f});
  for (int i = 0; i < 4; i++) {
    const float a = i * PI / 2;
    const vec3 n = yawDir(a), r{n.z, 0, -n.x};
    decal(m, n * .474f - r * .40f + vec3{0, 2.165f, 0}, r * .80f, {0, .15f, 0}, sa.phone, .12f);
  }
  m.st = S(0x8c9296, M_METAL, .4f, 0, .4f);
  m.box({-.33f, 1.35f, 0}, {.08f, .36f, .19f});
  m.st = S(0x23407c, M_PLAIN, .5f);
  m.box({-.24f, 1.55f, 0}, {.012f, .10f, .16f});
  m.st = S(0x17191b, M_RUBBER, .5f);
  m.roundBox({-.22f, 1.32f, .13f}, {.03f, .12f, .03f}, .012f), m.box({-.245f, 1.30f, -.03f}, {.006f, .07f, .07f});
  m.st = S(0x8c9296, M_METAL, .4f, 0, .4f);
  m.box({-.26f, .98f, 0}, {.14f, .015f, .30f});
  g.st = S(0x9ab0b0, M_PANE, .08f);
  g.quad({-.42f, .05f, .43f}, {.42f, .05f, .43f}, {.42f, 2.14f, .43f}, {-.42f, 2.14f, .43f});
  g.quad({.42f, .05f, -.43f}, {-.42f, .05f, -.43f}, {-.42f, 2.14f, -.43f}, {.42f, 2.14f, -.43f});
  g.quad({-.43f, .05f, -.42f}, {-.43f, .05f, .42f}, {-.43f, 2.14f, .42f}, {-.43f, 2.14f, -.42f});
  solid(SOL_BOX, {-.10f, 0, 0}, {.36f, 0, .46f}, 0, 0, 2.3f, 2.3f, SF_METAL, true);
}
void newsKiosk() {  // green, with a scaled dome; the papers face the houses
  MB m = mb();
  m.st = iron(0x1f4232);
  m.box({0, .07f, 0}, {.88f, .07f, 1.42f}, 4);
  m.box({.62f, 1.25f, 0}, {.20f, 1.11f, 1.36f}, 4), m.box({-.05f, 1.25f, 1.18f}, {.48f, 1.11f, .18f}, 4), m.box({-.05f, 1.25f, -1.18f}, {.48f, 1.11f, .18f}, 4);
  for (float z : {-1.38f, 1.38f})
    for (float x : {-.82f, .82f}) m.cyl({x, .14f, z}, {x, 2.36f, z}, .05f, .045f, 7, false);
  m.box({0, 2.42f, 0}, {.98f, .06f, 1.54f}), m.box({0, 2.62f, 0}, {.90f, .15f, 1.46f}), m.box({0, 2.79f, 0}, {1.00f, .03f, 1.56f});
  for (int i = 0; i < 4; i++) {  // the dome, in four steps over an oblong
    static const float W[5] = {.92f, .84f, .64f, .36f, .12f}, Y[5] = {2.82f, 3.02f, 3.20f, 3.32f, 3.38f};
    const float a = W[i], b = W[i + 1], y = Y[i], e = Y[i + 1], c = a + .54f, d = b + .54f;
    m.quad({a, y, c}, {a, y, -c}, {b, e, -d}, {b, e, d}), m.quad({-a, y, -c}, {-a, y, c}, {-b, e, d}, {-b, e, -d});
    m.quad({-a, y, c}, {a, y, c}, {b, e, d}, {-b, e, d}), m.quad({a, y, -c}, {-a, y, -c}, {-b, e, -d}, {b, e, -d});
  }
  m.cyl({0, 3.36f, 0}, {0, 3.44f, 0}, .10f, .05f, 8), m.ball({0, 3.52f, 0}, {.06f, .09f, .06f}, 7, 5);
  for (float s : {-1.f, 1.f}) {
    decal(m, {s * .906f, 2.50f, s * 1.0f}, {0, 0, -s * 2.0f}, {0, .24f, 0}, sa.news);
    decal(m, {-s * .60f, .30f, s * 1.366f}, {s * 1.05f, 0, 0}, {0, 1.95f, 0}, sa.show[s > 0 ? 0 : 3]);
  }
  for (int i = 0; i < 2; i++) decal(m, {.826f, .34f, 1.26f - i * 1.32f}, {0, 0, -1.2f}, {0, 1.85f, 0}, sa.show[1 + i]);
  m.st = S(0x1a1c1a, M_PLAIN, .9f);
  m.box({.40f, 1.3f, 0}, {.02f, 1.0f, 1.0f});
  m.st = S(0x6a4a30, M_WOOD, .7f);
  m.box({-.34f, .52f, 0}, {.30f, .38f, 1.0f}, 4);
  decal(m, {-.648f, .16f, -.98f}, {0, 0, 1.96f}, {0, .70f, 0}, sa.press);
  decal(m, {-.60f, .92f, -.98f}, {0, 0, 1.96f}, {.40f, .30f, 0}, sa.press);
  decal(m, {.374f, 1.32f, -.98f}, {0, 0, 1.96f}, {0, .92f, 0}, sa.press, .1f);
  for (float s : {-1.f, 1.f}) decal(m, {s > 0 ? -.52f : .38f, 1.0f, s * .996f}, {s > 0 ? .90f : -.90f, 0, 0}, {0, 1.2f, 0}, {sa.press.x, sa.press.y, lerp(sa.press.x, sa.press.z, .5f), sa.press.w}, .1f);
  m.st = S(0xffe8c0, M_GLOW, .5f, .5f);
  m.box({-.1f, 2.34f, 0}, {.05f, .02f, .8f});
  solid(SOL_BOX, {.04f, 0, 0}, {.86f, 0, 1.42f}, 0, 0, 2.8f, 2.8f, SF_METAL);
}
void posterColumn() {
  MB m = mb();
  m.st = iron();
  m.cyl({0, 0, 0}, {0, .22f, 0}, .80f, .78f, 16), m.cyl({0, .22f, 0}, {0, .74f, 0}, .72f, .70f, 16, false), m.cyl({0, .74f, 0}, {0, .82f, 0}, .75f, .73f, 16);
  m.cyl({0, .82f, 0}, {0, 3.74f, 0}, .675f, .675f, 16, false);
  m.cyl({0, 3.74f, 0}, {0, 3.90f, 0}, .72f, .80f, 16, false), m.cyl({0, 3.90f, 0}, {0, 4.02f, 0}, .98f, .98f, 6), m.cyl({0, 4.02f, 0}, {0, 4.22f, 0}, .92f, .74f, 16, false);
  m.ball({0, 4.20f, 0}, {.72f, .62f, .72f}, 14, 8), m.cyl({0, 4.78f, 0}, {0, 4.95f, 0}, .11f, .05f, 8), m.ball({0, 5.02f, 0}, {.06f, .12f, .06f}, 6, 5);
  for (int i = 0; i < 16; i++) {  // the posters go round it
    const float a = i * TAU / 16, b = a + TAU / 16, R_ = .683f;
    const vec4 q = sa.show[i / 4];
    const float u0 = lerp(q.x, q.z, 1 - (i % 4) / 4.f), u1 = lerp(q.x, q.z, 1 - (i % 4 + 1) / 4.f);
    m.st = S(0xffffff, M_SIGN, .6f, .02f, 1);
    m.quadUV({cosf(b) * R_, .90f, sinf(b) * R_}, {cosf(a) * R_, .90f, sinf(a) * R_}, {cosf(a) * R_, 3.68f, sinf(a) * R_}, {cosf(b) * R_, 3.68f, sinf(b) * R_}, {u1, q.y, u0, q.w});
  }
  solid(SOL_CYL, {0, 0, 0}, {.74f, 0, .74f}, 0, 0, 4.1f, 4.1f, SF_METAL);
}
void wallaceFountain() {  // drinking water under four iron women
  MB m = mb();
  m.st = iron(0x14402e);
  m.cyl({0, 0, 0}, {0, .12f, 0}, .52f, .50f, 8), m.cyl({0, .12f, 0}, {0, .24f, 0}, .42f, .36f, 8), m.cyl({0, .24f, 0}, {0, .78f, 0}, .26f, .30f, 8, false);
  m.cyl({0, .78f, 0}, {0, .92f, 0}, .40f, .44f, 8);
  for (int i = 0; i < 4; i++) {
    const float a = PI / 4 + i * PI / 2;
    const vec3 p = yawDir(a) * .29f, e = yawDir(a) * .05f;
    m.cyl(p + vec3{0, .92f, 0}, p + vec3{0, 1.38f, 0}, .085f, .055f, 7, false), m.cyl(p + vec3{0, 1.38f, 0}, p + vec3{0, 1.62f, 0}, .055f, .075f, 7, false);
    m.ball(p + vec3{0, 1.72f, 0}, {.046f, .06f, .046f}, 7, 5);
    m.cyl(p + vec3{0, 1.60f, 0} + e, p + e * .5f + vec3{0, 1.86f, 0}, .022f, .020f, 5, false);
    m.box(yawDir(a + PI / 4) * .27f + vec3{0, .48f, 0}, {.05f, .14f, .05f});
  }
  m.cyl({0, 1.84f, 0}, {0, 1.94f, 0}, .40f, .44f, 8), m.cyl({0, 1.94f, 0}, {0, 2.16f, 0}, .39f, .20f, 12, false), m.cyl({0, 2.16f, 0}, {0, 2.24f, 0}, .20f, .08f, 10), m.cyl({0, 2.24f, 0}, {0, 2.44f, 0}, .035f, .01f, 6);
  m.st = S(0xc8dcdc, M_PLAIN, .1f);
  m.cyl({0, .925f, 0}, {0, 1.84f, 0}, .010f, .008f, 5, false), m.cyl({0, .915f, 0}, {0, .925f, 0}, .24f, .24f, 10);
  solid(SOL_CYL, {0, 0, 0}, {.44f, 0, .44f}, 0, 0, 2.2f, 2.2f, SF_METAL);
}
static void cafeChair(MB &m, vec3 p, unsigned weave) {  // cane and rattan, facing +x
  m.st = S(weave, M_CLOTH, .7f);
  m.box(p + vec3{0, .45f, 0}, {.20f, .018f, .20f});
  m.quad(p + vec3{-.20f, .47f, .19f}, p + vec3{-.20f, .47f, -.19f}, p + vec3{-.27f, .88f, -.17f}, p + vec3{-.27f, .88f, .17f});
  m.st = S(0xa87a48, M_WOOD, .5f);
  for (float z : {-.185f, .185f}) {
    m.cyl(p + vec3{-.17f, 0, z}, p + vec3{-.20f, .45f, z}, .014f, .014f, 4, false), m.cyl(p + vec3{-.20f, .45f, z}, p + vec3{-.275f, .90f, z * .92f}, .014f, .014f, 4, false);
    m.cyl(p + vec3{.17f, 0, z}, p + vec3{.17f, .45f, z}, .014f, .014f, 4, false);
  }
  m.box(p + vec3{-.275f, .90f, 0}, {.014f, .014f, .175f});
}
static constexpr float SEAT_X = -.36f, SEAT_Z = .32f;
void cafeSet(bool shade) {  // a round table and two chairs that look at the street
  MB m = mb();
  m.st = S(shade ? 0xd8d4c8 : 0x5a2c22, M_STONE, .3f, 0, 1);
  m.cyl({.18f, .705f, 0}, {.18f, .73f, 0}, .30f, .30f, 14);
  m.st = S(0xb8944a, M_METAL, .35f, 0, .8f);
  m.cyl({.18f, .70f, 0}, {.18f, .728f, 0}, .308f, .308f, 14, false);
  m.st = iron(0x1a1c1e);
  m.cyl({.18f, .03f, 0}, {.18f, .70f, 0}, .024f, .024f, 6, false), m.cyl({.18f, 0, 0}, {.18f, .035f, 0}, .21f, .17f, 10);
  for (float s : {-1.f, 1.f}) cafeChair(m, {SEAT_X, 0, s * SEAT_Z}, shade ? 0x4a7a58 : 0xb89868);
  m.st = S(0xf2efe8, M_PLAIN, .3f);
  m.cyl({.10f, .735f, .12f}, {.10f, .745f, .12f}, .062f, .068f, 9), m.cyl({.10f, .745f, .12f}, {.10f, .80f, .12f}, .024f, .034f, 8, false);
  m.st = S(0xc89a2a, M_PLAIN, .15f);
  m.cyl({.20f, .73f, -.14f}, {.20f, .87f, -.14f}, .024f, .032f, 8);
  m.st = S(0x20242a, M_PLAIN, .5f);
  m.cyl({.32f, .73f, .02f}, {.32f, .755f, .02f}, .045f, .05f, 8);
  if (shade) {
    m.st = S(0xe8e2d2, M_METAL, .5f);
    m.cyl({.18f, .73f, 0}, {.18f, 2.62f, 0}, .02f, .02f, 6, false);
    m.st = S(0x7a2430, M_CLOTH, .9f);
    m.cyl({.18f, 2.16f, 0}, {.18f, 2.62f, 0}, 1.22f, .03f, 8, false);
  }
  solid(SOL_CYL, {.18f, 0, 0}, {.30f, 0, .30f}, 0, 0, .73f, .73f, SF_METAL, true);
  solid(SOL_BOX, {SEAT_X, 0, 0}, {.22f, 0, .52f}, 0, 0, .46f, .46f, SF_WOOD, true);
}
void wheelieBins() {  // out for the dustmen: green, one with a yellow lid for paper and tins
  MB m = mb();
  Rng r(9);
  for (int i = 0; i < 3; i++) {
    const float z = -.72f + i * .72f, x = r.r(-.05f, .05f);
    const mat4 X = m.X;
    m.X = X * mAt({x, 0, z}, r.r(-.12f, .12f));
    m.st = S(0x1f5436, M_PLAIN, .55f);
    const float a = .24f, b = .30f, y = .12f, t = .98f;
    m.quad({a, y, a}, {a, y, -a}, {b, t, -b}, {b, t, b}), m.quad({-a, y, -a}, {-a, y, a}, {-b, t, b}, {-b, t, -b}), m.quad({-a, y, a}, {a, y, a}, {b, t, b}, {-b, t, b}), m.quad({a, y, -a}, {-a, y, -a}, {-b, t, -b}, {b, t, -b});
    m.box({.20f, .06f, 0}, {.04f, .06f, .22f}, 4);  // it stands on its front edge
    m.box({0, .99f, 0}, {.32f, .02f, .31f});
    m.st = S(i == 1 ? 0xe8c02a : 0x1f5436, M_PLAIN, .5f);
    m.quad({-.33f, 1.10f, .31f}, {.34f, 1.02f, .31f}, {.34f, 1.02f, -.31f}, {-.33f, 1.10f, -.31f});
    m.quad({.34f, 1.0f, .31f}, {.34f, 1.0f, -.31f}, {.34f, 1.03f, -.31f}, {.34f, 1.03f, .31f});
    m.box({-.36f, 1.04f, 0}, {.02f, .02f, .24f});
    m.st = S(0x17191b, M_RUBBER, .7f);
    for (float s : {-.24f, .24f}) m.cyl({-.25f, .10f, s - .03f}, {-.25f, .10f, s + .03f}, .10f, .10f, 9);
    m.X = X;
  }
  solid(SOL_BOX, {0, 0, 0}, {.32f, 0, 1.03f}, 0, 0, 1.05f, 1.05f, SF_WOOD, true);
}
void toiletCabin() {  // grey and ribbed, rounded at both ends
  MB m = mb();
  m.st = S(0x9a968c, M_PLAIN, .8f);
  const int n = 20;
  auto at = [&](int i, float g) {
    const float a = i * TAU / n, c = cosf(a), s = sinf(a);
    return vec3{sgn(c) * powf(fabsf(c), .62f) * (.80f + g), 0, sgn(s) * powf(fabsf(s), .62f) * (1.12f + g)};
  };
  auto belt = [&](float y, float e, float g, float h) {
    for (int i = 0; i < n; i++) m.quad(at(i + 1, g) + vec3{0, y, 0}, at(i, g) + vec3{0, y, 0}, at(i, h) + vec3{0, e, 0}, at(i + 1, h) + vec3{0, e, 0});
  };
  belt(.12f, 2.2f, 0, 0);
  for (int i = 0; i < n; i++)
    if (i % 5) m.box(at(i, .012f) + vec3{0, 1.16f, 0}, {.012f, 1.02f, .012f}, 4 | 8);
  m.st = S(0x5e625e, M_PLAIN, .7f);
  belt(0, .12f, .05f, .05f), belt(2.2f, 2.42f, .06f, .06f), belt(2.42f, 2.52f, .06f, -.30f);
  for (int i = 1; i + 1 < n; i++) m.quad(at(0, -.30f) + vec3{0, 2.52f, 0}, at(i + 1, -.30f) + vec3{0, 2.52f, 0}, at(i, -.30f) + vec3{0, 2.52f, 0}, at(i, -.30f) + vec3{0, 2.52f, 0});
  m.st = S(0xb4b8b6, M_METAL, .4f, 0, .5f);
  for (float s : {-1.f, 1.f}) m.box({s * .806f, 1.14f, 0}, {.012f, 1.0f, .40f}, 4);
  for (float s : {-1.f, 1.f}) decal(m, {s * .872f, 2.225f, s * .55f}, {0, 0, -s * 1.1f}, {0, .18f, 0}, sa.toilet, .25f);
  m.st = S(0x2ac060, M_GLOW, .5f, .3f);
  m.box({-.82f, 1.3f, .50f}, {.008f, .03f, .03f});
  solid(SOL_BOX, {0, 0, 0}, {.80f, 0, 1.12f}, 0, 0, 2.5f, 2.5f, SF_CONCRETE);
}
void bottleBank() {
  MB m = mb();
  m.st = S(0x1c5a3a, M_PLAIN, .5f);
  m.cyl({0, 0, 0}, {0, 1.20f, 0}, .70f, .66f, 14, false), m.cyl({0, 1.20f, 0}, {0, 1.62f, 0}, .66f, .42f, 14, false), m.cyl({0, 1.62f, 0}, {0, 1.76f, 0}, .42f, .10f, 14);
  m.st = S(0x17191b, M_PLAIN, .8f);
  for (int i = 0; i < 4; i++) {
    const vec3 d = yawDir(i * PI / 2 + .3f);
    m.cyl(d * .50f + vec3{0, 1.36f, 0}, d * .61f + vec3{0, 1.40f, 0}, .11f, .11f, 9);
  }
  for (float s : {-1.f, 1.f}) decal(m, {s * .70f, .62f, s * .38f}, {0, 0, -s * .76f}, {-s * .012f, .22f, 0}, sa.glass);
  solid(SOL_CYL, {0, 0, 0}, {.68f, 0, .68f}, 0, 0, 1.6f, 1.6f, SF_METAL, true);
}
// ---- trees: each kind is made once, ten metres tall, and stretched to the size of the one that stands there ----
struct TreeLook {
  float wide, foot, low;  // radius of the crown, height of its lowest leaves, its form: 0 a ball, 1 a cone
  unsigned leaf[4];       // the end of October
  unsigned bark;
};
static const TreeLook &treeLook(int k) {
  static const TreeLook T[TREE_KINDS] = {{3.6f, 3.0f, .1f, {0xa89636, 0x97903a, 0x9c7830, 0xb49c40}, 0x8b8570}, {3.4f, 2.8f, .3f, {0xa2602c, 0x8c5a2c, 0xb07434, 0x7c5a30}, 0x4c4036},
                                         {3.0f, 2.5f, .45f, {0xc4a43c, 0xb0983a, 0xa88a34, 0x9a9440}, 0x4a4138}, {3.4f, 2.6f, .15f, {0xc0822e, 0xb0692a, 0xb8962f, 0xa0572a}, 0x514538},
                                         {3.3f, 2.9f, .1f, {0x8f9840, 0x9ea046, 0xa89e3e, 0x7f8c3a}, 0x453c32}, {3.6f, 2.6f, .1f, {0xa85030, 0x96442c, 0xb86a34, 0xa87c3a}, 0x4e352c},
                                         {1.1f, 1.0f, .2f, {0xb09c3a, 0xa09640, 0xbca640, 0x8e8c3a}, 0x5a5044}, {2.4f, 1.2f, .9f, {0x2f4a34, 0x3a5638, 0x28422e, 0x44603c}, 0x4a382c}};
  return T[k];
}
// Half the width of the crown at height t (0 its foot, 1 its top), as a share of its widest.
static float girth(const TreeLook &l, float t) {
  const float w = .5f - .32f * l.low, q = t < w ? (w - t) / w : (t - w) / (1 - w), ball = sqrtf(std::max(0.f, 1 - q * q));
  return lerp(ball, t < w ? ball : 1 - q, l.low);
}
void leafCard(MB &m, vec3 c, vec3 u, vec3 w, vec3 n, vec3 col, float par, vec2 o) {
  m.st = S(col, M_LEAF, .85f, 0, par);
  const vec3 a = norm(u) * .4f, b = norm(w) * .4f;
  const uint32_t v = m.vert(c - u - w, norm(n - a - b), o);
  m.vert(c + u - w, norm(n + a - b), o + vec2{1, 0}), m.vert(c + u + w, norm(n + a + b), o + vec2{1, 1}), m.vert(c - u + w, norm(n - a + b), o + vec2{0, 1});
  m.tri(v, v + 1, v + 2), m.tri(v, v + 2, v + 3);
}
void parisTree(int k) {
  const TreeLook &l = treeLook(k);
  Rng r(100 + k * 7);
  MB m = mb();
  const float top = 9.9f, span = top - l.foot;
  m.st = S(l.bark, M_WOOD, .9f, 0, 1);
  float rad = k == 6 || k == 5 ? .13f : .19f;
  std::vector<vec3> knot;
  m.cyl({0, -.1f, 0}, {0, .35f, 0}, rad * 1.5f, rad, 8, false);
  vec3 p{0, .35f, 0};
  const float rise = l.foot + span * .62f;
  for (int i = 0; i < 4; i++) {
    const vec3 q{p.x + r.r(-.10f, .10f), .35f + (rise - .35f) * (i + 1) / 4.f, p.z + r.r(-.10f, .10f)};
    m.cyl(p, q, rad, rad * .74f, 7, false);
    rad *= .74f, p = q;
    if (q.y > l.foot * .8f) knot.push_back(q);
  }
  const int limbs = k == 6 || k == 7 ? 4 : 8;
  for (int b = 0; b < limbs; b++) {
    const float a = TAU * b / limbs + r.r(-.3f, .3f), t = r.r(.22f, .72f), g = girth(l, t) * l.wide * .72f;
    const vec3 s = knot[b % knot.size()] - vec3{0, r.r(0, .5f), 0}, e{cosf(a) * g, l.foot + span * t, sinf(a) * g}, c = (s + e) * .5f - vec3{0, r.r(.1f, .4f), 0};
    m.st = S(l.bark, M_WOOD, .9f, 0, 1);
    m.cyl(s, c, .062f, .042f, 5, false), m.cyl(c, e, .042f, .016f, 4, false);
  }
  // tufts, each a small crown on two crossed cards, then single leaves over them
  const int tufts = k == 6 ? 16 : k == 7 ? 24 : 26, cards = k == 6 ? 70 : k == 7 ? 60 : 130;
  auto spot = [&](float in, vec3 &n) {
    const float t = r.r(.06f, .96f), a = r.r(0, TAU), g = girth(l, t) * l.wide * in;
    n = norm(vec3{cosf(a), (t - .42f) * 1.5f, sinf(a)});
    return vec3{cosf(a) * g, l.foot + span * t, sinf(a) * g};
  };
  const float size = k == 6 ? .85f : l.wide * .40f;
  for (int i = 0; i < tufts; i++) {
    vec3 n;
    const vec3 c = spot(i % 4 ? .66f : .25f, n), col = rgb(l.leaf[r.i(4)]) * r.r(.82f, 1.1f);
    const float a = r.r(0, PI), s = size * r.r(.85f, 1.2f);
    for (int q = 0; q < 2; q++) {
      const vec3 u{cosf(a + q * PI * .5f), 0, sinf(a + q * PI * .5f)}, w = norm(vec3{r.r(-.25f, .25f), 1, r.r(-.25f, .25f)});
      leafCard(m, c, u * s, w * (s * .86f), n, col, .5f, {(float)r.i(4), 0});
    }
  }
  for (int i = 0; i < cards; i++) {
    vec3 n;
    const vec3 c = spot(r.r(.82f, 1.02f), n), f = norm(n + r.dir() * .6f), u = norm(cross(f, r.dir())), w = cross(f, u), col = rgb(l.leaf[r.i(4)]) * r.r(.85f, 1.2f);
    const float s = r.r(.24f, .40f) * (k == 6 ? .8f : 1);
    leafCard(m, c, u * s, w * s, n, col, 0, {(float)r.i(9), (float)r.i(9)});
  }
  solid(SOL_CYL, {0, 0, 0}, {.17f, 0, .17f}, 0, 0, 3, 3, SF_WOOD, true);
}
void treeFrom(int k) {  // the same from afar: 14 triangles
  const TreeLook &l = treeLook(k);
  MB m = mb();
  m.st = S(l.bark, M_WOOD, .95f, 0, 1);
  m.cyl({0, 0, 0}, {0, l.foot + 1.6f, 0}, .19f, .13f, 3, false);
  m.crown({0, (l.foot + 10) * .5f - .1f, 0}, {l.wide * .92f, (10 - l.foot) * .5f, l.wide * .92f}, (rgb(l.leaf[0]) + rgb(l.leaf[1]) + rgb(l.leaf[2])) * (1 / 3.f), .4f);
}
void treeAt(int k, vec3 p, float yaw, float wide, float tall) {
  Prop q;
  q.kind = PR_TREES + k, q.p = p, q.yaw = yaw, q.wide = wide / treeLook(k).wide, q.tall = tall * .1f;
  props.push_back(q);
}
bool parisProp(int k) {  // the model of a kind of prop that only Paris has
  if (k >= PR_TREES) return parisTree(k - PR_TREES), true;
  switch (k) {
    case PR_DBENCH: doubleBench(); break;
    case PR_BAGBIN: bagBin(); break;
    case PR_CABINET: cabinet(); break;
    case PR_OLDLAMP: oldLamp(); break;
    case PR_BOLLARDS: bollards(); break;
    case PR_POSTBOX: postBox(); break;
    case PR_PHONEBOX: phoneBox(); break;
    case PR_KIOSK: newsKiosk(); break;
    case PR_COLUMN: posterColumn(); break;
    case PR_WALLACE: wallaceFountain(); break;
    case PR_CAFESET: cafeSet(false); break;
    case PR_PARASOL: cafeSet(true); break;
    case PR_WHEELIE: wheelieBins(); break;
    case PR_TOILET: toiletCabin(); break;
    case PR_BOTTLES: bottleBank(); break;
    case PR_LAMP: parisLamp(); break;
    default: return false;
  }
  return true;
}
