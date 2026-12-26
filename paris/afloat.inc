// ============================================================================
//  PARIS: WHAT IS SOLID OF A BOAT, OR OF A CABIN OF THE FUNICULAR
//     One table of boxes for each kind, used by the moored boats and by those under way. Whoever stands on a boat goes along with it.
// ============================================================================
struct BoatHull {
  enum { OPEN_, GLASS_, BARGE_, SAND_, HOUSE_A, HOUSE_B, LAUNCH_, MOTOR_A, MOTOR_B, N,
         CABIN = N, CABIN_RIGHT, CABIN_LEFT, KINDS };  // the funicular: shut, or its door open on one side
  static constexpr float CABIN_L = 5.6f, CABIN_W = 1.42f, CABIN_Y = 1.15f, CABIN_H = 3.6f, DOOR = .74f;  // long, half as wide, floor and roof above the rail under its middle; half the doorway
  static constexpr float Y = Paris::RIVER;  // of the water
  static float longOf(int k) {
    static const float L[KINDS] = {59.6f, 46.3f, 38.5f, 38.5f, 38.5f, 26.1f, 11, 7, 7, CABIN_L, CABIN_L, CABIN_L};
    return L[k];
  }
  static float beamOf(int k) {
    static const float B[KINDS] = {9.4f, 9, 5.05f, 5.05f, 5.05f, 4.7f, 3.4f, 2.4f, 2.4f, CABIN_W * 2, CABIN_W * 2, CABIN_W * 2};
    return B[k];
  }
  // f(x0, x1, y0, y1, z0, z1): x from the stern, y from the water.
  template <class F> static void boxes(int kind, F &&f) {
    if (kind >= N) {
      const float L = CABIN_L, W = CABIN_W, y = CABIN_Y, T = .10f, H = CABIN_H, c = L * .5f;
      f(0, L, .3f, y, -W, W), f(0, L, H, H + .2f, -W, W);
      f(0, T, y, H, -W, W), f(L - T, L, y, H, -W, W);
      f(T, .52f, y, y + .46f, .1f - W, W - .1f), f(L - .52f, L - T, y, y + .46f, .1f - W, W - .1f);  // a bench at either end
      for (int e = 0; e < 2; e++) {
        const float a = e ? W - T : -W, b = a + T;
        if (kind == (e ? CABIN_RIGHT : CABIN_LEFT)) f(0, c - DOOR, y, H, a, b), f(c + DOOR, L, y, H, a, b);
        else f(0, L, y, H, a, b);
      }
      return;
    }
    static const float DECK[N] = {1.3f, .8f, 1.5f, .62f, 1.25f, 1.25f, 1.0f, .5f, .5f};
    const float L = longOf(kind), w = beamOf(kind) * .5f, d = DECK[kind], K = -1.5f;
    if (kind == GLASS_) {
      f(.6f, L - 7, K, d, -4.4f, 4.4f);
      for (float z : {-3.3f, 0.f, 3.3f}) f(L - 7, L - 2.6f, K, d - .15f, z - .8f, z + .8f);
      f(4.f, 38.f, d, 3.72f, -4.2f, 4.2f), f(39.f, 41.6f, d, d + 1.95f, -1.2f, 1.2f);
      return;
    }
    f(.3f, L * .80f, K, d, .1f - w, w - .1f), f(L * .80f, L * .92f, K, d, -w * .72f, w * .72f), f(L * .92f, L - .3f, K, d, -w * .34f, w * .34f);
    switch (kind) {
      case OPEN_:
        f(2.6f, 53.6f, d, 3.3f, -4.5f, 4.5f), f(48.6f, 51.4f, 3.3f, 5.18f, -1.35f, 1.35f);
        for (float s : {-1.f, 1.f}) {
          f(3.f, 53.f, 3.3f, 4.3f, s * 4.3f - .04f, s * 4.3f + .04f);
          for (int k = 0; k < 24; k++) f(4.94f + k * 1.75f, 5.42f + k * 1.75f, 3.3f, 3.76f, s * 2.35f - 1.35f, s * 2.35f + 1.35f);
        }
        break;
      case BARGE_:
      case SAND_: f(8.f, 35.f, d, d + (kind == SAND_ ? .55f : .72f), -2.1f, 2.1f), f(1.2f, 6.4f, d, d + .95f, -2.f, 2.f), f(3.6f, 6.2f, d + .95f, d + 2.7f, -1.6f, 1.6f); break;
      case HOUSE_A:
      case HOUSE_B: {
        const float x0 = kind == HOUSE_B ? 6.5f : 7.5f, x1 = kind == HOUSE_B ? 20 : 34;
        f(x0, x1, d, 2.75f, .55f - w, w - .55f), f(2.f, x0, d, d + .3f, -1.6f, 1.6f), f(2.6f, 5.2f, d + .3f, d + 2.35f, -1.45f, 1.45f);
        break;
      }
      case LAUNCH_: f(4.4f, 7.6f, d, d + .9f, -1.2f, 1.2f), f(4.6f, 6.8f, d + .9f, d + 2.25f, -1.1f, 1.1f); break;
      default: break;
    }
  }
};
struct AfloatNow {  // the boats under way near the player
  struct Hull {
    int id, kind;
    CarPose P;  // of the stern, on the water
  };
  std::vector<Hull> hull;
  int ride = -1;
  vec3 at_, speed;
  bool near(vec3 p) const { return !hull.empty() && len(p - at_) < 80; }
  static bool over(const Hull &h, vec3 l, float r) { return l.x > -r && l.x < BoatHull::longOf(h.kind) + r && fabsf(l.z) < BoatHull::beamOf(h.kind) * .5f + r; }
  bool collide(vec3 &p, float r, float step, float height, vec3 &n) const {
    bool hit = false;
    for (auto &h : hull) {
      vec3 l = h.P.in(p);
      if (!over(h, l, r) || l.y > 5.3f || l.y + height < -1.5f) continue;
      const vec3 was = l;
      BoatHull::boxes(h.kind, [&](float x0, float x1, float y0, float y1, float z0, float z1) {
        if (l.y + step < y1 && l.y + height > y0) hit |= MetroNow::pushBox(l.x, l.z, r, x0, x1, z0, z1);
      });
      if (l.x == was.x && l.z == was.z) continue;
      const vec3 d = h.P.at(l) - h.P.at(was);
      p += d, n += d;
    }
    return hit;
  }
  float floor(float x, float z, float yMax) const {
    float y = -1e9f;
    for (auto &h : hull) {
      const vec3 l = h.P.in({x, yMax, z});
      if (!over(h, l, 0)) continue;
      BoatHull::boxes(h.kind, [&](float x0, float x1, float, float y1, float z0, float z1) {
        if (l.x > x0 && l.x < x1 && l.z > z0 && l.z < z1 && y1 <= l.y && h.P.p.y + y1 > y) y = h.P.p.y + y1;
      });
    }
    return y;
  }
  float ray(vec3 o, vec3 d, float best) const {
    for (auto &h : hull) {
      const vec3 a = h.P.in(o), b = h.P.in(o + d) - a;
      BoatHull::boxes(h.kind, [&](float x0, float x1, float y0, float y1, float z0, float z1) {
        float t0 = 0, t1 = best;
        const float lo[3] = {x0, y0, z0}, hi[3] = {x1, y1, z1}, q[3] = {a.x, a.y, a.z}, e[3] = {b.x, b.y, b.z};
        for (int k = 0; k < 3; k++) {
          if (fabsf(e[k]) < 1e-6f) {
            if (q[k] < lo[k] || q[k] > hi[k]) return;
            continue;
          }
          float u = (lo[k] - q[k]) / e[k], v = (hi[k] - q[k]) / e[k];
          if (u > v) std::swap(u, v);
          t0 = std::max(t0, u), t1 = std::min(t1, v);
        }
        if (t0 <= t1 && t0 > 0 && t0 < best) best = t0;
      });
    }
    return best;
  }
  // now: the boats within reach as they lie at this moment. The one he stands on takes him along.
  void step(float dt, std::vector<Hull> &now, vec3 &p, float &yaw, bool walks) {
    speed = {0, 0, 0};
    if (ride >= 0 && walks)
      for (auto &a : hull)
        for (auto &b : now)
          if (a.id == ride && b.id == ride && len(b.P.p - a.P.p) < 1) {
            const vec3 q = b.P.at(a.P.in(p));
            speed = (q - p) * (1 / dt), p = q;
            yaw = wrapPi(yaw + wrapPi(b.P.yaw - a.P.yaw));
          }
    hull.swap(now);
    at_ = p, ride = -1;
    if (!walks) return;
    for (auto &h : hull)
      if (const vec3 l = h.P.in(p); over(h, l, 0) && l.y > .3f && l.y < 7) ride = h.id;
  }
};
static AfloatNow gAfloat;
