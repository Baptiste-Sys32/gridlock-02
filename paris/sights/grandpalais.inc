// The Grand Palais of 1900 and across Avenue Winston Churchill the Petit Palais. x runs north to the Champs-Elysees, z east to the avenue. Part 0 is the middle: the porch
// of three arches, the crossing of the glass halls with the dome. 1 and 2 are the ends of the great nave with their colonnades and cut corners, south and north; 3 is what
// lies behind: the galleries and the palace on Avenue Franklin Roosevelt that holds the Palais de la Decouverte; 4 is the Petit Palais. In 2002 the nave was closed and the
// two bronze chariots of the corners were away for repair: their pedestals are empty.
static constexpr float GP_F = 3.0f, GP_C = 15.0f, GP_T = 17.6f, GP_S = 22.0f, GP_AX = 50, GP_HW = 24, GP_UP = 15;  // floor behind the columns, their top, top of the cornice; the glass vault: foot, axis, half width, rise
struct grandpalais_Row { float sill, h, w; bool arch; };
static Finish grandpalais_stone(float flood = .018f) { return stone(0xcdc3b0, .62f, flood); }
static Finish grandpalais_trim(float flood = .020f) { return carved(0xdad0bb, flood); }
static Finish grandpalais_step() { return S(0xc8bfad, M_STONE, .82f, .004f, .9f); }
static Finish grandpalais_iron() { return S(0x86a090, M_METAL, .55f, .006f, .1f); }  // the pale green of the ribs
static Finish grandpalais_roof() { return S(0x8a9ea2, M_METAL, .22f, .004f, .35f); }  // glass seen from outside, nothing to see behind it
static Finish grandpalais_pane(bool lit) { return lit ? S(0x413a31, M_MONUMENT, .86f, .6f, 0) : S(0x2e3438, M_METAL, .15f, 0, .85f); }
static Finish grandpalais_gilt() { return S(0xd9a843, M_METAL, .36f, .02f, .45f); }
// A window on a wall at z = 0 of the present frame, standing on `sill`
void grandpalais_window(float x, float sill, float w, float h, bool arch_, Finish pane, float frame = .32f) {
  if (!nr) {
    if (arch_) archPane(x, w, sill, sill + h - w * .5f, .16f, pane);
    else { const Finish keep = m.st; m.st = pane, m.quad({x - w * .5f, sill, .16f}, {x + w * .5f, sill, .16f}, {x + w * .5f, sill + h, .16f}, {x - w * .5f, sill + h, .16f}), m.st = keep; }
    return;
  }
  const Finish keep = m.st;
  if (!arch_) opening({x, sill, 0}, w, h, false, pane, frame, .20f);
  else {  // the same with fewer corners, there are hundreds of them
    const int n = w > 3.5f ? 10 : 6;
    std::vector<vec2> in{{w * .5f, 0}}, o{{w * .5f + frame, 0}};
    for (int i = 0; i <= n; i++) { const vec2 e{cosf(PI * i / n), sinf(PI * i / n)}; in.push_back(vec2{0, h - w * .5f} + e * (w * .5f)), o.push_back(vec2{0, h - w * .5f} + e * (w * .5f + frame)); }
    in.push_back({-w * .5f, 0}), o.push_back({-w * .5f - frame, 0});
    auto p = [&](vec2 q, float z) { return vec3{x + q.x, sill + q.y, z}; };
    for (size_t i = 0; i + 1 < in.size(); i++) m.quad(p(in[i], .2f), p(o[i], .2f), p(o[i + 1], .2f), p(in[i + 1], .2f)), m.quad(p(o[i], .2f), p(o[i], 0), p(o[i + 1], 0), p(o[i + 1], .2f)), m.quad(p(in[i], 0), p(in[i], .2f), p(in[i + 1], .2f), p(in[i + 1], 0));
    m.st = pane;
    std::vector<vec3> q{p(in.back(), .03f)};
    for (size_t i = 0; i + 1 < in.size(); i++) q.push_back(p(in[i], .03f));
    sheet(q), m.st = keep;
  }
  box({x - w * .5f - frame - .12f, sill - .25f, 0}, {x + w * .5f + frame + .12f, sill, .30f}, 16);
  if (arch_) box({x - .32f, sill + h - .1f, 0}, {x + .32f, sill + h + .75f, .38f}, 16);
  m.st = S(0x9a9384, M_PLAIN, .6f);
  const float top = arch_ ? h - w * .5f : h;
  auto bar = [&](float a, float b, float c, float d) { m.quad({x + a, sill + b, .09f}, {x + c, sill + b, .09f}, {x + c, sill + d, .09f}, {x + a, sill + d, .09f}); };
  bar(-.06f, 0, .06f, h - .05f), bar(-w * .5f, top - .07f, w * .5f, top + .07f);
  for (float q = 1.5f; q < top - .8f; q += 1.5f) bar(-w * .5f, q - .04f, w * .5f, q + .04f);
  m.st = keep;
}
void grandpalais_rail(vec3 a, vec3 b, float h, float every) {  // a balustrade; from afar a low wall
  if (nr) { balustrade(a, b, h, every); return; }
  const vec3 d = b - a;
  Turned t(*this, a, atan2f(d.z, d.x));
  box({0, 0, -.18f}, {len(flat(d)), h, .18f}, 4 | 1 | 2);
}
// A piece of wall from a to b, left to right as seen from outside, with n bays of windows and pilasters between them (pil: how wide, 0 none, from pb up to pt)
void grandpalais_run(vec2 a, vec2 b, float y0, float y1, int n, const std::vector<grandpalais_Row> &rows, int seed, float pil = 0, float pb = 0, float pt = 0) {
  const vec2 c = (a + b) * .5f, d = b - a;
  const float L = len(d), P = L / n;
  Turned t(*this, {c.x, 0, c.y}, atan2f(d.y, d.x));
  m.st = grandpalais_stone(), m.quad({-L * .5f, y0, 0}, {L * .5f, y0, 0}, {L * .5f, y1, 0}, {-L * .5f, y1, 0});
  m.st = grandpalais_trim();
  Rng r(seed);
  for (int i = 0; i < n; i++)
    for (auto &q : rows) grandpalais_window((i - (n - 1) * .5f) * P, q.sill, q.w, q.h, q.arch, grandpalais_pane(r.chance(.18f)));
  if (pil > 0)
    for (int i = 0; i <= n; i++) {
      const float x = clampf((i - n * .5f) * P, -L * .5f + pil * .62f, L * .5f - pil * .62f);
      if (nr) pilaster({x, pb, 0}, pil, pt - pb, .32f);
      else if (n < 9 || i % 2 == 0) box({x - pil * .5f, pb, 0}, {x + pil * .5f, pt, .4f}, 16 | 4 | 8);
    }
}
std::vector<vec2> grandpalais_path(float s_, std::vector<vec2> p) {  // the same outline on the other side, again from left to right
  for (vec2 &q : p) q.x *= s_;
  if (s_ < 0) std::reverse(p.begin(), p.end());
  return p;
}
void grandpalais_bands(const std::vector<vec2> &p, float low, float base, float top, float out, float h, bool ring = false) {  // the plinth, and the cornice whose upper edge is at top
  m.st = grandpalais_stone(.012f), mould(p, {{.3f, low}, {.3f, base - .25f}, {0, base}}, ring);
  m.st = grandpalais_trim(), cornice(p, top, out, h, ring);
}
// ---- glass ----
void grandpalais_rib(vec3 a, vec3 b, vec3 n, float w, float out) {  // an iron band on the glass from a to b, n: the way out
  const vec3 q = norm(cross(b - a, n)) * (w * .5f), u = n * out;
  m.quad(a - q + u, a + q + u, b + q + u, b - q + u);
  if (nr) m.quad(a + q - u, b + q - u, b + q + u, a + q + u), m.quad(b - q - u, a - q - u, a - q + u, b - q + u);
}
// A glass vault along x of the present frame, its foot at height 0, hw half as wide and `up` high; round: which ends are closed by half a dome (1 at x0, 2 at x1)
void grandpalais_vault(float x0, float x1, float hw, float up, int round_, float every = 5.0f) {
  const int K = nr ? 14 : 8, n = std::max(1, (int)roundf((x1 - x0) / every)), J = nr ? 9 : 5;
  auto p = [&](float x, int k_) { const float a = PI * k_ / K; return vec3{x, up * sinf(a), hw * cosf(a)}; };
  auto o = [&](vec3 q, float cx) { return norm(vec3{(q.x - cx) / (hw * hw), q.y / (up * up), q.z / (hw * hw)}); };
  m.st = grandpalais_roof();
  for (int k_ = 0; k_ < K; k_++) m.quad(p(x0, k_), p(x1, k_), p(x1, k_ + 1), p(x0, k_ + 1));
  auto cap = [&](float cx, float s_, int j, int k_) { const float a = (PI * .5f) * k_ / (K / 2), b = -PI * .5f + PI * j / J; return vec3{cx + s_ * hw * cosf(a) * cosf(b), up * sinf(a), s_ * hw * cosf(a) * sinf(b)}; };
  for (int e = 0; e < 2; e++)
    if (round_ >> e & 1)
      for (int j = 0; j < J; j++)
        for (int k_ = 0; k_ < K / 2; k_++) {
          const float cx = e ? x1 : x0, s_ = e ? 1.f : -1.f;
          const vec3 a = cap(cx, s_, j + 1, k_), b = cap(cx, s_, j, k_), c = cap(cx, s_, j, k_ + 1), d = cap(cx, s_, j + 1, k_ + 1);
          if (k_ + 1 < K / 2) m.quad(a, b, c, d);
          else sheet({a, b, c});
        }
  m.st = grandpalais_iron();
  const float w = nr ? .34f : .6f, h = nr ? .16f : .2f;
  for (int i = 0; i <= n; i += nr ? 1 : 3)
    for (int k_ = 0; k_ < K; k_++) { const float x = lerp(x0, x1, (float)i / n); const vec3 a = p(x, k_), b = p(x, k_ + 1); grandpalais_rib(a, b, o((a + b) * .5f, x), w, h); }
  for (int k_ = nr ? 1 : 4; k_ < K; k_ += nr ? 1 : 4) { const vec3 a = p(x0, k_), b = p(x1, k_); grandpalais_rib(a, b, o(a, x0), k_ == K / 2 ? 1.1f : nr ? .16f : .6f, k_ == K / 2 ? .5f : nr ? .09f : .2f); }
  for (int e = 0; e < 2; e++)
    if (round_ >> e & 1) {
      const float cx = e ? x1 : x0, s_ = e ? 1.f : -1.f;
      for (int j = 0; j <= J; j += nr ? 1 : 5)
        for (int k_ = 0; k_ < K / 2; k_++) { const vec3 a = cap(cx, s_, j, k_), b = cap(cx, s_, j, k_ + 1); grandpalais_rib(a, b, o((a + b) * .5f, cx), w, h); }
      if (nr) for (int k_ = 1; k_ < K / 2; k_++) for (int j = 0; j < J; j++) { const vec3 a = cap(cx, s_, j, k_), b = cap(cx, s_, j + 1, k_); grandpalais_rib(a, b, o((a + b) * .5f, cx), .16f, .09f); }
    }
}
// The upright band of windows under the foot of a vault, from a to b (left to right from outside)
void grandpalais_band(vec2 a, vec2 b, float y0, float y1) {
  const vec2 c = (a + b) * .5f, d = b - a;
  const float L = len(d);
  Turned t(*this, {c.x, 0, c.y}, atan2f(d.y, d.x));
  m.st = grandpalais_pane(false), m.quad({-L * .5f, y0, 0}, {L * .5f, y0, 0}, {L * .5f, y1, 0}, {-L * .5f, y1, 0});
  m.st = grandpalais_iron();
  if (!nr && L < 12) return;
  box({-L * .5f, y1 - .5f, 0}, {L * .5f, y1, .5f}, 16);
  const int n = std::max(1, (int)roundf(L / (nr ? 2.5f : 5)));
  for (int i = 0; i <= n; i++) { const float x = (i - n * .5f) * L / n, w = !nr || i % 2 == 0 ? .22f : .08f; box({x - w, y0, 0}, {x + w, y1 - .5f, nr ? .24f : .3f}, 16 | 4 | 8); }
}
void grandpalais_frieze(float x0, float x1, float y0, float y1, float z, int seed) {  // the long mosaic under the ceiling of the colonnade: the arts of all ages on a ground of dull gold
  m.st = S(0x9a7348, M_PLAIN, .6f, .008f), m.quad({x0, y0, z}, {x1, y0, z}, {x1, y1, z}, {x0, y1, z});
  m.st = S(0x6e3428, M_PLAIN, .6f, .008f);
  for (float y : {y0, y1 - .22f}) m.quad({x0, y, z + .05f}, {x1, y, z + .05f}, {x1, y + .22f, z + .05f}, {x0, y + .22f, z + .05f});
  if (!nr) return;
  static const unsigned C[8] = {0xc9b48a, 0x5e6a74, 0x7d4634, 0xb88f52, 0x66705a, 0xd2c09c, 0x5c4634, 0x8c5a40};
  Rng r(seed);
  const float h = y1 - y0 - .5f, b = y0 + .22f;
  auto q = [&](vec2 A, vec2 B, vec2 C_, vec2 D, float o) { m.quad({A.x, A.y, z + o}, {B.x, B.y, z + o}, {C_.x, C_.y, z + o}, {D.x, D.y, z + o}); };
  for (float x = x0 + .7f; x < x1 - .7f; x += r.r(.42f, .85f)) {  // a crowd in robes, each with an arm out
    const float t = h * r.r(.74f, .9f), w = r.r(.26f, .38f), e = r.chance(.5f) ? 1.f : -1.f, lean = r.r(-.08f, .08f), o = .04f + .02f * r.i(3);
    m.st = S(C[r.i(8)], M_PLAIN, .7f, .008f);
    q({x - w, b}, {x + w, b}, {x + lean + .21f, b + t * .78f}, {x + lean - .21f, b + t * .78f}, o);
    if (e > 0) q({x + .1f, b + t * .58f}, {x + .62f, b + t * .56f}, {x + .62f, b + t * .62f}, {x + .1f, b + t * .72f}, o + .01f);
    else q({x - .62f, b + t * .56f}, {x - .1f, b + t * .58f}, {x - .1f, b + t * .72f}, {x - .62f, b + t * .62f}, o + .01f);
    m.st = S(0xc4a07c, M_PLAIN, .7f, .008f), q({x + lean - .12f, b + t * .8f}, {x + lean + .12f, b + t * .8f}, {x + lean + .11f, b + t}, {x + lean - .11f, b + t}, o + .01f);
  }
}
void grandpalais_man(vec3 p, float h, float turn, Pose pose) {  // near a figure(), from afar a post with a head
  if (nr) { figure(p, h, turn, pose); return; }
  m.cyl(p, p + vec3{0, h * .8f, 0}, h * .18f, h * .11f, 4, false), m.cyl(p + vec3{0, h * .78f, 0}, p + vec3{0, h, 0}, h * .09f, h * .03f, 3, false);
}
void grandpalais_group(vec3 c, float w, float h, float turn, int n) {  // a crowd in stone round a taller figure in its middle
  Turned t(*this, c, turn);
  grandpalais_man({0, h * .16f, -.2f}, h * .84f, 0, RAISE);
  for (int i = 0; i < n; i++) { const float u = n > 1 ? (i / (n - 1.f) - .5f) * 2 : 0; if (nr || i % 2 == 0) grandpalais_man({u * w * .42f, 0, .55f + .35f * (1 - fabsf(u))}, h * (.62f - .08f * fabsf(u)), u * .8f, i % 3 == 1 ? SEATED : STAND); }
  if (nr) m.cyl({0, 0, -.1f}, {0, h * .2f, -.1f}, w * .34f, w * .22f, 9);
}
// ============ part 0 ============
void grandpalais_middle() {
  const Finish wall = grandpalais_stone(), trim = grandpalais_trim();
  const float E = 15.8f, T = 18.8f, ZW = 93.5f, ZC = 98.8f, X = 25;
  // the porch: three great arches with doors, pairs of columns before the piers, a wide flight of stairs
  steps(-X, X, 101, 111.5f, ground(0, 111) - .1f, GP_F, 0, grandpalais_step());
  m.st = grandpalais_step(), m.quad({-X, GP_F, 101}, {X, GP_F, 101}, {X, GP_F, ZW}, {-X, GP_F, ZW}), solid({-X, -1, ZW}, {X, GP_F, 101});
  m.st = wall, pierced(-X, X, GP_F, E, ZW, 3, 8.4f, GP_F, 9.4f);
  for (int i = -1; i <= 1; i++) {
    const float c = i * X * 2 / 3;
    m.st = wall, reveal(c, 8.4f, GP_F, 9.4f, ZW - 2.6f, ZW);
    archPane(c, 8.4f, GP_F, 9.4f, ZW - 2.6f, grandpalais_pane(false));
    m.st = trim;
    const int n = nr ? 14 : 7;
    for (int j = 0; j < n; j++) {  // the archivolt
      const vec2 a = arch((float)j / n, 8.4f, false), b = arch((j + 1.f) / n, 8.4f, false), A = a * 1.2f, B = b * 1.2f;
      m.quad({c + a.x, 9.4f + a.y, ZW + .3f}, {c + b.x, 9.4f + b.y, ZW + .3f}, {c + B.x, 9.4f + B.y, ZW + .3f}, {c + A.x, 9.4f + A.y, ZW + .3f});
      if (nr) m.quad({c + A.x, 9.4f + A.y, ZW + .3f}, {c + B.x, 9.4f + B.y, ZW + .3f}, {c + B.x, 9.4f + B.y, ZW}, {c + A.x, 9.4f + A.y, ZW}), m.quad({c + b.x, 9.4f + b.y, ZW + .3f}, {c + a.x, 9.4f + a.y, ZW + .3f}, {c + a.x, 9.4f + a.y, ZW - .02f}, {c + b.x, 9.4f + b.y, ZW - .02f});
    }
    box({c - .7f, 13.2f, ZW}, {c + .7f, 15.2f, ZW + .75f}, 16);
    if (nr) {  // doors of oak below, iron and glass above
      const float z = ZW - 2.6f;
      m.st = wood(0x5a3d26);
      for (int j = -1; j <= 1; j++) box({c + j * 2.8f - 1.15f, GP_F, z}, {c + j * 2.8f + 1.15f, 7.6f, z + .18f}, 16 | 4);
      m.st = grandpalais_iron();
      box({c - 4.2f, 7.6f, z}, {c + 4.2f, 8.2f, z + .4f}, 16 | 1 | 2);
      for (int j = -2; j <= 2; j++) m.cyl({c + j * .2f, 8.2f, z + .15f}, {c + sinf(j * .52f) * 4.1f, 9.4f + cosf(j * .52f) * 4.1f, z + .15f}, .07f, .07f, 4, false);
      for (float y : {-1.4f, 1.4f}) box({c + y - .12f, GP_F, z}, {c + y + .12f, 7.6f, z + .3f}, 16 | 4 | 8);
    }
  }
  m.st = trim;
  for (float x : {-23.5f, -21.2f, -9.4f, -7.2f, 7.2f, 9.4f, 21.2f, 23.5f}) {
    if (!nr) { m.cyl({x, GP_F, ZC}, {x, E, ZC}, .85f, .76f, 7, false); continue; }
    box({x - 1.2f, GP_F, ZC - 1.2f}, {x + 1.2f, GP_F + 1.1f, ZC + 1.2f}, 4), column({x, GP_F + 1.1f, ZC}, .82f, E - GP_F - 1.1f), solidRound({x, 0, ZC}, 1.15f, GP_F, E);
  }
  // what the columns carry: ceiling, architrave, cornice, a parapet with groups over the pairs
  m.st = wall, m.quad({-X, E, ZW}, {X, E, ZW}, {X, E, ZC + 1.1f}, {-X, E, ZC + 1.1f}), box({-X, E, ZW}, {X, T, ZC + 1.1f}, 4 | 8 | 16 | 1 | 2);
  m.st = trim, cornice({{-X, ZC + 1.1f}, {X, ZC + 1.1f}}, T, 1.1f, 1.5f, false);
  if (nr) mould({{-X, ZC + 1.1f}, {X, ZC + 1.1f}}, {{0, E + .7f}, {.15f, E + .75f}, {.15f, E + .95f}, {0, E + 1}}, false);
  m.st = wall, box({-X, T, 90}, {X, T + 2.4f, ZC - .6f}, 4 | 8 | 16), m.st = trim, box({-X, T + 2.1f, ZC - 1.4f}, {X, T + 2.6f, ZC - .2f}, 16);
  for (float x : {-22.3f, -8.3f, 8.3f, 22.3f}) m.st = trim, box({x - 1.7f, T, ZC - .7f}, {x + 1.7f, T + 1.2f, ZC + 1.0f}, 16 | 4), m.st = carved(0xc6bca6, .022f), grandpalais_group({x, T + 1.2f, ZC + .1f}, 3.2f, 5.4f, 0, 2);
  solid({-X, 0, 74}, {X, 20, ZW - .1f});
  solid({-X, E, ZW}, {X, T, ZC + 1.1f});
  // the solid piers on either side, each with a group of figures before it
  for (float s_ : {-1.f, 1.f}) {
    const float a = s_ > 0 ? X : -36.f, b = s_ > 0 ? 36.f : -X, c = (a + b) * .5f, Z1 = 101.6f, TP = 21.4f;
    m.st = wall, box({a, -1.5f, 74}, {b, TP, Z1}, 4 | 16 | 8);
    solid({a, -1.5f, 74}, {b, TP, Z1});
    grandpalais_bands({{a, 92}, {a, Z1}, {b, Z1}, {b, 92}}, -1.5f, GP_F, TP - 2.4f, .9f, 1.6f);
    m.st = trim, mould({{a, 92}, {a, Z1}, {b, Z1}, {b, 92}}, {{0, TP - .5f}, {.35f, TP - .4f}, {.35f, TP}, {0, TP + .02f}}, false);
    m.st = zinc(), m.quad({a, TP - .05f, Z1}, {b, TP - .05f, Z1}, {b, TP - .05f, 74}, {a, TP - .05f, 74});
    { Turned t(*this, {c, 0, Z1}); m.st = trim; grandpalais_window(0, 8.4f, 3.4f, 7.2f, true, stone(0xa89d88, 0, .008f), .5f); if (nr) figure({0, 8.5f, .35f}, 5.4f, 0, STAND); for (float x : {-4.4f, 4.4f}) pilaster({x, GP_F, 0}, 1.3f, 14.4f - GP_F + 1.6f, .3f); }
    m.st = trim, box({c - 3.2f, -1, Z1 - .1f}, {c + 3.2f, 3.4f, Z1 + 3.9f}, 16 | 4), box({c - 3.45f, 3.4f, Z1 - .1f}, {c + 3.45f, 3.8f, Z1 + 4.15f}, 16), solid({c - 3.4f, -1, Z1}, {c + 3.4f, 8, Z1 + 4.1f});
    m.st = carved(0xc6bca6, .022f), grandpalais_group({c, 3.8f, Z1 + 1.7f}, 5.2f, 5.2f, 0, 5);
  }
  m.st = zinc(), m.quad({-X, T + 2, 97.6f}, {X, T + 2, 97.6f}, {X, T + 2, 74}, {-X, T + 2, 74});
  // the crossing: a hall across the nave, and over the middle the shallow dome with its lantern and the flag
  { Turned t(*this, {0, GP_S, GP_AX}, PI / 2); grandpalais_vault(-27, 24, 17, 14.6f, 3); }
  { Turned t(*this, {0, GP_S, GP_AX}); grandpalais_vault(-38, 38, GP_HW, GP_UP, 0); }
  for (float s_ : {-1.f, 1.f}) for (int e = 0; e < 2; e++) {
    const float x0 = s_ > 0 ? 17.f : -38.f, x1 = x0 + 21;
    if (e == 0) grandpalais_band({x0, 74}, {x1, 74}, GP_T - .6f, GP_S);
    else grandpalais_band({x1, 26}, {x0, 26}, 13, GP_S);
  }
  for (int i = 0; i < 6; i++) { const float a = PI * i / 6, b = PI * (i + 1) / 6; grandpalais_band({-17 * cosf(a), 74 + 17 * sinf(a)}, {-17 * cosf(b), 74 + 17 * sinf(b)}, T, GP_S), grandpalais_band({17 * cosf(a), 23 - 17 * sinf(a)}, {17 * cosf(b), 23 - 17 * sinf(b)}, 13, GP_S); }
  m.st = zinc(), m.quad({-38, GP_T - .1f, 26}, {38, GP_T - .1f, 26}, {38, GP_T - .1f, 6}, {-38, GP_T - .1f, 6});  // the roof behind the crossing, and the step down to the galleries
  m.st = wall, m.quad({51, 15, 6}, {-51, 15, 6}, {-51, GP_T - .1f, 6}, {51, GP_T - .1f, 6});
  const vec3 d{0, 36.0f, GP_AX};
  const std::vector<vec2> dome = bowl(19.5f, 8.4f, nr ? 7 : 4, 3.2f);
  m.st = grandpalais_iron(), lathe(d, {{19.4f, -7}, {19.4f, -1.2f}, {20.4f, -.7f}, {20.4f, .1f}, {19.5f, .15f}}, nr ? 32 : 16);
  m.st = grandpalais_roof(), lathe(d, dome, nr ? 32 : 16);
  m.st = grandpalais_iron();
  if (nr) { ribs(d, dome, 32, .34f, .14f); for (int i = 1; i < 7; i++) lathe(d + vec3{0, dome[i].y, 0}, {{dome[i].x + .10f, -.12f}, {dome[i].x + .04f, .12f}}, 32); }
  else for (int i = 0; i < 8; i++) for (size_t j = 0; j + 1 < dome.size(); j++) { const float t = TAU * i / 8; const vec3 e{cosf(t), 0, sinf(t)}; grandpalais_rib(d + e * dome[j].x + vec3{0, dome[j].y, 0}, d + e * dome[j + 1].x + vec3{0, dome[j + 1].y, 0}, norm(e * .5f + vec3{0, 1, 0}), .7f, .2f); }
  const vec3 l = d + vec3{0, 8.4f, 0};
  lathe(l, {{3.6f, -.5f}, {3.7f, .5f}, {3.2f, .6f}}, nr ? 16 : 8);
  if (nr) for (int i = 0; i < 16; i++) { const float a = TAU * i / 16; m.cyl(l + vec3{cosf(a) * 3.4f, .5f, sinf(a) * 3.4f}, l + vec3{cosf(a) * 3.4f, 1.5f, sinf(a) * 3.4f}, .06f, .06f, 4, false); }
  lathe(l, {{3.5f, 1.5f}, {3.5f, 1.65f}, {3.3f, 1.65f}}, nr ? 16 : 8);
  for (int i = 0; i < 8; i++) { const float a = TAU * i / 8; m.cyl(l + vec3{cosf(a) * 2.0f, .5f, sinf(a) * 2.0f}, l + vec3{cosf(a) * 1.9f, 5.2f, sinf(a) * 1.9f}, nr ? .16f : .3f, nr ? .14f : .28f, nr ? 6 : 3, false); }
  lathe(l, {{2.4f, 5.1f}, {2.5f, 5.5f}, {2.1f, 5.7f}, {1.5f, 6.9f}, {.6f, 7.7f}, {.35f, 8.6f}, {0, 8.8f}}, nr ? 14 : 7);
  flag(l + vec3{0, 8.4f, 0}, 11.5f, .4f);
  solid({-36, -2, 6}, {36, GP_T, 74});
  lamp({0, 9, 104}, vec3{1, .78f, .5f} * 10, 30);
}
// ============ parts 1 and 2 ============
void grandpalais_end(float s_) {
  const Finish wall = grandpalais_stone(), trim = grandpalais_trim();
  auto X = [&](float a, float b, float y0, float z0, float y1, float z1, int skip = 0) { m.bbox({std::min(s_ * a, s_ * b), y0, z0}, {std::max(s_ * a, s_ * b), y1, z1}, skip); };
  auto Q = [&](float x0, float y0, float z0, float x1, float y1, float z1) { solid({std::min(s_ * x0, s_ * x1), y0, z0}, {std::max(s_ * x0, s_ * x1), y1, z1}); };
  const float ZW = 92, ZC = 97.3f, X0 = 36, X1 = 95;
  const std::vector<grandpalais_Row> two{{4.2f, 6.2f, 2.7f, false}, {11.6f, 2.0f, 2.4f, false}};
  // ---- the colonnade: podium, wall with tall windows, mosaic, columns, ceiling, cornice and balustrade ----
  m.st = wall, X(X0, X1, -1.5f, ZW, GP_F, ZC + 1.5f, 4 | 1 | 2 | 16), Q(X0, -1.5f, ZW - 1, X1, GP_F, ZC + 1.5f);
  m.st = trim, X(X0, X1, GP_F - .35f, ZC + 1.4f, GP_F + .02f, ZC + 1.75f, 16 | 1 | 2);
  const int n = 11;
  const float P = 5.15f, x0 = 41.0f;
  {
    const vec2 a{s_ > 0 ? X0 : -X1, ZW}, b{s_ > 0 ? X1 : -X0, ZW};
    grandpalais_run(a, b, GP_F, GP_C, n, {{3.4f, 6.9f, 2.6f, false}}, 31);
    grandpalais_frieze(a.x + 1, b.x - 1, 11.3f, 14.3f, ZW + (nr ? .12f : .3f), s_ > 0 ? 4 : 5);
  }
  if (nr) {  // small windows in the podium
    m.st = grandpalais_pane(false);
    for (int i = 0; i < n; i++) { const float x = s_ * (x0 + P * (i + .5f)); if (i < n - 1) m.quad({x - .8f, 1.0f, ZC + 1.53f}, {x + .8f, 1.0f, ZC + 1.53f}, {x + .8f, 2.0f, ZC + 1.53f}, {x - .8f, 2.0f, ZC + 1.53f}); }
  }
  m.st = trim;
  for (int i = 0; i < n; i++) {
    const float x = s_ * (x0 + P * i);
    if (nr) box({x - .95f, GP_F, ZC - .95f}, {x + .95f, GP_F + .9f, ZC + .95f}, 4), column({x, GP_F + .9f, ZC}, .66f, GP_C - GP_F - .9f, true), solidRound({x, 0, ZC}, .95f, GP_F, GP_C);
    else m.cyl({x, GP_F, ZC}, {x, GP_C, ZC}, .72f, .62f, 6, false);
    if (nr && i + 1 < n) {
      const float a = std::min(x, x + s_ * P) + .95f;
      balustrade({a, GP_F, ZC + .3f}, {a + P - 1.9f, GP_F, ZC + .3f}, .95f, .40f);
    }
  }
  Q(X0, GP_F, ZC + .1f, X1, GP_F + .95f, ZC + .5f);
  m.st = wall;
  { const float a = s_ > 0 ? X0 : -X1, b = s_ > 0 ? X1 : -X0; m.quad({a, GP_C, ZW}, {b, GP_C, ZW}, {b, GP_C, ZC + .85f}, {a, GP_C, ZC + .85f}), m.quad({a, GP_C, ZC + .85f}, {b, GP_C, ZC + .85f}, {b, GP_T, ZC + .85f}, {a, GP_T, ZC + .85f});
    m.st = trim, cornice({{a, ZC + .85f}, {b, ZC + .85f}}, GP_T, .95f, 1.3f, false);
    if (nr) mould({{a, ZC + .85f}, {b, ZC + .85f}}, {{0, GP_C + .6f}, {.12f, GP_C + .65f}, {.12f, GP_C + .8f}, {0, GP_C + .85f}}, false);
    grandpalais_rail({a, GP_T, ZC + .5f}, {b, GP_T, ZC + .5f}, 1.5f, .62f);
    for (int i = 0; i < 6; i++) { const float x = lerp(a, b, (i + .5f) / 6); m.st = trim; if (nr) lathe({x, GP_T + 1.5f, ZC + .5f}, {{.28f, 0}, {.16f, .3f}, {.5f, .75f}, {.56f, 1.15f}, {.4f, 1.25f}, {.3f, 1.55f}, {0, 1.8f}}, 9); else m.cyl({x, GP_T + 1.5f, ZC + .5f}, {x, GP_T + 3.1f, ZC + .5f}, .5f, .3f, 4); }
  }
  solid({s_ > 0 ? 36.f : -98.f, -2, 74}, {s_ > 0 ? 98.f : -36.f, 20, ZW});
  // ---- the cut corner: an arched portal between pairs of columns, stairs before it, an empty pedestal on top ----
  const std::vector<vec2> corner = grandpalais_path(s_, {{X1, ZC + 1.5f}, {98.8f, ZC + 1.5f}, {115.2f, 82.4f}, {115.2f, 77}});
  const float CT = 21.0f;
  m.st = wall;
  for (int i = 0; i < 3; i++) if (i != 1) m.quad({corner[i].x, -2, corner[i].y}, {corner[i + 1].x, -2, corner[i + 1].y}, {corner[i + 1].x, CT, corner[i + 1].y}, {corner[i].x, CT, corner[i].y});
  m.quad({s_ * X1, GP_T - 2, s_ > 0 ? 77.f : ZC + 1.5f}, {s_ * X1, GP_T - 2, s_ > 0 ? ZC + 1.5f : 77.f}, {s_ * X1, CT, s_ > 0 ? ZC + 1.5f : 77.f}, {s_ * X1, CT, s_ > 0 ? 77.f : ZC + 1.5f});
  m.quad({s_ * X1, GP_F, s_ > 0 ? ZW : ZC + 1.5f}, {s_ * X1, GP_F, s_ > 0 ? ZC + 1.5f : ZW}, {s_ * X1, GP_C, s_ > 0 ? ZC + 1.5f : ZW}, {s_ * X1, GP_C, s_ > 0 ? ZW : ZC + 1.5f});
  grandpalais_bands(corner, -2, GP_F, GP_T, .95f, 1.3f);
  m.st = trim, mould(corner, {{0, CT - .6f}, {.4f, CT - .45f}, {.4f, CT}, {0, CT + .02f}}, false);
  m.st = zinc(), sheet({{s_ * (s_ > 0 ? X1 : 115.2f), CT - .02f, s_ > 0 ? ZC + 1.5f : 82.4f}, {s_ * 98.8f, CT - .02f, ZC + 1.5f}, {s_ * (s_ > 0 ? 115.2f : X1), CT - .02f, s_ > 0 ? 82.4f : ZC + 1.5f}});
  { const std::vector<vec3> q{{s_ * X1, CT - .02f, ZC + 1.5f}, {s_ * 115.2f, CT - .02f, 82.4f}, {s_ * 115.2f, CT - .02f, 77}, {s_ * X1, CT - .02f, 77}}; if (s_ > 0) sheet(q); else sheet({q[3], q[2], q[1], q[0]}); }
  {
    const float L = len(vec2{16.4f, 16.4f}), h = L * .5f, w = 6.6f, sp = 8.6f;
    Turned t(*this, {s_ * 107, 0, 90.6f}, -s_ * PI / 4);
    m.st = wall, pierced(-h, h, -2, CT, 0, 1, w, GP_F, sp), reveal(0, w, GP_F, sp, -2.2f, 0, false, true, true), archPane(0, w, GP_F, sp, -2.2f, grandpalais_pane(false));
    m.st = trim;
    const int N = nr ? 14 : 6;
    for (int j = 0; j < N; j++) { const vec2 a = arch((float)j / N, w, false), b = arch((j + 1.f) / N, w, false), A = a * 1.2f, B = b * 1.2f; m.quad({a.x, sp + a.y, .3f}, {b.x, sp + b.y, .3f}, {B.x, sp + B.y, .3f}, {A.x, sp + A.y, .3f}), m.quad({A.x, sp + A.y, .3f}, {B.x, sp + B.y, .3f}, {B.x, sp + B.y, 0}, {A.x, sp + A.y, 0}); }
    box({-.6f, sp + 3.0f, 0}, {.6f, sp + 4.9f, .8f}, 16);
    if (nr) { m.st = wood(0x5a3d26), box({-2.0f, GP_F, -2.2f}, {2.0f, 7.4f, -2.0f}, 16 | 4), m.st = grandpalais_iron(), box({-w * .5f, 7.4f, -2.2f}, {w * .5f, 8.0f, -1.8f}, 16 | 1 | 2); for (float x : {-2.1f, 0.f, 2.1f}) box({x - .1f, x == 0 ? 8.f : GP_F, -2.2f}, {x + .1f, sp + 3.1f - fabsf(x) * .5f, -1.9f}, 16 | 4 | 8); }
    m.st = wall, box({-9.1f, -2, 0}, {-4.6f, GP_F, 2.4f}, 16 | 4), box({4.6f, -2, 0}, {9.1f, GP_F, 2.4f}, 16 | 4);
    for (float e : {-1.f, 1.f}) {  // a pair of columns, and over it a piece of the cornice that comes forward
      const float c = e * 6.85f;
      m.st = trim;
      for (float x : {-1.05f, 1.05f}) if (nr) column({c + x, GP_F, 1.35f}, .66f, GP_C - GP_F); else m.cyl({c + x, GP_F, 1.35f}, {c + x, GP_C, 1.35f}, .7f, .62f, 6, false);
      m.st = wall, box({c - 2.0f, GP_C, 0}, {c + 2.0f, GP_T - 1.2f, 2.2f}, 16);
      m.st = trim, box({c - 2.5f, GP_T - 1.2f, 0}, {c + 2.5f, GP_T, 3.0f}, 16);
      m.st = carved(0xc6bca6, .022f), grandpalais_man({c, GP_T, 1.5f}, 4.4f, e * .3f, e > 0 ? RAISE : STAND);
      if (nr) grandpalais_man({c - e * 1.3f, GP_T, 1.7f}, 3.0f, -e * .3f, SEATED);
    }
    m.st = trim, box({-5.6f, CT, -7.5f}, {5.6f, CT + 1.4f, -.6f}, 4), box({-5.0f, CT + 1.4f, -7}, {5.0f, CT + 3.2f, -1.1f}, 4), box({-5.4f, CT + 3.2f, -7.4f}, {5.4f, CT + 3.6f, -.7f});  // where the chariot will stand again
    if (nr) {
      m.st = grandpalais_step();
      const float g_ = ground(s_ * 112, 96) - .1f;
      const int k_ = 19;
      for (int i = 0; i < k_; i++) box({-4.6f, i ? g_ + (GP_F - g_) * i / k_ : g_ - .5f, 0}, {4.6f, g_ + (GP_F - g_) * (i + 1) / k_, 2.2f + (k_ - i) * .36f}, 4 | 16);
    }
  }
  if (nr) {  // the stairs go with the cut corner
    const float g_ = ground(s_ * 112, 96) - .1f, a = -s_ * PI / 4, run = 19 * .36f, mid = 2.2f + run * .5f;
    const vec3 c = at({s_ * (107 + mid * .7071f), 0, 90.6f + mid * .7071f});
    const int i = k.solid(SOL_STEPS, {c.x, 0, c.z}, {run * .5f, 0, 4.6f}, yaw + a - PI / 2, base + g_ - .5f, base + g_, base + GP_F, SF_CONCRETE);
    k.sol[i].R = 19;
    solidTurned({s_ * (107 + .9f * .7071f), 0, 90.6f + .9f * .7071f}, 4.6f, 1.4f, a, -1, GP_F);
    for (float e : {-1.f, 1.f}) { const float u = e * 6.85f; solidTurned({s_ * 107 + u * cosf(a) + 1.2f * s_ * .7071f, 0, 90.6f + u * sinf(a) + 1.2f * .7071f}, 2.3f, 1.3f, a, -2, GP_C); }
    lamp({s_ * 112, 8, 95.6f}, vec3{1, .78f, .5f} * 8, 22);
  }
  solidPrism({{s_ * X1, ZC + 1.5f}, {s_ * 98.8f, ZC + 1.5f}, {s_ * 115.2f, 82.4f}, {s_ * 115.2f, 77}, {s_ * X1, 77}}, -2, CT);
  // ---- round the end of the nave and along the back ----
  const std::vector<vec2> end = grandpalais_path(s_, {{114, 78}, {118, 66}, {120, 50}, {118, 34}, {114, 20}, {114, 6}, {51, 6}});
  const std::vector<int> bays = s_ > 0 ? std::vector<int>{2, 3, 3, 2, 2, 10} : std::vector<int>{10, 2, 2, 3, 3, 2};
  for (int i = 0; i < 6; i++) grandpalais_run(end[i], end[i + 1], -2, GP_T, bays[i], two, 50 + i, 1.1f, GP_F, GP_T - 1.6f);
  grandpalais_bands(end, -2, GP_F, GP_T, .95f, 1.3f);
  m.st = trim;
  for (int i = 0; i < 6; i++) grandpalais_rail({end[i].x, GP_T, end[i].y}, {end[i + 1].x, GP_T, end[i + 1].y}, 1.4f, 1.0f);
  solidPrism({{s_ * 36, 6}, {s_ * 114, 6}, {s_ * 118.2f, 34}, {s_ * 120.2f, 50}, {s_ * 118.2f, 66}, {s_ * 36, 74}}, -2, GP_T), solidPrism({{s_ * 36, 74}, {s_ * 118, 66}, {s_ * 114, 78}, {s_ * 36, 78}}, -2, GP_T);
  m.st = zinc();
  prism({{s_ * 38, 6}, {s_ * 114, 6}, {s_ * 114, 20}, {s_ * 118, 34}, {s_ * 120, 50}, {s_ * 118, 66}, {s_ * 114, 78}, {s_ * 95, 78}, {s_ * 95, 97.6f}, {s_ * 38, 97.6f}}, 0, GP_T - .1f, true, false);
  // ---- the nave ----
  { Turned t(*this, {0, GP_S, GP_AX}); if (s_ > 0) grandpalais_vault(38, 91, GP_HW, GP_UP, 2); else grandpalais_vault(-91, -38, GP_HW, GP_UP, 1); }
  std::vector<vec2> foot{{38, 74}, {91, 74}};
  for (int i = 1; i < 6; i++) { const float a = PI * .5f - PI * i / 6; foot.push_back({91 + cosf(a) * GP_HW, GP_AX + sinf(a) * GP_HW}); }
  foot.push_back({91, 26}), foot.push_back({38, 26});
  foot = grandpalais_path(s_, foot);
  for (size_t i = 0; i + 1 < foot.size(); i++) grandpalais_band(foot[i], foot[i + 1], GP_T - .4f, GP_S);
}
// ============ part 3 ============
void grandpalais_back() {
  const Finish wall = grandpalais_stone(), trim = grandpalais_trim();
  const std::vector<grandpalais_Row> two{{3.6f, 4.6f, 2.4f, false}, {10.0f, 3.4f, 2.2f, false}};
  const float H = 15.6f;
  // ---- the galleries between the two palaces, with the end of the crossing over them ----
  for (float s_ : {-1.f, 1.f}) {
    const std::vector<vec2> p = grandpalais_path(s_, {{51, 6}, {51, s_ > 0 ? -58.f : -46.f}});
    grandpalais_run(p[0], p[1], -2, H, 9, two, s_ > 0 ? 71 : 72, 1.0f, GP_F - .6f, H - 1.4f), grandpalais_bands(p, -2, GP_F - .6f, H, .8f, 1.2f);
    solid({s_ > 0 ? 0.f : -51.f, -2, -56}, {s_ > 0 ? 51.f : 0.f, H, 6});
    m.st = zinc();
    m.quad({s_ > 0 ? 20.f : -51.f, H - .1f, 6}, {s_ > 0 ? 51.f : -20.f, H - .1f, 6}, {s_ > 0 ? 51.f : -20.f, H - .1f, -58}, {s_ > 0 ? 20.f : -51.f, H - .1f, -58});
    gable(s_ > 0 ? 25.f : -46.f, -50, s_ > 0 ? 46.f : -25.f, 4, H, 4.6f, false, wall);
    m.st = grandpalais_roof(), box({s_ * 35.5f - 3, H + 3.4f, -44}, {s_ * 35.5f + 3, H + 5.1f, -2}, 4);
  }
  m.st = wall, box({-20, H - 1, -56}, {20, GP_S - 1, 6}, 4 | 8);
  m.st = zinc(), m.quad({-20, GP_S - 1.02f, 6}, {20, GP_S - 1.02f, 6}, {20, GP_S - 1.02f, -56}, {-20, GP_S - 1.02f, -56});
  { Turned t(*this, {0, GP_S - 1, -20}, PI / 2); grandpalais_vault(-24, 26, 13, 9, 1); }
  // ---- the palace on Avenue Franklin Roosevelt, a little askew; in its frame z looks out at the street ----
  const float turn = PI - .1096f, L = 74, D = 23.5f, T = 18.4f;
  const vec3 mid{1.07f, 0, -74.9f};
  solidTurned(mid, L + .3f, D + .3f, turn, -2, T);
  Turned t(*this, mid, turn);
  const std::vector<vec2> ring = Site::box(-L, -D, L, D);
  const std::vector<grandpalais_Row> front{{3.2f, 4.8f, 2.5f, false}, {10.2f, 5.0f, 2.5f, true}};
  for (float s_ : {-1.f, 1.f}) {
    grandpalais_run(s_ > 0 ? vec2{17, D} : vec2{-L, D}, s_ > 0 ? vec2{L, D} : vec2{-17, D}, -2, T, 10, front, s_ > 0 ? 81 : 82, 1.1f, 9.0f, T - 1.8f);
    grandpalais_run(s_ > 0 ? vec2{L, D} : vec2{-L, -D}, s_ > 0 ? vec2{L, -D} : vec2{-L, D}, -2, T, 8, front, s_ > 0 ? 83 : 84, 1.1f, 9.0f, T - 1.8f);
    grandpalais_run(s_ > 0 ? vec2{L, -D} : vec2{-45, -D}, s_ > 0 ? vec2{45, -D} : vec2{-L, -D}, -2, T, 4, front, 85, 1.1f, 9.0f, T - 1.8f);
  }
  grandpalais_bands(ring, -2, 2.4f, T, .9f, 1.4f, true);
  m.st = trim, mould(ring, {{0, 8.4f}, {.3f, 8.5f}, {.3f, 8.9f}, {0, 9.0f}});
  for (int i = 0; i < 4; i++) { const vec2 a = ring[(4 - i) % 4], b = ring[3 - i]; grandpalais_rail({a.x, T, a.y}, {b.x, T, b.y}, 1.3f, 1.2f); }
  m.st = zinc(0x8f989e), hip(-L + 2, -D + 2, L - 2, D - 2, T, 9, 4.6f, grandpalais_roof());
  // the entrance: a deep porch with four pairs of columns on a flight of stairs, a drum with a flat dome behind it
  const float Z = D + 3.4f, W = 17, F = 2.6f, E = 14.2f;
  m.st = wall, box({-W, -2, D - 6}, {W, T + 1.8f, D + .8f}, 4 | 8 | 16), box({-W, -2, D}, {W, F, Z + 1.4f}, 4 | 16);
  m.st = trim;
  for (float x : {-15.4f, -13.4f, -5.6f, -3.8f, 3.8f, 5.6f, 13.4f, 15.4f}) { if (nr) column({x, F, Z}, .64f, E - F); else m.cyl({x, F, Z}, {x, E, Z}, .7f, .62f, 6, false); }
  m.st = wall, box({-W, E, D}, {W, T - 1.6f, Z + .8f}, 16);
  m.st = trim, cornice({{-W, D}, {-W, Z + .8f}, {W, Z + .8f}, {W, D}}, T - .4f, 1.0f, 1.5f, false);
  m.st = wall, box({-W + .3f, T - .42f, D}, {W - .3f, T + 1.6f, Z}, 4 | 16);
  m.st = trim, box({-W, T + 1.6f, D - 6}, {W, T + 2.0f, Z + .3f}, 0);
  m.st = carved(0xc6bca6, .022f);
  for (float x : {-14.4f, -4.7f, 4.7f, 14.4f}) grandpalais_group({x, T + 2, Z - .9f}, 2.6f, 4.2f, 0, nr ? 2 : 1);
  { Turned q(*this, {0, 0, D + .8f}); m.st = trim; for (int i = -1; i <= 1; i++) grandpalais_window(i * 9.4f, F, 3.8f, 9.0f, true, i ? grandpalais_pane(false) : wood(0x4a3222), .5f); }
  m.st = wall, lathe({0, 0, D - 15}, {{12.6f, T}, {12.6f, T + 5.2f}}, nr ? 28 : 14);
  m.st = trim, lathe({0, 0, D - 15}, {{12.6f, T + 4.2f}, {13.4f, T + 4.8f}, {13.4f, T + 5.4f}, {12.2f, T + 5.5f}}, nr ? 28 : 14);
  m.st = zinc(0x8f989e), lathe({0, T + 5.5f, D - 15}, bowl(12.2f, 5.4f, nr ? 6 : 3, 2.2f), nr ? 28 : 14);
  m.st = grandpalais_roof(), lathe({0, T + 10.9f, D - 15}, {{2.4f, 0}, {2.4f, 1.0f}, {0, 1.8f}}, nr ? 14 : 7);
  if (nr) {
    m.st = grandpalais_step();
    for (int i = 0; i < 16; i++) { const int n = 16; box({-11, i ? F * i / n : -.6f, Z + 1.4f}, {11, F * (i + 1) / n, Z + 1.4f + (n - i) * .33f}, 4 | 16); }
  }
  if (nr) {
    auto W_ = [&](float x, float z) { return vec3{mid.x + x * cosf(turn) - z * sinf(turn), 0, mid.z + x * sinf(turn) + z * cosf(turn)}; };
    const float run = 16 * .33f;
    const vec3 c = at(W_(0, Z + 1.4f + run * .5f));
    const int i = k.solid(SOL_STEPS, {c.x, 0, c.z}, {run * .5f, 0, 11}, yaw + turn - PI / 2, base - .5f, base, base + F, SF_CONCRETE);
    k.sol[i].R = 16;
    solidTurned(W_(0, (D + Z + 1.4f) * .5f), W, (Z + 1.4f - D) * .5f, turn, -1, F);
    for (float x : {-15.4f, -13.4f, -5.6f, -3.8f, 3.8f, 5.6f, 13.4f, 15.4f}) solidRound(W_(x, Z), .8f, F, E);
    lamp(W_(0, Z + 5), vec3{1, .78f, .5f} * 8, 22);
  }
}
// ============ part 4 ============
// The Petit Palais, in a frame of its own: x to the right of somebody who comes from the avenue, z out of its front
void grandpalais_petit() {
  const vec3 O{-1.3f, 0, 187};
  const Finish wall = grandpalais_stone(), trim = grandpalais_trim(), gilt = grandpalais_gilt();
  const float F = 2.8f, E = 11.6f, T = 13.8f;
  auto Q = [&](float x0, float y0, float z0, float x1, float y1, float z1) { solid({O.x - x1, y0, O.z - z1}, {O.x - x0, y1, O.z - z0}); };
  Turned t0(*this, O, PI);
  // ---- the porch: one great arch with a gilded gate, columns, a dome behind it ----
  const float W = 13.5f, Z = 3.2f, w = 9.2f, sp = 10.6f, TP = 18.2f;
  m.st = wall, pierced(-W, W, F, TP, Z, 1, w, F, sp);
  reveal(0, w, F, sp, Z - 2.4f, Z);
  m.quad({W, -1.5f, Z}, {W, -1.5f, -14}, {W, TP, -14}, {W, TP, Z}), m.quad({-W, -1.5f, -14}, {-W, -1.5f, Z}, {-W, TP, Z}, {-W, TP, -14}), m.quad({W, 12, -14}, {-W, 12, -14}, {-W, TP, -14}, {W, TP, -14});
  archPane(0, w, F, sp, Z - 2.4f, grandpalais_pane(true));
  m.st = trim;
  const int N = nr ? 18 : 8;
  for (int j = 0; j < N; j++) {
    const vec2 a = arch((float)j / N, w, false), b = arch((j + 1.f) / N, w, false), A = a * 1.26f, B = b * 1.26f;
    m.quad({a.x, sp + a.y, Z + .35f}, {b.x, sp + b.y, Z + .35f}, {B.x, sp + B.y, Z + .35f}, {A.x, sp + A.y, Z + .35f}), m.quad({A.x, sp + A.y, Z + .35f}, {B.x, sp + B.y, Z + .35f}, {B.x, sp + B.y, Z}, {A.x, sp + A.y, Z});
  }
  if (nr) {  // the gate: bars, a sun of iron in the arch, all of it gilded
    const float z = Z - 2.2f;
    m.st = gilt;
    for (int i = -8; i <= 8; i++) { const float x = i * .52f; m.cyl({x, F, z}, {x, sp - .2f, z}, i % 4 == 0 ? .13f : .045f, i % 4 == 0 ? .13f : .045f, 5, false); }
    for (float y : {F + .15f, F + 1.5f, F + 5.2f, sp}) box({-w * .5f, y - .11f, z - .1f}, {w * .5f, y + .11f, z + .12f}, 1 | 2);
    for (int i = 0; i <= 12; i++) { const float a = PI * i / 12; m.cyl({cosf(a) * 1.1f, sp + sinf(a) * 1.1f, z}, {cosf(a) * 4.5f, sp + sinf(a) * 4.5f, z}, .06f, .05f, 5, false); }
    for (float r_ : {1.1f, 2.7f, 4.4f}) for (int i = 0; i < 14; i++) { const float a = PI * i / 14, b = PI * (i + 1) / 14; m.cyl({cosf(a) * r_, sp + sinf(a) * r_, z}, {cosf(b) * r_, sp + sinf(b) * r_, z}, .09f, .09f, 5, false); }
    m.ball({0, sp + .3f, z + .1f}, {.7f, .7f, .25f}, 10, 6);
    for (float x : {-3.1f, -1.05f, 1.05f, 3.1f}) m.ball({x, F + 3.4f, z}, {.5f, .75f, .14f}, 9, 6);
  } else {
    m.st = gilt;
    const float z = Z - 2.1f;
    for (int i = -2; i <= 2; i++) box({i * 2.1f - .22f, F, z}, {i * 2.1f + .22f, sp + (i % 2 ? 2.8f : 3.6f) - (i == 0 ? 0 : fabsf((float)i) * .4f), z + .2f}, 16 | 4 | 8);
    for (float y : {F + 5.2f, sp}) box({-w * .5f, y - .3f, z}, {w * .5f, y + .3f, z + .3f}, 16 | 1 | 2);
  }
  for (float s_ : {-1.f, 1.f}) {
    m.st = wall, box({s_ * 9.4f - 3.9f, -1.5f, Z}, {s_ * 9.4f + 3.9f, F, Z + 2.6f}, 16 | 4), Q(s_ * 9.4f - 3.9f, -1.5f, Z, s_ * 9.4f + 3.9f, E, Z + 2.6f);
    m.st = trim;
    for (float x : {7.4f, 11.6f}) if (nr) column({s_ * x, F, Z + 1.4f}, .62f, E - F); else m.cyl({s_ * x, F, Z + 1.4f}, {s_ * x, E, Z + 1.4f}, .68f, .6f, 6, false);
    m.st = wall, box({s_ * 9.5f - 3.6f, E, Z}, {s_ * 9.5f + 3.6f, T - 1.0f, Z + 2.2f}, 16);
    m.st = trim, box({s_ * 9.5f - 4.0f, T - 1.0f, Z}, {s_ * 9.5f + 4.0f, T, Z + 2.9f}, 16);
    m.st = carved(0xc6bca6, .022f), grandpalais_group({s_ * 9.5f, T, Z + 1.3f}, 3.4f, 4.6f, s_ * .2f, nr ? 2 : 1);
  }
  m.st = trim, cornice({{-W, -14}, {-W, Z}, {W, Z}, {W, -14}}, TP, .9f, 1.3f, false);
  if (nr) { m.st = carved(0xc6bca6, .022f); for (float x : {-3.3f, 3.3f}) figure({x, sp + 4.4f, Z + .3f}, 2.6f, x * .1f, WINGS); figure({0, TP - 3.0f, Z + .5f}, 2.6f, 0, SEATED); }
  m.st = zinc(0x8f989e), m.quad({-W, TP, Z}, {W, TP, Z}, {W, TP, -14}, {-W, TP, -14});
  const vec3 d{0, TP, -10.5f};
  const std::vector<vec2> shape{{11.4f, 0}, {11.2f, 1.6f}, {10.5f, 4.0f}, {9.0f, 6.5f}, {6.8f, 8.6f}, {4.3f, 10.0f}, {2.3f, 10.7f}}, dome = nr ? shape : std::vector<vec2>{shape[0], shape[2], shape[4], shape[6]};
  m.st = wall, lathe(d, {{11.8f, -4}, {11.8f, 3.0f}}, nr ? 32 : 14);
  m.st = trim, lathe(d, {{11.8f, 2.2f}, {12.6f, 2.8f}, {12.6f, 3.4f}, {11.4f, 3.5f}}, nr ? 32 : 14);
  m.st = slate(0x565b5e), lathe(d + vec3{0, 3.5f, 0}, dome, nr ? 32 : 14);
  m.st = lead(0x7f8688), ribs(d + vec3{0, 3.5f, 0}, dome, nr ? 16 : 8, nr ? .5f : .9f, .2f, PI / 16);
  if (nr) for (int i = 0; i < 8; i++) {  // round windows in the foot of the dome
    Turned q(*this, d + vec3{0, 3.5f, 0}, i * PI / 4);
    m.st = lead(0x8b9293);
    box({-1.0f, 1.2f, 10}, {1.0f, 3.0f, 11.5f}, 16), box({-1.3f, .8f, 10}, {1.3f, 1.2f, 11.8f}, 16);
    m.cyl({0, 3.0f, 9.8f}, {0, 3.0f, 11.5f}, 1.0f, 1.0f, 10);
    m.st = grandpalais_pane(false), m.cyl({0, 2.8f, 11.4f}, {0, 2.8f, 11.56f}, .62f, .62f, 12);
    m.st = gilt, m.ball({0, 4.25f, 11.0f}, {.3f, .36f, .3f}, 7, 5);
  }
  const vec3 l = d + vec3{0, 14.1f, 0};
  m.st = trim, lathe(l, {{2.7f, -.2f}, {2.7f, .5f}, {2.2f, .6f}}, nr ? 14 : 7);
  for (int i = 0; i < 8; i++) { const float a = TAU * i / 8; m.cyl(l + vec3{cosf(a) * 1.8f, .5f, sinf(a) * 1.8f}, l + vec3{cosf(a) * 1.8f, 3.4f, sinf(a) * 1.8f}, nr ? .2f : .32f, nr ? .18f : .32f, nr ? 6 : 3, false); }
  m.st = slate(0x565b5e), lathe(l, {{2.3f, 3.4f}, {2.4f, 3.8f}, {1.9f, 4.6f}, {.7f, 5.8f}, {.25f, 7.4f}, {0, 7.6f}}, nr ? 14 : 7);
  if (nr) m.st = gilt, m.ball(l + vec3{0, 7.8f, 0}, {.3f, .3f, .3f}, 8, 6);
  Q(-W, -1.5f, -14, W, TP, Z - .2f);
  // ---- the half round stairs ----
  {
    const int n = nr ? 17 : 4;
    const float g_ = ground(O.x, 176) - .1f;
    m.st = grandpalais_step();
    for (int i = 0; i < n; i++) {
      const float R = 4.8f + (n - i) * (6.0f / n), y0 = i ? g_ + (F - g_) * i / n : -1, y1 = g_ + (F - g_) * (i + 1) / n;
      lathe({0, 0, Z}, {{R, y0}, {R, y1}, {std::max(0.f, R - 6.0f / n - .02f), y1}}, nr ? 16 : 9, 0, PI);
      if (nr) for (int e = 0; e < 2; e++) {
        const float z = O.z - Z;
        std::vector<vec2> q{{O.x, z}};
        for (int j = 0; j < 5; j++) { const float a = PI * .5f * (e + j / 4.f); q.push_back({O.x - cosf(a) * R, z - sinf(a) * R}); }
        solidPrism(q, y0 - .3f, y1);
      }
    }
    m.st = grandpalais_step(), m.quad({-4.9f, F, Z + 4.9f}, {4.9f, F, Z + 4.9f}, {4.9f, F, Z - 2.4f}, {-4.9f, F, Z - 2.4f});
  }
  // ---- the wings: a colonnade each, then the corner pavilions and the slanting sides ----
  for (float s_ : {-1.f, 1.f}) {
    const float X0 = W, X1 = 47, ZW = -1.8f, a = s_ > 0 ? X0 : -X1, b = s_ > 0 ? X1 : -X0;
    m.st = wall, box({a, -1.5f, ZW}, {b, F, 2.6f}, 4 | 16 | 1 | 2), Q(a, -1.5f, -20, b, F, 2.6f), Q(a, F, -20, b, T, ZW);
    grandpalais_run({a, ZW}, {b, ZW}, F, E, 7, {{F + .9f, 6.9f, 2.5f, true}}, s_ > 0 ? 91 : 92);
    m.st = trim;
    for (int i = 0; i < 7; i++) {
      const float x = s_ * (X0 + (i + .5f) * (X1 - X0) / 7 + 2.0f);
      if (i == 6) break;
      if (nr) column({x, F, 1.3f}, .56f, E - F, false), m.ball({x - .55f, E - .55f, 1.75f}, {.22f, .22f, .16f}, 6, 3), m.ball({x + .55f, E - .55f, 1.75f}, {.22f, .22f, .16f}, 6, 3);
      else m.cyl({x, F, 1.3f}, {x, E, 1.3f}, .62f, .55f, 6, false);
      Q(x - .7f, F, .6f, x + .7f, E, 2.0f);
    }
    if (nr) m.st = trim, balustrade({a, F, 2.2f}, {b, F, 2.2f}, .9f, .42f);
    Q(a, F, 2.0f, b, F + .9f, 2.4f);
    m.st = wall, m.quad({a, E, ZW}, {b, E, ZW}, {b, E, 2.1f}, {a, E, 2.1f}), m.quad({a, E, 2.1f}, {b, E, 2.1f}, {b, T, 2.1f}, {a, T, 2.1f});
    m.st = trim, cornice({{a, 2.1f}, {b, 2.1f}}, T, .8f, 1.1f, false), grandpalais_rail({a, T, 1.8f}, {b, T, 1.8f}, 1.2f, .7f);
    if (nr) for (int i = 0; i < 5; i++) lathe({lerp(a, b, (i + .5f) / 5), T + 1.2f, 1.8f}, {{.25f, 0}, {.14f, .25f}, {.42f, .6f}, {.46f, .95f}, {.3f, 1.05f}, {0, 1.5f}}, 9);
    // corner pavilion with a window under an arch, its outer edge rounded
    const float PT = 15.4f;
    const std::vector<vec2> pav = grandpalais_path(s_, {{X1, -4}, {X1, 2.8f}, {59, 2.8f}, {62, .6f}, {64, -5}, {64, -12}, {62, -17.5f}, {59.4f, -21}});
    for (size_t i = 0; i + 1 < pav.size(); i++) {
      const bool front = fabsf(pav[i].y - 2.8f) < .1f && fabsf(pav[i + 1].y - 2.8f) < .1f, side = fabsf(pav[i].x) > 63.9f && fabsf(pav[i + 1].x) > 63.9f;
      if (front) grandpalais_run(pav[i], pav[i + 1], -1.5f, PT, 1, {{F + .7f, 8.6f, 4.4f, true}}, 95, 1.3f, F, E);
      else if (side) grandpalais_run(pav[i], pav[i + 1], -1.5f, PT, 1, {{F + .7f, 7.6f, 3.0f, true}}, 96);
      else grandpalais_run(pav[i], pav[i + 1], -1.5f, PT, 1, len(pav[i + 1] - pav[i]) > 5.5f && fabsf(pav[i].x) > 50 ? std::vector<grandpalais_Row>{{F + .7f, 7.0f, 2.2f, true}} : std::vector<grandpalais_Row>{}, 98);
    }
    grandpalais_bands(pav, -1.5f, F, T, .8f, 1.1f), m.st = trim, mould(pav, {{0, PT - .4f}, {.35f, PT - .3f}, {.35f, PT}, {0, PT + .02f}}, false);
    const vec2 pc{s_ * 55, -9};
    m.st = slate(0x565b5e);
    std::vector<vec2> r = pav;
    for (size_t i = 0; i + 1 < r.size(); i++) {  // a low roof in two slopes
      const vec2 u = r[i], v = r[i + 1], U = u + (pc - u) * .32f, V = v + (pc - v) * .32f;
      m.quad({u.x, PT, u.y}, {v.x, PT, v.y}, {V.x, PT + 3.6f, V.y}, {U.x, PT + 3.6f, U.y}), sheet({{U.x, PT + 3.6f, U.y}, {V.x, PT + 3.6f, V.y}, {pc.x, PT + 5.0f, pc.y}});
    }
    m.st = trim, lathe({pc.x, PT + 4.8f, pc.y}, {{.8f, 0}, {.5f, .5f}, {.7f, 1.3f}, {.3f, 1.9f}, {.1f, 3.0f}, {0, 3.1f}}, nr ? 9 : 5);
    // the slanting side, the pavilion at the back, half of the back wall
    const std::vector<vec2> side = grandpalais_path(s_, {{59.4f, -21}, {41.4f, -69}, {41.4f, -78}, {37.5f, -82}, {30, -82}, {30, -80.5f}, {0, -80.5f}});
    for (size_t i = 0; i + 1 < side.size(); i++) {
      const float L = len(side[i + 1] - side[i]);
      grandpalais_run(side[i], side[i + 1], -1.5f, T, L > 45 ? 9 : L > 20 ? 5 : 1, L > 8.5f ? std::vector<grandpalais_Row>{{F + .8f, 6.4f, 2.6f, true}} : std::vector<grandpalais_Row>{}, 97 + (int)i, L > 8 && nr ? .9f : 0, F, T - 1.4f);
    }
    grandpalais_bands(side, -1.5f, F, T, .8f, 1.1f);
    m.st = trim;
    for (size_t i = 0; i + 1 < side.size(); i++) if (len(side[i + 1] - side[i]) > 5) grandpalais_rail({side[i].x, T, side[i].y}, {side[i + 1].x, T, side[i + 1].y}, 1.2f, 1.7f);
    auto V = [&](float x, float z) { return vec2{O.x - s_ * x, O.z - z}; };
    solidPrism({V(X1, 2.8f), V(59, 2.8f), V(62.2f, .6f), V(64.2f, -5), V(64.2f, -12), V(X1, -12)}, -1.5f, PT), solidPrism({V(X1, -12), V(64.2f, -12), V(62.2f, -17.5f), V(59.6f, -21), V(X1, -21)}, -1.5f, PT);
    solidPrism({V(0, -20), V(59.8f, -20.5f), V(41.6f, -69), V(0, -69)}, -1.5f, T), solidPrism({V(0, -69), V(41.6f, -69), V(41.6f, -78), V(37.5f, -82.2f), V(30, -82.2f), V(0, -80.7f)}, -1.5f, T);
  }
  m.st = zinc(0x8f989e);
  prism({{-59, 0}, {59, 0}, {59.4f, -21}, {41.4f, -69}, {41.4f, -78}, {37.5f, -82}, {-37.5f, -82}, {-41.4f, -78}, {-41.4f, -69}, {-59.4f, -21}}, 0, T - .1f, true, false);
  m.st = zinc(0x8f989e), hip(-45, -16, -15, -3, T - .1f, 6.5f, 3.4f, zinc()), hip(15, -16, 45, -3, T - .1f, 6.5f, 3.4f, zinc());
  lamp({O.x, 9, O.z - Z - 6}, vec3{1, .78f, .5f} * 10, 26);
}
void grandpalais() {
  if (part == 0) grandpalais_middle();
  else if (part < 3) grandpalais_end(part == 1 ? -1.f : 1.f);
  else if (part == 3) grandpalais_back();
  else grandpalais_petit();
}
