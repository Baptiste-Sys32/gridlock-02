// ============================================================================
//  PARIS: THE MAP SCREEN
//     Drawn from the same plan as the city: land, water, parks, blocks, streets.
//     Every layer is cut into squares, so that only what is in sight is drawn.
// ============================================================================
inline void Chart::build() {
  const Paris &P = paris();
  auto C = [](unsigned h, float a = 1) { return Ink::C(h, a); };
  const float FAR = 9000, SQ = 512;
  const int NX = 20, NZ = 18;
  static const unsigned LAND = 0x2c3a2c, BEYOND = 0x232b25;  // woods and meadows round the city; past the wall
  rect(-FAR, -FAR, FAR, FAR, C(BEYOND));
  rect(Paris::X0, Paris::Z0, Paris::X1, Paris::Z1, C(WALK));
  cut({0, 0}, 1e9f);
  std::vector<std::array<int, 3>> t;
  auto flatOf = [&](const std::vector<vec2> &p, vec4 c, bool edge = true) {
    t.clear();
    City::cut(p, t);
    for (auto &q : t)
      for (int k : q) put(p[k], {0, 0}, 0, 0, 0, c);
    if (edge) {
      std::vector<vec2> o = p;
      o.push_back(p[0]);
      band(o, 0, .4f, c);
    }
  };
  auto squares = [&](const std::vector<Paris::Area> &from, const std::function<vec4(const Paris::Area &)> &col, const std::function<bool(const Paris::Area &)> &pick = nullptr) {
    std::vector<std::vector<int>> of(NX * NZ);
    for (int i = 0; i < (int)from.size(); i++) {
      if (pick && !pick(from[i])) continue;
      const vec2 m = (from[i].lo + from[i].hi) * .5f;
      of[clampi((int)((m.y - Paris::Z0) / SQ), 0, NZ - 1) * NX + clampi((int)((m.x - Paris::X0) / SQ), 0, NX - 1)].push_back(i);
    }
    for (auto &v : of) {
      vec2 lo{1e9f, 1e9f}, hi{-1e9f, -1e9f};
      for (int i : v) {
        const auto &a = from[i];
        flatOf(a.p, col(a));
        lo = {std::min(lo.x, a.lo.x), std::min(lo.y, a.lo.y)}, hi = {std::max(hi.x, a.hi.x), std::max(hi.y, a.hi.y)};
      }
      if (!v.empty()) cut((lo + hi) * .5f, len(hi - lo) * .5f + 5);
    }
  };
  for (size_t i = 0; i < P.pad.size(); i++)
    if (city().outer[i]) {
      flatOf(P.pad[i].p, C(LAND), false);
      cut({0, 0}, 1e9f);
    }
  // water with its quays; an outline inside another one is an island
  auto nested = [&](const std::vector<Paris::Area> &from, unsigned in, unsigned out) {
    for (int pass = 0; pass < 2; pass++)
      for (auto &a : from) {
        int deep = 0;
        for (auto &b : from) deep += &a != &b && Paris::inside(b.p, a.p[0]);
        if ((deep & 1) != pass) continue;
        flatOf(a.p, C(pass ? out : in));
        cut((a.lo + a.hi) * .5f, len(a.hi - a.lo) * .5f + 5);
      }
  };
  nested(P.trench, 0x6b6558, WALK);
  nested(P.river, WATER, 0x6b6558);
  for (auto &a : P.trench) {  // the islands lie on top of the water again
    bool isle = false;
    for (auto &b : P.trench) isle |= &a != &b && Paris::inside(b.p, a.p[0]);
    if (!isle) continue;
    flatOf(a.p, C(WALK));
    cut((a.lo + a.hi) * .5f, len(a.hi - a.lo) * .5f + 5);
  }
  squares(P.front, [&](const Paris::Area &) { return C(0x2d2b33); });
  auto ink = [&](const Paris::Area &a) {
    switch (a.kind) {
      case Paris::PARK: return C(city().lush[&a - &P.cover[0]] ? GREEN : 0x5c5f48);  // grass, or gravel with lawns in it
      case Paris::GRAVES: return C(0x44603f);
      case Paris::LAWN: return C(0x4c7a40);
      case Paris::WOOD: return C(0x345a2e);
      case Paris::SQUARE: return C(0x6d6455);
      default: return C(0x35333a);
    }
  };
  // the parks first and what lies in them after all of them: a park may belong to another square than its lawns
  squares(P.cover, ink, [](const Paris::Area &a) { return a.kind == Paris::PARK || a.kind == Paris::GRAVES; });
  squares(P.cover, ink, [](const Paris::Area &a) { return a.kind == Paris::TRACKS; });
  squares(P.cover, ink, [](const Paris::Area &a) { return a.kind == Paris::SQUARE; });
  squares(P.cover, ink, [](const Paris::Area &a) { return a.kind == Paris::LAWN || a.kind == Paris::WOOD; });
  for (int t = 0; t < City::TX * City::TZ; t++) {  // the lanes of the cemeteries
    const auto &v = city().aisle[t];
    if (v.empty()) continue;
    for (auto &e : v) band({e.a, e.b}, e.w, 0, C(0x5b6250));
    cut({Paris::X0 + (t % City::TX + .5f) * City::TILE, Paris::Z0 + (t / City::TX + .5f) * City::TILE}, City::TILE);
  }
  squares(P.lake, [&](const Paris::Area &) { return C(WATER); });
  for (int i = 0; i < Site::SITES; i++) {  // the landmarks: whatever of them stands on the ground and is higher than a man
    const Site &q = sites()[i];
    float far_ = 0;
    for (int j = 0; j < (int)q.part.size(); j++) {
      Kit k;
      landmark(k, i, j, true);
      for (auto &e : k.sol) {
        const float g = P.land(e.cx, e.cz) + CURB, hz = e.t == SOL_CYL ? e.hx : e.hz;
        if (e.thin || e.y0 > g + 3 || std::max(e.ya, e.yb) < g + 3.2f || std::min(e.hx, hz) < .45f) continue;
        std::vector<vec2> p;
        if (e.t == SOL_POLY)
          for (int n = 0; n < e.np; n++) p.push_back(e.pt[n] + vec2{e.cx, e.cz});
        else if (e.t == SOL_CYL)
          for (int n = 0; n < 12; n++) p.push_back(vec2{e.cx, e.cz} + vec2{cosf(n * TAU / 12), sinf(n * TAU / 12)} * hz);
        else
          for (vec2 u : {vec2{-e.hx, -hz}, vec2{e.hx, -hz}, vec2{e.hx, hz}, vec2{-e.hx, hz}}) p.push_back({e.cx + u.x * e.cs - u.y * e.sn, e.cz + u.x * e.sn + u.y * e.cs});
        flatOf(p, C(0xa08a62));
        for (vec2 v : p) far_ = std::max(far_, len(v - q.at));
      }
    }
    if (far_ > 0) cut(q.at, far_ + 5);
  }
  {  // streets for walkers: a thin light line between the houses
    std::vector<std::vector<int>> of(NX * NZ);
    for (int i = 0; i < (int)P.walk.size(); i++)
      if (const auto &w = P.walk[i]; !w.park && w.p.size() > 1)
        of[clampi((int)((w.p[0].y - Paris::Z0) / SQ), 0, NZ - 1) * NX + clampi((int)((w.p[0].x - Paris::X0) / SQ), 0, NX - 1)].push_back(i);
    for (auto &v : of) {
      vec2 lo{1e9f, 1e9f}, hi{-1e9f, -1e9f};
      for (int i : v) {
        std::vector<vec2> p;
        for (vec2 a : P.walk[i].p)
          if (p.empty() || len(a - p.back()) > .5f) p.push_back(a), lo = {std::min(lo.x, a.x), std::min(lo.y, a.y)}, hi = {std::max(hi.x, a.x), std::max(hi.y, a.y)};
        if (p.size() > 1) band(p, 1.6f, .3f, C(P.walk[i].steps ? 0x8d6f56 : 0x7d7466));
      }
      if (!v.empty()) cut((lo + hi) * .5f, len(hi - lo) * .5f + 5);
    }
  }
  {  // the wall round the map
    const float w = 24;
    std::vector<vec2> o{{Paris::X0 + w, Paris::Z0 + w}, {Paris::X1 - w, Paris::Z0 + w}, {Paris::X1 - w, Paris::Z1 - w}, {Paris::X0 + w, Paris::Z1 - w}, {Paris::X0 + w, Paris::Z0 + w}};
    rect(Paris::X0, Paris::Z0, Paris::X1, Paris::Z0 + w, C(BEYOND)), rect(Paris::X0, Paris::Z1 - w, Paris::X1, Paris::Z1, C(BEYOND));
    rect(Paris::X0, Paris::Z0, Paris::X0 + w, Paris::Z1, C(BEYOND)), rect(Paris::X1 - w, Paris::Z0, Paris::X1, Paris::Z1, C(BEYOND));
    band(o, 3, 1.6f, C(0x9a917c));
    cut({0, 0}, 1e9f);
  }
  // streets, the narrow ones first; the bridges over all
  for (int pass = 0; pass < 3; pass++) {
    std::vector<std::vector<int>> of(NX * NZ);
    for (int i = 0; i < (int)P.street.size(); i++) {
      const Paris::Street &q = P.street[i];
      if ((P.spanOf[i] >= 0 && !P.span[P.spanOf[i]].low ? 2 : q.cls <= 3 ? 1 : 0) != pass) continue;
      const vec2 m = q.at(q.len() * .5f);
      of[clampi((int)((m.y - Paris::Z0) / SQ), 0, NZ - 1) * NX + clampi((int)((m.x - Paris::X0) / SQ), 0, NX - 1)].push_back(i);
    }
    for (auto &v : of) {
      vec2 lo{1e9f, 1e9f}, hi{-1e9f, -1e9f};
      for (int e = pass == 2 ? 0 : 1; e < 2; e++)
        for (int i : v) {
          const Paris::Street &q = P.street[i];
          std::vector<vec2> p;
          for (vec2 a : q.p)
            if (p.empty() || len(a - p.back()) > .5f) p.push_back(a);
          if (p.size() < 2) continue;
          const vec4 c = e == 0 ? C(0x201e25) : pass == 2 ? C(0xc8bba2) : q.cls == 2 ? C(0xc2ab84) : q.cls == 3 ? C(0xada08c) : C(q.cls == 7 ? 0x837d76 : ROAD);
          band(p, q.hw + (e ? 0 : 2.5f), e ? (q.cls <= 2 ? 1.2f : q.cls == 3 ? .9f : q.cls <= 5 ? .6f : .42f) : 2.2f, c);
          for (vec2 a : p) lo = {std::min(lo.x, a.x), std::min(lo.y, a.y)}, hi = {std::max(hi.x, a.x), std::max(hi.y, a.y)};
          if (e && pass < 2)
            for (int s = 0; s < 2; s++) {  // round off the junction
              const vec2 m = s ? q.p.back() : q.p[0];
              for (int k = 0; k < 8; k++)
                for (int j : {0, k + 1, k + 2}) put(j ? m + vec2{cosf(j * TAU / 8), sinf(j * TAU / 8)} * q.hw : m, {0, 0}, 0, 0, 0, c);
            }
        }
      if (!v.empty()) cut((lo + hi) * .5f, len(hi - lo) * .5f + 20);
    }
  }
}
inline void Chart::names() {
  static const char *const BIG[] = {"ETOILE", "MONTMARTRE", "LOUVRE", "BASTILLE", "NATION", "CONCORDE", "REPUBLIQUE", "MONTPARNASSE", "PLACE D'ITALIE", "BUTTES-CHAUMONT", "INVALIDES", "LUXEMBOURG", "PERE LACHAISE", "TROCADERO", "ILE DE LA CITE", "CHAMP DE MARS"};
  marks.clear();
  for (int tier = 0; tier < 2; tier++)
    for (auto &q : quarters()) {
      bool big = false;
      for (const char *b : BIG) big |= !strcmp(b, q.name);
      if (big == !tier) marks.push_back({q.name, q.p, tier});
    }
  static std::vector<std::string> own;  // the landmarks, unless the quarter is called the same
  own.reserve(Site::SITES);
  for (auto &q : sites()) {
    if (!q.name || q.part.empty()) continue;
    std::string s = q.name;
    for (char &c : s) c = (char)toupper(c);
    bool same = false;
    for (auto &o : quarters()) {
      std::string a = s, b = o.name;  // PERE-LACHAISE is PERE LACHAISE
      for (auto *t : {&a, &b}) std::replace(t->begin(), t->end(), '-', ' ');
      same |= a == b && len(o.p - q.at) < 500;
    }
    if (!same && own.size() < own.capacity()) own.push_back(s), marks.push_back({own.back().c_str(), q.at, 2});
  }
  // Where the names of the streets go: the middle of every long straight part, not twice within 450 m.
  const Paris &P = paris();
  std::map<int, std::vector<int>> by;
  for (int i = 0; i < (int)P.street.size(); i++)
    if (!P.street[i].link && P.name[P.street[i].name].size() > 1) by[P.street[i].name].push_back(i);
  along.clear();
  for (auto &g : by) {
    std::vector<Along> got;
    for (int i : g.second) {
      const auto &s = P.street[i];
      vec2 d;
      const vec2 m = s.at(s.len() / 2, &d);
      std::vector<vec2> run;  // the parts of this street that lie on one line with it
      for (int j : g.second)
        for (size_t k = 1; k < P.street[j].p.size(); k++) {
          const vec2 a = P.street[j].p[k - 1] - m, b = P.street[j].p[k] - m;
          if (fabsf(a.x * d.y - a.y * d.x) > 8 || fabsf(b.x * d.y - b.y * d.x) > 8) continue;
          const float u = dot(a, d), v = dot(b, d);
          run.push_back({std::min(u, v), std::max(u, v)});
        }
      std::sort(run.begin(), run.end(), [](vec2 a, vec2 b) { return a.x < b.x; });
      float lo = 0, hi = 0;
      bool on = false;
      for (vec2 r : run) {
        if (on && r.x < hi + 30) {
          hi = std::max(hi, r.y);
          continue;
        }
        if (on && lo <= 0 && hi >= 0) break;
        lo = r.x, hi = r.y, on = true;
      }
      if (lo > 0 || hi < 0 || hi - lo < 25) continue;
      float a = atan2f(d.y, d.x);
      if (a > PI / 2) a -= PI;
      if (a <= -PI / 2) a += PI;
      for (int n = std::max(1, (int)((hi - lo) / 500)), k = 0; k < n; k++) got.push_back({m + d * lerp(lo, hi, (k + .5f) / n), a, s.hw, (hi - lo) / n, 0, s.name, s.cls});
    }
    std::sort(got.begin(), got.end(), [](const Along &a, const Along &b) { return a.room > b.room; });
    const size_t from = along.size();
    for (auto &q : got) {
      bool ok = true;
      for (size_t k = from; k < along.size() && ok; k++) ok = len(along[k].p - q.p) > 450;
      if (ok) along.push_back(q);
    }
  }
  std::stable_sort(along.begin(), along.end(), [](const Along &a, const Along &b) { return a.cls != b.cls ? a.cls < b.cls : a.room > b.room; });
}
inline void Chart::streets(const Eye &eye) {
  const float k = eye.k, W = ink.W, H = ink.H;
  static const struct { float x, z, rot; } SEINE[] = {{-3240, -760, -.75f}, {-1250, -1290, .06f}, {60, -720, .42f}, {2560, 1170, .62f}};
  for (auto &q : SEINE) {
    const vec2 at = eye.to({q.x, q.z});
    if (at.x < -90 || at.y < -90 || at.x > W + 90 || at.y > H + 90) continue;
    Ink::Turn t(ink, at.x, at.y, q.rot);
    Ink::Fx f;
    f.track = .3f;
    ink.text(FN_DIN, clampf(26 * sqrtf(k / .5f), 14, 34), at.x, at.y, Ink::C(0x7fb4c9, .9f), "LA SEINE", 0, f);
  }
  const float fs = clampf(10.5f * sqrtf(k / .45f), 9.6f, 15);
  int left = 170;
  std::vector<std::pair<int, vec2>> put;
  for (auto &q : along) {
    if (!left) break;
    if (q.room * k < fs * 3) continue;
    const vec2 at = eye.to(q.p);
    if (at.x < 0 || at.y < 0 || at.x > W || at.y > H) continue;
    const std::string &s = paris().name[q.name];
    if (q.w <= 0) q.w = ink.width(FN_DIN, 100, s, .02f) / 100;
    const float w = q.w * fs, h = fs * .95f;
    if (w > q.room * k * .96f) continue;
    bool twice = false;  // the same name close by, which happens when the whole city is in view
    for (auto &o : put) twice |= o.first == q.name && len(o.second - at) < w + 200;
    if (twice) continue;
    const vec2 d{cosf(q.rot), sinf(q.rot)};
    const int n = std::max(1, (int)ceilf(w / (h * 1.6f)));
    bool ok = true;
    for (int i = 0; i < n && ok; i++) {
      const vec2 c = at + d * (((i + .5f) / n - .5f) * w);
      ok = room(c.x - h * .75f, c.y - h * .75f, h * 1.5f, h * 1.5f, false);
    }
    if (!ok) continue;
    for (int i = 0; i < n; i++) {
      const vec2 c = at + d * (((i + .5f) / n - .5f) * w);
      used.push_back({c.x - h * .75f, c.y - h * .75f, h * 1.5f, h * 1.5f});
    }
    left--, put.push_back({q.name, at});
    const bool in = 2 * q.hw * k > fs * .8f;  // on the road itself where it is wide enough, outlined where it is not
    Ink::Fx f;
    f.track = .02f;
    f.ol = in ? 0 : 2;
    f.oc = Ink::C(0x17161c, .85f);
    Ink::Turn t(ink, at.x, at.y, q.rot);
    ink.text(FN_DIN, fs, at.x, at.y, in ? Ink::C(0x1d1a20) : Ink::C(Ink::PAPER, .86f), s, 0, f);
  }
}
