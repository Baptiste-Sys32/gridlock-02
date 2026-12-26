// ============================================================================
//  PARIS: WHERE THE LANDMARKS STAND
//     Places, the way they face, and the ground they need. What they look like
//     is in paris/sights/, the tools to build them with in paris/sight.inc.
//     Positions and outer measures follow published figures; the shapes are
//     modelled for this game.
// ============================================================================
struct Site {
  enum Id { EIFFEL, ARC, NOTRE_DAME, LOUVRE, CONCORDE, SACRE_COEUR, OPERA, INVALIDES, PANTHEON, POMPIDOU, GRAND_PALAIS, MONTPARNASSE, BASTILLE, REPUBLIQUE, GARE_NORD, GARE_EST, GARE_LYON, TROCADERO,
    FUNICULAR, LUXEMBOURG, TUILERIES, LACHAISE, DENFERT, HOTEL_DE_VILLE, MADELEINE, JUSTICE, ORSAY, LIBRARY, SAINT_JACQUES, VENDOME, WINDMILL, SAINT_SULPICE, ASSEMBLY, SAINT_EUSTACHE,
    PALAIS_ROYAL, INSTITUT, AUSTERLITZ, SAINT_LAZARE, BERCY, DEFENSE, VOSGES, GARE_MONTPARNASSE, SITES };
  // The frame of a landmark: x to the right of somebody who stands before its front and looks at it, y up from the pavement, z out of the front
  // towards him. bearing: the compass direction in which the front looks.
  struct Part {
    vec2 lo, hi;  // a piece that is loaded by itself, in that frame
  };
  typedef std::vector<vec2> Outline;
  const char *name;
  double lat, lon;
  float bearing;
  std::vector<Part> part;
  std::vector<Outline> plot, foot;  // no ordinary houses here; nothing at all here, neither trees nor street furniture
  vec2 at, r, f;                    // in the world: its middle, the way to the right, the way out of the front
  vec2 world(vec2 l) const { return at + r * l.x + f * l.y; }
  vec2 local(vec2 w) const { return {dot(w - at, r), dot(w - at, f)}; }
  static bool in(const Outline &o, vec2 p) {
    bool c = false;
    for (size_t i = 0, j = o.size() - 1; i < o.size(); j = i++)
      if ((o[i].y > p.y) != (o[j].y > p.y) && p.x < (o[j].x - o[i].x) * (p.y - o[i].y) / (o[j].y - o[i].y) + o[i].x) c = !c;
    return c;
  }
  static Outline box(float x0, float z0, float x1, float z1) { return {{x0, z0}, {x1, z0}, {x1, z1}, {x0, z1}}; }
};
static const std::vector<Site> &sites() {
  static const std::vector<Site> all = [] {
    auto B = Site::box;
    std::vector<Site> v(Site::SITES);
    auto put = [&](int id, const char *name, double lat, double lon, float bearing, std::vector<Site::Part> part, std::vector<Site::Outline> plot, std::vector<Site::Outline> foot) {
      Site &s = v[id];
      s.name = name, s.lat = lat, s.lon = lon, s.bearing = bearing, s.part = part, s.plot = plot, s.foot = foot;
      s.at = {(float)((lon - 2.3370) * 73388), (float)((48.8525 - lat) * 111207)};
      const float b = bearing * PI / 180;
      s.f = {sinf(b), -cosf(b)}, s.r = {-cosf(b), -sinf(b)};
    };
#include "sites_table.inc"
    return v;
  }();
  return all;
}
// Which landmark takes this piece of ground, or -1. bare: only where nothing else may stand.
static int siteAt(vec2 p, bool bare) {
  const auto &v = sites();
  for (int i = 0; i < (int)v.size(); i++) {
    if (!v[i].name || fabsf(p.x - v[i].at.x) > 420 || fabsf(p.y - v[i].at.y) > 420) continue;
    const vec2 l = v[i].local(p);
    for (auto &o : bare ? v[i].foot : v[i].plot)
      if (Site::in(o, l)) return i;
  }
  return -1;
}
// Before the great doors and gates no car parks, and no cabinet, bin or post stands in the way or in the picture.
static bool keepClear(vec2 p) {
  struct Gate {
    int site;
    vec2 at;
    float r;
  };
  static const Gate GATE[] = {{Site::PALAIS_ROYAL, {26.5f, 93}, 12}, {Site::PALAIS_ROYAL, {-62, -95}, 6}, {Site::INSTITUT, {0, 38}, 14}, {Site::JUSTICE, {-12, 62}, 13},
                              {Site::LUXEMBOURG, {0, -100}, 10},     {Site::LACHAISE, {-157, 353}, 14},   {Site::WINDMILL, {0, 6}, 13},     {Site::ASSEMBLY, {0, 38}, 12},
                              {Site::TUILERIES, {0, 352}, 14}};
  for (auto &g : GATE) {
    const Site &s = sites()[g.site];
    if (s.name && len(s.world(g.at) - p) < g.r) return true;
  }
  return false;
}
