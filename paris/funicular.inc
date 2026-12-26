// ============================================================================
//  PARIS: THE MONTMARTRE FUNICULAR
//     Two cabins, each on its own track and each hauled by its own rope, as they have run since 1991. One goes up while the other comes down.
//     Where they are follows from the time alone. The tracks and the two stations are in paris/sights/funicular.inc and use the measures given here.
//     Frame: that of Site::FUNICULAR, x east, z downhill, y from the pavement in its middle.
// ============================================================================
struct Funicular {
  typedef BoatHull B;
  static constexpr float TRACK = 2.87f, Z0 = 49, Z1 = -49;  // a track's middle, east and west; where the middle of a cabin stops, below and above
  static constexpr float Y0 = -8.0f, Y1 = 13.3f;            // the floors of the two stations
  static constexpr float V = 2.1f, A = .5f, WAIT = 17;
  static float floorAt(float z) { return Y0 + (Y1 - Y0) * (Z0 - z) / (Z0 - Z1); }  // of a cabin whose middle is there
  static float railAt(float z) { return floorAt(z) - B::CABIN_Y; }
  static constexpr float RIDE = (Z0 - Z1) / V + V / A;
  static float way(float t) { return t < V / A ? A * t * t * .5f : t > RIDE - V / A ? Z0 - Z1 - A * (RIDE - t) * (RIDE - t) * .5f : V * (t - V / A * .5f); }
  struct Now {
    float z, door;  // the cabin's middle; 0 shut to 1 open
  };
  static Now now(int i, double time) {
    float t = (float)fmod(time + i * (RIDE + WAIT), 2.0 * (RIDE + WAIT));
    const bool up = t < RIDE + WAIT;
    if (!up) t -= RIDE + WAIT;
    const float s = t < WAIT ? 0 : way(t - WAIT);
    return {up ? Z0 - s : Z1 + s, t < WAIT ? smooth(.7f, 2.1f, t) * (1 - smooth(WAIT - 2.4f, WAIT - 1.f, t)) : 0};
  }
  static CarPose pose(int i, float z) {  // of the lower end, at the height of the rail under its middle; x goes uphill, z to the east
    const Site &s = sites()[Site::FUNICULAR];
    const vec2 p = s.world({i ? TRACK : -TRACK, z + B::CABIN_L * .5f});
    CarPose o;
    o.p = {p.x, paris().land(s.at.x, s.at.y) + CURB + railAt(z), p.y}, o.yaw = atan2f(-s.f.y, -s.f.x);
    return o;
  }

  // ---- what it looks like. The west cabin has its door to the right of the way up, the east one to the left ----
  GpuMesh body[2], pane, leaf, leafPane, night;
  bool built = false;
  void build() {
    built = true;
    const float L = B::CABIN_L, W = B::CABIN_W, F = B::CABIN_Y, R0 = .30f, LOW = F + .82f, HIGH = F + 2.14f, TOP = B::CABIN_H, c = L * .5f, D = B::DOOR, SL = (Y1 - Y0) / (Z0 - Z1);
    const Finish white = S(0xe6e8e4, M_PLAIN, .35f), jade = S(0x2f9a84, M_PLAIN, .35f), grey = S(0x8a9094, M_METAL, .5f, 0, .5f), dark = S(0x24282c, M_PLAIN, .7f), steel = S(0xc8ccd0, M_METAL, .3f, 0, .8f), seat = S(0x2a6a8a, M_PLAIN, .6f);
    for (int e = 0; e < 3; e++) {  // the two bodies, then the glass of the first turned to serve both
      Mesh me;
      MB m(&me);
      const float side = e == 1 ? -1.f : 1.f;
      auto face = [&](vec3 a, vec3 b, vec3 c_, vec3 d, vec3 out) { a.z *= side, b.z *= side, c_.z *= side, d.z *= side, out.z *= side; dot(cross(b - a, c_ - a), out) > 0 ? m.quad(a, b, c_, d) : m.quad(d, c_, b, a); };
      auto brick = [&](vec3 lo, vec3 hi) { m.bbox({lo.x, lo.y, side > 0 ? lo.z : -hi.z}, {hi.x, hi.y, side > 0 ? hi.z : -lo.z}); };
      struct Pt { vec2 p, n; };
      std::vector<Pt> o;  // round the body from one side of the doorway to the other, the door on +z
      o.push_back({{c + D, W}, {0, 1}});
      auto turn = [&](float cx, float cz, float a0) { for (int k = 0; k <= 4; k++) { const float a = a0 - PI * .5f * k / 4; o.push_back({{cx + cosf(a) * R0, cz + sinf(a) * R0}, {cosf(a), sinf(a)}}); } };
      turn(L - R0, W - R0, PI * .5f), turn(L - R0, R0 - W, 0);
      for (float x : {c + .95f, c + .85f, c - .85f, c - .95f}) o.push_back({{x, -W}, {0, -1}});
      turn(R0, R0 - W, -PI * .5f), turn(R0, W - R0, PI);
      o.push_back({{c - D, W}, {0, 1}});
      const float t = .05f;
      for (size_t i = 0; i + 1 < o.size(); i++) {
        const Pt &a = o[i], &b = o[i + 1];
        if (len(b.p - a.p) < .01f) continue;
        const vec2 mid = a.n + b.n;
        const vec3 out{mid.x, 0, mid.y};
        const bool post = fabsf(b.p.x - a.p.x) < .13f && fabsf(b.p.y + W) < .01f && fabsf(a.p.y + W) < .01f, bend = len(b.n - a.n) > .1f;
        auto wall = [&](float y0, float y1) {
          face({a.p.x, y0, a.p.y}, {b.p.x, y0, b.p.y}, {b.p.x, y1, b.p.y}, {a.p.x, y1, a.p.y}, out);
          const vec2 p = a.p - a.n * t, q = b.p - b.n * t;
          face({p.x, y0, p.y}, {q.x, y0, q.y}, {q.x, y1, q.y}, {p.x, y1, p.y}, out * -1.f);
        };
        if (e < 2) {
          m.st = jade, wall(F - .12f, F + .22f);
          m.st = white, wall(F + .22f, LOW), wall(HIGH, TOP);
          if (post) wall(LOW, HIGH);
          m.st = dark;
          if (!post) {  // the rubber round the panes
            const vec2 p = a.p + a.n * .006f, q = b.p + b.n * .006f;
            for (float y : {LOW, HIGH - .05f}) face({p.x, y, p.y}, {q.x, y, q.y}, {q.x, y + .05f, q.y}, {p.x, y + .05f, p.y}, out);
          }
        } else if (!post) {
          m.st = S(0x9ab0b4, M_PANE, .06f, 0, .16f);
          face({a.p.x, LOW, a.p.y}, {b.p.x, LOW, b.p.y}, {b.p.x, HIGH, b.p.y}, {a.p.x, HIGH, a.p.y}, out);
        }
        (void)bend;
      }
      auto arc = [&](float z, float y) { return y + .24f * (1 - z * z / (W * W)); };
      const float Z[7] = {-W, -W + .5f, -.45f, 0, .45f, W - .5f, W};
      if (e == 2) {
        m.st = S(0x8aa0a8, M_PANE, .06f, 0, .22f);  // the middle of the roof
        for (int k = 2; k < 4; k++) face({.5f, arc(Z[k], TOP), Z[k]}, {L - .5f, arc(Z[k], TOP), Z[k]}, {L - .5f, arc(Z[k + 1], TOP), Z[k + 1]}, {.5f, arc(Z[k + 1], TOP), Z[k + 1]}, {0, 1, 0});
        pane.upload(me);
        continue;
      }
      for (int k = 0; k < 6; k++)
        for (int u = 0; u < 3; u++) {
          const float x0 = u == 0 ? .04f : u == 1 ? .5f : L - .5f, x1 = u == 0 ? .5f : u == 1 ? L - .5f : L - .04f;
          if (u == 1 && (k == 2 || k == 3)) continue;
          m.st = white;
          face({x0, arc(Z[k], TOP), Z[k]}, {x1, arc(Z[k], TOP), Z[k]}, {x1, arc(Z[k + 1], TOP), Z[k + 1]}, {x0, arc(Z[k + 1], TOP), Z[k + 1]}, {0, 1, 0});
          face({x0, arc(Z[k], TOP - .05f), Z[k]}, {x1, arc(Z[k], TOP - .05f), Z[k]}, {x1, arc(Z[k + 1], TOP - .05f), Z[k + 1]}, {x0, arc(Z[k + 1], TOP - .05f), Z[k + 1]}, {0, -1, 0});
        }
      for (float x : {.04f, L - .04f}) m.st = white, face({x, TOP, -W}, {x, TOP, W}, {x, TOP + .24f, .35f}, {x, TOP + .24f, -.35f}, {x < 1 ? -1.f : 1.f, 0, 0});
      m.st = white;
      brick({c - D - .06f, F, W - .06f}, {c - D, HIGH, W}), brick({c + D, F, W - .06f}, {c + D + .06f, HIGH, W});  // the doorway
      brick({c - D * 2 - .1f, HIGH - .02f, W - .02f}, {c + D * 2 + .1f, HIGH + .16f, W + .09f});                  // the case its leaves hang from
      m.st = S(0x5a6064, M_PLAIN, .8f);
      brick({.05f, F - .12f, .05f - W}, {L - .05f, F, W - .05f});
      m.st = seat;
      brick({.07f, F, .12f - W}, {.52f, F + .44f, W - .12f}), brick({L - .52f, F, .12f - W}, {L - .07f, F + .44f, W - .12f});
      m.st = steel;
      for (float x : {1.35f, L - 1.35f}) for (float z : {-.75f, .75f}) m.cyl({x, F, z}, {x, TOP, z}, .018f, .018f, 6, false);
      for (float z : {-1.12f, 1.12f}) m.cyl({.4f, F + 1.95f, z}, {L - .4f, F + 1.95f, z}, .016f, .016f, 6, false);
      // under the floor: a frame as deep as the slope wants it, four wheels, the rope's anchor
      auto rail = [&](float x) { return (x - c) * SL; };
      m.st = grey;
      for (float z : {-.80f, .80f}) {
        const float a = .35f, b = L - .35f;
        for (float s : {-.06f, .06f}) face({a, rail(a) + .34f, z + s}, {b, rail(b) + .34f, z + s}, {b, F - .12f, z + s}, {a, F - .12f, z + s}, {0, 0, s});
        face({a, rail(a) + .34f, z - .06f}, {b, rail(b) + .34f, z - .06f}, {b, rail(b) + .34f, z + .06f}, {a, rail(a) + .34f, z + .06f}, {0, -1, 0});
        face({a, rail(a) + .34f, z - .06f}, {a, rail(a) + .34f, z + .06f}, {a, F - .12f, z + .06f}, {a, F - .12f, z - .06f}, {-1, 0, 0});
      }
      brick({.35f, F - .32f, -.8f}, {.55f, F - .12f, .8f}), brick({L - .55f, F - .30f, -.8f}, {L - .35f, F - .12f, .8f});
      m.st = dark;
      for (float x : {.9f, L - .9f}) for (float z : {-.72f, .72f}) m.cyl({x, rail(x) + .24f, z - .06f}, {x, rail(x) + .24f, z + .06f}, .24f, .24f, 12);
      brick({.05f, F - .34f, -.5f}, {.35f, F - .16f, .5f});  // buffer below
      body[e].upload(me);
    }
    {  // one leaf of the door, around the middle of its own foot, facing +z
      Mesh a, b;
      MB m(&a), g(&b);
      const float w = D * .5f, h = HIGH - F;
      m.st = jade, m.bbox({-w, -.10f, -.02f}, {w, .22f, .02f});
      m.st = white, m.bbox({-w, .22f, -.02f}, {w, .5f, .02f}), m.bbox({-w, h - .12f, -.02f}, {w, h, .02f});
      for (float s : {-1.f, 1.f}) m.bbox({s > 0 ? w - .06f : -w, .5f, -.02f}, {s > 0 ? w : .06f - w, h - .12f, .02f});
      g.st = S(0x9ab0b4, M_PANE, .06f, 0, .16f);
      g.quad({-w + .06f, .5f, 0}, {w - .06f, .5f, 0}, {w - .06f, h - .12f, 0}, {-w + .06f, h - .12f, 0});
      leaf.upload(a), leafPane.upload(b);
    }
    {
      Mesh a;
      MB m(&a);
      m.st = S(0xfff0d8, M_GLOW, .5f, .5f);
      for (float z : {-.8f, .8f}) m.bbox({.6f, TOP + .01f, z - .05f}, {L - .6f, TOP + .06f, z + .05f});
      night.upload(a);
    }
  }
  // What one can stand on or bump into, near the player.
  static void near(vec3 p, std::vector<AfloatNow::Hull> &out) {
    const Site &s = sites()[Site::FUNICULAR];
    if (!s.name || len(vec2{p.x, p.z} - s.at) > 130) return;
    for (int i = 0; i < 2; i++) {
      const Now n = now(i, gTime);
      out.push_back({1000 + i, n.door < .55f ? B::CABIN : i ? B::CABIN_LEFT : B::CABIN_RIGHT, pose(i, n.z)});
    }
  }
  void draw(const View &v) {
    const Site &s = sites()[Site::FUNICULAR];
    if (!s.name || len(vec2{v.eye.x, v.eye.z} - s.at) > 900) return;
    if (!built) build();
    const bool lit = gEnv.lamps();
    for (int i = 0; i < 2; i++) {
      const Now n = now(i, gTime);
      const CarPose P = pose(i, n.z);
      const mat4 X = P.X();
      R.inst(&body[i], X), R.inst(&pane, X);
      const float side = i ? -1.f : 1.f, w = B::DOOR * .5f, away = B::DOOR * .97f * n.door;
      for (float e : {-1.f, 1.f}) {
        const mat4 Y = X * mAt({B::CABIN_L * .5f + e * (w + away), B::CABIN_Y, side * (B::CABIN_W + .045f)}, 0);
        R.inst(&leaf, Y), R.inst(&leafPane, Y);
      }
      if (!lit) continue;
      R.inst(&night, X);
      R.light(P.at({B::CABIN_L * .5f, 3.2f, 0}), vec3{1.f, .90f, .72f} * 2.2f, 7, {0, 0, 0}, 0);
    }
  }
};
static Funicular funicular;
