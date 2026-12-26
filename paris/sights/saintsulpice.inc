// The church Saint-Sulpice. x = 0 is the axis of the nave; the front looks west over the square (z), the round choir ends at z = -55. The front with its two unequal towers, by Servandoni,
// Maclaurin and Chalgrin, was never finished: the northern tower (-x) has all its columns and statues, the southern one is lower and bare.
//   part 0 the front with the towers; 1 the body of the church; 2 the fountain of the four bishops in the square.
static constexpr float SU_FL = 1.5f, SU_E1 = 13.9f, SU_Y1 = 17.0f, SU_E2 = 29.6f, SU_Y2 = 32.4f;  // the floor of the portico; from where to where the two entablatures of the front go
static constexpr float SU_T = 21.9f, SU_H = 5.7f, SU_ZT = 52.5f;                                  // middle and half the width of a tower, how far forward its middle stands
static constexpr float SU_HW = 22.5f, SU_CW = 8.3f, SU_TX = 27.0f, SU_AZ = -27.0f, SU_ZB = 47.5f; // half the body, half the nave above it, the ends of the transept, the middle of the round choir, the back of the front
static constexpr float SU_A1 = 17.2f, SU_CL = 33.0f, SU_RIDGE = 43.0f;                            // the cornice of the chapels, that of the nave, the ridge of the roofs
Finish saintsulpice_wall() const { return stone(0xcdc3af, .55f, part ? .013f : .022f); }
Finish saintsulpice_trim() const { return carved(0xdad1bf, part ? .014f : .024f); }
Finish saintsulpice_glass() const { return S(nr ? 0x30363c : 0x464a4c, M_METAL, .30f, 0, .6f); }
Turned saintsulpice_out(vec3 p, vec2 d) { return Turned(*this, p, atan2f(-d.x, d.y)); }  // a frame at p whose z looks along d
// An entablature along an outline: from its underside y0 to the top of its cornice y1. in: how far it reaches back
void saintsulpice_entab(const std::vector<vec2> &p, float y0, float y1, float out, bool ring, float in = 1.2f) {
  const float h = y1 - y0;
  auto Y = [&](float f) { return y0 + h * f; };
  if (nr) mould(p, {{-in, y0}, {0, y0}, {0, Y(.16f)}, {.06f, Y(.165f)}, {.06f, Y(.31f)}, {.15f, Y(.32f)}, {.15f, Y(.36f)}, {.02f, Y(.37f)}, {.02f, Y(.66f)}, {.20f, Y(.71f)}, {.24f, Y(.78f)}, {out * .85f, Y(.80f)}, {out * .88f, Y(.92f)}, {out, Y(.94f)}, {out, y1}, {-in, y1 + .06f}}, ring);
  else mould(p, {{-in, y0}, {0, y0}, {0, Y(.70f)}, {out, Y(.8f)}, {out, y1}, {-in, y1 + .06f}}, ring);
}
// A fluted column. kind 0: Doric, 1: Ionic with its scrolls to the front, 2: a head of leaves
void saintsulpice_column(vec3 p, float r, float h, int kind) {
  if (!nr) { m.cyl(p, p + vec3{0, h, 0}, r, r * .9f, 5, false); return; }
  const float c = kind == 0 ? r * .9f : kind == 1 ? r * .95f : r * 2.2f, foot = r * .62f;
  box({p.x - r * 1.34f, p.y, p.z - r * 1.34f}, {p.x + r * 1.34f, p.y + r * .28f, p.z + r * 1.34f}, 4);
  lathe(p, {{r * 1.30f, r * .28f}, {r * 1.30f, r * .44f}, {r * 1.06f, foot}}, 12);
  const int F = 14;
  for (int i = 0; i < F; i++) {
    auto q = [&](float t, float f, bool up) { return vec3{p.x + cosf(t) * r * f * (up ? .86f : 1), up ? p.y + h - c : p.y + foot, p.z + sinf(t) * r * f * (up ? .86f : 1)}; };
    const float a = TAU * i / F, b = TAU * (i + .5f) / F, d = TAU * (i + 1) / F;
    m.quad(q(b, .90f, false), q(a, 1, false), q(a, 1, true), q(b, .90f, true)), m.quad(q(d, 1, false), q(b, .90f, false), q(b, .90f, true), q(d, 1, true));
  }
  const float y = p.y + h - c;
  if (kind == 0) lathe({p.x, y, p.z}, {{r * .86f, -r * .3f}, {r * .96f, -r * .24f}, {r * .88f, -r * .16f}, {r * .88f, c * .25f}, {r * 1.22f, c * .6f}}, 12), box({p.x - r * 1.28f, y + c * .6f, p.z - r * 1.28f}, {p.x + r * 1.28f, y + c, p.z + r * 1.28f}, 8);
  if (kind == 1) {
    lathe({p.x, y, p.z}, {{r * .86f, 0}, {r * 1.12f, c * .5f}}, 12);
    for (float e : {-1.f, 1.f}) m.cyl({p.x + e * r * 1.02f, y + c * .30f, p.z - r * 1.08f}, {p.x + e * r * 1.02f, y + c * .30f, p.z + r * 1.08f}, r * .44f, r * .44f, 8);
    box({p.x - r * 1.1f, y + c * .48f, p.z - r * 1.0f}, {p.x + r * 1.1f, y + c * .74f, p.z + r * 1.0f}, 8 | 4), box({p.x - r * 1.26f, y + c * .74f, p.z - r * 1.18f}, {p.x + r * 1.26f, y + c, p.z + r * 1.18f}, 8);
  }
  if (kind == 2) {
    lathe({p.x, y, p.z}, {{r * .86f, 0}, {r * 1.12f, c * .30f}, {r * .98f, c * .34f}, {r * 1.24f, c * .66f}, {r * 1.08f, c * .70f}, {r * 1.42f, c * .86f}}, 10);
    box({p.x - r * 1.38f, y + c * .86f, p.z - r * 1.38f}, {p.x + r * 1.38f, y + c, p.z + r * 1.38f}, 8);
  }
}
// What fills an arched hole, in no more triangles than one sees: middle c, width w, from sill to where the arch springs, at depth z
void saintsulpice_pane(float c, float w, float sill, float sp, float z, Finish fill) {
  const Finish keep = m.st;
  const int n = nr ? 10 : 3;
  std::vector<vec3> p{{c - w * .5f, sill, z}, {c + w * .5f, sill, z}};
  for (int j = 0; j <= n; j++) p.push_back({c + cosf(PI * j / n) * w * .5f, sp + sinf(PI * j / n) * w * .5f, z});
  m.st = fill, sheet(p), m.st = keep;
}
// Stairs up from z1 (y0) to z0 (y1), the risers a little darker than the treads so that one sees them. One can walk up
void saintsulpice_steps(float x0, float x1, float z1, float z0, float y0, float y1, unsigned col, float flood) {
  const int n = nr ? std::max(1, (int)roundf((y1 - y0) / .16f)) : 2;
  const vec3 c = rgb(col);
  auto Y = [&](int i) { return lerp(y0, y1, (float)i / n); };
  auto Z = [&](int i) { return lerp(z1, z0, (float)i / n); };
  for (int i = 0; i < n; i++) {
    const float d = i ? 0 : 1.2f;
    m.st = carved(0, flood), m.st.col = c * .74f, m.quad({x0, Y(i) - d, Z(i)}, {x1, Y(i) - d, Z(i)}, {x1, Y(i + 1), Z(i)}, {x0, Y(i + 1), Z(i)});
    m.st.col = c, m.quad({x0, Y(i + 1), Z(i)}, {x1, Y(i + 1), Z(i)}, {x1, Y(i + 1), Z(i + 1)}, {x0, Y(i + 1), Z(i + 1)});
    m.quad({x1, y0 - 1.2f, Z(i)}, {x1, y0 - 1.2f, Z(i + 1)}, {x1, Y(i + 1), Z(i + 1)}, {x1, Y(i + 1), Z(i)}), m.quad({x0, y0 - 1.2f, Z(i + 1)}, {x0, y0 - 1.2f, Z(i)}, {x0, Y(i + 1), Z(i)}, {x0, Y(i + 1), Z(i + 1)});
  }
  steps(x0, x1, z1, z0, y0, y1, 0, m.st, false);
}
// One bay of a wall in the present frame, its face at z = 0: a window with a round head, w wide, from sill to top, glass in lead behind it.
void saintsulpice_bay(float P, float y0, float y1, float w, float sill, float top, float deep = .9f, float frame = .36f) {
  const float sp = top - w * .5f, q = P * .5f;
  m.st = saintsulpice_wall();
  if (!nr) {
    m.quad({-q, y0, 0}, {q, y0, 0}, {q, y1, 0}, {-q, y1, 0});
    saintsulpice_pane(0, w, sill, sp, .14f, saintsulpice_glass());
    return;
  }
  pierced(-q, q, y0, y1, 0, 1, w, sill, sp), reveal(0, w, sill, sp, -deep, 0, false, true, true);
  saintsulpice_pane(0, w, sill, sp, -deep, saintsulpice_glass());
  m.st = S(0x5a5f62, M_METAL, .6f, 0, .3f);
  const float z = -deep + .07f;
  for (float e : {-.5f, .5f}) { const float x = e * w * .34f; m.quad({x - .05f, sill, z}, {x + .05f, sill, z}, {x + .05f, sp + w * .46f, z}, {x - .05f, sp + w * .46f, z}); }
  const int n = std::max(2, (int)((sp - sill) / 1.5f));
  for (int i = 1; i <= n; i++) { const float y = lerp(sill, sp, (float)i / n); m.quad({-w * .5f, y - .05f, z}, {w * .5f, y - .05f, z}, {w * .5f, y + .05f, z}, {-w * .5f, y + .05f, z}); }
  m.st = saintsulpice_trim();
  if (frame <= 0) return;
  for (float e : {-1.f, 1.f}) box({e * (w + frame) * .5f - frame * .5f, sill, 0}, {e * (w + frame) * .5f + frame * .5f, sp, .13f}, 16 | 4 | 8);
  invalides_ring({0, sp, 0}, w * .5f, frame, .13f, 10);
  box({-.28f, top - .1f, 0}, {.28f, top + .75f, .26f}, 16), box({-w * .5f - .5f, sill - .35f, 0}, {w * .5f + .5f, sill, .24f}, 16);
}
// A buttress over the roofs of the chapels: a wall that swings up in a hollow curve and ends below in a scroll. o: the foot of the nave wall, d: the way out from it
void saintsulpice_scroll(vec2 o, vec2 d, float run, float y0, float y1, float t) {
  const vec2 w = vec2{-d.y, d.x} * (t * .5f);
  const int n = nr ? 9 : 2;
  std::vector<vec2> c;  // out from the wall, height; from below to above
  for (int i = 0; i <= n; i++) { const float u = (float)i / n; c.push_back({run * (1 - u), y0 + (y1 - y0) * (.14f * u + .86f * powf(u, 2.4f))}); }
  auto P = [&](vec2 q, float e) { const vec2 g = o + d * q.x + w * e; return vec3{g.x, q.y, g.y}; };
  m.st = saintsulpice_wall();
  for (int i = 0; i < n; i++) {
    const vec2 a = c[i], b = c[i + 1], a0{a.x, y0 - 2.4f}, b0{b.x, y0 - 2.4f};
    m.quad(P(a0, 1), P(b0, 1), P(b, 1), P(a, 1)), m.quad(P(b0, -1), P(a0, -1), P(a, -1), P(b, -1));
  }
  m.st = saintsulpice_trim();
  const float k_ = nr ? 1.25f : 1;
  for (int i = 0; i < n; i++) {
    vec2 a = c[i], b = c[i + 1];
    const vec2 u{0, nr ? .22f : 0};
    m.quad(P(a + u, k_), P(b + u, k_), P(b + u, -k_), P(a + u, -k_));
    if (nr) m.quad(P(a, k_), P(b, k_), P(b + u, k_), P(a + u, k_)), m.quad(P(b, -k_), P(a, -k_), P(a + u, -k_), P(b + u, -k_));
  }
  const vec2 g = o + d * run;  // the scroll at its foot
  if (nr) m.cyl({g.x + w.x * 1.35f, y0 - .55f, g.y + w.y * 1.35f}, {g.x - w.x * 1.35f, y0 - .55f, g.y - w.y * 1.35f}, .95f, .95f, 12), m.cyl({g.x + w.x * 1.6f, y0 - .55f, g.y + w.y * 1.6f}, {g.x - w.x * 1.6f, y0 - .55f, g.y - w.y * 1.6f}, .38f, .38f, 8);
  else m.quad(P({run, y0 - 2.4f}, -1), P({run, y0 - 2.4f}, 1), P({run, y0}, 1), P({run, y0}, -1));
}
// One bay of the chapels along the sides and round the choir: pilasters, a window, the cornice with its parapet
void saintsulpice_chapel(float P, bool window, float low) {
  if (window) saintsulpice_bay(P, low, SU_A1 - .4f, 3.1f, 5.0f, 12.9f);
  else m.st = saintsulpice_wall(), m.quad({-P * .5f, low, 0}, {P * .5f, low, 0}, {P * .5f, SU_A1 - .4f, 0}, {-P * .5f, SU_A1 - .4f, 0});
  m.st = saintsulpice_trim();
  const std::vector<vec2> line{{-P * .5f, 0}, {P * .5f, 0}};
  if (nr) cornice(line, SU_A1, .85f, 1.5f, false);
  else mould(line, {{0, SU_A1 - 1.5f}, {.85f, SU_A1 - .4f}, {.85f, SU_A1}}, false);
  m.quad({-P * .5f, SU_A1, .1f}, {P * .5f, SU_A1, .1f}, {P * .5f, SU_A1 + 1.1f, .1f}, {-P * .5f, SU_A1 + 1.1f, .1f});  // the parapet
  if (!nr) { m.quad({-P * .5f, low, .2f}, {-P * .5f + .9f, low, .2f}, {-P * .5f + .9f, SU_A1 - 1.5f, .2f}, {-P * .5f, SU_A1 - 1.5f, .2f}); return; }
  mould(line, {{.26f, low}, {.26f, 1.9f}, {.10f, 2.1f}, {0, 2.12f}}, false);
  pilaster({-P * .5f, 2.1f, 0}, 1.05f, SU_A1 - 3.6f, .24f), pilaster({P * .5f - .01f, 2.1f, 0}, 1.05f, SU_A1 - 3.6f, .24f);
  mould(line, {{.25f, SU_A1 + 1.1f}, {.25f, SU_A1 + 1.3f}, {-.2f, SU_A1 + 1.32f}}, false);
}
// The end of the transept in its own frame: two orders of columns, a door and a great window. x runs along it, 8.3 either way
void saintsulpice_transept(float low) {
  const float H = SU_CW, zc = .30f;
  const Finish wall = saintsulpice_wall(), trim = saintsulpice_trim();
  m.st = wall;
  if (nr) pierced(-H, H, low, SU_Y1 - .6f, 0, 1, 3.6f, 0, 6.0f), reveal(0, 3.6f, 0, 6.0f, -1.0f, 0);
  else m.quad({-H, low, 0}, {H, low, 0}, {H, SU_Y1 - .6f, 0}, {-H, SU_Y1 - .6f, 0});
  saintsulpice_pane(0, 3.6f, 0, 6.0f, nr ? -1.0f : .14f, wood(0x5b3a28));
  if (nr) {
    m.st = wood(0x4a2e20);
    box({-.06f, -.2f, -1.0f}, {.06f, 6.0f, -.90f}, 16 | 4), box({-1.8f, 5.9f, -1.0f}, {1.8f, 6.15f, -.88f}, 16);
    for (float x : {-.92f, .92f}) for (int i = 0; i < 3; i++) box({x - .62f, .5f + i * 1.8f, -1.0f}, {x + .62f, 1.95f + i * 1.8f, -.93f}, 16);
  }
  { Turned t(*this, {0, SU_Y1, 0}); saintsulpice_bay(H * 2, -.6f, SU_CL - SU_Y1 - 1.0f, 4.6f, 3.6f, 12.0f, 1.0f); }
  m.st = trim;
  const float X[4] = {-6.9f, -3.9f, 3.9f, 6.9f};
  for (float x : X) {
    m.st = wall, box({x - 1.05f, low, 0}, {x + 1.05f, 1.6f, 1.15f}, 16 | 4);
    m.st = trim, saintsulpice_column({x, 1.6f, zc}, .70f, SU_E1 - 1.6f, 2);
    if (nr) box({x - .95f, SU_Y1, 0}, {x + .95f, SU_Y1 + 1.5f, 1.05f}, 16 | 4);
    saintsulpice_column({x, SU_Y1 + (nr ? 1.5f : 0), zc}, .62f, 30.4f - SU_Y1 - (nr ? 1.5f : 0), 2);
  }
  const std::vector<vec2> line{{-H - .02f, .95f}, {H + .02f, .95f}};
  saintsulpice_entab(line, SU_E1, SU_Y1, .9f, false, .95f);
  saintsulpice_entab(line, 30.4f, SU_CL + .2f, .9f, false, .95f);
  for (float e : {-1.f, 1.f}) {  // the ends of both
    const float x = e * (H + .02f);
    for (int j = 0; j < 2; j++) { const float a = j ? 30.4f : SU_E1, b = j ? SU_CL + .2f : SU_Y1; if (e > 0) m.quad({x, a, .95f}, {x, a, 0}, {x, b, 0}, {x, b, .95f}); else m.quad({x, a, 0}, {x, a, .95f}, {x, b, .95f}, {x, b, 0}); }
  }
  if (!nr) return;
  for (float e : {-1.f, 1.f}) {  // saints in niches between the columns, a panel over each
    const float x = e * 5.4f;
    m.st = saintsulpice_glass(), m.st = carved(0xa89d88, .012f);
    { std::vector<vec3> p{{x - .85f, 4.0f, .03f}, {x + .85f, 4.0f, .03f}}; for (int j = 0; j <= 8; j++) p.push_back({x + cosf(PI * j / 8) * .85f, 7.4f + sinf(PI * j / 8) * .85f, .03f}); sheet(p); }
    m.st = trim;
    invalides_ring({x, 7.4f, 0}, .85f, .22f, .14f, 8), box({x - 1.1f, 3.4f, 0}, {x + 1.1f, 4.0f, .75f}, 16);
    figure({x, 4.0f, .38f}, 3.2f, 0, e > 0 ? RAISE : STAND);
    box({x - .95f, 9.6f, 0}, {x + .95f, 12.2f, .10f}, 16);
  }
  box({-2.5f, 8.2f, 0}, {2.5f, 8.7f, .5f}, 16), box({-1.9f, 9.2f, 0}, {1.9f, 12.4f, .12f}, 16);
  invalides_ring({0, 6.0f, 0}, 1.8f, .4f, .16f, 10);
  for (float e : {-1.f, 1.f}) box({e * 2.0f - .2f, 0, 0}, {e * 2.0f + .2f, 6.0f, .16f}, 16 | 4 | 8);
}
void saintsulpice_body() {
  const Finish wall = saintsulpice_wall(), trim = saintsulpice_trim(), roof = slate(0x5a636e), flat_ = lead(0x767e85);
  const float low = -2.4f, HW = SU_HW, CW = SU_CW, TX = SU_TX, AZ = SU_AZ, T1 = 16;  // the transept lies between z = 0 and T1
  struct Run { float z0, z1; int n; } R[2] = {{AZ, 0, 4}, {T1, SU_ZB, 5}};
  for (float s_ : {-1.f, 1.f}) {
    const vec2 d{s_, 0};
    for (auto &q : R) {
      const float P = (q.z1 - q.z0) / q.n;
      for (int i = 0; i < q.n; i++) {
        const float z = q.z0 + P * (i + .5f);
        { Turned t = saintsulpice_out({s_ * HW, 0, z}, d); saintsulpice_chapel(P, true, low); }
        { Turned t = saintsulpice_out({s_ * CW, 0, z}, d); saintsulpice_bay(P, 19.4f, SU_CL - .5f, 2.9f, 21.6f, 29.8f, .8f, .3f); m.st = trim; if (nr) cornice({{-P * .5f, 0}, {P * .5f, 0}}, SU_CL, .8f, 1.4f, false); else mould({{-P * .5f, 0}, {P * .5f, 0}}, {{0, SU_CL - 1.4f}, {.8f, SU_CL - .4f}, {.8f, SU_CL}}, false); }
        if (i) saintsulpice_scroll({s_ * CW, z - P * .5f}, d, 11.6f, 19.6f, 30.6f, 1.2f);
      }
      m.st = flat_;  // the roof over the chapels
      auto r_ = [&](float x, float y, float z) { return vec3{s_ * x, y, z}; };
      if (s_ > 0) m.quad(r_(HW - .1f, SU_A1 + .5f, q.z1), r_(HW - .1f, SU_A1 + .5f, q.z0), r_(CW, 20.8f, q.z0), r_(CW, 20.8f, q.z1));
      else m.quad(r_(HW - .1f, SU_A1 + .5f, q.z0), r_(HW - .1f, SU_A1 + .5f, q.z1), r_(CW, 20.8f, q.z1), r_(CW, 20.8f, q.z0));
      m.st = roof;  // the slates of nave and choir
      if (s_ > 0) m.quad(r_(CW + .7f, SU_CL, q.z1), r_(CW + .7f, SU_CL, q.z0), r_(0, SU_RIDGE, q.z0), r_(0, SU_RIDGE, q.z1));
      else m.quad(r_(CW + .7f, SU_CL, q.z0), r_(CW + .7f, SU_CL, q.z1), r_(0, SU_RIDGE, q.z1), r_(0, SU_RIDGE, q.z0));
    }
    // the arm of the transept: its sides, its end, its roof with a slope at the end
    for (float e : {-1.f, 1.f}) {
      const float z = e > 0 ? T1 : 0;
      const float a = CW, b = TX, l = e * s_ > 0 ? a : b;  // left end as seen from outside
      auto at_ = [&](float x, float y) { return vec3{s_ * x, y, z}; };
      m.st = wall;
      const float r = l == a ? b : a;
      m.quad(at_(l == a ? HW : b, low), at_(l == a ? b : HW, low), at_(l == a ? b : HW, 20), at_(l == a ? HW : b, 20));
      { Turned t = saintsulpice_out({s_ * (a + b) * .5f, 0, z}, {0, e}); saintsulpice_bay(b - a, 17.4f, SU_CL - .5f, 3.4f, 21.8f, 29.6f, .8f, .3f); }
      m.st = trim;
      const std::vector<vec2> line{{s_ * l, z}, {s_ * r, z}};
      cornice(line, SU_CL, .8f, 1.4f, false);
      cornice({{s_ * (l == a ? HW : b), z}, {s_ * (l == a ? b : HW), z}}, SU_A1, .5f, 1.5f, false);
    }
    { Turned t = saintsulpice_out({s_ * TX, 0, T1 * .5f}, d); saintsulpice_transept(low); }
    m.st = trim;
    louvre_rail({s_ * (TX + .6f), s_ > 0 ? T1 : 0}, {s_ * (TX + .6f), s_ > 0 ? 0 : T1}, SU_CL + .2f, 1.3f);
    m.st = roof;
    const float z0 = -.7f, z1 = T1 + .7f, zm = T1 * .5f, xe = TX - .2f, xr = TX - 5.5f, y = SU_CL + .05f, Y = SU_RIDGE - .05f;
    auto r_ = [&](float x, float y_, float z) { return vec3{s_ * x, y_, z}; };
    if (s_ > 0) m.quad(r_(0, y, z1), r_(xe, y, z1), r_(xr, Y, zm), r_(0, Y, zm)), m.quad(r_(xe, y, z0), r_(0, y, z0), r_(0, Y, zm), r_(xr, Y, zm)), sheet({r_(xe, y, z1), r_(xe, y, z0), r_(xr, Y, zm)});
    else m.quad(r_(xe, y, z1), r_(0, y, z1), r_(0, Y, zm), r_(xr, Y, zm)), m.quad(r_(0, y, z0), r_(xe, y, z0), r_(xr, Y, zm), r_(0, Y, zm)), sheet({r_(xe, y, z0), r_(xe, y, z1), r_(xr, Y, zm)});
    solid({s_ > 0 ? 0 : -HW, low, AZ}, {s_ > 0 ? HW : 0, SU_A1, SU_ZB}), solid({s_ > 0 ? 0 : -TX, low, 0}, {s_ > 0 ? TX : 0, SU_CL, T1});
    solid({s_ > 0 ? 0 : -CW, SU_A1, AZ}, {s_ > 0 ? CW : 0, SU_CL, SU_ZB});
  }
  if (nr) { m.st = lead(0x6b7379); box({-.16f, SU_RIDGE - .12f, AZ}, {.16f, SU_RIDGE + .14f, SU_ZB}, 4); box({-TX + 5.4f, SU_RIDGE - .14f, 7.84f}, {TX - 5.4f, SU_RIDGE + .12f, 8.16f}, 4); }
  // ---- the round choir: nine chapels, above them five sides with windows, a pointed roof ----
  const vec2 o{0, AZ};
  auto dir = [](float a) { return vec2{cosf(a), -sinf(a)}; };
  for (int i = 0; i < 9; i++) {
    const float a = PI * (i + .5f) / 9, P = 2 * HW * sinf(PI / 18);
    const vec2 d = dir(a), p = o + d * (HW * cosf(PI / 18)), q0 = o + dir(PI * i / 9) * (HW - .1f), q1 = o + dir(PI * (i + 1) / 9) * (HW - .1f), r0 = o + dir(PI * i / 9) * CW, r1 = o + dir(PI * (i + 1) / 9) * CW;
    if (i != 4) { Turned t = saintsulpice_out({p.x, 0, p.y}, d); saintsulpice_chapel(P, i < 3 || i > 5, low); }
    m.st = flat_, m.quad({q0.x, SU_A1 + .5f, q0.y}, {q1.x, SU_A1 + .5f, q1.y}, {r1.x, 20.8f, r1.y}, {r0.x, 20.8f, r0.y});
  }
  for (int i = 0; i < 5; i++) {
    const float a = PI * (i + .5f) / 5, P = 2 * CW * sinf(PI / 10);
    const vec2 d = dir(a), p = o + d * (CW * cosf(PI / 10)), e0 = o + dir(PI * i / 5) * (CW + .7f), e1 = o + dir(PI * (i + 1) / 5) * (CW + .7f);
    { Turned t = saintsulpice_out({p.x, 0, p.y}, d); saintsulpice_bay(P, 19.4f, SU_CL - .5f, 2.5f, 21.8f, 29.6f, .8f, .3f); m.st = trim; cornice({{-P * .5f - .2f, 0}, {P * .5f + .2f, 0}}, SU_CL, .8f, 1.4f, false); }
    m.st = roof, sheet({{e0.x, SU_CL, e0.y}, {e1.x, SU_CL, e1.y}, {0, SU_RIDGE, AZ}});
    if (i) { const vec2 w = dir(PI * i / 5); saintsulpice_scroll(o + w * CW, w, 11.4f, 19.6f, 30.6f, 1.2f); }
  }
  std::vector<vec2> ring;
  for (int i = 0; i <= 4; i++) ring.push_back(o + dir(PI * i / 4) * HW);
  solidPrism(ring, low, SU_A1);
  // ---- the chapel of the Virgin behind it, with a low dome of slate ----
  const vec2 c{0, -48.6f};
  const int n = nr ? 20 : 8;
  std::vector<vec2> oval;
  for (int i = 0; i < n; i++) { const float a = TAU * (i + .5f) / n; oval.push_back(c + vec2{cosf(a) * 6.9f, sinf(a) * 6.4f}); }
  m.st = wall, prism(oval, low, 18.4f, false);
  m.st = trim, cornice(oval, 18.6f, .7f, 1.3f);
  if (nr) mould(oval, {{.24f, low}, {.24f, 2.0f}, {0, 2.2f}}), mould(oval, {{0, 11.6f}, {.2f, 11.7f}, {.2f, 12.0f}, {0, 12.1f}});
  for (float a : {-.62f, .62f}) {  // two windows and a blind niche between them
    const vec2 d{sinf(a), -cosf(a)};
    Turned t = saintsulpice_out({c.x + d.x * 6.75f, 0, c.y + d.y * 6.55f}, d);
    m.st = trim, opening({0, 12.6f, 0}, 1.7f, 3.4f, true, saintsulpice_glass(), .25f, .16f);
  }
  {
    Turned t = saintsulpice_out({0, 0, c.y - 6.42f}, {0, -1});
    m.st = trim;
    if (nr) box({-1.5f, 4.2f, -.4f}, {1.5f, 4.8f, .7f}, 16), figure({0, 4.8f, .28f}, 3.4f, 0, RAISE), invalides_ring({0, 8.4f, -.1f}, 1.25f, .3f, .35f, 8), box({-1.55f, 4.8f, -.4f}, {-1.25f, 8.4f, .25f}, 16 | 4), box({1.25f, 4.8f, -.4f}, {1.55f, 8.4f, .25f}, 16 | 4);
  }
  {
    const mat4 keep = m.X;
    m.X = m.X * mAt({c.x, 18.6f, c.y}) * mStretch({7.1f, 1, 6.6f});
    m.st = roof;
    lathe({0, 0, 0}, {{1, 0}, {.97f, 1.6f}, {.86f, 3.4f}, {.66f, 5.0f}, {.40f, 6.2f}, {.16f, 6.8f}}, nr ? 20 : 7);
    m.X = keep;
    m.st = flat_, m.cyl({c.x, 25.2f, c.y}, {c.x, 27.4f, c.y}, 1.0f, .9f, nr ? 8 : 4, false), m.cyl({c.x, 27.4f, c.y}, {c.x, 28.8f, c.y}, 1.15f, .05f, nr ? 8 : 4, false);
  }
  solidPrism({{-6.6f, -46}, {-6.2f, -51.5f}, {-3, -54.7f}, {3, -54.7f}, {6.2f, -51.5f}, {6.6f, -46}}, low, 18.4f);
  m.st = wall;  // the gable behind the front
  sheet({{-CW - .7f, SU_CL, SU_ZB}, {CW + .7f, SU_CL, SU_ZB}, {0, SU_RIDGE + .1f, SU_ZB}});
  lamp({TX + 2.5f, 5, 8}, vec3{1.f, .8f, .55f} * 6.f, 14), lamp({-TX - 2.5f, 5, 8}, vec3{1.f, .8f, .55f} * 6.f, 14);
}
// What stands on the roof of the front. north: the tower with columns, gables and the four evangelists; else the bare one
void saintsulpice_tower(bool north) {
  const Finish wall = saintsulpice_wall(), trim = saintsulpice_trim(), hole = dark(0x24282c);
  Turned at_(*this, {north ? -SU_T : SU_T, 0, SU_ZT});
  const float A = SU_Y2, B = A + 2.6f, H = north ? 12.4f : 11.4f, C = B + H, D = C + 2.3f, h = 4.8f;  // the foot, the order of the square storey, its entablature
  auto sq = [](float a) { return Site::box(-a, -a, a, a); };
  m.st = wall, prism(sq(5.75f), A, B, true);
  m.st = trim, cornice(sq(5.75f), B, .3f, .5f);
  for (int e = 0; e < 4; e++) {
    Turned t(*this, {0, 0, 0}, e * PI / 2);
    m.st = wall;
    const float w = 3.3f, sill = B + 1.6f, sp = C - 3.2f;
    if (nr) pierced(-h, h, B, C, h, 1, w, sill, sp), reveal(0, w, sill, sp, h - 1.3f, h, false, true, true);
    else m.quad({-h, B, h}, {h, B, h}, {h, C, h}, {-h, C, h});
    saintsulpice_pane(0, w, sill, sp, nr ? h - 1.3f : h + .16f, hole);
    if (nr) {
      m.st = wood(0x5c5248);  // the slats before the bells
      for (int i = 0; i < 9; i++) { const float y = sill + .4f + i * (sp - sill) / 9; m.quad({-w * .5f, y, h - .75f}, {w * .5f, y, h - .75f}, {w * .5f, y + .42f, h - 1.15f}, {-w * .5f, y + .42f, h - 1.15f}); }
      m.st = trim, invalides_ring({0, sp, h}, w * .5f, .34f, .14f, 10);
      box({-.3f, sp + w * .5f - .1f, h}, {.3f, C - .1f, h + .3f}, 16);
      louvre_rail({-1.6f, h + .1f}, {1.6f, h + .1f}, B, 1.3f);
    }
    m.st = trim;
    if (north) for (float x : {-4.0f, 4.0f}) saintsulpice_column({x, B, h + .25f}, .62f, H, 2);
    else for (float x : {-4.05f, 4.05f}) pilaster({x, B, h}, 1.2f, H, nr ? .28f : .4f);
    const float g = h + (north ? .95f : .5f);
    if (north) {  // a gable over each side
      Turned u(*this, {0, D, 0});
      if (nr) pediment(-g + .3f, g - .3f, 0, 2.2f, g - 1.2f, g + .55f, .42f);
      else sheet({{-g, 0, g + .5f}, {g, 0, g + .5f}, {0, 2.7f, g + .5f}}), m.quad({g, 0, g + .5f}, {g, 0, 0}, {0, 2.7f, 0}, {0, 2.7f, g + .5f}), m.quad({-g, 0, 0}, {-g, 0, g + .5f}, {0, 2.7f, g + .5f}, {0, 2.7f, 0});
      if (nr) figure({0, .15f, g - .25f}, 1.7f, 0, SEATED);
    } else {  // a curved one
      const int n = nr ? 10 : 3;
      auto p = [&](int i, float r, float z) { const float a = PI * (.22f + .56f * i / n); return vec3{-cosf(a) * r * 1.13f, D - 3.35f + sinf(a) * r, z}; };
      std::vector<vec3> f;
      for (int i = n; i >= 0; i--) f.push_back(p(i, 5.2f, g));
      sheet(f);
      for (int i = 0; i < n; i++) m.quad(p(i, 5.2f, g + .5f), p(i + 1, 5.2f, g + .5f), p(i + 1, 5.7f, g + .5f), p(i, 5.7f, g + .5f)), m.quad(p(i, 5.7f, g + .5f), p(i + 1, 5.7f, g + .5f), p(i + 1, 5.7f, g - 1.6f), p(i, 5.7f, g - 1.6f)), m.quad(p(i + 1, 5.2f, g), p(i, 5.2f, g), p(i, 5.2f, g + .5f), p(i + 1, 5.2f, g + .5f));
    }
  }
  const float g = h + (north ? .95f : .5f);
  m.st = trim, saintsulpice_entab(sq(g), C, D, .8f, true, .9f);
  m.st = lead(0x8a9094), sheet({{-g, D + .06f, g}, {g, D + .06f, g}, {g, D + .06f, -g}, {-g, D + .06f, -g}});
  // the round storey, or the eight-sided one of the other tower
  const float E = D + (north ? 2.8f : 2.2f), F = north ? E + 11.2f : 63.6f, G = F + 1.9f;
  const int n = nr ? 24 : 6;
  m.st = wall;
  if (north) lathe({0, 0, 0}, {{4.95f, D}, {4.95f, E - .3f}, {5.15f, E - .25f}, {5.15f, E}, {3.4f, E + .02f}}, n);
  else { std::vector<vec2> o; for (int i = 0; i < 8; i++) o.push_back({cosf(PI * (i + .5f) / 4) * 5.1f, sinf(PI * (i + .5f) / 4) * 5.1f}); prism(o, D, E), m.st = trim, cornice(o, E, .25f, .4f); }
  const float ap = north ? 3.8f : 4.35f, half = ap * tanf(PI / 8);
  for (int i = 0; i < 8; i++) {
    const float a = TAU * i / 8;
    Turned t = saintsulpice_out({cosf(a) * ap, 0, sinf(a) * ap}, {cosf(a), sinf(a)});
    m.st = wall;
    const float w = north ? 1.8f : 1.95f, sill = E + .9f, sp = F - 2.2f;
    if (nr) pierced(-half, half, E, F, 0, 1, w, sill, sp), reveal(0, w, sill, sp, -.8f, 0, false, true, true);
    else m.quad({-half, E, 0}, {half, E, 0}, {half, F, 0}, {-half, F, 0});
    if (nr || i % 2 == 0 || north) saintsulpice_pane(0, w, sill, sp, nr ? -.8f : .16f, hole);
    m.st = trim;
    if (nr) invalides_ring({0, sp, 0}, w * .5f, .22f, .1f, 8);
    if (!north && nr) box({-half - .1f, E, -.2f}, {-half + .42f, F, .16f}, 16 | 4), box({half - .42f, E, -.2f}, {half + .1f, F, .16f}, 16 | 4);
  }
  m.st = trim;
  if (north) {
    for (int i = 0; i < 8; i++) { const float a = TAU * (i + .5f) / 8; saintsulpice_column({cosf(a) * 4.62f, E, sinf(a) * 4.62f}, .50f, F - E, 2); }
    lathe({0, 0, 0}, nr ? std::vector<vec2>{{3.6f, F}, {5.1f, F}, {5.1f, F + 1.1f}, {5.3f, F + 1.2f}, {5.8f, F + 1.35f}, {5.85f, G}, {3.4f, G + .1f}} : std::vector<vec2>{{3.6f, F}, {5.1f, F}, {5.2f, F + 1.0f}, {5.8f, F + 1.2f}, {5.8f, G}, {3.4f, G + .1f}}, n);
    for (int i = 0; i < 12; i++) { const float a = TAU * i / 12, b = TAU * (i + 1) / 12; if (nr) louvre_rail(vec2{cosf(b), sinf(b)} * 5.2f, vec2{cosf(a), sinf(a)} * 5.2f, G, 1.5f); }
    m.st = trim;
    if (!nr) m.cyl({0, G, 0}, {0, G + 1.4f, 0}, 5.2f, 5.2f, 6, false);
    m.st = wall, lathe({0, 0, 0}, {{3.5f, G}, {3.5f, G + 2.5f}, {3.8f, G + 2.6f}, {3.8f, G + 3.0f}, {3.0f, G + 3.3f}, {1.2f, 73.0f}, {.02f, 73.1f}}, nr ? 16 : 5);
    for (int i = 0; i < 4; i++) {  // Matthew, Mark, Luke and John at its foot
      const float a = PI / 4 + i * PI / 2;
      m.st = wall, box({cosf(a) * 6.0f - .75f, D, sinf(a) * 6.0f - .75f}, {cosf(a) * 6.0f + .75f, D + 1.0f, sinf(a) * 6.0f + .75f}, 4);
      m.st = trim;
      if (nr) figure({cosf(a) * 6.0f, D + 1.0f, sinf(a) * 6.0f}, 3.9f, PI / 2 - a, SEATED);
      else m.cyl({cosf(a) * 6.0f, D + 1.0f, sinf(a) * 6.0f}, {cosf(a) * 6.0f, D + 4.2f, sinf(a) * 6.0f}, .9f, .2f, 4, false);
    }
  } else {
    std::vector<vec2> o;
    for (int i = 0; i < 8; i++) o.push_back({cosf(PI * (i + .5f) / 4) * 4.71f, sinf(PI * (i + .5f) / 4) * 4.71f});
    saintsulpice_entab(o, F, G, .7f, true, .9f);
    m.st = wall, prism(o, G, 67.4f), m.st = trim;
    if (nr) mould(o, {{0, 67.1f}, {.18f, 67.15f}, {.18f, 67.5f}, {-.4f, 67.55f}});
    m.st = lead(0x7c858c), m.cyl({0, 67.4f, 0}, {0, 68.2f, 0}, 3.8f, .1f, nr ? 8 : 4, false);
  }
}
void saintsulpice_front() {
  const Finish wall = saintsulpice_wall(), trim = saintsulpice_trim(), shade = stone(0x9b907b, .55f, .020f), door = wood(0x5b3a28), hole = dark(0x24282c);
  const float ZC = 57.2f, ZW = 50.5f, IN = SU_T - SU_H, ZF = SU_ZT + SU_H, low = -3.0f, FL = SU_FL;  // the columns, the wall behind them, the inner side and the face of the towers
  const float g0 = ground(0, 64.5f);
  // ---- the steps and the floor ----
  m.st = stone(0xc2b8a4, .9f, .016f);
  box({-IN, low, ZW}, {IN, FL, 59.0f}, 1 | 2 | 4 | 16);
  solid({-IN, low, SU_ZB}, {IN, FL, 59.0f});
  saintsulpice_steps(-IN, IN, 63.6f, 59.0f, g0 - .02f, FL, 0xcbc1ad, .016f);
  // ---- the storey behind the columns: three doors and two panels ----
  m.st = shade;
  m.quad({-IN, FL, ZW}, {IN, FL, ZW}, {IN, SU_E1 + .3f, ZW}, {-IN, SU_E1 + .3f, ZW});
  solid({-IN, FL, SU_ZB}, {IN, SU_Y2, ZW});
  for (int i = -2; i <= 2; i++) {
    const float x = i * 6.5f, w = i ? 2.8f : 3.6f, h = i ? 6.6f : 7.8f;
    Turned t(*this, {x, FL, ZW});
    m.st = trim;
    if (abs(i) < 2) {
      opening({0, 0, 0}, w, h, false, door, .5f, nr ? .24f : .3f);
      if (nr) {
        box({-w * .5f - .9f, h + .7f, 0}, {w * .5f + .9f, h + 1.1f, .7f}, 16);
        m.st = wood(0x472c1f), box({-.05f, 0, 0}, {.05f, h, .10f}, 16 | 4);
        for (float e : {-.25f, .25f}) for (int j = 0; j < 4; j++) box({e * w - w * .17f, .4f + j * h * .24f, 0}, {e * w + w * .17f, h * .20f + j * h * .24f, .08f}, 16);
      }
    } else if (nr) {
      m.st = carved(0x8f8573, .014f);
      std::vector<vec3> p{{-1.2f, 2.0f, .03f}, {1.2f, 2.0f, .03f}};
      for (int j = 0; j <= 8; j++) p.push_back({cosf(PI * j / 8) * 1.2f, 6.2f + sinf(PI * j / 8) * 1.2f, .03f});
      sheet(p), m.st = trim, invalides_ring({0, 6.2f, 0}, 1.2f, .3f, .15f, 8), box({-1.5f, 1.2f, 0}, {1.5f, 2.0f, .8f}, 16), figure({0, 2.0f, .42f}, 3.9f, 0, i < 0 ? STAND : RAISE);
    }
    if (nr) m.st = trim, box({-1.9f, h + 1.7f, 0}, {1.9f, h + 3.5f, .12f}, 16), m.st = carved(0xbdb29c, .02f), box({-1.6f, h + 1.95f, .1f}, {1.6f, h + 3.25f, .2f}, 16);
  }
  m.st = carved(0xb3a992, .02f), m.quad({-IN, SU_E1, ZC + .5f}, {-IN, SU_E1, ZW}, {IN, SU_E1, ZW}, {IN, SU_E1, ZC + .5f});  // the ceiling
  m.st = trim;
  for (int i = 0; i < 6; i++) {
    const float x = -16.25f + 6.5f * i + (i == 0 ? .75f : i == 5 ? -.75f : 0);
    saintsulpice_column({x, FL, ZC}, .86f, SU_E1 - FL, 0), solidRound({x, FL, ZC}, 1.0f, FL, SU_E1);
    if (nr) saintsulpice_column({x, FL, ZC - 3.0f}, .86f, SU_E1 - FL, 0), solidRound({x, FL, ZC - 3.0f}, 1.0f, FL, SU_E1), box({x - .8f, SU_E1 - .02f, ZW}, {x + .8f, SU_E1 + .3f, ZC}, 8 | 16 | 32);
  }
  // ---- the gallery over them ----
  m.st = wall;
  const float Zu = 56.7f, sill = SU_Y1 + 1.5f, w = 4.3f, sp = 25.2f;
  if (nr) {
    pierced(-16.25f, 16.25f, SU_Y1, SU_E2 + .2f, Zu, 5, w, sill, sp);
    for (int i = -2; i <= 2; i++) reveal(i * 6.5f, w, sill, sp, Zu - 1.5f, Zu, false, true, true);
    for (float e : {-1.f, 1.f}) box({e * 16.45f - .25f, SU_Y1, Zu - 1.4f}, {e * 16.45f + .25f, SU_E2 + .2f, Zu}, 16 | 4 | 8);
    m.st = shade, m.quad({-IN, SU_Y1, ZW}, {IN, SU_Y1, ZW}, {IN, SU_E2 + .2f, ZW}, {-IN, SU_E2 + .2f, ZW});
    m.quad({-IN, sill, Zu - 1.5f}, {IN, sill, Zu - 1.5f}, {IN, sill, ZW}, {-IN, sill, ZW}), m.quad({-IN, SU_E2 - .1f, Zu}, {-IN, SU_E2 - .1f, ZW}, {IN, SU_E2 - .1f, ZW}, {IN, SU_E2 - .1f, Zu});
    for (int i = -2; i <= 2; i++) { Turned t(*this, {i * 6.5f, sill, ZW}); m.st = trim, opening({0, .4f, 0}, 2.8f, 8.6f, true, saintsulpice_glass(), .35f, .15f); }
    m.st = trim;
    for (int i = -2; i <= 2; i++) {
      invalides_ring({i * 6.5f, sp, Zu}, w * .5f, .42f, .16f, 10), box({i * 6.5f - .35f, sp + w * .5f - .15f, Zu}, {i * 6.5f + .35f, SU_E2, Zu + .4f}, 16);
      louvre_rail({i * 6.5f - w * .5f, Zu - .4f}, {i * 6.5f + w * .5f, Zu - .4f}, sill, 1.15f), m.st = trim;
      for (float e : {-1.f, 1.f}) box({i * 6.5f + e * (w * .5f + .35f) - .35f, sp - .35f, Zu}, {i * 6.5f + e * (w * .5f + .35f) + .35f, sp, Zu + .22f}, 16);
    }
  } else {
    m.quad({-IN, SU_Y1, Zu}, {IN, SU_Y1, Zu}, {IN, SU_E2 + .2f, Zu}, {-IN, SU_E2 + .2f, Zu});
    for (int i = -2; i <= 2; i++) saintsulpice_pane(i * 6.5f, w, sill, sp, Zu + .16f, hole);
  }
  m.st = trim;
  for (int i = 0; i < 6; i++) {
    const float x = -16.25f + 6.5f * i + (i == 0 ? .75f : i == 5 ? -.75f : 0);
    box({x - 1.0f, SU_Y1, Zu}, {x + 1.0f, sill, ZC + 1.0f}, 16 | 4);
    saintsulpice_column({x, sill, ZC}, .74f, SU_E2 - sill, 1);
  }
  // ---- the feet of the towers ----
  for (float s_ : {-1.f, 1.f}) {
    Turned at_(*this, {s_ * SU_T, 0, 0});
    m.st = wall, box({-SU_H, low, SU_ZB}, {SU_H, SU_Y2, ZF}, 4 | 8 | 32);
    solid({s_ * SU_T - SU_H, low, SU_ZB}, {s_ * SU_T + SU_H, SU_Y2, ZF + 1.1f});
    for (int j = 0; j < 2; j++) {
      const float y0 = j ? SU_Y1 : FL, y1 = j ? SU_E2 : SU_E1, base_ = j ? sill : FL;
      Turned t(*this, {0, 0, ZF});
      m.st = wall;
      if (j) {
        if (nr) pierced(-SU_H, SU_H, y0, y1 + .2f, 0, 1, 3.3f, sill, 24.7f), reveal(0, 3.3f, sill, 24.7f, -1.2f, 0, false, true, true);
        else m.quad({-SU_H, y0, 0}, {SU_H, y0, 0}, {SU_H, y1 + .2f, 0}, {-SU_H, y1 + .2f, 0});
        saintsulpice_pane(0, 3.3f, sill, 24.7f, nr ? -1.2f : .16f, saintsulpice_glass());
        m.st = trim;
        if (nr) invalides_ring({0, 24.7f, 0}, 1.65f, .36f, .15f, 10), louvre_rail({-1.6f, -.3f}, {1.6f, -.3f}, sill, 1.15f);
      } else {
        m.quad({-SU_H, low, 0}, {SU_H, low, 0}, {SU_H, y1 + .3f, 0}, {-SU_H, y1 + .3f, 0});
        box({-SU_H, low, 0}, {SU_H, FL, 1.05f}, 16 | 4);
        m.st = nr ? carved(0x8f8573, .014f) : carved(0xa89d88, .02f);
        std::vector<vec3> p{{-1.35f, 4.2f, nr ? .03f : .16f}, {1.35f, 4.2f, nr ? .03f : .16f}};  // a niche; the real ones have stood empty since the Revolution
        for (int q = 0; q <= (nr ? 10 : 4); q++) p.push_back({cosf(PI * q / (nr ? 10 : 4)) * 1.35f, 9.0f + sinf(PI * q / (nr ? 10 : 4)) * 1.35f, nr ? .03f : .16f});
        sheet(p);
        m.st = trim;
        if (nr) invalides_ring({0, 9.0f, 0}, 1.35f, .34f, .16f, 10), box({-1.8f, 3.5f, 0}, {1.8f, 4.2f, .5f}, 16), box({-1.7f, 11.0f, 0}, {1.7f, 12.8f, .12f}, 16);
      }
      m.st = trim;
      for (float x : {-3.9f, 3.9f}) {
        if (j) box({x - 1.0f, SU_Y1, 0}, {x + 1.0f, sill, 1.05f}, 16 | 4);
        saintsulpice_column({x, base_, .12f}, j ? .74f : .86f, y1 - base_, j);
      }
      Turned side = saintsulpice_out({s_ * SU_H, 0, -SU_H}, {s_, 0});  // the outer side: pilasters, a window
      for (float x : {-4.3f, 4.3f}) pilaster({x, base_, 0}, 1.5f, y1 - base_, .3f);
      opening({0, j ? sill + .3f : 4.6f, 0}, 2.6f, j ? 8.6f : 6.2f, true, saintsulpice_glass(), .36f, .16f);
      if (nr && !j) mould({{-SU_H, 0}, {SU_H, 0}}, {{.32f, low}, {.32f, FL - .2f}, {.12f, FL}, {0, FL + .02f}}, false);
    }
  }
  // ---- the two entablatures, right round the front ----
  const float W = SU_T + SU_H, ZT_ = ZF + .95f, ZM = ZC + .95f;
  const std::vector<vec2> line{{-W - .3f, SU_ZB}, {-W - .3f, ZT_}, {-IN + .3f, ZT_}, {-IN + .3f, ZM}, {IN - .3f, ZM}, {IN - .3f, ZT_}, {W + .3f, ZT_}, {W + .3f, SU_ZB}};
  m.st = trim;
  saintsulpice_entab(line, SU_E1, SU_Y1, 1.0f, false, 1.9f), saintsulpice_entab(line, SU_E2, SU_Y2, 1.0f, false, 1.9f);
  if (nr) {
    const float y = SU_E1 + (SU_Y1 - SU_E1) * .38f, Y = SU_E1 + (SU_Y1 - SU_E1) * .66f;
    auto tri_ = [&](float a, float b, float z) {  // the triglyphs of the Doric frieze
      const int n = (int)roundf((b - a) / 1.3f);
      for (int i = 0; i <= n; i++) { const float x = lerp(a + .35f, b - .35f, (float)i / n); for (int j = -1; j <= 1; j++) box({x + j * .21f - .075f, y, z}, {x + j * .21f + .075f, Y, z + .10f}, 16 | 4 | 8); }
    };
    tri_(-W - .2f, -IN + .2f, ZT_ + .02f), tri_(IN - .2f, W + .2f, ZT_ + .02f), tri_(-IN + .6f, IN - .6f, ZM + .02f);
    const float d = SU_E2 + (SU_Y2 - SU_E2) * .70f;
    for (int i = 0; i < 48; i++) { const float x = lerp(-IN + .5f, IN - .5f, (i + .5f) / 48); box({x - .16f, d, ZM + .1f}, {x + .16f, d + .22f, ZM + .5f}, 16 | 8); }
  }
  m.st = lead(0x8a9094);
  m.quad({-W, SU_Y2 + .02f, ZT_}, {W, SU_Y2 + .02f, ZT_}, {W, SU_Y2 + .02f, SU_ZB}, {-W, SU_Y2 + .02f, SU_ZB});
  louvre_rail({-IN + .3f, ZM + .35f}, {IN - .3f, ZM + .35f}, SU_Y2, 1.7f);
  m.st = wall;
  m.quad({IN, SU_Y1, SU_ZB}, {-IN, SU_Y1, SU_ZB}, {-IN, SU_Y2, SU_ZB}, {IN, SU_Y2, SU_ZB});
  saintsulpice_tower(true), saintsulpice_tower(false);
  for (float x : {-9.75f, 9.75f}) lamp({x, 9, 53}, vec3{1.f, .76f, .46f} * 9.f, 15);
}
// One of the four lions round the basins: it sits up and holds the arms of the city. It looks along +z
void saintsulpice_lion() {
  if (!nr) { m.cyl({0, 0, -.2f}, {0, 2.0f, .1f}, .62f, .40f, 5, false); return; }
  m.ball({0, .60f, -.45f}, {.44f, .60f, .56f}, 9, 7), m.cyl({0, .75f, -.35f}, {0, 1.45f, .10f}, .43f, .36f, 9, false);
  m.ball({0, 1.60f, .02f}, {.55f, .60f, .42f}, 10, 7), m.ball({0, 1.16f, .22f}, {.40f, .46f, .28f}, 9, 6);  // the mane, over head and chest
  for (int i = 0; i < 11; i++) { const float a = PI * (i / 10.f * 1.5f - .25f); m.cyl({cosf(a) * .34f, 1.66f + sinf(a) * .36f, .30f}, {cosf(a) * .64f, 1.54f + sinf(a) * .62f, -.06f}, .13f, .03f, 5, false); }
  m.ball({0, 1.72f, .36f}, {.29f, .33f, .28f}, 9, 7), m.ball({0, 1.62f, .60f}, {.19f, .16f, .20f}, 8, 6), m.ball({0, 1.49f, .55f}, {.14f, .08f, .16f}, 6, 4), m.ball({0, 1.90f, .52f}, {.20f, .07f, .10f}, 6, 4);
  for (float e : {-1.f, 1.f}) {
    m.cyl({e * .27f, 1.2f, .25f}, {e * .28f, .10f, .52f}, .15f, .11f, 6, false), m.ball({e * .28f, .10f, .62f}, {.14f, .11f, .20f}, 6, 4);
    m.ball({e * .42f, .30f, -.30f}, {.20f, .32f, .42f}, 6, 4), m.ball({e * .45f, .09f, .12f}, {.13f, .10f, .24f}, 6, 4);
  }
  box({-.24f, .12f, .60f}, {.24f, .92f, .72f}, 16);
}
// Visconti's fountain of 1848: three basins of eight sides one over the other, in the middle a square house of stone with a bishop on each side
void saintsulpice_fountain() {
  const float y = ground(0, 114);
  const Finish wall = stone(0xc3b9a5, .5f, .020f), trim = carved(0xd2c8b4, .022f), statue = carved(0xb9ae99, .024f), deep = carved(0x8a806e, .012f), water = S(0x2a5a60, M_WATER, .05f, 0, .3f);
  Turned at_(*this, {0, y, 114});
  auto eight = [](float r) { std::vector<vec2> p; for (int i = 0; i < 8; i++) p.push_back({cosf(PI * (i + .5f) / 4) * r, sinf(PI * (i + .5f) / 4) * r}); return p; };
  auto pool = [&](float r, float y0, float rim, float level, float t) {  // a basin: its outside, its rim t wide, the water in it
    m.st = wall, prism(eight(r), y0, rim - .2f, false);
    m.st = trim;
    if (nr) mould(eight(r), {{0, rim - .32f}, {.14f, rim - .20f}, {.16f, rim}, {-t, rim}, {-t, level - .1f}}), mould(eight(r), {{.18f, y0}, {.18f, std::min(rim - .5f, y0 + 1.9f)}, {0, std::min(rim - .4f, y0 + 2.0f)}});
    else mould(eight(r), {{0, rim - .2f}, {0, rim}, {-t, rim}});
    m.st = water;
    std::vector<vec3> p;
    for (vec2 q : eight(r - t + .05f)) p.push_back({q.x, level, q.y});
    std::reverse(p.begin(), p.end()), sheet(p);
  };
  pool(10.2f, -1.6f, .62f, .40f, .55f), pool(6.7f, 0, 2.0f, 1.82f, .45f), pool(4.4f, 1.4f, 3.6f, 3.44f, .40f);
  const float B = 3.2f, h = 1.75f, C = 9.3f;
  m.st = wall, box({-h - .35f, B, -h - .35f}, {h + .35f, B + 1.1f, h + .35f}, 4);
  for (int e = 0; e < 4; e++) {
    Turned t(*this, {0, 0, 0}, e * PI / 2);
    m.st = wall;
    if (nr) {
      pierced(-h, h, B + 1.1f, C, h, 1, 1.9f, B + 1.1f, 7.2f), reveal(0, 1.9f, B + 1.1f, 7.2f, h - .7f, h);
      saintsulpice_pane(0, 1.9f, B + 1.1f, 7.2f, h - .7f, deep);
      m.st = statue, figure({0, B + 1.1f, h - .1f}, 3.35f, 0, SEATED), box({-.62f, B + 1.1f, h - .6f}, {.62f, B + 2.2f, h - .1f}, 4 | 16);
      m.st = trim, invalides_ring({0, 7.2f, h}, .95f, .20f, .10f, 8);
      for (float x : {-1.42f, 1.42f}) pilaster({x, B + 1.1f, h}, .46f, C - B - 1.1f, .14f);
      m.st = statue, m.ball({0, 2.75f, 4.25f}, {.34f, .42f, .20f}, 8, 6);  // a mask that spouts
      m.st = trocadero_water(), m.cyl({0, 2.7f, 4.45f}, {0, 1.84f, 5.0f}, .06f, .09f, 5, false);
    } else {
      m.quad({-h, B + 1.1f, h}, {h, B + 1.1f, h}, {h, C, h}, {-h, C, h}), saintsulpice_pane(0, 1.7f, B + 1.1f, 7.2f, h + .16f, deep);
      m.st = statue, m.cyl({0, B + 1.1f, h + .2f}, {0, B + 3.8f, h + .2f}, .6f, .25f, 3, false);
    }
    m.st = trim;
    Turned u(*this, {0, C + .95f, 0});
    if (nr) pediment(-h, h, 0, .75f, 0, h + .42f, .20f);
  }
  m.st = trim, saintsulpice_entab(Site::box(-h - .1f, -h - .1f, h + .1f, h + .1f), C, C + .95f, .35f, true, .5f);
  lathe({0, C + .95f, 0}, {{1.75f, 0}, {1.7f, .7f}, {1.35f, 1.3f}, {.7f, 1.75f}, {.32f, 1.95f}, {.36f, 2.3f}, {.12f, 2.6f}}, nr ? 14 : 4);
  if (nr) box({-.06f, C + 3.4f, -.06f}, {.06f, C + 4.4f, .06f}, 4), box({-.32f, C + 3.9f, -.06f}, {.32f, C + 4.02f, .06f});
  for (int i = 0; i < 4; i++) {  // at the four corners a lion on a block in the lowest basin, a vase in the middle one
    const float a = PI / 4 + i * PI / 2;
    Turned t = saintsulpice_out({cosf(a) * 7.7f, 0, sinf(a) * 7.7f}, {cosf(a), sinf(a)});
    m.st = trim, box({-.68f, -.3f, -1.1f}, {.68f, 1.45f, .95f}, 4);
    m.st = statue;
    { Turned u(*this, {0, 1.45f, 0}); saintsulpice_lion(); }
    if (nr) m.st = statue, lathe({0, 1.8f, -2.4f}, {{.34f, 0}, {.16f, .28f}, {.44f, .72f}, {.50f, 1.05f}, {.40f, 1.12f}, {.52f, 1.32f}, {.10f, 1.34f}}, 10);
  }
  if (nr) {
    m.st = trocadero_water();  // a thin sheet of water over the edge of each basin
    for (int i = 0; i < 8; i++) {
      const float a = PI * i / 4, ap = cosf(PI / 8);
      Turned t = saintsulpice_out({0, 0, 0}, {cosf(a), sinf(a)});
      for (float x : {-1.f, 0.f, 1.f}) if (i & 1) m.cyl({x * .8f, 3.55f, 4.4f * ap + .18f}, {x * .8f, 1.84f, 4.4f * ap + .42f}, .05f, .07f, 4, false);
      for (float x : {-1.6f, 1.6f}) m.cyl({x, 1.95f, 6.7f * ap + .18f}, {x, .42f, 6.7f * ap + .45f}, .06f, .09f, 4, false);
    }
  }
  for (int i = 0; i < 8; i++) { const float a = PI * i / 4, r = 10.0f * cosf(PI / 8); solidTurned({cosf(a) * r, 0, 114 + sinf(a) * r}, .32f, 4.1f, a, y - 1, y + .62f); }
  solidRound({0, 0, 114}, 6.7f, y - 1, y + 4.9f);
  for (int i = 0; i < 4; i++) { const float a = PI / 4 + i * PI / 2; solidTurned({cosf(a) * 7.7f, 0, 114 + sinf(a) * 7.7f}, 1.0f, .68f, a, y - 1, y + 4.9f); }
  lamp({0, y + 5.5f, 114 + 5.2f}, vec3{1.f, .82f, .58f} * 6.f, 13), lamp({0, y + 5.5f, 114 - 5.2f}, vec3{1.f, .82f, .58f} * 6.f, 13);
}
void saintsulpice() { part == 0 ? saintsulpice_front() : part == 1 ? saintsulpice_body() : saintsulpice_fountain(); }
