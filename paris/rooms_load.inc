// ============================================================================
//  THE METRO OF PARIS: ITS ROOMS
//     Ticket halls, stairs, corridors and the ways down from the street, laid
//     beforehand by rooms.py; the table stands in rooms.inc. For every name on
//     the map there is one group of rooms, and all of them hang together.
//     Heights are floors. Measures are outside ones: walls stand inside them.
// ============================================================================
struct RoomPoint {
  float x, z, y;
};
struct RoomHallRow {
  short group, stn;       // its line, by the number of the station in RAIL_STN
  unsigned char kind;     // 0 below ground, 1 on the street below a viaduct, 2 a small house on the street beside a cutting
  signed char end;        // the end of the platforms it stands at: 0 near, 1 far, 2 neither
  float x, z, yaw, hl, hw, y;  // middle, heading (away from the platforms), half length along it, half width, floor
  float gate;             // the gates stand across it here, along the heading from the middle: ways to the platforms and to other lines leave the hall before them, ways to the street beyond
  float head;             // room for its ceiling: 3 m, or up to the viaduct
};
enum { ROOM_STAIR, ROOM_CHANGE, ROOM_STREET };
struct RoomWayRow {  // a passage along its middle line; between two points with different floors run steps, or an escalator where `lift` says so
  short group;
  unsigned char kind;     // ROOM_STAIR from a platform, ROOM_CHANGE between lines, ROOM_STREET to an opening
  unsigned char flags;    // 1 it climbs so far that an escalator belongs there, 2 it leads from the street to within the gates, so gates stand in it, 4 a passage from one platform to the other below the tracks
  int a, b;               // what it leads from and to, see RoomNode
  float hw;               // half width
  int p0, p1;             // ROOM_PT
};
struct RoomMouthRow {
  short group;
  unsigned char kind;     // 0 an opening of 5.8 by 2.2 m in the pavement, 1 a door of a hall on the street
  unsigned char no;       // the number on its sign, 0 for none
  float x, z, yaw;        // middle; the way one comes up and out
  float y, floor, run;    // street where one steps out, foot of the stairs, how far from the upper edge of the opening to the foot in plan
  short way, hall;        // the way at its foot, or the hall whose door it is; else -1
  signed char side;       // where people walk past it: 1 on the right of the yaw, -1 on the left
  float wider;            // so much wider the pavement has to be made for it, 0 for most
  const char *name;       // what its sign says, with accents
};
struct RoomGroupRow {
  const char *name, *sign;
  int hall0, hall1, way0, way1, mouth0, mouth1;
};
struct RoomOutline {
  int p0, p1;             // ROOM_EDGE, a closed outline
  unsigned char kind;     // 0 no houses here: a line runs in the open; 1 pavement here
};
struct RoomMoveRow {      // things of the street that stand where an opening is
  float x, z;
  short mouth;
  char what;              // t tree, b bench or bin, k kiosk, column or toilet
};
#include "rooms.inc"

// Ends of ways: a hall, another way (joined at the first or last point), a platform of a station, an opening.
struct RoomNode {
  enum Kind { HALL, WAY, PLATFORM, MOUTH } kind;
  int i, side;            // side, for platforms: 1 on the right of the first direction, -1 on the left, 0 between the tracks
  static RoomNode of(int v) {
    const int k = v / 100000, w = v % 100000;
    return k == 2 ? RoomNode{PLATFORM, w / 4, w % 4 - 1} : RoomNode{(Kind)k, w, 0};
  }
};
struct MetroRooms {
  static constexpr float C = 64;
  static const int NX = 160, NZ = 138;
  std::vector<std::vector<short>> cell{(size_t)NX * NZ};  // openings by place, so that nobody has to look through all of them
  std::vector<short> group;                               // of each station
  static int at(float x, float z) {
    const int i = (int)floorf((x + 5120) / C), j = (int)floorf((z + 4416) / C);
    return i < 0 || j < 0 || i >= NX || j >= NZ ? -1 : j * NX + i;
  }
  MetroRooms() : group(sizeof RAIL_STN / sizeof *RAIL_STN, -1) {
    for (int m = 0; m < (int)(sizeof ROOM_MOUTH / sizeof *ROOM_MOUTH); m++)
      if (const int c = at(ROOM_MOUTH[m].x, ROOM_MOUTH[m].z); c >= 0) cell[c].push_back((short)m);
    for (auto &h : ROOM_HALL) group[h.stn] = h.group;
    for (auto &w : ROOM_WAY)
      for (int v : {w.a, w.b})
        if (const RoomNode n = RoomNode::of(v); n.kind == RoomNode::PLATFORM) group[n.i] = w.group;
  }
  // Is there an opening so near that nothing may stand here? `room`: metres kept free round its parapet, 1.2 where people walk.
  int mouthBy(float x, float z, float room) const {
    for (int dj = -1; dj <= 1; dj++)
      for (int di = -1; di <= 1; di++) {
        const int c = at(x + di * 8, z + dj * 8);
        if (c < 0 || (di && at(x, z + dj * 8) == c) || (dj && at(x + di * 8, z) == c)) continue;
        for (int m : cell[c]) {
          const RoomMouthRow &q = ROOM_MOUTH[m];
          if (q.kind) continue;
          const float dx = x - q.x, dz = z - q.z, u = dx * cosf(q.yaw) + dz * sinf(q.yaw), v = dz * cosf(q.yaw) - dx * sinf(q.yaw);
          if (fabsf(u) < 3.1f + room && fabsf(v) < 1.3f + room) return m;
        }
      }
    return -1;
  }
};
static const MetroRooms &metroRooms() {
  static const MetroRooms r;
  return r;
}
