// ============================================================================
//  THE METRO OF PARIS: WHERE IT RUNS
//     Everything is laid beforehand by metro.py and stands in metro.inc. A line
//     is one closed track, as in section 4b: out, round, back, round. Lines
//     that go on beyond the map turn back near its edge, below ground.
// ============================================================================
struct RailBitRow {
  float x, z, a, L, k;
};  // L metres from (x, z) along heading a, turning k radians a metre
struct RailLevRow {
  float s, y;
};  // height of the rail head at a distance along the ring
struct RailStopRow {
  short stn, side;
  float s;
};  // side: 1 when the platform is on the right of the train, -1 on the left
struct RailPartRow {
  unsigned char kind;
  float s0, s1, gap0, gap1;
  int flags;
  float o0, o1;
};  // a piece of the way, see MetroPart: from s0 to s1 along the ring, with the other track gap0 .. gap1 to its left. That track runs there from o0 back to o1, straight across from s0 and s1; -1: this track is alone.
    // flags: for kind 0 the station, else 1 a bridge over water, 2 through the station hall of Austerlitz, 4 level with the ground and not in a cutting
struct RailStnRow {
  const char *name;
  short line;
  float x, z, yaw, y, half, gap;  // middle of the platforms, heading of the first direction, height of the platforms, half their length, how far the tracks lie apart
  unsigned char form, look;       // form: 0 a platform on either side, 1 one between the tracks, 2 two tracks but a platform only on the right of the first direction, 3 one track with the platform on its right; look: see StationLook
  float land;                     // height of the street above it
  const char *sign;               // the name with its accents, for signs that can show them
  unsigned char ends, air;        // ends where a ticket hall fits over the running tunnel: 1 the far one, 2 the near one. air: 0 below ground, 6 on a viaduct, 9 in a cutting or level with the ground
};
struct RailLineRow {  // every: seconds from one train to the next
  const char *name;
  unsigned col, ink;
  int kind, cars;
  float vmax, bend;
  int every, gates, bit0, bit1, lev0, lev1, stop0, stop1, part0, part1;
};
#include "metro.inc"

static bool gRailAll = false;  // for tests: every line runs
static bool railOpen(const char *) { return gRailAll; }  // the lines that have their stations; the others are only drawn on the transport map, and no train runs there

void MetroMap::paris() {
  for (auto &w : RAIL_STN) {
    MetroStation s{w.name, w.line, w.x, w.z, w.yaw, w.y, w.half, {MetroStation::NONE, MetroStation::NONE}, w.look};
    s.land = w.land;
    s.gap = w.gap;
    s.island = w.form == 1;
    s.rim = RAIL_LINE[w.line].kind == CK_MI09 ? 1.52f : 1.28f;  // as MetroLine::rim, whatever the hall looks like
    stn.push_back(s);
  }
  for (auto &w : RAIL_LINE) {
    MetroLine l{w.name, w.col, w.ink, rollingOf(w.kind), w.vmax, w.bend, 0, {}, {}, {}, 0};
    l.car.cars = w.cars;
    l.gates = w.gates;
    for (int i = w.bit0; i < w.bit1; i++) {
      const RailBitRow &b = RAIL_BIT[i];
      l.tr.bit.push_back({l.tr.total, b.L, b.x, b.z, b.a, b.k});
      l.tr.total += b.L;
    }
    for (int i = w.lev0; i < w.lev1; i++) l.tr.lev.push_back({RAIL_LEV[i].s, RAIL_LEV[i].y});
    for (int i = w.stop0; i < w.stop1; i++) l.stop.push_back({RAIL_STOP[i].stn, RAIL_STOP[i].side, RAIL_STOP[i].s});
    settle(l, railOpen(w.name));
    if (l.round > 0) l.trains = std::max(1, std::min(99, (int)lround(l.round / w.every)));  // 99: see MetroNow::key
    line.push_back(l);
  }
}
