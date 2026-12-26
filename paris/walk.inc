// ============================================================================
//  PARIS: WHERE PEOPLE WALK
//     A line along every pavement between kerb and houses, the crossings at the
//     junctions, the decks of the bridges, the paths of the parks and the
//     streets without cars.
// ============================================================================
inline void WalkNet::build() {
  const Paris &P = paris();
  City::Hash wall;  // the building lines
  for (int k = 0; k < (int)P.front.size(); k++)
    for (size_t i = 0, n = P.front[k].p.size(); i < n; i++) wall.add(P.front[k].p[i], P.front[k].p[(i + 1) % n]);
  for (auto *v : {&city().fence, &city().gwall})  // and the railings and walls
    for (auto &t : *v)
      for (auto &e : t) wall.add(e.a, e.b);
  auto blocked = [&](vec2 a, vec2 b) {  // does a building line lie between them?
    bool hit = false;
    const vec2 m = (a + b) * .5f;
    for (float L = len(b - a), t = 0; !hit && t <= L; t += 2.5f) hit = siteAt(a + (b - a) * (t / std::max(L, .01f)), true) >= 0;  // or a landmark?
    if (hit) return true;
    wall.near(m, len(b - a) * .5f + 1, [&](const City::Hash::L &l) {
      auto turn = [](vec2 p, vec2 q, vec2 r) { return (q.x - p.x) * (r.y - p.y) - (q.y - p.y) * (r.x - p.x); };
      if ((turn(a, b, l.a) > 0) != (turn(a, b, l.b) > 0) && (turn(l.a, l.b, a) > 0) != (turn(l.a, l.b, b) > 0)) hit = true;
    });
    return hit;
  };
  auto depth = [&](vec2 p, vec2 in) {  // how far it is from the kerb to the houses
    float d = 6;
    const vec2 q = p + in * 6.f;
    wall.near((p + q) * .5f, 4, [&](const City::Hash::L &l) {
      const vec2 e = l.b - l.a, w = l.a - p;
      const float D = in.x * e.y - in.y * e.x;
      if (fabsf(D) < 1e-5f) return;
      const float t = (w.x * e.y - w.y * e.x) / D, u = (w.x * in.y - w.y * in.x) / D;
      if (t > .1f && t < d && u >= -.01f && u <= 1.01f) d = t;
    });
    return d;
  };
  auto on = [&](vec2 p, float lift = CURB) { return vec3{p.x, P.land(p.x, p.y) + lift, p.y}; };
  std::vector<std::vector<int>> ring(P.pad.size());  // the links of each pavement, one of each pair
  for (int k = 0; k < (int)P.pad.size(); k++) {
    const auto &o = P.pad[k].p;
    if (o.size() < 3 || fabsf(Paris::size(o)) < 60) continue;
    struct Stop {
      vec2 p;
      float in, d;
    };
    std::vector<Stop> st;
    const size_t n = o.size();
    for (size_t i = 0; i < n; i++) {  // along the kerb, a point every few metres
      const vec2 a = o[i], b = o[(i + 1) % n], e = b - a;
      const float L = len(e);
      if (L < .3f) continue;
      const vec2 u = e * (1 / L), in{-u.y, u.x};
      const int m = std::max(1, (int)(L / 9));
      for (int j = 0; j < m; j++) {
        const vec2 p = a + e * ((j + .5f) / m);
        const float d = depth(p, in), w = clampf(d * .52f, .7f, 2.6f);
        st.push_back({p + in * w, w, d});
      }
    }
    auto good = [&](vec2 p) { return P.zone(p.x, p.y) == k; };
    // Leaves out what does not bend, and every point that fell off the pavement.
    std::vector<Stop> q;
    for (auto &s : st)
      if (good(s.p) && (q.empty() || len(q.back().p - s.p) > 1.6f)) q.push_back(s);
    std::vector<Stop> r;
    for (size_t i = 0; i < q.size(); i++) {
      if (!r.empty() && i + 1 < q.size()) {
        const vec2 a = r.back().p, c = q[i + 1].p, e = c - a;
        const float L = len(e);
        float off = 0;
        for (size_t j = i; j > 0 && len(q[j].p - a) > .01f && j + 12 > i; j--) off = std::max(off, fabsf((q[j].p.x - a.x) * e.y - (q[j].p.y - a.y) * e.x) / std::max(.1f, L));
        if (L < 42 && L > .5f && off < .22f && dot(q[i].p - a, e) > 0) continue;
      }
      r.push_back(q[i]);
    }
    if (r.size() < 3) continue;
    std::vector<int> id;
    for (auto &s : r) id.push_back(add(on(s.p)));
    for (size_t i = 0; i < r.size(); i++) {
      const Stop &a = r[i], &b = r[(i + 1) % r.size()];
      const float L = len(b.p - a.p);
      if (L < .4f || L > 60) continue;
      bool ok = !blocked(a.p, b.p);
      for (float s = 1; s < L && ok; s += 1.5f) ok = good(a.p + (b.p - a.p) * (s / L));
      if (!ok) continue;
      const float in = std::min(a.in, b.in), w = std::min(a.d, b.d);
      if (const int l = join(id[i], id[(i + 1) % r.size()], SIDE, -std::max(0.f, in - .7f), std::max(.06f, std::min(w - in - .5f, 2.2f))); l >= 0) ring[k].push_back(l);
    }
  }
  auto meet = [&](vec2 p, float most) {  // a node on the nearest pavement line of the block at p
    const int k = P.zone(p.x, p.y);
    if (k < 0 || k >= (int)ring.size()) return -1;
    int b = -1;
    float bd = most;
    for (int i : ring[k]) {
      const Link &l = link[i];
      const vec2 a{l.p.x, l.p.z}, u{l.d.x, l.d.z};
      const float s = clampf(dot(p - a, u), 0, l.len), d = len(p - a - u * s);
      if (d < bd) bd = d, b = i;
    }
    if (b < 0) return -1;
    const size_t was = link.size();
    const int m = split(b, on(p));
    if (link.size() > was) ring[k].push_back((int)was);
    return m;
  };
  // crossings
  for (int i = 0; i < (int)P.street.size(); i++)
    for (int e = 0; e < 2; e++) {
      if (!RoadMap::zebra(i, e)) continue;
      const Paris::Street &q = P.street[i];
      const float s = q.cut[e] + (RoadMap::ZEB0 + RoadMap::ZEB1) * .5f;
      vec2 d;
      const vec2 c = q.at(e ? q.len() - s : s, &d), n{-d.y, d.x};
      const int a = meet(c + n * (q.hw + .7f), 6), b = meet(c - n * (q.hw + .7f), 6), nd = e ? q.b : q.a;
      if (a < 0 || b < 0 || a == b) continue;
      const int l = join(a, b, CROSS, -1.1f, 1.1f);
      if (l < 0) continue;
      for (int j : {l, l + 1}) link[j].nd = P.node[nd].signal ? nd : -1, link[j].ph = gMap.arm(nd, i * 2 + e);
    }
  // bridges
  for (auto &b : P.span) {
    const Paris::Street &q = P.street[b.street];
    if (q.sw < .9f) continue;
    for (float g : {1.f, -1.f}) {
      int last = -1;
      const int m = std::max(1, (int)ceilf((b.s1 - b.s0) / 22));
      const float w = std::max(0.f, q.sw * .5f - .45f);
      for (int j = 0; j <= m; j++) {
        const float s = lerp(b.s0 + .6f, b.s1 - .6f, (float)j / m);
        vec2 d;
        const vec2 c = q.at(s, &d), p = c + vec2{-d.y, d.x} * (g * (q.hw + q.sw * .5f));
        const int n = add({p.x, b.y(s) + CURB, p.y});
        if (last >= 0) join(last, n, DECK, -w, w);
        if (!j || j == m) {
          const float t = j ? b.s1 + 2 : b.s0 - 2;
          const vec2 h = q.at(t), z = (t < 0 || t > q.len() ? c + d * (j ? 2.6f : -2.6f) : h) + vec2{-d.y, d.x} * (g * (q.hw + q.sw * .5f));
          if (const int a = meet(z, 9); a >= 0) join(n, a, DECK, 0, 0);
        }
        last = n;
      }
    }
  }
  // The great gardens, of which the plan shows no paths: their main walks, in the frame of the landmark. Each was walked from end to end.
  struct Alley {
    int site;
    std::vector<vec2> p;
  };
  static const Alley ALLEY[] = {
      {Site::TUILERIES, {{0, 352}, {0, 300}, {0, 256}, {-46, 240}, {-46, 182}, {0, 162}, {0, 60}, {0, -125}, {0, -165}, {-27, -184}, {-28, -236}, {0, -256}, {0, -335}}},
      {Site::TUILERIES, {{9, 300}, {46, 240}, {46, 182}, {9, 162}, {9, -160}, {34, -184}, {34, -238}, {9, -256}}},
      {Site::TUILERIES, {{-15, 150}, {-15, -125}}},
      {Site::TUILERIES, {{-108, -125}, {-15, -125}, {0, -125}, {108, -125}}},
      {Site::TUILERIES, {{-108, -125}, {-108, 60}, {0, 60}, {75, 60}}},
      {Site::TUILERIES, {{75, 60}, {100, 60}, {100, -125}}},
      {Site::LUXEMBOURG, {{31, 72}, {31, 166}, {31, 290}, {0, 303}, {-17, 330}, {-17, 440}}},
      {Site::LUXEMBOURG, {{-31, 72}, {-31, 166}, {-31, 290}, {0, 303}, {17, 330}, {17, 440}}},
      {Site::LUXEMBOURG, {{-31, 72}, {0, 70}, {31, 72}, {84, 74}, {88, 40}, {84, -40}, {84, -72}}},
      {Site::LUXEMBOURG, {{31, 166}, {93, 166}, {130, 170}, {150, 160}, {205, 105}, {222, 98}}},
      {Site::LUXEMBOURG, {{31, 290}, {110, 230}, {130, 170}}},
      {Site::LUXEMBOURG, {{88, 40}, {84, 62}, {160, 66}}},
      {Site::LUXEMBOURG, {{-31, 290}, {-110, 300}, {-190, 300}, {-250, 300}, {-330, 300}}},
      {Site::LUXEMBOURG, {{-31, 166}, {-93, 166}, {-190, 166}}},
      {Site::LUXEMBOURG, {{-260, 90}, {-190, 60}, {-190, 166}, {-190, 300}, {-190, 420}}},
      {Site::LOUVRE, {{-2.5f, 200}, {-3, 232}, {-10, 300}, {-18, 372}}},
      {Site::LOUVRE, {{3.6f, 215}, {3.6f, 232}, {-3, 290}, {-12, 372}}},
  };
  std::vector<Paris::Walk> walks = P.walk;
  for (auto &q : ALLEY) {
    Paris::Walk w{};
    w.park = true;
    for (vec2 l : q.p) w.p.push_back(sites()[q.site].world(l));
    walks.push_back(w);
  }
  // paths and streets without cars; where two begin at one point they share it
  std::map<std::pair<int, int>, int> spot;
  std::vector<std::pair<int, vec2>> ends;
  for (auto &w : walks) {
    int last = -1;
    vec2 was{};
    for (size_t i = 0; i < w.p.size(); i++) {
      std::vector<vec2> pts;
      if (i) {
        const float L = len(w.p[i] - w.p[i - 1]);
        const vec2 h = (w.p[i] + w.p[i - 1]) * .5f;
        const bool hump = fabsf(P.land(h.x, h.y) - (P.land(w.p[i].x, w.p[i].y) + P.land(w.p[i - 1].x, w.p[i - 1].y)) * .5f) > .2f;
        for (int j = 1, m = (int)(L / (hump ? 8 : 30)); j <= m; j++) pts.push_back(w.p[i - 1] + (w.p[i] - w.p[i - 1]) * ((float)j / (m + 1)));
      }
      pts.push_back(w.p[i]);
      for (vec2 p : pts) {
        const int z = P.zone(p.x, p.y);
        if (z < 0 || z >= (int)ring.size()) {
          if (last >= 0 && z == Paris::ROAD) ends.push_back({last, was});
          last = -1;
          continue;
        }
        if (siteAt(p, true) >= 0) {  // a landmark stands on it
          if (last >= 0) ends.push_back({last, was});
          last = -1;
          continue;
        }
        int &n = spot.try_emplace({(int)lrintf(p.x * 5), (int)lrintf(p.y * 5)}, -1).first->second;
        const bool fresh = n < 0;
        if (fresh) n = add(on(p, w.park ? CURB + .02f : CURB));
        if (last >= 0 && !blocked(was, p) && P.zone((p.x + was.x) * .5f, (p.y + was.y) * .5f) == z) w.steps ? join(last, n, PATH, .45f, 1.2f) : join(last, n, PATH, -.8f, .8f);  // a handrail stands in the middle of the stairs
        else if (last < 0) ends.push_back({n, p});
        last = n, was = p;
      }
    }
    if (last >= 0) ends.push_back({last, was});
  }
  for (auto &e : ends)
    if (node[e.first].out.size() < 2)
      if (const int a = meet(e.second, 14); a >= 0 && a != e.first && !blocked(e.second, {node[a].p.x, node[a].p.z})) join(e.first, a, PATH, -.6f, .6f);
  cell.assign((size_t)CX * CZ, {});
  for (int i = 0; i < (int)link.size(); i++)
    if (link[i].rev > i) {
      int last = -1;
      const Link &l = link[i];
      for (float s = 0;; s += 10) {
        const int c = cellOf(l.p + l.d * std::min(s, l.len));
        if (c != last) cell[c].push_back(i);
        last = c;
        if (s >= l.len) break;
      }
    }
}
