// ============================================================================
//  PARIS: THE TRANSPORT MAP
//     The metro and the RER the way such maps are drawn: no scale, only level,
//     upright and slanting strokes, but every line where one expects it. The
//     courses stand here, on a grid of its own; which stations a line has, what
//     they are called, its colour and whether it runs come from gMetro. A
//     station that is not named here finds its place between its neighbours.
//     All of it is worked out when the map is first opened.
// ============================================================================
static const char *VS_TRANSIT = R"GLSL(
layout(location=0) in vec2 aP; layout(location=1) in vec2 aN; layout(location=2) in vec3 aW; layout(location=3) in vec4 aC;
uniform vec2 uO,uScr; uniform float uK,uPitch,uHalf,uPx,uMix; uniform vec3 uTint; out vec4 vC;
void main(){ vec2 s=aP*uK+uO+aN*(aW.x*uPitch+aW.y*uHalf+aW.z*uPx); vC=vec4(mix(aC.rgb,uTint,uMix),aW.z>0.?0.:aC.a); gl_Position=vec4(s.x/uScr.x*2.-1.,1.-s.y/uScr.y*2.,0.,1.); }
)GLSL";
static const char *FS_TRANSIT = R"GLSL(
in vec4 vC; out vec4 o; void main(){ o=vC; }
)GLSL";

struct Transit {
  // ---- the plan ----
  struct Bend {
    float x, y;
    const char *stop;  // a station that lies here, or null
    float lane;        // from here on: beside the axis, to the right of the way it is written in, counted in lines. Two lines in one street take -.5 and .5
  };
  struct Way {
    const char *line;
    bool side;  // a branch or a loop of a line whose main way is written before it
    std::vector<Bend> b;
  };
  static const std::vector<Way> &ways() {
    static const std::vector<Way> all = {
        {"1", false, {{-33.5f, -8, "Pont de Neuilly"}, {-30, -8, "Les Sablons"}, {-27.4f, -8, "Porte Maillot"}, {-25, -8}, {-22, -5, "Charles de Gaulle - Etoile"}, {-19, -2}, {-18, -2, "Franklin D. Roosevelt"},
                      {-14, -2, "Champs-Elysees - Clemenceau"}, {-10, -2, "Concorde"}, {-4, 4, "Palais Royal - Musee du Louvre"}, {-3, 5}, {3, 5, "Chatelet", .5f}, {5, 5, "Hotel de Ville"}, {8.6f, 5, "Saint-Paul"}, {12, 5}, {15, 8, "Bastille"},
                      {19, 12, "Gare de Lyon"}, {22, 12, "Reuilly - Diderot"}, {28, 12, "Nation"}, {33, 12, "Porte de Vincennes"}}},
        {"2", false, {{28, 11, "Nation"}, {28, 8}, {21, 1, "Pere Lachaise"}, {16, -4, "Belleville"}, {16, -10, "Jaures"}, {15, -11, nullptr, -.5f}, {13, -11, "Stalingrad", -.5f}, {11, -11}, {6, -11, "Barbes - Rochechouart"},
                      {-1, -11, "Pigalle"}, {-6, -11, "Place de Clichy"}, {-11, -11, "Villiers"}, {-16, -11}, {-22, -5, "Charles de Gaulle - Etoile"}, {-24, -3}, {-25, -3, "Victor Hugo"}, {-28, -3, "Porte Dauphine"}}},
        {"3", false, {{-29, -20, "Pont de Levallois - Becon"}, {-26, -17, "Anatole France"}, {-24, -15, "Louise Michel"}, {-22, -13}, {-20.8f, -13, "Porte de Champerret"}, {-13, -13}, {-11, -11, "Villiers"}, {-8, -8, "Saint-Lazare"},
                      {-6, -6, "Havre - Caumartin"}, {-4, -4, "Opera"}, {-1, -1}, {8, -1, "Reaumur - Sebastopol"}, {10.6f, -1, "Arts et Metiers", -.5f}, {13, -1, "Republique"}, {15, -1}, {17, 1}, {21, 1, "Pere Lachaise"}, {23, 1},
                      {25, -1, "Gambetta"}, {28, -1, "Porte de Bagnolet"}}},
        {"3bis", false, {{25, -1, "Gambetta"}, {26.4f, -2.4f, "Pelleport"}, {27.8f, -3.8f, "Saint-Fargeau"}, {29, -5}, {29, -6, "Porte des Lilas"}}},
        {"4", false, {{6, -20, "Porte de Clignancourt"}, {6, -17, "Marcadet - Poissonniers"}, {6, -11, "Barbes - Rochechouart"}, {8, -9, "Gare du Nord"}, {8, -7, "Gare de l'Est"}, {8, -4, "Strasbourg - Saint-Denis"},
                      {8, -1, "Reaumur - Sebastopol"}, {5, 2, "Les Halles"}, {3, 4}, {3, 5, "Chatelet"}, {3, 8, "Cite"}, {3, 9}, {2.4f, 9.6f, "Saint-Michel"}, {2, 10}, {-1, 10, "Odeon"}, {-4, 10}, {-7, 13}, {-7, 15},
                      {-6, 16, "Montparnasse-Bienvenue", .5f}, {-4.7f, 16, "Vavin", .5f}, {-4, 16, nullptr, .5f}, {-2, 18, nullptr, .5f}, {-2, 18.6f, "Raspail", .5f}, {-2, 20.4f, "Denfert-Rochereau", .5f}, {-2, 21.4f}, {-6, 25.4f}, {-6, 28, "Mairie de Montrouge"}, {-6, 31, "Barbara"}}},
        {"5", false, {{29, -16, "Eglise de Pantin"}, {26.4f, -16, "Hoche"}, {21, -16}, {16, -11, "Jaures", .5f}, {13, -11, "Stalingrad", .5f}, {11, -11}, {9, -9, "Gare du Nord"}, {9, -7, "Gare de l'Est"}, {13, -3},
                      {13, -1, "Republique", .5f}, {14.6f, .6f, nullptr, .5f}, {15, 1}, {15, 2.4f, "Oberkampf"}, {15, 8, "Bastille"}, {15, 11.9f, "Quai de la Rapee"}, {15, 15, "Gare d'Austerlitz"}, {8, 22, "Place d'Italie"}}},
        {"6", false, {{-22, -5, "Charles de Gaulle - Etoile"}, {-22, -3}, {-26, 1, "Trocadero"}, {-26, 4}, {-21, 9, "La Motte-Picquet - Grenelle"}, {-14, 16, "Pasteur", .5f}, {-9, 16, "Montparnasse-Bienvenue", .5f}, {-7.5f, 16, nullptr, -.5f},
                      {-4, 16, nullptr, -.5f}, {-2.9f, 17.1f, "Edgar Quinet", -.5f}, {-2, 18, nullptr, -.5f}, {-2, 18.6f, "Raspail", -.5f}, {-2, 20.4f, "Denfert-Rochereau", -.5f}, {-2, 21}, {-1, 22}, {8, 22, "Place d'Italie"}, {15, 22}, {21, 16, "Bercy"}, {25, 16, "Daumesnil"}, {27, 16},
                      {28, 15}, {28, 13, "Nation"}}},
        {"7", false, {{15, -18, "Corentin Cariou"}, {15, -15.6f, "Crimee"}, {15, -15}, {13, -13}, {13, -11, "Stalingrad"}, {13, -10}, {12, -9, "Louis Blanc"}, {10, -7}, {8.5f, -7, "Gare de l'Est"}, {-3, -7},
                      {-4, -6, "Chaussee d'Antin - La Fayette"}, {-4, -4, "Opera"}, {-4, 0, "Pyramides"}, {-4, 4, "Palais Royal - Musee du Louvre"}, {-4, 5}, {-3, 6}, {3, 6, "Chatelet"}, {5, 6}, {11, 12}, {11, 13},
                      {9.5f, 14.5f, "Jussieu"}, {8, 16}, {8, 22, "Place d'Italie"}, {8, 26, "Maison Blanche"}, {8, 27}, {9, 28}, {9.4f, 28, "Porte d'Italie"}, {14.2f, 28, "Porte d'Ivry"}, {17, 28, "Pierre et Marie Curie"},
                      {20, 28, "Mairie d'Ivry"}}},
        {"7bis", false, {{12, -9, "Louis Blanc"}, {16, -9, "Jaures"}, {21, -9, "Botzaris"}}},
        {"7bis", true, {{21, -9, "Botzaris"}, {24, -6, nullptr, -.5f}, {24.5f, -6, "Place des Fetes", -.5f}, {25, -6}, {26, -7}, {26, -8.6f, "Pre Saint-Gervais"}, {26, -10}, {25, -11}, {24, -11, "Danube"}, {23, -11}, {21, -9}}},
        {"8", false, {{28, 27, "Charenton - Ecoles"}, {28, 24, "Liberte"}, {28, 21.5f, "Porte de Charenton"}, {28, 19, "Porte Doree"}, {25, 16, "Daumesnil"}, {22, 13}, {22, 12, "Reuilly - Diderot"}, {22, 10}, {20, 8},
                      {16, 8, "Bastille"}, {13, 5}, {13, 4.5f, "Chemin Vert"}, {13, -1, "Republique", -.5f}, {10, -4, nullptr, -.5f}, {8, -4, "Strasbourg - Saint-Denis", -.5f}, {1.7f, -4, "Richelieu - Drouot"}, {-4, -4, "Opera"},
                      {-8, -4, "Madeleine", -.5f}, {-10, -2, "Concorde"}, {-14, 2, "Invalides"}, {-21, 9, "La Motte-Picquet - Grenelle"}, {-21, 13, "Commerce"}, {-27, 19, "Balard"}}},
        {"9", false, {{-31, 10, "Michel-Ange - Auteuil"}, {-31, 7.4f, "Jasmin"}, {-31, 3}, {-30.6f, 2.6f, "La Muette"}, {-29, 1}, {-28.6f, 1, "Rue de la Pompe"}, {-26, 1, "Trocadero"}, {-21, 1}, {-18, -2, "Franklin D. Roosevelt"},
                      {-14, -6, "Miromesnil"}, {-6, -6, "Havre - Caumartin"}, {-4, -6, "Chaussee d'Antin - La Fayette"}, {-1, -6}, {1, -4, nullptr, -.5f}, {1.7f, -4, "Richelieu - Drouot", -.5f}, {8, -4, "Strasbourg - Saint-Denis", -.5f},
                      {10, -4, nullptr, -.5f}, {13, -1, "Republique", -.5f}, {14.6f, .6f, nullptr, -.5f}, {15, 1}, {16.4f, 2.4f, "Oberkampf"}, {25, 11}, {28, 11, "Nation"}, {29, 11}, {31.4f, 8.6f, "Maraichers"}, {33.4f, 6.6f, "Porte de Montreuil"}}},
        {"10", false, {{-31.6f, 12, "Mirabeau"}, {-30, 12}, {-29, 11}, {-27.2f, 11, "Javel - Andre Citroen"}, {-21, 11, "La Motte-Picquet - Grenelle"}, {-14, 11, "Duroc"}, {-8, 11, "Sevres - Babylone"}, {-1, 11, "Odeon"}, {6, 11},
                       {9.5f, 14.5f, "Jussieu"}, {10, 15}, {15, 15, "Gare d'Austerlitz"}}},
        {"10", true, {{-31.6f, 10, "Eglise d'Auteuil"}, {-30, 10}, {-29, 11}, {-27.2f, 11, "Javel - Andre Citroen"}}},
        {"11", false, {{3, 5, "Chatelet", -.5f}, {5, 5, "Hotel de Ville"}, {6, 5}, {6, 3}, {7.55f, 1.45f, "Rambuteau"}, {10, -1, nullptr, .5f}, {10.6f, -1, "Arts et Metiers", .5f}, {13, -1, "Republique"}, {16, -4, "Belleville"}, {18, -6}, {24, -6, nullptr, .5f},
                       {24.5f, -6, "Place des Fetes", .5f}, {25, -6}, {29, -6, "Porte des Lilas"}}},
        {"12", false, {{-26, 28, "Mairie d'Issy"}, {-14, 16, "Pasteur", -.5f}, {-9, 16, "Montparnasse-Bienvenue"}, {-8, 15}, {-8, 11, "Sevres - Babylone"}, {-8, 6}, {-10, 4}, {-10, 2.1f, "Assemblee Nationale"},
                       {-10, -2, "Concorde", -.5f}, {-8, -4, "Madeleine", -.5f}, {-8, -8, "Saint-Lazare", .5f}, {-7, -9}, {-5.2f, -9, "Trinite - d'Estienne d'Orves"}, {-3.1f, -9, "Notre-Dame-de-Lorette"}, {-2, -9},
                       {-1.4f, -9.6f, "Saint-Georges"}, {-1, -10}, {-1, -11, "Pigalle"}, {-1, -15.5f}, {.5f, -17}, {6, -17, "Marcadet - Poissonniers"}, {10, -17, "Marx Dormoy"}, {13, -17, "Porte de la Chapelle"}}},
        {"13", false, {{-12, -19.5f, "Porte de Clichy"}, {-9, -16.5f, "Brochant"}, {-6, -13.5f, "La Fourche"}, {-6, -11, "Place de Clichy"}, {-6, -10}, {-7, -9, nullptr, .5f}, {-8, -8, "Saint-Lazare"}, {-13, -8}, {-14, -7},
                       {-14, -6, "Miromesnil"}, {-14, -2, "Champs-Elysees - Clemenceau"}, {-14, 2, "Invalides"}, {-14, 11, "Duroc"}, {-9, 16, "Montparnasse-Bienvenue"}, {-9, 18, "Gaite"}, {-17, 26},
                       {-17, 27.6f, "Malakoff - Rue Etienne Dolet"}, {-17, 31, "Chatillon - Montrouge"}}},
        {"14", false, {{-14, -18, "Porte de Clichy"}, {-11, -15, "Pont Cardinet"}, {-8, -12}, {-8, -8, "Saint-Lazare", -.5f}, {-8, -4, "Madeleine"}, {-4, 0, "Pyramides"}, {0, 4}, {3, 4, "Chatelet"}, {9, 4}, {19, 14, "Gare de Lyon"},
                       {21, 16, "Bercy"}, {24, 19}, {24, 20}, {22, 22, "Bibliotheque Francois Mitterrand"}, {20, 24}, {14, 24, "Olympiades"}, {10, 24}, {8, 26, "Maison Blanche"}, {5, 29, "Hopital Bicetre"}}},
        {"A", false, {{-32, -5, "La Defense"}, {-22, -5, "Charles de Gaulle - Etoile"}, {-6, -5, "Auber"}, {-2, -5}, {5, 2, "Chatelet - Les Halles"}, {8, 2}, {19, 13, "Gare de Lyon"}, {28, 13, "Nation"}, {33, 13, "Vincennes"}}},
    };
    return all;
  }
  // Two names for one station: here one goes from the metro to the RER without leaving it.
  static std::string same(const std::string &k) { return k == "leshalles" ? "chateletleshalles" : k; }
  // What tells stations apart: their letters alone, small and without accents, since tables differ in hyphens and capitals.
  static std::string key(const std::string &s) {
    std::string o;
    for (size_t i = 0; i < s.size();)
      if (const char c = Ink::plain(Ink::next(s, i)); isalnum((uint8_t)c)) o += (char)tolower(c);
    return same(o);
  }
  // The name of a station as the table spells it with its accents, or if it has none, the plain one.
  template <class R> static auto sign_(const R &r, int) -> decltype(r.sign) { return r.sign; }
  template <class R> static const char *sign_(const R &r, long) { return r.name; }
  static const char *called(int station) { return station < (int)(sizeof RAIL_STN / sizeof *RAIL_STN) ? sign_(RAIL_STN[station], 0) : gMetro.stn[station].name; }

  // ---- what is worked out from it ----
  struct Run {
    std::vector<vec2> p, n;
    std::vector<float> lane;
  };
  struct Path {
    int line;
    bool side;
    std::vector<vec2> p, n;  // the course with its corners rounded, and which way is right; n is longer where it bends
    std::vector<float> d, lane;
    std::map<int, float> pin;  // station: how far along
    float a = 0, b = 0;        // the part between its first and last station
    int first = 0, count = 0;
    vec2 at(float s, vec2 *nn = nullptr, float *l = nullptr) const {
      const size_t k = std::min(p.size() - 1, std::max<size_t>(1, std::upper_bound(d.begin(), d.end(), s) - d.begin()));
      const float u = sat((s - d[k - 1]) / std::max(1e-4f, d[k] - d[k - 1]));
      if (nn) *nn = norm(n[k - 1] * (1 - u) + n[k] * u);
      if (l) *l = lerp(lane[k - 1], lane[k], u);
      return p[k - 1] * (1 - u) + p[k] * u;
    }
    Run run() const {  // what is seen of it, without the points that lie on a straight line
      Run r;
      auto add = [&](float s) {
        vec2 u;
        float l;
        r.p.push_back(at(s, &u, &l)), r.n.push_back(u), r.lane.push_back(l);
      };
      add(a);
      for (size_t i = 1; i + 1 < p.size(); i++) {
        if (d[i] <= a + .01f || d[i] >= b - .01f) continue;
        const vec2 u = p[i] - p[i - 1], v = p[i + 1] - p[i];
        if (fabsf(u.x * v.y - u.y * v.x) < 1e-4f && lane[i] == lane[i - 1] && lane[i] == lane[i + 1]) continue;
        r.p.push_back(p[i]), r.n.push_back(n[i]), r.lane.push_back(lane[i]);
      }
      add(b);
      return r;
    }
  };
  struct Spot {  // where one line stops
    int line, hub, path;
    float at;
    vec2 p, n;
    float lane;
    vec3 real{0, 0, 0};
  };
  struct Hub {  // a station with all its lines
    std::string name, row[2];
    float long1 = 0, long2 = 0;  // how wide the name is in one row and in two, for letters of size 1
    std::vector<int> spot, line;
    std::vector<vec2> foot;  // the places its lines lie at, without their lanes
    vec2 p;                  // their middle
    vec3 real{0, 0, 0};
    int stops = 0;           // lines that end here
    int seat = 0, rows = 1;  // where the name stands, see box()
    float from = 0;          // the scale from which it is shown
    float fade = 0;          // how far it has come into sight, 0 to 1
    bool plate = false;      // it crosses a line: on a ground of its own
    bool wide = false;       // its round marker has to cover lines side by side
  };
  struct Look {  // everything that depends on the scale alone
    float k, w, pitch, r1, r2, f1, f2, f3, rb;
  };
  struct Badge {
    int line;
    vec2 p, dir;
    bool big;  // beside the marker of a station with several lines
    vec2 at(const Look &l) const { return p * l.k + dir * ((big ? l.r2 : l.r1 + .6f) + l.rb + 1.5f); }
  };
  static Look look(float k) {
    const float q = k / 13.6f;
    Look l;
    l.k = k;
    l.w = 4.7f * powf(q, .55f);
    l.pitch = l.w + 1.3f * powf(q, .4f);
    l.r1 = 2.9f * powf(q, .55f);
    l.r2 = 5.2f * powf(q, .48f);
    l.f1 = 10.6f * powf(q, .27f);
    l.f2 = 12 * powf(q, .25f);
    l.f3 = 13.4f * powf(q, .25f);
    l.rb = 7.6f * powf(q, .27f);
    return l;
  }
  std::vector<Path> path;
  std::vector<Spot> spot;
  std::vector<Hub> hub;
  std::vector<Badge> badge;
  std::vector<int> open, shut;  // the lines that run and those that do not yet
  bool ready = false;
  float cost = 0, part = 0;  // milliseconds that all of this took, and the names alone
  // ---- the drawing in store ----
  struct V {
    float x, y, nx, ny, lane, half, out;
    uint8_t c[4];
  };
  std::vector<V> vb;
  GLuint vao = 0, vbo = 0;
  Prog prog;
  int fills = 0;
  static constexpr unsigned LAND = 0xe8e4d7, TOWN = 0xf7f4ea, SEINE = 0xb9d9e6, WOOD = 0xd3e2bf, GRAVE = 0xdfe5cf, DARK = 0x20243a, NAVY = 0x1b2a63, SOFT = 0x46507a;
  static constexpr float X0 = -34.7f, X1 = 33.6f, Y0 = -19, Y1 = 30.4f;  // what has to fit into the window

  void put(vec2 p, vec2 n, float lane, float half, float out, vec4 c) { vb.push_back({p.x, p.y, n.x, n.y, lane, half, out, {Ink::b8(c.x), Ink::b8(c.y), Ink::b8(c.z), Ink::b8(c.w)}}); }
  // Corners rounded with radius r, but never more than about half of a side.
  static std::vector<vec2> round(const std::vector<vec2> &q, bool ring, const std::function<float(int)> &r, std::vector<int> *mid = nullptr) {
    std::vector<vec2> o;
    const int n = (int)q.size();
    for (int i = 0; i < n; i++) {
      if (!ring && (i == 0 || i == n - 1)) {
        if (mid) mid->push_back((int)o.size());
        o.push_back(q[i]);
        continue;
      }
      const vec2 u = q[i] - q[(i + n - 1) % n], v = q[(i + 1) % n] - q[i];
      const float lu = len(u), lv = len(v), turn = acosf(clampf(dot(u, v) / std::max(1e-4f, lu * lv), -1, 1)), th = tanf(turn * .5f);
      if (turn < .02f) {
        if (mid) mid->push_back((int)o.size());
        o.push_back(q[i]);
        continue;
      }
      const float t = std::min(r(i) * th, .48f * std::min(lu, lv)), R_ = t / th, sg = u.x * v.y - u.y * v.x > 0 ? 1.f : -1.f, a0 = atan2f(u.y, u.x);
      const vec2 a = q[i] - u * (t / lu), c = a + vec2{-u.y, u.x} * (sg * R_ / lu);
      const int m = std::max(2, (int)ceilf(turn / .13f)) & ~1;
      for (int k = 0; k <= m; k++) {
        if (mid && k == m / 2) mid->push_back((int)o.size());
        const float e = a0 + sg * turn * k / m;
        o.push_back(c + vec2{sinf(e), -cosf(e)} * (sg * R_));
      }
    }
    return o;
  }
  static std::vector<vec2> finer(const std::vector<vec2> &p, float step, std::vector<int> *mid = nullptr) {  // more points on the straight parts
    std::vector<vec2> o;
    std::vector<int> to_;
    for (size_t i = 0; i < p.size(); i++) {
      if (i)
        for (int n = std::max(1, (int)ceilf(len(p[i] - p[i - 1]) / step)), k = 1; k < n; k++) o.push_back(p[i - 1] + (p[i] - p[i - 1]) * ((float)k / n));
      to_.push_back((int)o.size());
      o.push_back(p[i]);
    }
    if (mid)
      for (int &m : *mid) m = to_[m];
    return o;
  }
  void area(const std::vector<vec2> &q, float r, unsigned col) {
    const std::vector<vec2> p = round(q, true, [&](int) { return r; });
    const vec4 c = Ink::C(col);
    std::vector<vec2> big;
    for (vec2 v : p) big.push_back(v * 100.f);
    std::vector<std::array<int, 3>> t;
    City::cut(big, t);
    for (auto &k : t)
      for (int i : k) put(p[i], {0, 0}, 0, 0, 0, c);
    float s = 0;
    const size_t n = p.size();
    for (size_t i = 0; i < n; i++) s += p[i].x * p[(i + 1) % n].y - p[(i + 1) % n].x * p[i].y;
    s = s > 0 ? 1.f : -1.f;
    for (size_t i = 0; i < n; i++) {
      const vec2 a = p[i], b = p[(i + 1) % n], u = norm(vec2{b.y - a.y, a.x - b.x}) * s;
      for (int k : {0, 1, 2, 0, 2, 3}) put(k == 0 || k == 3 ? a : b, u, 0, 0, k > 1 ? 1.f : 0.f, c);
    }
  }
  void ribbon(const std::vector<vec2> &q, float r, const std::function<float(vec2)> &hw, unsigned col) {
    const std::vector<vec2> p = finer(round(q, false, [&](int) { return r; }), .6f);
    std::vector<vec2> l, e;
    for (size_t i = 0; i < p.size(); i++) {
      const vec2 u = norm(p[std::min(i + 1, p.size() - 1)] - p[i ? i - 1 : 0]), n{-u.y, u.x};
      l.push_back(p[i] + n * hw(p[i])), e.push_back(p[i] - n * hw(p[i]));
    }
    l.insert(l.end(), e.rbegin(), e.rend());
    area(l, .12f, col);
  }
  void ground() {
    area({{6, -18.7f}, {17, -18.4f}, {24.6f, -18}, {25, -14.6f}, {27.4f, -11}, {30.4f, -7.4f}, {30.6f, -1}, {32.6f, 5}, {32.4f, 11}, {31, 15.6f}, {30, 19.4f}, {29.9f, 22.6f}, {26.4f, 25}, {22, 27.4f}, {15.7f, 28.6f}, {15.2f, 29.6f},
          {8, 29.7f}, {1, 28.4f}, {-5, 26.8f}, {-8, 26.9f}, {-14.6f, 25.8f}, {-18, 24.2f}, {-22.6f, 25.4f}, {-28.8f, 21.4f}, {-31.6f, 16.4f}, {-34.4f, 13}, {-34, 5}, {-31.6f, .6f}, {-29.7f, -2}, {-29, -8.6f}, {-24, -14}, {-16, -18.2f}, {-5, -19}},
         4, TOWN);
    // woods, gardens, cemeteries
    area({{-30, -6}, {-30.4f, -1.8f}, {-32.4f, 1.4f}, {-34, 5}, {-34.8f, 12.4f}, {-44, 17}, {-80, 14}, {-80, -10}, {-42, -10}, {-33, -6.6f}}, 1.8f, WOOD);
    area({{31.2f, 15.6f}, {30.3f, 19.4f}, {31.2f, 23.4f}, {38, 28}, {90, 30}, {90, 12}, {42, 13.6f}, {35.4f, 14.6f}}, 1.6f, WOOD);
    area({{18, -9.9f}, {20.4f, -9.9f}, {21.5f, -10.9f}, {20.6f, -12.4f}, {18.9f, -12}, {17.6f, -10.9f}}, .7f, WOOD);
    area({{-3.5f, 12.1f}, {-.5f, 12.1f}, {-.1f, 13.2f}, {-.1f, 15.4f}, {-2.3f, 15.4f}, {-3.8f, 14.4f}}, .6f, WOOD);
    area({{10.3f, 15.8f}, {13.4f, 15.8f}, {11.2f, 18}, {10.3f, 17.4f}}, .4f, WOOD);
    area({{-8.9f, -.1f}, {-4.9f, 3.9f}, {-5.4f, 4.4f}, {-9.4f, .4f}}, .2f, WOOD);
    area({{-22.2f, 4.5f}, {-21.1f, 3.4f}, {-18.7f, 5.8f}, {-19.8f, 6.9f}}, .35f, WOOD);
    area({{-16.6f, -9.9f}, {-14.5f, -9.9f}, {-14.2f, -9}, {-15.2f, -8.3f}, {-16.7f, -8.8f}}, .45f, WOOD);
    area({{.2f, 24}, {2.8f, 23.8f}, {3.8f, 25.6f}, {2.4f, 27.3f}, {.1f, 26.6f}}, .8f, WOOD);
    area({{18.7f, -17.2f}, {23.2f, -17.2f}, {23, -19.2f}, {20.6f, -20}, {18.7f, -19}}, .7f, WOOD);
    area({{-18.8f, 22.2f}, {-17, 21.8f}, {-16.4f, 23.2f}, {-18, 24}}, .5f, WOOD);
    area({{-28.4f, 13.6f}, {-26.7f, 13.6f}, {-26.4f, 15.2f}, {-28, 15.9f}}, .4f, WOOD);
    area({{20.4f, 16.7f}, {21.1f, 16.7f}, {23.3f, 18.9f}, {23, 19.4f}}, .15f, WOOD);
    area({{22.8f, 1.9f}, {24.4f, .9f}, {26.6f, 1.1f}, {27.3f, 3.2f}, {26.3f, 5.1f}, {25.4f, 4.8f}}, .6f, GRAVE);
    area({{-7.8f, 17.2f}, {-4.8f, 17.2f}, {-3.6f, 18.4f}, {-4.2f, 19.8f}, {-7.8f, 19.4f}}, .5f, GRAVE);
    area({{-4.9f, -12}, {-3.2f, -12}, {-3.2f, -13.8f}, {-4.9f, -13.6f}}, .5f, GRAVE);
    // the canal, the Seine and its islands
    const auto thin = [](vec2) { return .19f; };
    ribbon({{14.5f, -3.9f}, {14.5f, -11.9f}, {18.7f, -16.1f}, {24, -21.4f}, {60, -30}}, 1, thin, SEINE);
    const float I0 = -.4f, I1 = 9.6f;  // it widens round the islands
    ribbon({{-80, 40}, {-46, 28}, {-36, 19.4f}, {-29.3f, 12.7f}, {-29.3f, 8.5f}, {-23.4f, 2.6f}, {-19, 2.6f}, {-16.4f, 0}, {-10.6f, 0}, {-2.7f, 7.9f}, {4.7f, 7.9f}, {10.3f, 13.5f}, {16, 13.5f}, {27, 24.5f}, {36, 29.6f}, {80, 40}}, 2.2f,
           [&](vec2 p) { return .56f + (p.y > 7 && p.y < 14 ? .52f * smooth(I0 - 1.6f, I0 + 1, p.x) * (1 - smooth(I1 - 2.4f, I1 + .4f, p.x)) : 0); }, SEINE);
    area({{-.7f, 7.95f}, {.9f, 7.35f}, {4.1f, 7.35f}, {5.5f, 8.35f}, {5, 9}, {3.6f, 8.5f}, {.9f, 8.5f}}, .45f, TOWN);
    area({{6, 8.9f}, {6.8f, 8.9f}, {9, 11.1f}, {9.1f, 12}, {8.3f, 12}, {5.9f, 9.6f}}, .35f, TOWN);
    ribbon({{-24.9f, 4.55f}, {-27.3f, 6.9f}}, 1, [&](vec2) { return .11f; }, WOOD);  // the long island below Passy
  }

  void lay() {  // the courses, and where the stations lie on them
    std::map<std::string, int> known;
    std::vector<std::vector<int>> ring;  // per line: its stations in the order of the ring
    for (int l = 0; l < (int)gMetro.line.size(); l++) {
      const MetroLine &m = gMetro.line[l];
      (m.trains > 0 ? open : shut).push_back(l);
      ring.push_back({});
      for (auto &q : m.stop) {
        const std::string name = called(q.station);
        const int h = known.emplace(key(name), (int)hub.size()).first->second;
        if (h == (int)hub.size()) hub.push_back(Hub());
        if (name.size() > hub[h].name.size()) hub[h].name = name;
        if (ring.back().empty() || ring.back().back() != h) ring.back().push_back(h);
      }
      if (ring.back().size() > 1 && ring.back().back() == ring.back()[0]) ring.back().pop_back();
    }
    for (auto &w : ways()) {
      Path t;
      t.line = -1, t.side = w.side;
      for (int l = 0; l < (int)gMetro.line.size(); l++)
        if (!strcmp(gMetro.line[l].name, w.line)) t.line = l;
      if (t.line < 0) continue;
      const auto &has = ring[t.line];
      std::vector<vec2> q;
      std::vector<int> at(w.b.size(), -1), mid;
      for (size_t i = 0; i < w.b.size(); i++) {
        q.push_back({w.b[i].x, w.b[i].y});
        if (!w.b[i].stop) continue;
        const auto f = known.find(key(w.b[i].stop));
        if (f != known.end() && std::find(has.begin(), has.end(), f->second) != has.end()) at[i] = f->second;
      }
      t.p = finer(round(q, false, [&](int i) { return at[i] >= 0 ? .35f : 1.3f; }, &mid), .2f, &mid);
      const size_t n = t.p.size();
      t.d.assign(n, 0);
      for (size_t i = 1; i < n; i++) t.d[i] = t.d[i - 1] + len(t.p[i] - t.p[i - 1]);
      for (size_t i = 0; i < n; i++) {
        const vec2 a = norm(t.p[std::max<size_t>(i, 1)] - t.p[std::max<size_t>(i, 1) - 1]), b = norm(t.p[std::min(i + 1, n - 1)] - t.p[std::min(i + 1, n - 1) - 1]), k = norm(vec2{-a.y - b.y, a.x + b.x});
        t.n.push_back(k * (1 / std::max(.5f, dot(k, vec2{-b.y, b.x}))));
      }
      for (size_t i = 0; i < n; i++) {  // over to another lane: beyond the end of the part that two lines share
        size_t s = 0;
        while (s + 2 < mid.size() && t.d[mid[s + 1]] <= t.d[i] + 1e-4f) s++;
        float v = w.b[s].lane;
        const float from = t.d[i] - t.d[mid[s]], left = t.d[mid[s + 1]] - t.d[i], T = 1.2f;
        const float was = s ? w.b[s - 1].lane : v, next = s + 2 < mid.size() ? w.b[s + 1].lane : v;
        if (was != v && was != 0 && v == 0) v = was * (1 - smooth(0, T, from));
        else if (next != v && next != 0 && w.b[s].lane == 0) v = next * (1 - smooth(0, T, left));
        else if (was != v && v != 0 && was != 0) v = lerp(was, v, .5f + .5f * smooth(0, .5f, from));
        else if (next != v && v != 0 && next != 0) v = lerp(v, next, .5f * (1 - smooth(0, .5f, left)));
        t.lane.push_back(v);
      }
      for (size_t i = 0; i < at.size(); i++)
        if (at[i] >= 0) t.pin.emplace(at[i], t.d[mid[i]]);
      if (!t.pin.empty()) path.push_back(t);
    }
    // the stations without a place of their own stand evenly between those that have one
    for (int l = 0; l < (int)ring.size(); l++) {
      const auto &q = ring[l];
      const int n = (int)q.size();
      auto on = [&](int h, int not_ = -1) {
        for (int i = 0; i < (int)path.size(); i++)
          if (path[i].line == l && path[i].pin.count(h) && i != not_) return i;
        return -1;
      };
      std::vector<std::array<int, 3>> put_;  // which path, station, place in the ring
      for (int i = 0; i < n; i++) {
        if (on(q[i]) < 0) continue;
        int m = 1;
        while (m < n && on(q[(i + m) % n]) < 0) m++;
        if (m == 1) continue;
        const int a = q[i], b = q[(i + m) % n];
        int t = -1;
        for (int j = 0; j < (int)path.size() && t < 0; j++)
          if (path[j].line == l && path[j].pin.count(a) && path[j].pin.count(b)) t = j;
        if (t < 0) continue;
        Path &w = path[t];
        const float A = w.pin[a], B = a == b ? (A > w.d.back() * .5f ? w.d.back() : 0) : w.pin[b];  // beyond its last known station: on towards the one that comes next in the plan
        std::vector<std::pair<int, float>> add;
        for (int k = 1; k < m; k++) add.push_back({q[(i + k) % n], clampf(lerp(A, B, (float)k / m), 0, w.d.back())});
        for (auto &e : add) w.pin.emplace(e.first, e.second);
      }
    }
    path.erase(std::remove_if(path.begin(), path.end(), [](const Path &t) { return t.pin.size() < 2; }), path.end());
    for (int i = 0; i < (int)path.size(); i++) {
      Path &t = path[i];
      t.a = 1e9f, t.b = -1e9f;
      for (auto &e : t.pin) t.a = std::min(t.a, e.second), t.b = std::max(t.b, e.second);
      if (t.side && len(t.p[0] - t.p.back()) < .1f) t.a = 0, t.b = t.d.back();
      for (auto &e : t.pin) {
        bool had = false;
        for (int j : hub[e.first].spot) had |= spot[j].line == t.line;
        if (had) continue;
        Spot s;
        s.line = t.line, s.hub = e.first, s.path = i, s.at = e.second;
        s.p = t.at(s.at, &s.n, &s.lane);
        hub[e.first].spot.push_back((int)spot.size());
        spot.push_back(s);
      }
    }
    for (int l = 0; l < (int)gMetro.line.size(); l++)
      for (auto &q : gMetro.line[l].stop) {
        const MetroStation &s = gMetro.stn[q.station];
        Hub &h = hub[known[key(called(q.station))]];
        for (int j : h.spot)
          if (spot[j].line == l) spot[j].real = {s.x, s.land, s.z};
        if (std::find(h.line.begin(), h.line.end(), l) != h.line.end()) continue;
        h.real = (h.real * (float)h.line.size() + vec3{s.x, s.land, s.z}) * (1.f / (h.line.size() + 1));
        h.line.push_back(l);
        if (h.spot.empty()) printf("transport map: no place for %s\n", called(q.station));
      }
    for (auto &h : hub) {
      vec2 m{0, 0};
      for (int j : h.spot) {
        const vec2 p = spot[j].p;
        bool had = false;
        for (vec2 &o : h.foot) had |= len(o - p) < .2f;
        if (!had) h.foot.push_back(vec2{roundf(p.x * 10) * .1f, roundf(p.y * 10) * .1f});
      }
      std::sort(h.foot.begin(), h.foot.end(), [](vec2 a, vec2 b) { return a.y != b.y ? a.y < b.y : a.x < b.x; });
      for (vec2 v : h.foot) m = m + v * (1.f / h.foot.size());
      h.p = m;
      if (h.spot.size() == 1) h.p = spot[h.spot[0]].p;
      if (h.foot.size() == 1 && h.spot.size() > 2)
        for (int j : h.spot) h.wide |= spot[j].lane != 0;
      split(h);
    }
  }
  static void split(Hub &h) {  // the name in two rows, where a break looks natural
    const std::string &s = h.name;
    float best = 1e9f;
    for (size_t i = 1; i + 1 < s.size(); i++) {
      std::string a, b;
      float worth = 0;
      if (s[i] == ' ' && s[i - 1] != '-' && s[i + 1] != '-') a = s.substr(0, i), b = s.substr(i + 1), worth = 2;
      if (s[i] == ' ' && s[i + 1] == '-') a = s.substr(0, i), b = s.substr(std::min(s.size(), i + 3));
      if (s[i] == '-' && s[i - 1] != ' ' && s[i + 1] != ' ') a = s.substr(0, i + 1), b = s.substr(i + 1), worth = 2.6f;
      if (a.size() < 3 || b.size() < 3) continue;
      if (b[0] == '(') worth = 0;
      const float w = std::max(ink.width(FN_BODY, 10, a), ink.width(FN_BODY, 10, b)) / 5 + worth;
      if (w < best) best = w, h.row[0] = a, h.row[1] = b;
    }
    h.long1 = ink.width(FN_BODY, 100, s) * .01f, h.long2 = std::max(ink.width(FN_BODY, 100, h.row[0]), ink.width(FN_BODY, 100, h.row[1])) * .01f;
  }

  // ---- names ----
  struct Box {
    float x0, y0, x1, y1;
    bool hits(const Box &o) const { return x0 < o.x1 && o.x0 < x1 && y0 < o.y1 && o.y0 < y1; }
  };
  static constexpr int SEATS = 46;  // right, left, below, above; four corners beside a slanting line, below and above from the edge of the marker on, four corners between two lines that cross, right and left clear of slanting lines; all but the first two again, a little further off and further still
  static float letters(const Hub &h, const Look &l) { return h.line.size() > 3 ? l.f3 : h.line.size() > 1 ? l.f2 : l.f1; }
  static float radius(const Hub &h, const Look &l) { return h.line.size() < 2 ? l.r1 : h.wide ? std::max(l.r2, (l.pitch + l.w) * .5f + 1.1f) : l.r2; }
  // The points a marker stretches over, in canvas units: one for a round one.
  std::vector<vec2> shape(const Hub &h, const Look &l) const {
    std::vector<vec2> o;
    if (h.foot.empty()) return {h.p * l.k};
    if (h.foot.size() < 2 && h.spot.size() > 2) return {h.foot[0] * l.k};
    if (h.foot.size() < 2 && (h.spot.size() == 1 || spot[h.spot[0]].lane * spot[h.spot[1]].lane != 0)) {
      for (int j : h.spot) o.push_back(spot[j].p * l.k + spot[j].n * (spot[j].lane * l.pitch));
      return o;
    }
    for (vec2 v : h.foot) o.push_back(v * l.k);
    return o;
  }
  Box body(const Hub &h, const Look &l) const {  // the marker itself, from the middle of the station
    const float r = radius(h, l);
    Box b{1e9f, 1e9f, -1e9f, -1e9f};
    for (vec2 q : shape(h, l)) {
      q = q - h.p * l.k;
      b = {std::min(b.x0, q.x - r), std::min(b.y0, q.y - r), std::max(b.x1, q.x + r), std::max(b.y1, q.y + r)};
    }
    return b;
  }
  Box box(const Hub &h, const Look &l, int seat, int rows, int *align = nullptr) const {
    const float f = letters(h, l), w = (rows > 1 ? h.long2 : h.long1) * f + 2, H = f * (rows > 1 ? 1.82f : .86f);
    const Box b = body(h, l);
    const int k = seat < 18 ? seat : (seat - 18) % 14 + 2, far_ = seat < 18 ? 0 : 1 + (seat - 18) / 14;
    const float g = 1.6f + l.f1 * .16f + far_ * l.f1 * .8f;
    float x = 0, y = 0;  // left and top
    int a = -1;
    switch (k) {
      case 0: x = b.x1 + g, y = (b.y0 + b.y1 - H) * .5f; break;
      case 1: x = b.x0 - g - w, y = (b.y0 + b.y1 - H) * .5f, a = 1; break;
      case 2: x = (b.x0 + b.x1 - w) * .5f, y = b.y1 + g, a = 0; break;
      case 3: x = (b.x0 + b.x1 - w) * .5f, y = b.y0 - g - H, a = 0; break;
      case 8: x = b.x0 - 1, y = b.y1 + g * .7f; break;
      case 9: x = b.x0 - 1, y = b.y0 - g * .7f - H; break;
      case 10: x = b.x1 + 1 - w, y = b.y1 + g * .7f, a = 1; break;
      case 11: x = b.x1 + 1 - w, y = b.y0 - g * .7f - H, a = 1; break;
      case 12: case 13: case 14: case 15: {
        const float in = radius(h, l) * .29f - g * .3f;
        x = k < 14 ? b.x1 - in : b.x0 + in - w, y = k & 1 ? b.y1 - in : b.y0 + in - H, a = k < 14 ? -1 : 1;
        break;
      }
      case 16: x = b.x1 + g + H * .5f, y = (b.y0 + b.y1 - H) * .5f; break;
      case 17: x = b.x0 - g - H * .5f - w, y = (b.y0 + b.y1 - H) * .5f, a = 1; break;
      default: {  // beside a slanting line, as close as it lets the name come
        const float r = radius(h, l), e = clampf((l.w * .5f + 1.5f) * 1.42f - r - g * .5f, -H * .42f, H);
        x = k < 6 ? b.x1 + g * .5f : b.x0 - g * .5f - w, a = k < 6 ? -1 : 1;
        y = k & 1 ? b.y1 - r + e : b.y0 + r - e - H;
      }
    }
    if (far_ && k > 3 && k < 8) y += (k & 1 ? 1.f : -1.f) * far_ * l.f1 * .5f;
    if (align) *align = a;
    return {x, y, x + w, y + H};
  }
  // How much of the way from a to b lies in the box, in the unit of the box.
  static float inside(const Box &q, vec2 a, vec2 b) {
    float t0 = 0, t1 = 1;
    const vec2 d = b - a;
    for (int i = 0; i < 2; i++) {
      const float p = i ? a.y : a.x, e = i ? d.y : d.x, lo = i ? q.y0 : q.x0, hi = i ? q.y1 : q.x1;
      if (fabsf(e) < 1e-5f) {
        if (p <= lo || p >= hi) return 0;
        continue;
      }
      float u = (lo - p) / e, v = (hi - p) / e;
      if (u > v) std::swap(u, v);
      t0 = std::max(t0, u), t1 = std::min(t1, v);
    }
    return t1 > t0 ? (t1 - t0) * len(d) : 0;
  }
  float fitK = 13.6f;
  static constexpr int LV = 13, ROUNDS = 10;
  static constexpr float STEP = 1.145f, TOP = 5.1f;  // the scale of one step, and how far one can go in
  void letter() {
    struct Seg {
      vec2 a, b, n;
      float lane, w, far_ = 0;
    };
    std::vector<Seg> seg;
    for (auto &t : path) {
      const Run r = t.run();
      for (size_t i = 1; i < r.p.size(); i++) seg.push_back({r.p[i - 1], r.p[i], norm(r.n[i - 1] + r.n[i]), (r.lane[i - 1] + r.lane[i]) * .5f, gMetro.line[t.line].wide() ? 1.3f : 1.f});
    }
    Look lv[LV];
    for (int i = 0; i < LV; i++) lv[i] = look(fitK * powf(STEP, (float)i));
    const int N = (int)hub.size();
    std::vector<std::array<Box, LV>> bod(N);
    for (int i = 0; i < N; i++)
      for (int e = 0; e < LV; e++) bod[i][e] = body(hub[i], lv[e]);
    auto least = [&](const Hub &h) { return h.line.size() > 1 ? 0 : 4; };                                  // before this the map stays quiet
    auto most = [&](const Hub &h) { return h.line.size() >= 4 ? 0 : h.line.size() == 3 ? 3 : LV - 1; };  // and from here on the name has to be there
    // For every station: what lies round about, the nearest first, and from which zoom on each seat is free of lines, stations and badges.
    typedef std::pair<float, int> Near;
    struct Seat {
      int seat, rows, e;
      float v;
    };
    struct Around {
      std::vector<Seg> line;
      std::vector<Near> hubs, badges;
      std::vector<Seat> seat;
    };
    std::vector<Around> around(N);
    const vec2 mid_{(X0 + X1) * .5f, (Y0 + Y1) * .5f}, edge{(ink.W - side()) * .5f / fitK, (ink.H - FOOT) * .5f / fitK};  // the window of the first view
    auto cutOff = [&](const Hub &h, const Box &o) {
      const vec2 a = h.p + vec2{o.x0, o.y0} * (1 / fitK) - mid_, b = h.p + vec2{o.x1, o.y1} * (1 / fitK) - mid_;
      return a.x < -edge.x || a.y < -edge.y || b.x > edge.x || b.y > edge.y;
    };
    auto moved_ = [](const Box &t, vec2 m, float x = 0, float y = 0) { return Box{t.x0 + m.x - x, t.y0 + m.y - y, t.x1 + m.x + x, t.y1 + m.y + y}; };
    auto far_ = [](const Box &o, float k) { return len(vec2{std::max(fabsf(o.x0), fabsf(o.x1)), std::max(fabsf(o.y0), fabsf(o.y1))}) / k; };
    auto bad = [&](int id, int e, const Box &o, bool any) {  // what a name there would lie on, apart from other names; 0: nothing
      const Look &l = lv[e];
      const Around &r = around[id];
      const vec2 c = hub[id].p * l.k;
      const float reach = far_(o, l.k);
      float s = 0;
      for (auto &g : r.hubs) {
        if (g.first > reach + 2.5f) break;
        if (o.hits(moved_(bod[g.second][e], hub[g.second].p * l.k - c, 1, 1))) s += hub[g.second].line.size() > 1 ? 400 : 120;
        if (s && any) return s;
      }
      for (auto &g : r.badges) {
        if (g.first > reach + 30 / l.k) break;
        if (o.hits(moved_({0, 0, 0, 0}, badge[g.second].at(l) - c, l.rb + 1, l.rb + 1))) s += 600;
        if (s && any) return s;
      }
      for (auto &t : r.line) {
        if (t.far_ > reach + 12 / l.k) break;
        const float g = l.w * .5f * t.w + .9f;
        const vec2 u = t.n * (t.lane * l.pitch) - c;
        if (const float in = inside(moved_(o, {0, 0}, g * fabsf(t.n.x), g * fabsf(t.n.y)), t.a * l.k + u, t.b * l.k + u); in > 0) s += 2 + in;
        if (s && any) return s;
      }
      return s;
    };
    auto off = [](const Box &a, const Box &b) { return len(vec2{std::max(0.f, std::max(a.x0 - b.x1, b.x0 - a.x1)), std::max(0.f, std::max(a.y0 - b.y1, b.y0 - a.y1))}); };
    auto misleads = [&](int id, int e, const Box &o) {  // it lies nearer to another station than to its own
      const float own = off(o, bod[id][e]), reach = far_(o, lv[e].k);
      for (auto &g : around[id].hubs) {
        if (g.first > reach + 4) break;
        if (off(o, moved_(bod[g.second][e], (hub[g.second].p - hub[id].p) * lv[e].k)) < own + 3) return true;
      }
      return false;
    };
    float longest = 0;
    for (auto &h : hub) longest = std::max(longest, h.long1 * lv[0].f3 / lv[0].k);
    for (int id = 0; id < N; id++) {
      const Hub &h = hub[id];
      if (h.spot.empty()) continue;
      Around &r = around[id];
      const float R_ = (h.long1 * lv[0].f3 + 60) / lv[0].k;
      for (auto &q : seg) {
        const vec2 e = q.b - q.a, v = h.p - q.a;
        if (const float d = len(v - e * sat(dot(v, e) / std::max(1e-6f, dot(e, e)))); d < R_) r.line.push_back(q), r.line.back().far_ = d;
      }
      std::sort(r.line.begin(), r.line.end(), [](const Seg &a, const Seg &b) { return a.far_ < b.far_; });
      for (int i = 0; i < N; i++)
        if (const float d = len(hub[i].p - h.p); i != id && !hub[i].spot.empty() && d < R_ + longest) r.hubs.push_back({d, i});
      for (size_t i = 0; i < badge.size(); i++)
        if (const float d = len(badge[i].p - h.p); d < R_ + 2) r.badges.push_back({d, (int)i});
      std::sort(r.hubs.begin(), r.hubs.end()), std::sort(r.badges.begin(), r.badges.end());
      const float size = h.long1 * 10;
      for (int rows = 1; rows < (h.row[1].empty() ? 2 : 3); rows++)
        for (int seat = 0; seat < 18; seat++) {
          int e = LV;
          while (e > least(h) && bad(id, e - 1, box(h, lv[e - 1], seat, rows), true) == 0) e--;
          static const float LIKE[18] = {0, .15f, .3f, .35f, .4f, .4f, .45f, .45f, .6f, .6f, .65f, .65f, .5f, .5f, .55f, .55f, .8f, .85f};
          if (e < LV) r.seat.push_back({seat, rows, e, LIKE[seat] + (rows == 2 ? (size > 74 ? -.5f : size > 50 ? .3f : 1.2f) : 0) + (misleads(id, e, box(h, lv[e], seat, rows)) ? 1.2f : 0) + (cutOff(h, box(h, lv[0], seat, rows)) ? .9f : 0)});
        }
    }
    // One name after the other takes the best seat that is left. The names that came off badly go earlier in the next round; the best round counts.
    struct Got {
      int seat = 0, rows = 1, e = LV;
      bool plate = false;
    };
    std::vector<int> ord;
    std::vector<float> first(N);
    for (int i = 0; i < N; i++) {
      if (!hub[i].spot.empty()) ord.push_back(i);
      first[i] = hub[i].line.size() * 10.f + hub[i].stops * 4;
    }
    float best = 1e9f;
    for (int round = 0; round < ROUNDS; round++) {
      std::sort(ord.begin(), ord.end(), [&](int a, int b) { return first[a] != first[b] ? first[a] > first[b] : hub[a].name < hub[b].name; });
      std::vector<Got> got(N);
      std::vector<std::array<Box, LV>> taken(N);  // the names already placed, from the middle of their station
      float sum = 0;
      for (int id : ord) {
        const Hub &h = hub[id];
        Got &g = got[id];
        auto names = [&](int e, const Box &o) {  // how many other names it would lie on
          const float reach = far_(o, lv[e].k) + 210 / lv[e].k;
          int n = 0;
          for (auto &q : around[id].hubs) {
            if (q.first > reach) break;
            if (got[q.second].e <= e && o.hits(moved_(taken[q.second][e], (hub[q.second].p - h.p) * lv[e].k, lv[e].f1 * .7f, lv[e].f1 * .4f))) n++;
          }
          return n;
        };
        float v0 = 1e9f;
        for (auto &t : around[id].seat) {
          if (t.e + t.v >= v0) continue;
          int e = LV;
          while (e > t.e && !names(e - 1, box(h, lv[e - 1], t.seat, t.rows))) e--;
          if (e < LV && e + t.v < v0) v0 = e + t.v, g.seat = t.seat, g.rows = t.rows, g.e = e;
        }
        sum += (std::min(g.e, LV) - least(h)) * (h.line.size() > 1 ? 1.6f : 1) + (g.e > 6 ? 2 : 0);
        if (const int m = most(h); g.e > m) {  // no free place: where it covers least, if need be on a ground of its own
          v0 = 1e9f;
          const bool liked = key(h.name) == "montparnassebienvenue";  // above its long marker, where only the eye finds the room
          for (int rows = 1; rows < (h.row[1].empty() ? 2 : 3); rows++)
            for (int seat = 0; seat < SEATS; seat++) {
              float v = seat < 18 ? 0 : seat < 32 ? 9 : 20;
              for (int e : {m, std::min(LV - 1, m + 3), std::min(LV - 1, m + 7)})
                if (const Box o = box(h, lv[e], seat, rows); v < v0) v += names(e, o) * 900 + bad(id, e, o, false);
              if (v < v0 && misleads(id, m, box(h, lv[m], seat, rows))) v += 14;
              if (seat == 42 && rows == 1 && liked) v = 0;
              if (v < v0) v0 = v, g.seat = seat, g.rows = rows;
            }
          g.e = m, sum += 4 + std::min(30.f, v0 * .7f);
          const Box o = box(h, lv[m], g.seat, g.rows);
          for (auto &t : around[id].line) {
            const vec2 u = t.n * (t.lane * lv[m].pitch) - h.p * lv[m].k;
            g.plate |= inside(o, t.a * lv[m].k + u, t.b * lv[m].k + u) > 0;
          }
        }
        for (int e = 0; e < LV; e++) taken[id][e] = box(h, lv[e], g.seat, g.rows);
        if (h.line.size() < 4) first[id] = std::min(39.f, first[id] + std::max(0, g.e - least(h) - 1) * 1.7f);  // the big ones always come first
      }
      if (sum >= best) continue;
      best = sum;
      for (int id : ord) hub[id].seat = got[id].seat, hub[id].rows = got[id].rows, hub[id].plate = got[id].plate, hub[id].from = got[id].e ? lv[got[id].e].k : 0;
    }
  }
  // The hubs at the two ends of a line; one that ends in a loop (7bis) has its end half way round.
  std::pair<int, int> termini(int line, float *s = nullptr, const Path **at_ = nullptr) const {
    std::pair<int, int> r{-1, -1};
    for (auto &t : path) {
      if (t.line != line) continue;
      const bool loop = t.side && len(t.p.front() - t.p.back()) < .1f;
      if (t.side && !loop) continue;
      float near_ = 1e9f;
      for (auto &g : t.pin) {
        if (!loop && fabsf(g.second - t.a) < 1e-3f) r.first = g.first;
        if (!loop && fabsf(g.second - t.b) < 1e-3f) r.second = g.first;
        if (loop && fabsf(g.second - t.d.back() * .5f) < near_) {
          near_ = fabsf(g.second - t.d.back() * .5f), r.second = g.first;
          if (s) *s = g.second, *at_ = &t;
        }
      }
    }
    return r;
  }
  void ends() {  // the number of a line at its ends
    struct Own {
      const char *line, *stop;
      float x, y, dx, dy;
    };  // where the way straight on is taken
    static const Own own[] = {{"1", "nation", 28, 12, 1, 0},          {"A", "nation", 28, 13, 1, .25f},       {"2", "nation", 28, 9.2f, 1, 0},      {"6", "nation", 28, 15.2f, 1, 0},
                              {"6", "charlesdegaulleetoile", -22, -3.9f, -1, .1f}, {"A", "charlesdegaulleetoile", -20.6f, -5, 0, -1}, {"3", "gambetta", 25, -1, -1, -.08f}, {"3bis", "gambetta", 25, -1, -.2f, -1},
                              {"3bis", "portedeslilas", 29, -5.2f, 1, 0}, {"11", "portedeslilas", 29, -6, 0, -1},   {"11", "telegraphe", 27, -6, 0, -1},   {"11", "chatelet", 4, 5, 0, 1},               {"5", "placeditalie", 8.7f, 21.3f, .8f, .6f},
                              {"7bis", "louisblanc", 13, -9, 0, 1},   {"10", "garedausterlitz", 15, 15, 1, 0},  {"14", "maisonblanche", 8.3f, 25.7f, .8f, .6f}};
    for (auto &t : path) {
      if (t.side) continue;
      for (int e = 0; e < 2; e++) {
        const float s = e ? t.b : t.a;
        const vec2 p = t.at(s), q = t.at(e ? s - .2f : s + .2f);
        Badge b{t.line, p, norm(p - q), false};
        std::string who;
        float round_ = 0;
        const Path *loop = nullptr;
        const auto z = termini(t.line, &round_, &loop);
        if (const int i = e ? z.second : z.first; i >= 0) who = key(hub[i].name), hub[i].stops++, b.big = hub[i].line.size() > 1;
        if (e && loop) b.p = loop->at(round_), b.dir = {1, 0};
        for (auto &o : own)
          if (!strcmp(o.line, gMetro.line[t.line].name) && who == o.stop) b.p = {o.x, o.y}, b.dir = {o.dx, o.dy};
        badge.push_back(b);
      }
    }
  }
  void build(float k) {
    const auto t0 = std::chrono::steady_clock::now();
    if (!ready) {
      lay();
      ends();
      ground();
      fills = (int)vb.size();
      for (auto &t : path) {
        t.first = (int)vb.size();
        const vec4 c = Ink::C(gMetro.line[t.line].col);
        const Run r = t.run();
        for (size_t i = 0; i + 1 < r.p.size(); i++)
          for (int f = 0; f < 3; f++)
            for (int k_ : {0, 1, 2, 0, 2, 3}) {
              const size_t j = i + (k_ == 1 || k_ == 2);
              const float s = f == 0 ? (k_ > 1 ? -1.f : 1.f) : f == 1 ? 1.f : -1.f;
              put(r.p[j], r.n[j] * s, r.lane[j] * s, 1, f == 0 ? -.5f : k_ > 1 ? .5f : -.5f, c);
            }
        t.count = (int)vb.size() - t.first;
      }
    }
    fitK = k;
    for (auto &h : hub) h.plate = false;
    const auto t1 = std::chrono::steady_clock::now();
    letter();
    part = std::chrono::duration<float, std::milli>(std::chrono::steady_clock::now() - t1).count();
    cost = std::chrono::duration<float, std::milli>(std::chrono::steady_clock::now() - t0).count();
    if (ready) return;
    ready = true;
    prog = makeProg("transport map", VS_TRANSIT, FS_TRANSIT, "", false, false);
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, vb.size() * sizeof(V), vb.data(), GL_STATIC_DRAW);
    size_t o = 0;
    for (int i = 0; i < 3; i++) {
      glEnableVertexAttribArray(i);
      glVertexAttribPointer(i, i < 2 ? 2 : 3, GL_FLOAT, 0, sizeof(V), (void *)o);
      o += (i < 2 ? 2 : 3) * 4;
    }
    glEnableVertexAttribArray(3);
    glVertexAttribPointer(3, 4, GL_UNSIGNED_BYTE, 1, sizeof(V), (void *)o);
    std::vector<V>().swap(vb);
  }

  // ---- looking at it ----
  struct Me {  // the player: where he is, which way he looks, and the line and the place on its ring when he sits in a train
    vec3 p{0, 0, 0};
    float heading = 0;
    int line = -1;
    float s = 0;
  };
  static constexpr float FOOT = 46;  // the strip with the keys
  vec2 at{0, 0}, cur{0, 0}, grabAt{0, 0}, grabLook{0, 0};
  float mag = 13, magTo = 13, builtW = 0, clock = 0, drawn = 0;  // drawn: what the clock said at the last picture
  bool drag = false, moved = false, aimed = false, fresh = true;  // fresh: not yet drawn since then. aimed: he has moved the cursor since the map was opened; before that it points at nothing
  int lit = -1, held = -1, over = -1;  // the line under the pointer in the legend, the one clicked there, the station under the pointer
  int pinHub = -1;
  vec3 pinAt{0, 0, 0};
  static bool idle() {  // does no line run?
    for (auto &l : gMetro.line)
      if (l.trains > 0) return false;
    return true;
  }
  bool slim() const { return ink.W < 1060; }
  float side() const { return slim() ? 86.f : 246.f; }  // the legend: on narrow windows the numbers alone
  vec2 mid() const { return {(ink.W - side()) * .5f, (ink.H - FOOT) * .5f}; }
  float fit() const { return std::min((ink.W - side() - 10) / (X1 - X0), (ink.H - FOOT - 8) / (Y1 - Y0)); }
  vec2 to(vec2 p) const { return (p - at) * mag + mid(); }
  vec2 back(vec2 q) const { return (q - mid()) * (1 / mag) + at; }
  void ask() {  // worked out once, and again only when the shape of the window has changed
    if (ready && builtW == ink.W) return;
    builtW = ink.W;
    build(fit());
    mag = magTo = fit();
    keep();
  }
  void enter() {
    magTo = mag = fit();
    drag = aimed = false;
    fresh = true;
    held = lit = over = -1;
    at = {(X0 + X1) * .5f, (Y0 + Y1) * .5f};
    cur = mid();
  }
  vec2 keep() {  // holds the window on the map; returns by how much it was pushed back
    const vec2 was = at, h = {(ink.W - side()) * .5f / mag, (ink.H - FOOT) * .5f / mag};
    const float g = sat((mag / fit() - 1) * 3), x0 = X0 - 3.5f * g, x1 = X1 + 3.5f * g, y0 = Y0 - 1.5f * g, y1 = Y1 + 1.5f * g;  // some room round it, but seen as a whole it lies in the middle
    at.x = x1 - x0 < 2 * h.x ? (X0 + X1) * .5f : clampf(at.x, x0 + h.x, x1 - h.x);
    at.y = y1 - y0 < 2 * h.y ? (Y0 + Y1) * .5f : clampf(at.y, y0 + h.y, y1 - h.y);
    return was - at;
  }
  vec2 onPlan(vec3 p) const {  // from the city to the plan: as the stations round about have moved
    auto flat_ = [](vec3 q) { return vec2{q.x / 165, 5.5f + q.z / 187}; };
    vec2 sum{0, 0};
    float w = 0;
    for (auto &s : spot) {
      const float x = s.real.x - p.x, z = s.real.z - p.z, d = x * x + z * z + 60, k = 1 / (d * d);
      sum = sum + (s.p - flat_(s.real)) * k, w += k;
    }
    return flat_(p) + (w > 0 ? sum * (1 / w) : vec2{0, 0});
  }
  vec2 whereIs(const Me &me, const Look &l) const {  // in canvas units, not yet moved to where the window looks
    if (me.line >= 0 && me.line < (int)gMetro.line.size()) {
      const auto &q = gMetro.line[me.line].stop;
      const RailPath &tr = gMetro.line[me.line].tr;
      for (size_t i = 0; i < q.size(); i++) {
        const MetroStop &a = q[i], &b = q[(i + 1) % q.size()];
        const float L = tr.wrap(b.s - a.s), u = tr.wrap(me.s - a.s);
        if (u > L) continue;
        const int ha = hubOf(a.station), hb = hubOf(b.station);
        for (auto &t : path)
          if (t.line == me.line && t.pin.count(ha) && t.pin.count(hb)) {
            vec2 n;
            float lane;
            const float A = t.pin.at(ha), B = t.pin.at(hb), round_ = t.side && B < A && len(t.p.front() - t.p.back()) < .1f ? t.d.back() : 0;  // a loop is ridden one way, on over its beginning
            const vec2 p = t.at(lerp(A, B + round_, u / std::max(1.f, L)), &n, &lane);
            return p * l.k + n * (lane * l.pitch);
          }
      }
    }
    return onPlan(me.p) * l.k;
  }
  // Is this in the catacombs and not in the metro? Asked of the metro's own plan, as soon as that can tell them apart.
  template <class M> static auto bones_(const M &m, vec3 p, int) -> decltype(m.catacomb(p)) { return m.catacomb(p); }
  template <class M> static bool bones_(const M &, vec3, long) { return false; }
  static bool bones(vec3 p) { return bones_(gMetro, p, 0); }
  int hubOf(int station) const {
    const std::string k = key(called(station));
    for (size_t i = 0; i < hub.size(); i++)
      if (key(hub[i].name) == k) return (int)i;
    return -1;
  }
  vec3 wayIn(int h, vec3 from) const {  // the nearest of its entrances, or the station itself
    vec3 o = hub[h].real;
    float best = 1e9f;
    for (auto &m : gMetro.mouth) {
      vec3 q{(m.x0 + m.x1) * .5f, 0, (m.z0 + m.z1) * .5f};
      q.y = -4 + terrainY(q.x, q.z);
      if (bones(q)) continue;
      int near_ = -1;
      float d = 400;
      for (auto &s : spot)
        if (const float e = len(flat(s.real - q)); e < d) d = e, near_ = s.hub;
      if (near_ == h && len(flat(q - from)) < best) best = len(flat(q - from)), o = q;
    }
    return o;
  }
  int under(vec2 c) const {  // the station there
    const Look l = look(mag);
    int b = -1;
    float d = 11;
    if (c.x > ink.W - side() || c.y > ink.H - FOOT) return -1;
    for (size_t i = 0; i < hub.size(); i++) {
      if (hub[i].spot.empty()) continue;
      const auto s = shape(hub[i], l);
      const float r = radius(hub[i], l);
      for (size_t k = 0; k < s.size(); k++) {
        const vec2 a = s[k] + to({0, 0}), e = s[std::min(k + 1, s.size() - 1)] - s[k];
        const float t = sat(dot(c - a, e) / std::max(1e-3f, dot(e, e))), v = len(c - a - e * t) - r;
        if (v < d) d = v, b = (int)i;
      }
    }
    return b;
  }
  // The rows of the legend.
  Box row(int l) const {
    const float x = ink.W - side(), n = (float)gMetro.line.size();
    if (slim()) return {x + 8 + (l % 2) * 36, 20 + (l / 2) * 40.f, x + 42 + (l % 2) * 36, 58 + (l / 2) * 40.f};
    const float h = std::min(30.f, (ink.H - FOOT - 78 - 84) / n);
    return {x + 10, 78 + l * h, ink.W - 10, 78 + (l + 1) * h};
  }
  // One frame of handling it, as with the other map. Returns 1 when a pin was set, 2 when it was taken away.
  int steer(float dt, vec2 mv, float zm, float wheel, vec2 mouse, bool mouseMoved, bool press, bool click, bool ok, const Me *find, bool pinOn, vec3 pin, vec3 *out) {
    ask();
    clock += dt;
    const float lo = fit(), hi = lo * TOP;
    magTo = clampf(magTo * expf(zm * 1.7f * dt + wheel * .12f), lo, hi);
    if (mouseMoved) cur = mouse;
    const vec2 was = back(cur);
    mag = fabsf(mag - magTo) < .002f * magTo ? magTo : damp(mag, magTo, 12, dt);
    at = at + (was - back(cur));  // zooms about the cursor
    if (find) {
      magTo = std::max(magTo, lo * 2.6f), mag = magTo;
      const Look l = look(mag);
      at = whereIs(*find, l) * (1 / mag);
      cur = mid();
    }
    keep();
    if (len(mv) > 0) {  // the map moves; at its edge the cursor goes on, and comes back to the middle first
      const float step = dt * 560;
      const vec2 m = mid();
      vec2 go = mv * step;
      for (int i = 0; i < 2; i++) {
        float &c = i ? cur.y : cur.x, g = i ? go.y : go.x;
        const float o = i ? m.y : m.x;
        if (g * (o - c) > 0) c += clampf(g, -fabsf(o - c), fabsf(o - c)), (i ? go.y : go.x) = 0;
      }
      at = at + go * (1 / mag);
      const vec2 rest = keep() * mag;
      cur = cur + rest;
    }
    cur = {clampf(cur.x, 0, ink.W), clampf(cur.y, 0, ink.H)};
    if (press && !drag) drag = true, moved = false, grabAt = cur, grabLook = at;
    if (!press) drag = false;
    if (drag) {
      if (len(cur - grabAt) > 5) moved = true;
      if (moved && grabAt.x < ink.W - side()) at = grabLook - (cur - grabAt) * (1 / mag), keep();  // not by the legend
    }
    aimed |= mouseMoved || press || click || find || len(mv) > 0 || zm != 0 || wheel != 0;
    lit = -1;
    for (int l = 0; l < (int)gMetro.line.size(); l++)
      if (const Box b = row(l); cur.x >= b.x0 && cur.x < b.x1 && cur.y >= b.y0 && cur.y < b.y1) lit = l;
    over = !aimed || (drag && moved) ? -1 : under(cur);
    if (!((click && !moved) || ok)) return 0;
    if (lit >= 0) return held = held == lit ? -1 : lit, 0;
    if (over < 0) return held = -1, 0;
    if (pinOn && over == pinHub && len(flat(pin - pinAt)) < 1) return pinHub = -1, 2;
    pinHub = over;
    return *out = pinAt = wayIn(over, hero.p), 1;
  }

  // ---- drawing it ----
  static vec4 mix(vec4 a, vec4 b, float t) { return {lerp(a.x, b.x, t), lerp(a.y, b.y, t), lerp(a.z, b.z, t), lerp(a.w, b.w, t)}; }
  static void sign(int l, vec2 q, float r, float a = 1) {  // the number of a line: a disc, for the RER a square
    const MetroLine &m = gMetro.line[l];
    const vec4 c = Ink::C(m.col, a), t = Ink::C(m.ink, a);
    if (m.wide())
      ink.box(q.x - r * .94f, q.y - r * .94f, r * 1.88f, r * 1.88f, r * .42f, c);
    else
      ink.disc(q.x, q.y, r, c);
    if (strlen(m.name) > 2) {  // 3bis
      ink.text(FN_CAPS, r * 1.32f, q.x - r * .47f, q.y - r * .02f, t, std::string(m.name, 1), 0);
      ink.text(FN_CAPS, r * .74f, q.x + r * .36f, q.y + r * .15f, t, m.name + 1, 0);
    } else
      ink.text(FN_CAPS, r * (strlen(m.name) > 1 ? 1.32f : 1.5f), q.x, q.y, t, m.name, 0);
  }
  void marker(const Hub &h, const Look &l, vec2 o, float fade, bool hot) const {
    const bool big = h.line.size() > 1;
    bool runs = false;
    for (int j : h.line) runs |= gMetro.line[j].trains > 0;
    const float r = radius(h, l) * (runs ? 1 : .86f), e = r * (big ? .30f : .36f);
    const vec4 dark = mix(mix(Ink::C(DARK), Ink::C(TOWN), runs ? 0 : .42f), Ink::C(TOWN), fade), white = Ink::C(0xffffff);
    const auto s = shape(h, l);
    if (hot) {
      const vec4 c = Ink::C(Ink::CAB);
      if (s.size() == 1) ink.disc(s[0].x + o.x, s[0].y + o.y, r + 3.4f, c);
      for (size_t i = 0; i + 1 < s.size(); i++) capsule(s[i] + o, s[i + 1] + o, r + 3.4f, c);
    }
    if (s.size() == 1) return ink.disc(s[0].x + o.x, s[0].y + o.y, r, white, e, dark);
    for (int pass = 0; pass < 2; pass++)
      for (size_t i = 0; i + 1 < s.size(); i++) capsule(s[i] + o, s[i + 1] + o, pass ? r - e : r, pass ? white : dark);
  }
  static void capsule(vec2 a, vec2 b, float r, vec4 c) {
    const vec2 m = (a + b) * .5f, d = b - a;
    const float L = len(d) * .5f + r;
    if (fabsf(d.x) < .01f) return ink.box(m.x - r, m.y - L, 2 * r, 2 * L, r, c);
    if (fabsf(d.y) < .01f) return ink.box(m.x - L, m.y - r, 2 * L, 2 * r, r, c);
    Ink::Turn t(ink, m.x, m.y, atan2f(d.y, d.x));
    ink.box(m.x - L, m.y - r, 2 * L, 2 * r, r, c);
  }
  void lines(const Look &l, vec2 o, int only) {
    ink.flush();
    glBindFramebuffer(GL_FRAMEBUFFER, ink.fb);
    glViewport(0, 0, ink.pw, ink.ph);
    glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    prog.use();
    prog.v2("uScr", ink.W, ink.H);
    prog.v2("uO", o.x, o.y);
    prog.f("uK", l.k);
    prog.f("uPx", ink.px);
    prog.f("uPitch", l.pitch);
    glBindVertexArray(vao);
    auto pass = [&](int first, int n, float half, unsigned tint, float mix_) {
      prog.f("uHalf", half);
      prog.v3("uTint", rgb(tint));
      prog.f("uMix", mix_);
      glDrawArrays(GL_TRIANGLES, first, n);
    };
    pass(0, fills, 0, TOWN, only >= 0 ? .5f : 0);
    // those that do not run yet lie below the others, the RER below the metro, the one pointed at on top
    for (int turn = 0; turn < 5; turn++)
      for (auto &t : path) {
        const MetroLine &m = gMetro.line[t.line];
        const bool runs = m.trains > 0;
        if (turn != (t.line == only ? 4 : (runs ? 2 : 0) + !m.wide())) continue;
        const float half = l.w * .5f * (m.wide() ? 1.3f : 1) * (runs ? 1 : t.line == only ? .85f : .62f), fade = t.line == only ? (runs ? 0 : .12f) : only >= 0 ? .84f : runs ? 0 : .42f;
        pass(t.first, t.count, half + (l.pitch - l.w) * .85f, TOWN, 1);
        pass(t.first, t.count, half, TOWN, fade);
        if (m.wide()) pass(t.first, t.count, half * .26f, 0xffffff, .88f);
      }
    glDisable(GL_BLEND);
  }
  void draw(const Me &me, bool pinOn, vec3 pin, float shown) {
    ask();
    const float W_ = ink.W, H = ink.H, sw = side();
    const Look l = look(mag);
    const vec2 o = mid() - at * mag;
    const int only = lit >= 0 ? lit : held;
    ink.box(0, 0, W_, H, 0, Ink::C(LAND));
    lines(l, o, only);
    const Box win{-20, -20, W_ - sw + 20, H - FOOT + 20};
    // stations, numbers, names
    auto lights = [&](const Hub &h) { return only < 0 || std::find(h.line.begin(), h.line.end(), only) != h.line.end(); };
    auto seen = [&](const Hub &h, float m) {
      const vec2 c = h.p * mag + o;
      return !h.spot.empty() && c.x > win.x0 - m && c.y > win.y0 - m && c.x < win.x1 + m && c.y < win.y1 + m;
    };
    std::vector<float> vis(hub.size(), 0);
    const float step = clampf(clock - drawn, 0, .1f) * 7;
    for (size_t i = 0; i < hub.size(); i++) {  // names come and go in time and not with the scale, or he could stop where they are half there
      const float to_ = mag >= hub[i].from * .999f ? 1.f : 0.f;
      hub[i].fade = fresh ? to_ : clampf(to_, hub[i].fade - step, hub[i].fade + step);
      vis[i] = seen(hub[i], 260) ? hub[i].fade * (lights(hub[i]) ? 1 : .2f) : 0;
    }
    fresh = false, drawn = clock;
    if (only >= 0) {  // a line that is pointed at tells more of its stations, as far as they do not cover each other
      std::vector<Box> had;
      auto body_ = [&](const Hub &h, const Box &b) { return Box{h.p.x * mag + b.x0, h.p.y * mag + b.y0, h.p.x * mag + b.x1, h.p.y * mag + b.y1}; };
      for (int turn = 0; turn < 2; turn++)
        for (size_t i = 0; i < hub.size(); i++) {
          if (!seen(hub[i], 260) || !lights(hub[i]) || (vis[i] >= 1) != !turn) continue;
          const Box b = body_(hub[i], box(hub[i], l, hub[i].seat, hub[i].rows));
          bool ok = true;
          for (auto &q : had) ok &= !q.hits({b.x0 - 5, b.y0 - 4, b.x1 + 5, b.y1 + 4});
          for (size_t j = 0; j < hub.size() && ok && turn; j++) ok = j == i || hub[j].spot.empty() || !lights(hub[j]) || !b.hits(body_(hub[j], body(hub[j], l)));
          if (ok) had.push_back(b), vis[i] = 1;
        }
      for (size_t i = 0; i < hub.size(); i++)  // the pale ones of the other lines make way
        if (vis[i] > 0 && !lights(hub[i])) {
          const Box b = body_(hub[i], box(hub[i], l, hub[i].seat, hub[i].rows));
          for (auto &q : had)
            if (q.hits({b.x0 - 5, b.y0 - 3, b.x1 + 5, b.y1 + 3})) vis[i] = 0;
        }
    }
    std::vector<Box> cover;  // the names that are to be seen
    for (size_t i = 0; i < hub.size(); i++)
      if (vis[i] > .1f) {
        const Box b = box(hub[i], l, hub[i].seat, hub[i].rows);
        const vec2 c = hub[i].p * mag + o;
        cover.push_back({c.x + b.x0, c.y + b.y0, c.x + b.x1, c.y + b.y1});
      }
    // names of the land, faint
    struct Soft {
      const char *s;
      float x, y, rot, size, from;
      unsigned col;
    };
    static const Soft SOFT_[] = {{"LA SEINE", 12.7f, 13.55f, 0, 9.5f, 0, 0x7aabc0},             {"LA SEINE", -5.3f, 5.3f, PI / 4, 9, 1.4f, 0x7aabc0}, {"LA SEINE", -31.3f, 15.1f, -.68f, 9.5f, 0, 0x7aabc0},
                                 {"BOIS DE|BOULOGNE", -32.9f, -3.4f, 0, 9.5f, 0, 0x8fae74},  {"BOIS DE|VINCENNES", 32.4f, 18.4f, 0, 9.5f, 0, 0x8fae74}, {"JARDIN DU|LUXEMBOURG", -1.9f, 13.7f, 0, 7, 2.2f, 0x8aa86f},
                                 {"BUTTES-|CHAUMONT", 19.5f, -11, 0, 7, 2.2f, 0x8aa86f},     {"PERE|LACHAISE", 25.4f, 2.7f, 0, 7, 2.2f, 0x98a884}, {"PARC|MONTSOURIS", 1.9f, 25.5f, 0, 7, 1.8f, 0x8aa86f},
                                 {"JARDIN DES|PLANTES", 11.3f, 16.6f, 0, 6, 3.4f, 0x8aa86f}, {"CHAMP|DE MARS", -20.5f, 5.1f, 0, 6, 2.6f, 0x8aa86f}, {"PARC DE|LA VILLETTE", 20.9f, -18.6f, 0, 7, 1.8f, 0x8aa86f},
                                 {"TUILERIES", -7.1f, 2.15f, PI / 4, 6, 2.6f, 0x8aa86f},     {"CIMETIERE|MONTPARNASSE", -5.9f, 18.4f, 0, 6, 3, 0x98a884}};
    for (auto &q : SOFT_) {
      const float z = powf(mag / fit(), .5f);
      float a = q.from > 0 ? sat((mag / fit() / q.from - 1) * 8) : 1;
      const vec2 c = vec2{q.x, q.y} * mag + o;
      if (a <= 0 || c.x < 0 || c.y < 0 || c.x > win.x1 || c.y > win.y1) continue;
      Ink::Turn t(ink, c.x, c.y, q.rot);
      Ink::Fx f;
      f.track = .1f;
      const char *bar = strchr(q.s, '|');
      const std::string s0 = bar ? std::string(q.s, bar) : q.s, s1 = bar ? bar + 1 : "";
      const float sz = q.size * z, half = std::max(ink.width(FN_BODY, sz, s0, .1f), ink.width(FN_BODY, sz, s1, .1f)) * .5f, high = sz * (bar ? 1.1f : .55f);
      const vec2 dir{cosf(q.rot), sinf(q.rot)}, ext{fabsf(dir.x) * half + fabsf(dir.y) * high, fabsf(dir.y) * half + fabsf(dir.x) * high};
      a *= sat(std::min({c.x - ext.x, c.y - ext.y, W_ - sw - c.x - ext.x, H - FOOT - c.y - ext.y}) / 8);  // whole or not at all
      for (auto &n : cover)
        for (int k = -2; k < 3; k++) {
          const vec2 m = c + dir * (half * k * .5f);
          if (n.hits({m.x - high, m.y - high, m.x + high, m.y + high})) a = 0;
        }
      if (a <= 0) continue;
      ink.text(FN_BODY, sz, c.x, c.y - (bar ? sz * .52f : 0), Ink::C(q.col, a), s0, 0, f);
      if (bar) ink.text(FN_BODY, sz, c.x, c.y + sz * .52f, Ink::C(q.col, a), s1, 0, f);
    }
    for (int big = 0; big < 2; big++)
      for (size_t i = 0; i < hub.size(); i++)
        if ((hub[i].line.size() > 1) == (big > 0) && seen(hub[i], 60)) marker(hub[i], l, o, lights(hub[i]) ? 0 : .8f, (int)i == over);
    for (auto &b : badge) {
      const vec2 q = b.at(l) + o;
      if (q.x < win.x0 || q.y < win.y0 || q.x > win.x1 || q.y > win.y1) continue;
      const bool runs = gMetro.line[b.line].trains > 0, on = only < 0 || only == b.line;
      if (on) ink.disc(q.x, q.y, l.rb + 1.3f, Ink::C(TOWN));  // a pale one must not cut the line that is pointed at
      sign(b.line, q, l.rb, (on ? 1.f : .16f) * (runs ? 1 : .62f));
    }
    for (int pass = 0; pass < 3; pass++)
      for (size_t i = 0; i < hub.size(); i++) {
        const Hub &h = hub[i];
        const float a = vis[i];
        if (a <= 0) continue;
        int align;
        const Box b = box(h, l, h.seat, h.rows, &align);
        const vec2 c = h.p * mag + o;
        const float f = letters(h, l), x = align < 0 ? b.x0 + 1 : align > 0 ? b.x1 - 1 : (b.x0 + b.x1) * .5f, y = (b.y0 + b.y1) * .5f;
        if (c.x + b.x0 > win.x1 || c.x + b.x1 < win.x0 || c.y + b.y0 > win.y1 || c.y + b.y1 < win.y0) continue;
        if (pass == 0) {
          if (h.plate) ink.box(c.x + b.x0 - 1.5f, c.y + b.y0 - 1, b.x1 - b.x0 + 3, b.y1 - b.y0 + 2, 3, Ink::C(TOWN, .86f * a));
          continue;
        }
        Ink::Fx fx;
        if (pass == 1) fx.ol = 1.5f, fx.oc = Ink::C(TOWN, .9f);
        const vec4 col = pass == 1 ? Ink::C(TOWN, a) : Ink::C(h.line.size() > 1 ? NAVY : SOFT, a);
        for (int r = 0; r < h.rows; r++) ink.text(FN_BODY, f, c.x + x, c.y + y + (h.rows > 1 ? (r - .5f) * f * .96f : 0), col, h.rows > 1 ? h.row[r] : h.name, align, fx);
      }
    {  // the player
      const vec2 q = whereIs(me, l) + o;
      const float u = fmodf(clock, 1.5f) / 1.5f;
      if (q.x < W_ - sw + 20) {
        ink.ring(q.x, q.y, 9 + 17 * u, 2.4f, Ink::C(0xe2401c, .8f * (1 - u)));
        Ink::Fx f;
        f.ol = 2.6f, f.oc = Ink::C(0xffffff), f.drop = 1.6f;
        ink.icon(IC_ARROW, q.x, q.y, 23, Ink::C(0xe2401c), f, me.heading + PI / 2);
      }
    }
    if (pinOn) {
      const vec2 q = (pinHub >= 0 && len(flat(pin - pinAt)) < 1 ? hub[pinHub].p : onPlan(pin)) * mag + o;
      Ink::Fx f;
      f.ol = 2, f.oc = Ink::C(0xffffff), f.drop = 1.6f;
      if (q.x < W_ - sw + 20) ink.icon(IC_PIN, q.x, q.y - 14, 28, Ink::C(0xd81f7a), f);
    }
    legend(only);
    ink.box(0, H - FOOT, W_, FOOT, 0, Ink::C(Ink::NIGHT));  // nothing of the pale map may shine through
    float x = 28;
    const float y = H - 23;
    struct K {
      const char *k, *d;
    };
    for (auto &e : {K{"T", "City map"}, K{"W A S D", "Move"}, K{"Q E", "Zoom"}, K{"ENTER", pinOn && over >= 0 && over == pinHub ? "Remove pin" : "Pin at a station"}, K{"R", "Find me"}, K{"M", "Back"}}) {
      x += ink.keys(x, y, e.k, 13) + 8;
      ink.text(FN_BODY, 16, x, y, Ink::C(Ink::PAPER), e.d);
      x += ink.width(FN_BODY, 16, e.d) + 24;
    }
    for (int i = 0; i < 4; i++) {
      const vec2 d{i == 0 ? 1.f : i == 1 ? -1.f : 0.f, i == 2 ? 1.f : i == 3 ? -1.f : 0.f};
      ink.line(cur + d * 8.f, cur + d * 20.f, 4.6f, Ink::C(0xffffff, .9f));
      ink.line(cur + d * 9.f, cur + d * 19.f, 2.2f, Ink::C(Ink::NIGHT));
    }
    if (over >= 0) card(hub[over]);
    if (shown < 1) ink.box(0, 0, W_, H, 0, Ink::C(Ink::NIGHT, 1 - shown));
  }
  void card(const Hub &h) const {  // the station under the cursor
    std::vector<int> go, later;
    for (int j : h.line) (gMetro.line[j].trains > 0 ? go : later).push_back(j);
    std::vector<std::string> t;
    auto list = [&](const std::vector<int> &v) {
      std::string s;
      for (size_t i = 0; i < v.size(); i++) s += (i ? i + 1 == v.size() ? " and " : ", " : "") + std::string(gMetro.line[v[i]].wide() ? "RER " : "") + gMetro.line[v[i]].name;
      return s;
    };
    if (h.line.size() > 1) t.push_back("Change here between " + std::string(gMetro.line[h.line[0]].wide() ? "" : "lines ") + list(h.line));
    if (!later.empty()) t.push_back(later.size() == h.line.size() ? (h.line.size() > 1 ? "These lines open later" : "This line opens later") : std::string(later.size() > 1 ? "Lines " : "Line ") + list(later) + (later.size() > 1 ? " open later" : " opens later"));
    if (t.empty()) t.push_back("No other line stops here");
    const float r = 11;
    float w = std::max(ink.width(FN_CAPS, 18, h.name), h.line.size() * (2 * r + 5.f));
    for (auto &s : t) w = std::max(w, ink.width(FN_BODY, 13.5f, s));
    w += 28;
    const float H = 68 + t.size() * 17.f, x = clampf(cur.x + 24, 8, ink.W - side() - w - 8), y = cur.y + 26 + H > ink.H - FOOT - 8 ? cur.y - H - 22 : cur.y + 26;
    ink.shade(x - 2, y, w + 4, H + 5, 9, 8, Ink::C(0, .32f));
    ink.box(x, y, w, H, 8, Ink::C(Ink::NIGHT));
    ink.text(FN_CAPS, 18, x + 14, y + 19, Ink::C(Ink::CAB), h.name);
    for (size_t i = 0; i < h.line.size(); i++) {
      const bool runs = gMetro.line[h.line[i]].trains > 0;
      sign(h.line[i], {x + 14 + r + i * (2 * r + 5.f), y + 45}, r, runs ? 1 : .5f);
    }
    for (size_t i = 0; i < t.size(); i++) ink.text(FN_BODY, 13.5f, x + 14, y + 71 + i * 17.f, Ink::C(Ink::PAPER), t[i]);
  }
  void legend(int only) const {
    const float W_ = ink.W, H = ink.H - FOOT, sw = side(), x = W_ - sw;
    ink.side(x - 14, 0, 14, H, Ink::C(0, 0), Ink::C(0x2a2418, .16f));
    ink.box(x, 0, sw, H, 0, Ink::C(0xfdfbf4));
    if (!slim()) {
      Ink::Turn tr(ink, x + 20, 40, -.03f);
      ink.brush(x + 6, 10, sw - 18, 54, Ink::C(Ink::CAB), .37f, .98f);
      ink.text(FN_STEN, 34, x + 22, 38, Ink::C(Ink::NIGHT), "TRANSPORT", -1);
    }
    for (int l = 0; l < (int)gMetro.line.size(); l++) {
      const MetroLine &m = gMetro.line[l];
      const Box b = row(l);
      const bool runs = m.trains > 0;
      const float y = (b.y0 + b.y1) * .5f, a = only >= 0 && only != l ? .3f : runs ? 1.f : .62f;
      if (only == l) ink.box(b.x0, b.y0 + .5f, b.x1 - b.x0, b.y1 - b.y0 - 1, 6, Ink::C(0xffe9ae));
      if (slim()) {
        sign(l, {(b.x0 + b.x1) * .5f, y}, 14, a);
        continue;
      }
      sign(l, {b.x0 + 16, y}, 10.6f, a);
      const auto z = termini(l);
      const vec4 c = Ink::C(NAVY, a);
      if (z.first >= 0 && z.second >= 0)
        for (int i = 0; i < 2; i++) ink.fit(FN_BODY, 12.2f, b.x0 + 35, y + (i ? 6.6f : -6.2f), c, hub[i ? z.second : z.first].name, b.x1 - b.x0 - 40, -1);
    }
    if (slim()) return;
    const float kx = x + 26, ky = H - 70;
    const vec4 navy = Ink::C(NAVY);
    ink.box(x + 14, ky - 13, sw - 28, 1.2f, 0, Ink::C(0xd9d3c2));
    capsule({kx - 6, ky + 2}, {kx + 6, ky + 2}, 6, Ink::C(DARK));
    capsule({kx - 6, ky + 2}, {kx + 6, ky + 2}, 4, Ink::C(0xffffff));
    ink.text(FN_BODY, 13, x + 45, ky + 2, navy, "Change of line", -1);
    Ink::Fx f;
    f.ol = 1.6f, f.oc = Ink::C(0xffffff);
    ink.icon(IC_ARROW, kx, ky + 22, 16, Ink::C(0xe2401c), f);
    ink.text(FN_BODY, 13, x + 45, ky + 22, navy, "You are here", -1);
    if (!shut.empty()) {
      ink.box(kx - 12, ky + 41, 24, 2.8f, 1.4f, mix(Ink::C(NAVY), Ink::C(TOWN), .42f));
      ink.text(FN_BODY, 13, x + 45, ky + 42, navy, "Thin and pale: opens later", -1);
    }
  }
};
static Transit gTransit;
