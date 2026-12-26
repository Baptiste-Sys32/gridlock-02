// What metro.py has to know about the ground, read from the game's own plan. A step by itself: it changes only when map.inc or the landmarks do. From the game's folder:
//   sed -n '/^static const float PI = /,/^static inline float damp/p' gridlock.cpp > OUT/mathcut.inc
//   clang++ -std=c++17 -O2 -w -I. -IOUT paris/metro_ground.cpp -o OUT/ground && (cd OUT && ./ground RESEARCH/metro/routes.csv)
// Writes ground.bin (heights, zones, feet of landmarks, every 4 m), places.txt (roads on bridges and by the river, catacombs, the way through the hall of Austerlitz)
// and strips.csv (beside the open stretches of the metro: how far it is to the roadway on either side).
#include <algorithm>
#include <array>
#include <cfloat>
#include <climits>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <functional>
#include <map>
#include <set>
#include <string>
#include <unordered_map>
#include <vector>
#include "mathcut.inc"
static constexpr float CURB = .14f;
#include "paris/sites.inc"
#include "paris/map.inc"
int main(int, char **arg) {
  const Paris &P = paris();
  const int NX = 2560, NZ = 2208;
  std::vector<float> h(NX * NZ), w(NX * NZ);
  std::vector<int8_t> k(NX * NZ), foot(NX * NZ);
  for (int j = 0; j < NZ; j++)
    for (int i = 0; i < NX; i++) {
      const float x = -5120 + i * 4 + 2, z = -4416 + j * 4 + 2;
      const int q = P.zone(x, z), n = j * NX + i;
      h[n] = P.land(x, z), k[n] = q == Paris::WATER ? 2 : q == Paris::QUAYSIDE ? 1 : q == Paris::ROAD ? 3 : 0;
      w[n] = q <= -2 ? P.level(x, z) : -99;
      foot[n] = siteAt({x, z}, true) + 1;
    }
  FILE *f = fopen("ground.bin", "wb");
  fwrite(h.data(), 4, h.size(), f), fwrite(w.data(), 4, w.size(), f), fwrite(k.data(), 1, k.size(), f), fwrite(foot.data(), 1, foot.size(), f);
  fclose(f);
  f = fopen("places.txt", "w");
  for (auto &b : P.span)  // deck x z y low
    for (float s = b.s0; s <= b.s1; s += 5) {
      const vec2 m = P.street[b.street].at(s);
      fprintf(f, "deck %.1f %.1f %.2f %d\n", m.x, m.y, b.y(s), b.low);
    }
  {  // the vaults under Place Denfert-Rochereau, see sights/denfert.inc; the last number: height of the street there
    const Site &s = sites()[Site::DENFERT];
    const float V[4][4] = {{22, 49, 30, 57}, {-43, 49, -35, 57}, {-12, 52, 60, 164}, {-54, 52, 0, 146}};
    for (auto &v : V) {
      fprintf(f, "vault");
      for (vec2 q : Site::box(v[0], v[1], v[2], v[3])) fprintf(f, " %.2f %.2f", s.world(q).x, s.world(q).y);
      fprintf(f, " %.2f\n", P.land(s.at.x, s.at.y));
    }
  }
  {  // the hall of Austerlitz: the middle of the arches in its two walls, then the way on; height of the pavement
    const Site &s = sites()[Site::AUSTERLITZ];
    for (vec2 q : {vec2{-67, -60.7f}, vec2{42, -60.7f}, vec2{80, -50}, vec2{106, -45}, vec2{122, -43}, vec2{141, -43}, vec2{166, -52}}) fprintf(f, "hall %.2f %.2f %.2f\n", s.world(q).x, s.world(q).y, P.land(s.at.x, s.at.y));
  }
  for (int i : {Site::VENDOME, Site::CONCORDE, Site::BASTILLE, Site::REPUBLIQUE, Site::SAINT_SULPICE, Site::LOUVRE, Site::BERCY}) fprintf(f, "square %d %.1f %.1f\n", i, sites()[i].at.x, sites()[i].at.y);
  fclose(f);
  f = fopen("strips.csv", "w");
  fprintf(f, "line,x,z,nx,nz,left,right,zone\n");  // n: across, to the right of the way
  FILE *r = fopen(arg[1], "r");
  char l[400], line[16], branch[32], lev[32], was[64] = "";
  int seq;
  double lat, lon, px = 0, pz = 0;
  bool open = false;
  while (r && fgets(l, 400, r)) {
    if (sscanf(l, "%15[^,],%31[^,],%d,%lf,%lf,%31[^,],", line, branch, &seq, &lat, &lon, lev) != 6) continue;
    const double x = (lon - 2.3370) * 73388, z = (48.8525 - lat) * 111207;
    const std::string key = std::string(line) + branch;
    const bool now = strcmp(lev, "tunnel") != 0;
    if (key == was && (now || open) && fabs(x) < 5120 && fabs(z) < 4416 && (!strcmp(line, "2") || !strcmp(line, "5") || !strcmp(line, "6") || !strcmp(line, "1"))) {
      const double L = hypot(x - px, z - pz);
      for (double s = 0; s < L; s += 3) {
        const float ux = (x - px) / L, uz = (z - pz) / L, cx = px + ux * s, cz = pz + uz * s;
        float d[2];
        for (int g = 0; g < 2; g++)
          for (d[g] = 0; d[g] < 30; d[g] += .2f)
            if (P.zone(cx - uz * (g ? d[g] : -d[g]), cz + ux * (g ? d[g] : -d[g])) < 0) break;
        fprintf(f, "%s,%.2f,%.2f,%.4f,%.4f,%.1f,%.1f,%d\n", line, cx, cz, -uz, ux, d[0], d[1], std::min(0, P.zone(cx, cz)));
      }
    }
    snprintf(was, 64, "%s", key.c_str());
    px = x, pz = z, open = now;
  }
  fclose(f);
}
