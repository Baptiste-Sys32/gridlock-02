// ============================================================================
//  PARIS: ROADS, LANES AND LIGHTS
//     One Road for every street of the plan, with the same number. A junction
//     has any number of arms at any angle: the arms that lie along the widest
//     one share its green, the others get the second phase.
// ============================================================================
inline RoadMap::Plan RoadMap::plan(const Paris::Street &q) {
  Plan o;
  o.n = std::max(1, q.nf + q.nb);
  const float gap = o.n > 1 ? .35f : .15f, l = q.park & 2 ? 2.15f : gap, r = q.park & 1 ? 2.15f : gap;
  o.a = -q.hw + l;
  o.w = (2 * q.hw - l - r) / o.n;
  if (o.w < 2.2f) o.a = -q.hw + .1f, o.w = (2 * q.hw - .2f) / o.n;
  return o;
}
inline bool RoadMap::zebra(int i, int e) {
  const Paris &P = paris();
  const Paris::Street &q = P.street[i];
  const Paris::Node &n = P.node[e ? q.b : q.a];
  return !q.ring && !q.link && q.cls <= 6 && q.sw >= 1.1f && q.hw >= 1.9f && (n.arm.size() > 2 || n.signal) && q.len() - q.cut[0] - q.cut[1] > 15;
}
// A few metres between two junctions that are really one: whoever is on them has passed the lights and drives on.
inline bool RoadMap::inner(int i) {
  const Paris &P = paris();
  const Paris::Street &q = P.street[i];
  return q.len() - q.cut[0] - q.cut[1] < 17 && P.node[q.a].arm.size() > 2 && P.node[q.b].arm.size() > 2;
}
inline void RoadMap::posts(int nd, std::vector<Post> &out) const {
  out.clear();
  const Paris &P = paris();
  if (!P.node[nd].signal) return;
  for (int a : P.node[nd].arm) {
    const Paris::Street &q = P.street[a >> 1];
    const bool end = a & 1, cars = end ? q.nf : q.nb, people = zebra(a >> 1, end);
    if ((!cars && !people) || q.ring || inner(a >> 1)) continue;
    const float room = q.len() - q.cut[0] - q.cut[1], in = std::min(STOP, room * .5f), s = end ? q.len() - q.cut[1] - in : q.cut[0] + in;
    vec2 d;
    const vec2 c = q.at(s, &d), h = end ? d : d * -1.f, rt{-h.y, h.x};
    const Paris::Span *b = P.spanOf[a >> 1] >= 0 ? &P.span[P.spanOf[a >> 1]] : nullptr;
    const bool deck = b && s > b->s0 && s < b->s1;
    const int ph = arm(nd, a);
    for (float g : {1.f, -1.f}) {
      const bool here = cars && (g > 0 || (!(q.nf && q.nb) && q.hw >= 4.2f));  // broad one-way streets have a second one on the left
      if (!here && !people) continue;
      const vec2 p = c + rt * (g * (q.hw + .45f)), f = here ? h * -1.f : rt * -g;
      if (!deck && P.zone(p.x, p.y) < 0) continue;
      out.push_back({{p.x, deck ? b->y(s) + CURB : P.land(p.x, p.y) + CURB, p.y}, atan2f(f.y, f.x), ph, !here ? 2 : people ? (int)g : 0});
    }
  }
}
// The phase of an arm (street * 2 + which end) of a junction.
inline int RoadMap::arm(int nd, int a) const {
  const Paris &P = paris();
  auto dir = [&](int k) {
    const Paris::Street &q = P.street[k >> 1];
    const float s = std::min(q.len(), q.cut[k & 1] + 6);
    const vec2 e = q.at(k & 1 ? q.len() - s : s) - P.node[nd].p;
    return norm(e);
  };
  int best = -1;
  float w = -1;
  for (int k : P.node[nd].arm)
    if (const float v = P.street[k >> 1].hw + (7 - P.street[k >> 1].cls) * .3f + P.street[k >> 1].len() * 1e-5f; v > w) w = v, best = k;
  return fabsf(dot(dir(best), dir(a))) > .7f ? 0 : 1;
}
inline void RoadMap::build() {
  const Paris &P = paris();
  for (auto &g : grid)
    for (int &v : g) v = -1;
  for (auto &n : P.node) {
    float r = 4;
    for (int a : n.arm) r = std::max(r, P.street[a >> 1].cut[a & 1]);
    addNode({n.p.x, P.land(n.p.x, n.p.y), n.p.y}, r, r, n.signal);
    node.back().off = (n.p.x + n.p.y) / 13.f;
  }
  static const float SPD[8] = {13, 17, 13.5f, 13, 11.5f, 10, 9.5f, 6};
  for (int i = 0; i < (int)P.street.size(); i++) {
    const Paris::Street &q = P.street[i];
    const Plan pl = plan(q);
    Road r;
    r.name = P.name[q.name].c_str();
    r.kind = P.spanOf[i] >= 0 ? RK_BRIDGE : q.cls <= 3 ? RK_AVENUE : RK_STREET;
    r.hw = q.hw;
    r.spd = q.ring || q.link ? 9 : P.spanOf[i] >= 0 && P.span[P.spanOf[i]].low ? 17 : SPD[q.cls];
    r.n0 = q.a, r.n1 = q.b;
    r.ring = q.ring;
    for (int k = 0; k < q.nf; k++) r.fwd.push_back(pl.left(q.nb + k) + pl.w * .5f);
    for (int k = 0; k < q.nb; k++) r.back.push_back(-(pl.left(q.nb - 1 - k) + pl.w * .5f));
    const float L = q.len();
    auto bent = [&](float s, vec2 *d) {  // the middle of the road with its corners rounded off
      const vec2 a = q.at(s - 4), b = q.at(s), c = q.at(s + 4);
      vec2 u;
      q.at(s, &u);
      const vec2 e = c - a;
      *d = len(e) > .5f ? norm(e) : u;
      const float k = std::min({s, L - s, 4.f}) / 4 * .25f;
      return b + (a + c - b * 2.f) * std::max(0.f, k);
    };
    const int n = std::max(1, (int)ceilf(L / 10));
    for (int k = 0; k <= n; k++) {
      const float s = L * k / n;
      vec2 d;
      const vec2 c = bent(s, &d);
      r.p.push_back({c.x, P.roadY(i, s, c), c.y});
    }
    road.push_back(r);
    const float room = L - q.cut[0] - q.cut[1];
    for (int s = 0; s < 2; s++) {
      const auto &of = s ? r.back : r.fwd;
      const int first = (int)lane.size(), na = s ? q.b : q.a, nb = s ? q.a : q.b, ea = s, eb = !s;
      const float m0 = zebra(i, ea) ? STOP : std::min(.8f, room * .2f), m1 = zebra(i, eb) || (P.node[nb].signal && room > 14) ? STOP : std::min(1.f, room * .2f);
      for (size_t k = 0; k < of.size(); k++) {
        Lane l;
        l.road = i, l.idx = (int)k, l.n0 = na, l.n1 = nb, l.spd = r.spd;
        l.phase = arm(nb, i * 2 + eb);
        const float a = q.cut[ea] + m0, b = L - q.cut[eb] - m1;
        const int m = std::max(1, (int)ceilf((b - a) / 8));
        for (int j = 0; j <= m; j++) {
          const float t = a + (b - a) * j / m, u = s ? L - t : t;
          vec2 d;
          vec2 c = bent(u, &d);
          if (s) d = d * -1.f;
          c = c + vec2{-d.y, d.x} * of[k];
          l.p.push_back({c.x, P.roadY(i, u, c), c.y});
        }
        seal(l);
        if (k) l.left = first + (int)k - 1, lane[first + k - 1].right = first + (int)k;
        node[na].out.push_back((int)lane.size());
        node[nb].in.push_back((int)lane.size());
        lane.push_back(l);
      }
    }
  }
  turns();
  // A lane is a chain of straight pieces and the land under it is not: more points wherever the two part, or cars would hover and dip on their way.
  for (Lane &l : lane) {
    if (l.link)
      for (size_t k = 1; k + 1 < l.p.size(); k++)
        if (float y; P.zone(l.p[k].x, l.p[k].z) >= Paris::ROAD && !P.deck({l.p[k].x, l.p[k].z}, y)) l.p[k].y = P.land(l.p[k].x, l.p[k].z);
    std::vector<vec3> o{l.p[0]};
    std::function<void(vec3, vec3, vec3, vec3, int)> on = [&](vec3 a, vec3 b, vec3 ta, vec3 tb, int deep) {  // ta, tb: which way the lane runs there
      const vec3 e = b - a;
      if (const float w = len(flat(e)); deep < 5 && w > 1.2f) {
        float off = 0;
        for (float t : {.25f, .5f, .75f}) {
          const vec3 m = a + e * t;
          if (float y; P.zone(m.x, m.z) < Paris::ROAD || P.deck({m.x, m.z}, y)) return o.push_back(b);  // on a bridge
          off = std::max(off, fabsf(P.land(m.x, m.z) - m.y));
        }
        if (off > .03f && fabsf(a.y - P.land(a.x, a.z)) < .1f && fabsf(b.y - P.land(b.x, b.z)) < .1f) {
          const vec3 m = a + e * .5f + (ta - tb) * (w / 8), c{m.x, P.land(m.x, m.z), m.z}, t = norm(e * (1.5f / w) - (ta + tb) * .25f);  // on the curve, not on the chord
          on(a, c, ta, t, deep + 1), on(c, b, t, tb, deep + 1);
          return;
        }
      }
      o.push_back(b);
    };
    auto way = [&](size_t k) { return norm(flat(l.p[std::min(k + 1, l.p.size() - 1)] - l.p[k]) * (k + 1 < l.p.size() ? 1.f : 0) + (k ? norm(flat(l.p[k] - l.p[k - 1])) * (k + 1 < l.p.size() ? len(flat(l.p[k + 1] - l.p[k])) : 1.f) : vec3{})); };
    for (size_t k = 1; k < l.p.size(); k++) on(l.p[k - 1], l.p[k], way(k - 1), way(k), 0);
    if (o.size() > l.p.size() || l.link) l.p.swap(o), seal(l);
  }
  bin.assign((size_t)BX * BZ, {});
  for (int id = 0; id < (int)lane.size(); id++) {
    int last = -1;
    const Lane &l = lane[id];
    for (float s = 0; s <= l.len + 6; s += 6) {
      const vec3 p = at(id, s);
      const int b = binOf(p.x, p.z);
      if (b >= 0 && b != last && std::find(bin[b].begin(), bin[b].end(), id) == bin[b].end()) bin[b].push_back(id);
      last = b;
    }
  }
}
// Who may go where at a junction, and in which lane.
inline void RoadMap::turns() {
  const Paris &P = paris();
  // The way across a junction is one curve. Where two streets meet at a narrow angle it would lead over the corner of the block between them:
  // there a car goes straight on as far as it takes, bends, and goes straight into the other street.
  auto over = [&](const std::vector<vec3> &p) {  // metres over a pavement, and a third of those where only one side of the car is
    float w = 0;
    for (size_t k = 1; k < p.size(); k++) {
      const vec3 e = p[k] - p[k - 1];
      const float L = len(e);
      if (L < 1e-3f) continue;
      const vec2 r = vec2{-e.z, e.x} * (.8f / L);
      const int n = std::max(1, (int)(L / .5f));
      for (int i = 0; i < n; i++) {
        const vec3 q = p[k - 1] + e * ((i + .5f) / n);
        float y;
        if (P.deck({q.x, q.z}, y)) continue;
        if (P.zone(q.x, q.z) >= 0) w += L / n; else if (P.zone(q.x + r.x, q.z + r.y) >= 0 || P.zone(q.x - r.x, q.z - r.y) >= 0) w += L / n * .33f;
      }
    }
    return w;
  };
  auto tight = [](const std::vector<vec3> &p) {  // how much of it is tighter than a car can steer
    float t = 0;
    for (size_t k = 1; k + 1 < p.size(); k++) {
      const vec3 u = flat(p[k] - p[k - 1]), v = flat(p[k + 1] - p[k]);
      t += std::max(0.f, fabsf(atan2f(u.x * v.z - u.z * v.x, dot(u, v))) - (len(u) + len(v)) * .5f / 4.6f);
    }
    return t;
  };
  auto sweep = [](const std::vector<vec3> &p) {  // how far round it goes
    float t = 0;
    for (size_t k = 1; k + 1 < p.size(); k++) {
      const vec3 u = flat(p[k] - p[k - 1]), v = flat(p[k + 1] - p[k]);
      t += atan2f(u.x * v.z - u.z * v.x, dot(u, v));
    }
    return fabsf(t);
  };
  auto tie = [&](int a, int b, int nd, int turn) {
    link(a, b, nd, turn);
    const float was = over(lane.back().p);
    if (was < .9f) return;
    const vec3 p0 = lane[a].p.back(), p1 = lane[b].p[0], d0 = norm(p0 - lane[a].p[lane[a].p.size() - 2]), d1 = norm(lane[b].p[1] - p1);
    const float first = lane.back().len;
    float best = 1e9f;
    std::vector<vec3> way, o;
    if (turn == 2) {  // back where he came from, in a smaller circle
      const vec3 n{-d0.z, 0, d0.x}, mid = (p0 + p1) * .5f;
      for (float R : {4.9f, 4.2f, 3.6f, 3.f})
        for (float F = 1; F < 24; F += 1) {
          const vec3 c = mid + d0 * F, A = c + n * R, B = c - n * R;
          auto curve = [&](vec3 u, vec3 v, vec3 du, vec3 dv) {
            const float h = len(v - u) * .4f;
            for (int i = 0; i <= 6; i++) {
              const float t = i / 6.f, w = 1 - t;
              o.push_back(u * (w * w * w) + (u + du * h) * (3 * w * w * t) + (v - dv * h) * (3 * w * t * t) + v * (t * t * t));
            }
          };
          o.clear();
          curve(p0, A, d0, d0);
          for (int i = 1; i < 10; i++) o.push_back(c + n * (cosf(PI * i / 10) * R) + d0 * (sinf(PI * i / 10) * R));
          curve(B, p1, d0 * -1.f, d1);
          if (const float cost = over(o) * 3 + tight(o) * 6 + F * .05f; cost < best) best = cost, way = o;
        }
      if (over(way) > was - .5f) return;
      lane.back().p = way;
      seal(lane.back());
      return;
    }
    for (float s0 = 0; s0 <= 30; s0 += 2)
      for (float s1 = 0; s1 <= 30; s1 += 2) {
        const vec3 A = p0 + d0 * s0, B = p1 - d1 * s1;
        const float L = len(B - A), h = L * (turn ? .52f : .33f);
        if (L < 1) continue;
        o.clear();
        if (s0 > 0) o.push_back(p0);
        for (int i = 0; i <= 9; i++) {
          const float t = i / 9.f, u = 1 - t;
          o.push_back(A * (u * u * u) + (A + d0 * h) * (3 * u * u * t) + (B - d1 * h) * (3 * u * t * t) + B * (t * t * t));
        }
        if (s1 > 0) o.push_back(p1);
        float run = 0;
        for (size_t k = 1; k < o.size(); k++) run += len(o[k] - o[k - 1]);
        if (run > first + 12) continue;  // not along another street
        float cost = run * .1f + tight(o) * 6;
        if (cost >= best) continue;
        cost += over(o) * 3;
        if (cost < best) best = cost, way = o;
      }
    if (way.empty() || over(way) > was - .5f) return;
    lane.back().p = way;
    seal(lane.back());
  };
  for (int nd = 0; nd < (int)node.size(); nd++) {
    struct Arm {
      int road;
      std::vector<int> l;  // from left to right
    };
    std::vector<Arm> in, out;
    auto sort = [&](const std::vector<int> &from, std::vector<Arm> &to) {
      for (int l : from) {
        auto it = std::find_if(to.begin(), to.end(), [&](const Arm &a) { return a.road == lane[l].road; });
        if (it == to.end()) to.push_back({lane[l].road, {}}), it = to.end() - 1;
        it->l.push_back(l);
      }
    };
    sort(node[nd].in, in), sort(node[nd].out, out);
    for (const Arm &a : in) {
      vec3 da;
      at(a.l[0], lane[a.l[0]].len, &da);
      struct Way {
        const Arm *to;
        float ang;
        int turn;
      };
      std::vector<Way> w;
      const Arm *back = nullptr;
      for (const Arm &b : out) {
        if (b.road == a.road && road[a.road].n0 != road[a.road].n1) {
          back = &b;
          continue;
        }
        if (std::find(P.ban.begin(), P.ban.end(), std::make_pair(a.road, b.road)) != P.ban.end()) continue;
        vec3 db;
        at(b.l[0], 0, &db);
        const vec3 e = lane[b.l[b.l.size() / 2]].p[0] - lane[a.l[a.l.size() / 2]].p.back();
        float ang = atan2f(da.x * db.z - da.z * db.x, dot(flat(da), flat(db)));
        if (fabsf(ang) > 2.6f && len(flat(e)) < 9) {  // straight back beside itself: only where nothing else is left
          if (!back) back = &b;
          continue;
        }
        w.push_back({&b, ang, ang > 0 ? 1 : -1});
      }
      // the arm that carries on: on a roundabout its next piece, else the one most nearly ahead
      int ahead = -1;
      for (size_t k = 0; k < w.size(); k++)
        if (fabsf(w[k].ang) < .95f || (road[a.road].ring && road[w[k].to->road].ring)) {
          auto worth = [&](const Way &q) { return fabsf(q.ang) - (road[q.to->road].ring == road[a.road].ring && road[a.road].ring ? 9 : 0) - (road[q.to->road].name == road[a.road].name ? .35f : 0); };
          if (ahead < 0 || worth(w[k]) < worth(w[ahead])) ahead = (int)k;
        }
      if (ahead >= 0) w[ahead].turn = 0;
      if (w.empty()) {
        if (back)
          for (int i = 0; i < (int)a.l.size(); i++) tie(a.l[i], back->l[std::min(i, (int)back->l.size() - 1)], nd, 2);
        continue;
      }
      std::sort(w.begin(), w.end(), [](const Way &p, const Way &q) { return p.ang < q.ang; });
      const int m = (int)a.l.size();
      int lefts = 0, rights = 0;
      for (auto &q : w) lefts += q.turn < 0, rights += q.turn > 0;
      for (auto &q : w) {
        const int n = (int)q.to->l.size();
        if (!q.turn) {
          for (int i = 0; i < m; i++) {  // into the lane that lies ahead
            int best = 0;
            float bd = 1e9f;
            const vec3 rt{-da.z, 0, da.x};
            for (int j = 0; j < n; j++) {
              vec3 db;
              at(q.to->l[j], 0, &db);
              const float side = fabsf((i + .5f) / m - (j + .5f) / n) * 2 + fabsf(dot(lane[q.to->l[j]].p[0] - lane[a.l[i]].p.back(), rt)) * .1f;
              if (side < bd) bd = side, best = j;
            }
            tie(a.l[i], q.to->l[best], nd, 0);
          }
        } else {
          // without a way ahead the lanes share the two sides out; with one, only the outer ones turn
          int k = 1;
          if (ahead < 0) k = lefts && rights ? std::max(1, m / 2) : m;
          else if (m >= 4 && n >= 2) k = 2;
          k = std::min(k, std::max(1, n));
          if (ahead < 0 && !(lefts && rights)) k = m;
          for (int i = 0; i < std::min(k, m); i++) {
            const int from = q.turn > 0 ? m - 1 - i : i, to = q.turn > 0 ? std::max(0, n - 1 - i) : std::min(n - 1, i);
            tie(a.l[from], q.to->l[to], nd, q.turn);
          }
        }
      }
      for (int l : a.l)  // nobody is left standing
        if (lane[l].next.empty()) {
          const Way *b = &w[0];
          for (auto &q : w)
            if (fabsf(q.ang) < fabsf(b->ang)) b = &q;
          const int i = (int)(std::find(a.l.begin(), a.l.end(), l) - a.l.begin());
          tie(l, b->to->l[std::min((int)b->to->l.size() - 1, i)], nd, b->turn);
        }
    }
  }
  // What still leads over a pavement, or round in a loop, is a hairpin round the tip of a block. Nobody drives that, unless it is the only way in or out.
  std::vector<int> into(lane.size()), from(lane.size(), -1), now(lane.size());
  for (int i = 0; i < (int)lane.size(); i++)
    for (int t : lane[i].next) into[t]++, from[t] = i;
  std::vector<char> gone(lane.size());
  for (int i = 0; i < (int)lane.size(); i++) {
    const Lane &l = lane[i];
    if (!l.link || l.turn == 2 || from[i] < 0) continue;
    int left = 0;
    for (int t : lane[from[i]].next) left += !gone[t];
    if (left < 2 || into[l.next[0]] < 2 || (over(l.p) < 2.5f && sweep(l.p) < 3.5f)) continue;
    gone[i] = 1, into[l.next[0]]--;
  }
  int n = 0;
  for (int i = 0; i < (int)lane.size(); i++) now[i] = gone[i] ? -1 : n++;
  for (int i = 0; i < (int)lane.size(); i++)
    if (!gone[i]) {
      auto &v = lane[i].next;
      for (int &t : v) t = now[t];
      v.erase(std::remove(v.begin(), v.end(), -1), v.end());
      if (now[i] != i) lane[now[i]] = std::move(lane[i]);
    }
  lane.resize(n);
}
