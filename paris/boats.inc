// ============================================================================
//  PARIS: BOATS ON THE SEINE
//     All of it follows from the time alone, so that a replay shows the same boats. The courses keep to the one-way arms round the islands and
//     to the arches of every bridge; no boat is more than 5.2 m high. Names and colours are made up.
// ============================================================================
struct Seine : BoatHull {  // paris/afloat.inc
  GpuMesh mesh[N], lamps[N];
  bool built = false;

  // ---- courses ----
  struct Course {
    std::vector<vec2> p;  // every two metres
    float L = 0;
    void lay(const std::vector<vec2> &k, bool ring) {
      const int n = (int)k.size();
      auto at = [&](int i) { return ring ? k[(i % n + n) % n] : k[std::clamp(i, 0, n - 1)]; };
      auto dir = [&](int i) {  // of the curve at a node
        const vec2 a = at(i) - at(i - 1), b = at(i + 1) - at(i);
        const float la = len(a), lb = len(b);
        return la < .01f ? norm(b) : lb < .01f ? norm(a) : norm(b * (la / lb) + a * (lb / la));
      };
      for (int i = 0; i < (ring ? n : n - 1); i++) {
        const vec2 a = at(i), b = at(i + 1), u = dir(i), v = dir(i + 1);
        const float l = len(b - a);
        const int m = std::max(1, (int)roundf(l / 2));
        for (int j = 0; j < m; j++) {
          const float t = (float)j / m, t2 = t * t, t3 = t2 * t;
          p.push_back(a * (2 * t3 - 3 * t2 + 1) + u * (l * (t3 - 2 * t2 + t)) + b * (3 * t2 - 2 * t3) + v * (l * (t3 - t2)));
        }
      }
      p.push_back(ring ? p[0] : k.back());
      std::vector<vec2> q{p[0]};  // now evenly
      float over = 0;
      for (size_t i = 1; i < p.size(); i++) {
        const float l = len(p[i] - p[i - 1]);
        for (float s = 2 - over; s <= l; s += 2) q.push_back(p[i - 1] + (p[i] - p[i - 1]) * (s / l));
        over = fmodf(over + l, 2.f);
      }
      p.swap(q);
      L = (p.size() - 1) * 2.f;
    }
    vec2 at(float s) const {
      s = clampf(s * .5f, 0, p.size() - 1.001f);
      const int i = (int)s;
      return p[i] + (p[i + 1] - p[i]) * (s - i);
    }
    float find(vec2 q) const {
      float b = 1e18f;
      size_t k = 0;
      for (size_t i = 0; i < p.size(); i++)
        if (const float d = dot(p[i] - q, p[i] - q); d < b) b = d, k = i;
      return k * 2.f;
    }
  };
  Course down, up_, loop;
  static constexpr float V = 3.1f;  // all at one speed, 11 km/h: nobody ever overtakes
  struct Boat {
    int kind, course;  // 0 the round trip, 1 downstream and out of town, 2 upstream
    float s0;
  };
  std::vector<Boat> fleet;
  struct Moored {
    int kind;
    vec3 p;  // its stern
    float yaw;
  };
  static const std::vector<Moored> &moored() {  // houseboats along the lower quays, and pleasure boats at their piers
    static const std::vector<Moored> v = [] {
      std::vector<Moored> o;
      const Paris &P = paris();
      auto berth = [&](int kind, vec2 q, vec2 u) {  // alongside the wall next to q, bow the way of u
        const float L = longOf(kind), B = beamOf(kind);
        vec2 n{-u.y, u.x};
        auto wet = [&](vec2 a) { return P.zone(a.x, a.y) == Paris::WATER; };
        if (wet(q + n * 7) == wet(q - n * 7)) return;
        if (wet(q + n * 7)) n = n * -1.f;  // to the land
        float d = 8;
        while (d > -8 && !wet(q + n * d)) d -= .25f;
        const vec2 c = q + n * (d - B * .5f - .7f), a = c - u * (L * .5f);
        for (float s = -1; s < L + 1.5f; s += 2)
          for (float w : {-.5f, 0.f, .5f})
            if (!wet(a + u * s + n * (B * w * 1.06f))) return;
        for (auto &b : P.span) {  // not under a bridge
          const auto &st = P.street[b.street];
          if (!b.low)
            for (float s = b.s0; s < b.s1; s += 6)
              if (const vec2 e = st.at(s) - c; fabsf(dot(e, u)) < L * .5f + st.hw + 9 && fabsf(dot(e, n)) < 14) return;
        }
        for (auto &k : o)
          if (len(vec2{k.p.x, k.p.z} - a) < 9) return;
        o.push_back({kind, {a.x, 0, a.y}, atan2f(u.y, u.x)});
      };
      static const struct {
        vec2 a, b;
      } ROW[] = {{{-1835, -1292}, {-1475, -1318}}, {{-2464, -1167}, {-2128, -1178}}, {{-1777, -1185}, {-1528, -1194}}, {{-1029, -1043}, {-841, -956}}, {{-3187, -1052}, {-3055, -1133}}};
      Rng r(2002);
      for (auto &w : ROW) {
        const vec2 u = norm(w.b - w.a);
        const float L = len(w.b - w.a);
        for (float s = 0; s < L;) {
          const int k = r.chance(.6f) ? HOUSE_A : HOUSE_B;
          if (r.chance(.85f)) berth(k, w.a + u * (s + longOf(k) * .5f), r.chance(.7f) ? u : u * -1.f);
          s += longOf(k) + r.r(4, 9);
        }
      }
      berth(OPEN_, {-2246, -1286}, norm(vec2{-1, .03f})), berth(OPEN_, {-2312, -1284}, norm(vec2{-1, .03f}));
      berth(GLASS_, {-2839, -1116}, norm(vec2{-.93f, .36f})), berth(GLASS_, {-3218, -832}, norm(vec2{-.69f, .72f}));
      berth(GLASS_, {235, -534}, norm(vec2{-1, -.25f}));
      berth(LAUNCH_, {2043, 852}, norm(vec2{.67f, .74f})), berth(LAUNCH_, {2052, 861}, norm(vec2{.67f, .74f}));
      return o;
    }();
    return v;
  }

  // ---- models: stern at x = 0, bow at +x, y as in the world ----
  static void sitter(MB &m, vec3 p, float yaw, Rng &r) {  // enough of a passenger to be seen from the quay
    static const unsigned COAT[8] = {0x2a3448, 0x7a2a2a, 0xc8b48a, 0x384a38, 0x20242a, 0x6a4a34, 0x8a96a4, 0xb0402a}, HAIR[4] = {0x2a1c14, 0x6a4424, 0xb89058, 0x8a8a88};
    const vec3 f = yawDir(yaw);
    m.st = S(COAT[r.i(8)], M_CLOTH, .8f);
    m.cyl(p, p + vec3{0, .52f, 0}, .17f, .20f, 6, false), m.cyl(p + vec3{0, .52f, 0}, p + vec3{0, .62f, 0}, .20f, .07f, 6, false);
    m.cyl(p + vec3{0, .04f, 0}, p + f * .42f + vec3{0, .05f, 0}, .12f, .09f, 5, false);
    m.st = S(vec3{.72f, .52f, .40f} * r.r(.5f, 1.1f), M_PLAIN, .7f);
    m.ball(p + vec3{0, .74f, 0} + f * .02f, {.095f, .12f, .10f}, 7, 5);
    m.st = S(HAIR[r.i(4)], M_PLAIN, .9f);
    m.ball(p + vec3{0, .79f, 0} - f * .03f, {.105f, .10f, .108f}, 6, 4);
  }
  static void rails(MB &m, float x0, float x1, float w, float y, float h, unsigned c) {
    m.st = S(c, M_METAL, .5f, 0, .1f);
    for (float s : {-1.f, 1.f}) {
      for (float v : {.5f, 1.f}) m.bbox({x0, y + h * v - .02f, s * w - .02f}, {x1, y + h * v + .02f, s * w + .02f});
      const int n = std::max(1, (int)roundf((x1 - x0) / 2.6f));
      for (int i = 0; i <= n; i++) m.bbox({lerp(x0, x1, (float)i / n) - .02f, y, s * w - .02f}, {lerp(x0, x1, (float)i / n) + .02f, y + h, s * w + .02f}, 4 | 8);
    }
  }
  static void wheelhouse(MB &m, float x0, float x1, float w, float y, float h, unsigned c) {
    m.st = S(c, M_PLAIN, .5f);
    m.bbox({x0, y, -w}, {x1, y + h * .45f, w}, 4);
    m.bbox({x0 - .15f, y + h - .10f, -w - .15f}, {x1 + .25f, y + h, w + .15f});
    for (float x : {x0, x1 - .08f})
      for (float z : {-w, w - .08f}) m.bbox({x, y + h * .45f, z}, {x + .08f, y + h - .1f, z + .08f}, 4 | 8);
    m.st = S(0x24343a, M_METAL, .1f, 0, .9f);
    m.bbox({x0 + .04f, y + h * .45f, -w + .04f}, {x1 - .04f, y + h - .1f, w - .04f}, 4 | 8);
  }
  void chart() {  // the courses, and who is on them
    static const std::vector<vec2> D = {
      {5380, 3860}, {5124, 3860}, {4959, 3778}, {4790, 3691}, {4615, 3594}, {4534, 3545}, {4381, 3440}, {4333, 3397}, {4175, 3236}, {3994, 3056}, {3888, 2936}, {3737, 2777},
      {3588, 2595}, {3437, 2409}, {3288, 2226}, {3137, 2040}, {2985, 1854}, {2868, 1698}, {2753, 1541}, {2633, 1380}, {2466, 1194}, {2296, 1004}, {2154, 850},
      {2001, 678}, {1848, 506}, {1812, 464}, {1783, 418}, {1764, 366}, {1747, 273}, {1733, 169}, {1726, 140}, {1708, 105}, {1684, 80}, {1646, 57}, {1551, 12},
      {1436, -48}, {1319, -105}, {1248, -142}, {1195, -179}, {1088, -277}, {1015, -330}, {886, -406}, {723, -481}, {642, -510}, {454, -561}, {263, -618}, {214, -629},
      {125, -643}, {91, -651}, {-118, -719}, {-328, -785}, {-479, -852}, {-652, -941}, {-831, -1032}, {-912, -1071}, {-1095, -1150}, {-1284, -1231}, {-1331, -1247},
      {-1389, -1261}, {-1453, -1272}, {-1533, -1276}, {-1788, -1275}, {-1963, -1271}, {-2048, -1265}, {-2257, -1242}, {-2426, -1230}, {-2596, -1222}, {-2721, -1210},
      {-2755, -1204}, {-2793, -1193}, {-2948, -1136}, {-3045, -1085}, {-3146, -1019}, {-3267, -915}, {-3334, -848}, {-3378, -787}, {-3487, -608}, {-3529, -545},
      {-3562, -502}, {-3718, -326}, {-3878, -147}, {-4035, 28}, {-4195, 207}, {-4304, 344}, {-4382, 460}, {-4474, 559}, {-4558, 683}, {-4656, 822}, {-4767, 1000},
      {-4879, 1178}, {-4993, 1360}, {-5130, 1575}, {-5380, 1575}}, U = {
      {-5380, 1591}, {-5106, 1591}, {-4985, 1401}, {-4866, 1210}, {-4746, 1019}, {-4624, 825}, {-4595, 784}, {-4529, 702}, {-4451, 586}, {-4394, 516}, {-4350, 450}, {-4326, 425},
      {-4237, 352}, {-4182, 300}, {-4041, 152}, {-3897, -1}, {-3756, -150}, {-3612, -303}, {-3594, -327}, {-3581, -353}, {-3553, -454}, {-3541, -482}, {-3459, -594},
      {-3334, -799}, {-3307, -835}, {-3275, -867}, {-3185, -947}, {-3127, -994}, {-3031, -1056}, {-2938, -1105}, {-2782, -1160}, {-2748, -1169}, {-2714, -1175},
      {-2590, -1186}, {-2425, -1194}, {-2250, -1206}, {-2041, -1228}, {-1962, -1234}, {-1897, -1232}, {-1794, -1213}, {-1739, -1208}, {-1639, -1212}, {-1455, -1229},
      {-1405, -1227}, {-1351, -1218}, {-1289, -1199}, {-1100, -1119}, {-907, -1036}, {-701, -933}, {-497, -828}, {-365, -768}, {-280, -738}, {-131, -694}, {22, -649},
      {68, -630}, {94, -614}, {117, -596}, {276, -451}, {314, -411}, {392, -314}, {426, -276}, {478, -230}, {534, -188}, {569, -168}, {726, -92}, {869, 0}, {992, 66},
      {1052, 93}, {1108, 114}, {1270, 164}, {1384, 217}, {1426, 243}, {1514, 308}, {1677, 397}, {1755, 450}, {1806, 498}, {1946, 662}, {2090, 827}, {2184, 931},
      {2283, 1038}, {2439, 1213}, {2599, 1392}, {2643, 1447}, {2746, 1588}, {2849, 1730}, {2957, 1874}, {3100, 2048}, {3242, 2222}, {3383, 2397}, {3525, 2572},
      {3669, 2751}, {3709, 2796}, {3788, 2872}, {3854, 2941}, {3977, 3079}, {4155, 3255}, {4319, 3423}, {4349, 3450}, {4385, 3477}, {4529, 3575}, {4620, 3629},
      {4782, 3718}, {4946, 3803}, {5112, 3886}, {5380, 3888}}, EAST = {
      {1824, 517}, {1915, 623}, {1927, 630}, {1935, 630}, {1944, 628}, {1954, 620}, {1957, 603}, {1950, 588}, {1892, 550}, {1873, 534}}, WEST = {
      {-4367, 439}, {-4382, 452}, {-4432, 484}, {-4446, 497}, {-4451, 513}, {-4447, 526}, {-4434, 536}, {-4421, 536}, {-4413, 532}, {-4402, 523}, {-4362, 466},
      {-4322, 422}};
    down.lay(D, false), up_.lay(U, false);
    std::vector<vec2> r;
    auto part = [&](const std::vector<vec2> &v, vec2 a, vec2 b) {
      bool on = false;
      for (vec2 q : v) {
        on |= len(q - a) < 1;
        if (on) r.push_back(q);
        if (len(q - b) < 1) break;
      }
    };
    part(U, {-4237, 352}, {1806, 498});
    r.insert(r.end(), EAST.begin(), EAST.end());
    part(D, {1848, 506}, {-4304, 344});
    r.insert(r.end(), WEST.begin(), WEST.end());
    loop.lay(r, true);
    // Everything turns round in the time of one round trip, so that what is a gap between two boats stays one.
    const int n = 22;
    const float gap = loop.L / n, dn = down.find({1848, 506}) - loop.find({1848, 506}), un = up_.find({-4237, 352}) - loop.find({-4237, 352});
    for (int i = 0; i < n; i++) fleet.push_back({i % 5 == 2 || i % 5 == 4 ? OPEN_ : GLASS_, 0, i * gap});
    static const int CARGO[8] = {BARGE_, MOTOR_A, SAND_, LAUNCH_, BARGE_, MOTOR_B, SAND_, MOTOR_A};
    for (int i = 0; i < n; i += 2)
      for (int c : {1, 2}) fleet.push_back({CARGO[(i / 2 + c * 3) % 8], c, (i + .5f) * gap + (c == 1 ? dn : un)});
  }
  void build() {
    built = true;
    if (fleet.empty()) chart();
    for (int i = 0; i < N; i++) {
      Kit k, l;
      MB m = k.mb(), g(&k.mesh), e = l.mb();
      Rng q(i * 17 + 3);
      model(i, m, g, e, q);
      k.edges();
      mesh[i].upload(k.mesh);
      if (!l.mesh.i.empty()) lamps[i].upload(l.mesh);
    }
  }
  static void model(int i, MB &m, MB &g, MB &e, Rng &r) {
    const float L = longOf(i), B = beamOf(i);
    const Finish white = S(0xeceae2, M_PLAIN, .45f), dark = S(0x24343a, M_METAL, .1f, 0, .9f);
    auto glow = [&](vec3 lo, vec3 hi, unsigned c, float p) { e.st = S(c, M_GLOW, .5f, p), e.bbox(lo, hi); };
    switch (i) {
      case OPEN_: {  // two hundred seats in the open on top of a glazed saloon
        const float d = Y + 1.3f, t = Y + 3.3f, w = 4.25f;
        Kit::hull(m, L, B, d, 2.6f, white, 0x1c2c4a, 20, .74f, .5f, .88f);
        m.st = S(0x8a7a62, M_WOOD, .7f);
        Kit::deckTop(m, L, B, d - .02f, .74f, .88f, .5f, 16);
        m.st = white;
        m.bbox({3.4f, d, -w}, {50, d + .62f, w}, 4), m.bbox({2.6f, t - .16f, -w - .30f}, {53.6f, t, w + .30f});
        m.st = dark;
        m.bbox({3.45f, d + .62f, -w + .05f}, {49.95f, t - .16f, w - .05f}, 4 | 8);
        m.quad({50, d, w}, {52.6f, d + .1f, w - .8f}, {52.6f, t - .16f, w - .8f}, {50, t - .16f, w}), m.quad({52.6f, d + .1f, -w + .8f}, {50, d, -w}, {50, t - .16f, -w}, {52.6f, t - .16f, -w + .8f});
        m.quad({52.6f, d, w - .8f}, {52.6f, d, -w + .8f}, {52.6f, t - .16f, -w + .8f}, {52.6f, t - .16f, w - .8f});
        m.st = white;
        for (float s : {-1.f, 1.f})
          for (int k = 0; k <= 17; k++) m.bbox({3.4f + k * 2.74f - .05f, d + .62f, s * w - .04f}, {3.4f + k * 2.74f + .05f, t - .16f, s * w + .04f}, 4 | 8);
        rails(m, 3, 53, w + .05f, t, 1.05f, 0xf0eee8);
        m.st = S(0xf0eee8, M_METAL, .5f);
        for (float x : {3.f, 53.f}) m.bbox({x - .02f, t + 1.03f, -w}, {x + .02f, t + 1.07f, w}), m.bbox({x - .02f, t + .5f, -w}, {x + .02f, t + .54f, w});
        for (int k = 0; k < 24; k++)
          for (float s : {-1.f, 1.f}) {
            const float x = 5 + k * 1.75f;
            m.st = S(0xc86a24, M_PLAIN, .5f);
            m.bbox({x, t + .40f, s * 2.35f - 1.35f}, {x + .42f, t + .46f, s * 2.35f + 1.35f}), m.bbox({x - .06f, t + .46f, s * 2.35f - 1.35f}, {x, t + .86f, s * 2.35f + 1.35f});
            m.st = S(0x9a9a94, M_METAL, .5f);
            for (float z : {-1.1f, 1.1f}) m.bbox({x + .15f, t, s * 2.35f + z - .03f}, {x + .21f, t + .40f, s * 2.35f + z + .03f}, 4 | 8);
            for (float z : {-1.f, -.33f, .33f, 1.f})
              if (r.chance(.34f)) sitter(m, {x + .16f, t + .46f, s * 2.35f + z}, r.r(-.7f, .7f), r);
          }
        wheelhouse(m, 48.6f, 51.4f, 1.35f, t, 1.88f, 0xeceae2);
        for (int k = 0; k < 26; k++)
          for (float s : {-1.f, 1.f}) glow({4 + k * 1.86f, t - .14f, s * (w + .31f) - .05f}, {4.5f + k * 1.86f, t - .02f, s * (w + .31f) + .05f}, k & 1 ? 0xffa040 : 0xfff4e0, .85f);
        for (float s : {-1.f, 1.f}) glow({3, d - .20f, s * (B * .5f + .01f) - .03f}, {42, d - .13f, s * (B * .5f + .01f) + .03f}, 0x3060ff, .7f), glow({3.6f, d + .9f, s * (w - .02f) - .02f}, {49.6f, d + 1.5f, s * (w - .02f) + .02f}, 0xffd8a0, .32f);
        break;
      }
      case GLASS_: {  // three slim hulls under one arched roof of glass
        const float d = Y + .8f, foot = d + .95f, top = Y + 3.75f, w = 4.2f;
        const Finish hullPaint = S(0x3a4046, M_METAL, .5f, 0, .1f);
        for (float z : {-3.3f, 0.f, 3.3f}) {
          const mat4 X = m.X;
          m.X = X * mTrans({z == 0 ? 1.2f : 0, 0, z});
          Kit::hull(m, L - (z == 0 ? 1.2f : 2.2f), 2.3f, d - .15f, 2.0f, hullPaint, 0x20242a, 12, .72f, .15f, .8f);
          m.X = X;
        }
        m.st = S(0x6a5a48, M_WOOD, .7f);
        m.bbox({1, d - .15f, -4.4f}, {L - 7, d, 4.4f});
        m.st = white;
        m.bbox({4, d, -w}, {38, d + .14f, w}, 4);
        const int seg = 8, bays = 12;
        auto arch = [&](int k, float x) {
          const float a = PI * k / seg;
          return vec3{x, foot + sinf(a) * (top - foot), -cosf(a) * w};
        };
        g.st = S(0xa8c0c0, M_PANE, .06f);
        for (int k = 1; k + 1 < seg; k++) g.quad(arch(k, 4), arch(k, 38), arch(k + 1, 38), arch(k + 1, 4));
        m.st = white;
        for (int b = 0; b <= bays; b++) {
          const float x = 4 + 34.f * b / bays;
          for (int k = 0; k < seg; k++) m.cyl(arch(k, x), arch(k + 1, x), .05f, .05f, 5, false);
          for (float s : {-w, w}) m.cyl({x, d, s}, {x, foot, s}, .05f, .05f, 5, false);
        }
        for (int k : {0, 2, 4, 6, 8}) m.cyl(arch(k, 4), arch(k, 38), .035f, .035f, 5, false);
        rails(m, 1.4f, 38, w + .12f, d, .95f, 0xd8dadc);
        for (int k = 0; k < 21; k++)
          for (float s : {-1.f, 1.f}) {
            const float x = 5 + k * 1.55f;
            m.st = S(0x9c2430, M_CLOTH, .7f);
            m.bbox({x, d + .38f, s * 2.2f - 1.35f}, {x + .44f, d + .47f, s * 2.2f + 1.35f}), m.bbox({x - .08f, d + .38f, s * 2.2f - 1.35f}, {x, d + .98f, s * 2.2f + 1.35f});
            for (float z : {-1.f, -.33f, .33f, 1.f})
              if (r.chance(.42f)) sitter(m, {x + .18f, d + .47f, s * 2.2f + z}, r.r(-.5f, .5f), r);
          }
        wheelhouse(m, 39, 41.6f, 1.2f, d, 1.95f, 0xd8dadc);
        for (int b = 0; b < bays; b++) glow({4 + 34.f * (b + .5f) / bays - .3f, top - .10f, -.06f}, {4 + 34.f * (b + .5f) / bays + .3f, top - .05f, .06f}, 0xffe2b0, .9f);
        for (float s : {-1.f, 1.f}) glow({2, d - .10f, s * 4.41f - .02f}, {38, d - .04f, s * 4.41f + .02f}, 0xffb060, .7f);
        for (int b = 0; b < 9; b++)
          for (float s : {-1.f, 1.f}) glow({5 + b * 3.8f, d + .20f, s * (w + .20f) - .06f}, {5.35f + b * 3.8f, d + .34f, s * (w + .20f) + .06f}, 0xfff4e0, .95f);
        break;
      }
      case BARGE_:
      case SAND_: {
        const bool sand = i == SAND_;
        const float d = Y + (sand ? .62f : 1.5f);
        Kit::hull(m, L, B, d, .5f, S(sand ? 0x1a1c20 : 0x232a34, M_METAL, .7f), sand ? 0x1a1c20 : 0x5a2420, 14, .93f, .25f, .9f);
        m.st = S(0x4a4640, M_METAL, .7f);
        Kit::deckTop(m, L, B, d - .02f, .93f, .9f, .25f, 10);
        m.st = S(sand ? 0x2a2c30 : 0x6a7278, M_METAL, .6f);
        for (float z : {-1.f, 1.f}) m.bbox({8, d, z * 2.05f - .05f}, {35, d + .55f, z * 2.05f + .05f}, 4);
        for (float x : {8.f, 35.f}) m.bbox({x - .05f, d, -2.05f}, {x + .05f, d + .55f, 2.05f}, 4);
        if (sand)
          for (int k = 0; k < 6; k++) {
            m.st = S(vec3{.62f, .52f, .34f} * r.r(.9f, 1.05f), M_ROOF, .95f);
            const float x = 10.4f + k * 4.4f, h = r.r(.5f, 1.0f), a = 2.3f, z = 1.95f, y = d + .30f;
            m.quad({x - a, y, z}, {x + a, y, z}, {x + .8f, y + h, .3f}, {x - .8f, y + h, .3f}), m.quad({x + a, y, -z}, {x - a, y, -z}, {x - .8f, y + h, -.3f}, {x + .8f, y + h, -.3f});
            m.quad({x + a, y, z}, {x + a, y, -z}, {x + .8f, y + h, -.3f}, {x + .8f, y + h, .3f}), m.quad({x - a, y, -z}, {x - a, y, z}, {x - .8f, y + h, .3f}, {x - .8f, y + h, -.3f});
            m.quad({x - .8f, y + h, .3f}, {x + .8f, y + h, .3f}, {x + .8f, y + h, -.3f}, {x - .8f, y + h, -.3f});
          }
        else
          for (int k = 0; k < 13; k++) {
            m.st = S(k % 2 ? 0x7c868c : 0x8c969c, M_METAL, .5f, 0, .3f);
            const float x = 8.1f + k * 2.07f;
            m.quad({x, d + .55f, 2.1f}, {x + 2.0f, d + .55f, 2.1f}, {x + 2.0f, d + .90f, 0}, {x, d + .90f, 0}), m.quad({x + 2.0f, d + .55f, -2.1f}, {x, d + .55f, -2.1f}, {x, d + .90f, 0}, {x + 2.0f, d + .90f, 0});
          }
        m.st = white;
        m.bbox({1.2f, d, -2.0f}, {6.4f, d + .95f, 2.0f}, 4);
        wheelhouse(m, 3.6f, 6.2f, 1.6f, d + .95f, sand ? 2.0f : 1.75f, 0xeceae2);
        m.st = S(0x8a5a34, M_WOOD, .5f);
        m.bbox({3.55f, d + .95f, -1.65f}, {6.25f, d + 1.35f, 1.65f}, 4);
        for (float s : {-1.f, 1.f}) glow({5, d + .4f, s * 2.0f - .02f}, {5.7f, d + .7f, s * 2.0f + .02f}, 0xffd8a0, .5f);
        break;
      }
      case HOUSE_A:
      case HOUSE_B: {  // somebody lives here
        const bool dutch = i == HOUSE_B;
        const float d = Y + 1.25f, t = Y + 2.65f, x0 = dutch ? 6.5f : 7.5f, x1 = dutch ? 20 : 34, w = B * .5f - .55f;
        Kit::hull(m, L, B, d, .7f, S(dutch ? 0x1f4a3a : 0x20262e, M_METAL, .6f), dutch ? 0x14161a : 0x7a2a22, 12, dutch ? .78f : .92f, .3f, .85f);
        m.st = S(0x7a6248, M_WOOD, .75f);
        Kit::deckTop(m, L, B, d - .02f, dutch ? .78f : .92f, .85f, .3f, 10);
        const Finish cabin = S(dutch ? 0xe8e4d6 : 0x9a4a30, M_PLAIN, .55f);
        m.st = cabin;
        m.bbox({x0, d, -w}, {x1, t, w}, 4 | 8);
        m.st = S(dutch ? 0x5a6a70 : 0xd8d2c0, M_PLAIN, .6f);
        m.bbox({x0 - .15f, t, -w - .15f}, {x1 + .15f, t + .10f, w + .15f});
        for (float x = x0 + 1.2f; x < x1 - 1; x += 2.3f)
          for (float s : {-1.f, 1.f}) {
            m.st = white;
            m.bbox({x - .55f, d + .42f, s * w - .03f}, {x + .55f, d + 1.18f, s * w + .03f});
            m.st = dark;
            m.bbox({x - .47f, d + .50f, s * w - .04f}, {x + .47f, d + 1.10f, s * w + .04f});
            if (r.chance(.6f)) glow({x - .47f, d + .50f, s * w - .05f}, {x + .47f, d + 1.10f, s * w + .05f}, 0xffc880, .42f);
          }
        wheelhouse(m, 2.6f, 5.2f, 1.45f, d + .3f, 2.05f, dutch ? 0x8a5a34 : 0xeceae2);
        m.st = S(0x6a5a48, M_WOOD, .7f);
        m.bbox({2.0f, d, -1.6f}, {x0, d + .3f, 1.6f}, 4);
        for (int k = 0; k < 7; k++) {  // pots with plants on the roof
          const float x = lerp(x0 + .8f, x1 - .8f, (k + r.f() * .7f) / 7), z = r.r(-w + .4f, w - .4f), h = r.r(.35f, .9f);
          m.st = S(r.chance(.5f) ? 0xa8583a : 0x3a4a5a, M_PLAIN, .8f);
          m.cyl({x, t + .1f, z}, {x, t + .42f, z}, .15f, .20f, 7);
          m.st = S(vec3{.20f, .32f, .12f} * r.r(.7f, 1.3f), M_LEAF, .9f, 0, .5f);
          for (int j = 0; j < 2; j++) {
            const vec3 u = vec3{cosf(k + j * 1.57f), 0, sinf(k + j * 1.57f)} * (h * .7f), v{0, h * .6f, 0}, c{x, t + .42f + h * .5f, z};
            const uint32_t b = m.vert(c - u - v, {0, 1, 0}, {(float)j, 0});
            m.vert(c + u - v, {0, 1, 0}, {j + 1.f, 0}), m.vert(c + u + v, {0, 1, 0}, {j + 1.f, 1}), m.vert(c - u + v, {0, 1, 0}, {(float)j, 1});
            m.tri(b, b + 1, b + 2), m.tri(b, b + 2, b + 3);
          }
        }
        m.st = S(0xd8d4c4, M_PLAIN, .6f);  // table and chairs behind the wheelhouse, a stove pipe
        m.cyl({x1 + 1.6f, d + .70f, 0}, {x1 + 1.6f, d + .74f, 0}, .45f, .45f, 10), m.cyl({x1 + 1.6f, d, 0}, {x1 + 1.6f, d + .7f, 0}, .04f, .04f, 5, false);
        m.st = S(0x20242a, M_METAL, .6f);
        m.cyl({x0 + 2, t + .1f, w * .4f}, {x0 + 2, t + .85f, w * .4f}, .07f, .07f, 7), m.cyl({x0 + 2, t + .85f, w * .4f}, {x0 + 2, t + .95f, w * .4f}, .12f, .03f, 7);
        break;
      }
      case LAUNCH_: {
        const float d = Y + 1.0f;
        Kit::hull(m, L, B, d, 1.4f, S(0x1c3a7a, M_PLAIN, .4f), 0x9a2420, 12, .55f, .45f, .9f);
        m.st = S(0x7a3a30, M_PLAIN, .8f);
        Kit::deckTop(m, L, B, d - .02f, .55f, .9f, .45f, 8);
        m.st = white;
        m.bbox({4.4f, d, -1.2f}, {7.6f, d + .9f, 1.2f}, 4);
        wheelhouse(m, 4.6f, 6.8f, 1.1f, d + .9f, 1.35f, 0xeceae2);
        m.st = S(0xd8dadc, M_METAL, .5f);
        m.cyl({5, d + 2.25f, 0}, {5, Y + 4.4f, 0}, .03f, .02f, 6, false);
        m.st = S(0x2050e0, M_PLAIN, .3f);
        m.cyl({5.8f, d + 2.25f, 0}, {5.8f, d + 2.42f, 0}, .10f, .09f, 8);
        rails(m, .4f, 4.2f, 1.45f, d, .8f, 0xd8dadc);
        for (float s : {-1.f, 1.f}) m.st = S(0xffffff, M_SIGN, .4f, 0, 0), m.quadUV({s > 0 ? 1.0f : 3.8f, d - .55f, s * 1.72f}, {s > 0 ? 3.8f : 1.0f, d - .55f, s * 1.72f}, {s > 0 ? 3.8f : 1.0f, d - .12f, s * 1.74f}, {s > 0 ? 1.0f : 3.8f, d - .12f, s * 1.74f}, ParisSigns::police);
        for (float z : {-.5f, .5f}) sitter(m, {5.6f, d + .7f, z}, 0, r);
        break;
      }
      default: {
        const float d = Y + .78f;
        const bool wood = i == MOTOR_B;
        Kit::hull(m, L, B, d, 1.1f, wood ? S(0x6a3a1c, M_WOOD, .35f) : S(0xeceae2, M_PLAIN, .35f), wood ? 0x20242a : 0x1c3a6a, 10, .5f, .3f, .88f);
        m.st = S(wood ? 0x8a5a30 : 0xd8d0bc, M_WOOD, .5f);
        Kit::deckTop(m, L, B, d - .30f, .5f, .88f, .62f, 7);
        m.st = S(wood ? 0x7a2a24 : 0x2a4a7a, M_CLOTH, .7f);
        for (float x : {1.0f, 2.4f}) m.bbox({x, d - .3f, -.95f}, {x + .5f, d + .05f, .95f}, 4), m.bbox({x - .1f, d - .3f, -.95f}, {x, d + .4f, .95f}, 4);
        m.st = dark;
        m.quad({4.0f, d + .02f, .95f}, {4.0f, d + .02f, -.95f}, {3.6f, d + .68f, -.8f}, {3.6f, d + .68f, .8f});
        for (float z : {-.45f, .45f}) sitter(m, {2.6f, d + .05f, z}, 0, r);
        if (!wood) sitter(m, {1.2f, d + .05f, .1f}, .4f, r);
      }
    }
  }

  // ---- every picture ----
  void wake(MB &b, vec2 p, vec2 f, float B, float v) {  // drawn as river: its foam gathers where u, the distance to a shore, is small
    const vec2 s{-f.y, f.x};
    b.st = S(0x2c3f36, M_RIVER, .2f, 0, .22f);
    const int N = 7;
    const float L = v * 8;
    uint32_t last = 0;
    for (int i = 0; i <= N; i++) {
      const float t = (float)i / N, d = t * L, w = B * .40f + d * .24f, fade = 7 * smooth(.25f, 1, t);
      const float off[9] = {-w - 1.8f, -w, -w + 1.6f, -B * .42f, 0, B * .42f, w - 1.6f, w, w + 1.8f}, u[9] = {8, .5f + fade, 6, 5.f, 1.2f + 14 * t, 5.f, 6, .5f + fade, 8};
      uint32_t row = 0;
      for (int k_ = 0; k_ < 9; k_++) {
        const vec2 q = p + f * (1.5f - d) + s * (t * L < 2 && (k_ == 3 || k_ == 5) ? off[k_] * .8f : off[k_]);
        const uint32_t n = b.vert({q.x, Y + .05f * (k_ && k_ < 8 ? 1.f : .2f), q.y}, {0, 1, 0}, {u[k_], 0});
        if (!k_) row = n;
      }
      for (uint32_t k_ = 0; i && k_ < 8; k_++) b.tri(last + k_, last + k_ + 1, row + k_ + 1), b.tri(last + k_, row + k_ + 1, row + k_);
      last = row;
    }
  }
  void show(MB &b, const View &v, int kind, vec3 p, float yaw, bool lit, float night) {
    const float l = len(p + yawDir(yaw) * (longOf(kind) * .5f) - v.eye);
    const mat4 X = mAt(p, yaw);
    R.inst(&mesh[kind], X);
    if (night < .05f) return;
    if (lamps[kind].n) R.inst(&lamps[kind], X);
    if (l < 260 && (kind == OPEN_ || kind == GLASS_)) {
      const vec3 f = yawDir(yaw), s{-f.z, 0, f.x};
      for (float g : {-1.f, 1.f}) R.light(p + f * (longOf(kind) * .5f) + s * (g * 7) + vec3{0, Y + 3.4f, 0}, vec3{1.f, .82f, .55f} * (5.5f * night * smooth(260, 180, l)), 26, {0, 0, 0}, 0);
    }
    if (!lit) return;
    const vec3 f = yawDir(yaw), s{-f.z, 0, f.x}, fore = p + f * (longOf(kind) * .8f) + vec3{0, Y + 2.2f, 0};
    Harbor::bulb(b, fore + s * (beamOf(kind) * .5f), v.eye, rgb(0x20ff70), .07f, night), Harbor::bulb(b, fore - s * (beamOf(kind) * .5f), v.eye, rgb(0xff3020), .07f, night);
    Harbor::bulb(b, p + f * (longOf(kind) * .85f) + vec3{0, Y + 4.6f, 0}, v.eye, rgb(0xfff2d8), .08f, night);
  }
  bool pose(size_t i, float time, CarPose &o, vec2 *f_ = nullptr) const {  // false: out of town
    const Boat &q = fleet[i];
    const Course &c = q.course == 0 ? loop : q.course == 1 ? down : up_;
    const float L = longOf(q.kind);
    float s = (float)fmod((double)q.s0 + (double)V * time, (double)loop.L);
    if (s < 0) s += loop.L;
    if (q.course && s + L > c.L) return false;
    const vec2 a = c.at(s), e = c.at(s + L > c.L ? s + L - c.L : s + L), f = norm(e - a);
    o.p = {a.x, .035f * sinf(time * .7f + i * 2), a.y}, o.yaw = atan2f(f.y, f.x);
    if (f_) *f_ = f;
    return true;
  }
  void step(float dt, vec3 &p, float &yaw, bool walks) {  // what the player can stand on or bump into
    if (fleet.empty()) chart();
    static std::vector<AfloatNow::Hull> now;
    now.clear();
    if (p.y < 14)
      for (size_t i = 0; i < fleet.size(); i++)
        if (CarPose q; pose(i, gTime, q) && fabsf(q.p.x - p.x) < 110 && fabsf(q.p.z - p.z) < 110) q.p.y += Y, now.push_back({(int)i, fleet[i].kind, q});
    Funicular::near(p, now);  // the cabins at Montmartre carry people in the same way
    gAfloat.step(dt, now, p, yaw, walks);
  }
  void draw(MB &b, const View &v) {
    if (!built) build();
    const float night = gEnv.lamps() ? std::max(.4f, gEnv.night()) : 0;
    for (size_t i = 0; i < fleet.size(); i++) {
      CarPose q;
      vec2 f;
      if (!pose(i, gTime, q, &f) || len(q.p - v.eye) > 1500) continue;
      show(b, v, fleet[i].kind, q.p, q.yaw, true, night);
      if (len(q.p - v.eye) < 500) wake(b, {q.p.x, q.p.z}, f, beamOf(fleet[i].kind), V);
    }
    for (size_t i = 0; i < moored().size(); i++) {
      const Moored &q = moored()[i];
      if (len(q.p - v.eye) < 900) show(b, v, q.kind, q.p + vec3{0, .02f * sinf(gTime * .5f + i), 0}, q.yaw, false, night);
    }
  }
};
static Seine seine;
static void moorings(Kit &k, vec2 lo, vec2 hi) {  // to stand on, and to bump into
  for (auto &q : Seine::moored()) {
    const vec3 f = yawDir(q.yaw), c = q.p + f * (Seine::longOf(q.kind) * .5f);
    if (c.x < lo.x || c.x >= hi.x || c.z < lo.y || c.z >= hi.y) continue;
    const vec3 s{-f.z, 0, f.x};
    BoatHull::boxes(q.kind, [&](float x0, float x1, float y0, float y1, float z0, float z1) {
      const vec3 m = q.p + f * ((x0 + x1) * .5f) + s * ((z0 + z1) * .5f);
      k.solid(SOL_BOX, {m.x, 0, m.z}, {(x1 - x0) * .5f, 0, (z1 - z0) * .5f}, q.yaw, Seine::Y + y0, Seine::Y + y1, Seine::Y + y1, SF_WOOD, z1 - z0 < .2f);
    });
  }
}
