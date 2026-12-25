// ============================================================================
//  PARIS: PLACES
//     Where the cameras of the title and of the benchmark go. Heights count
//     from the street below. The jobs, races and finds of the new map come here
//     as well.
// ============================================================================
static vec3 overStreet(float x, float h, float z) { return {x, terrainY(x, z) < 0 ? h : paris().land(x, z) + h, z}; }
static vec2 parisAt(double lon, double lat) { return {(float)((lon - 2.3370) * 73388), (float)((48.8525 - lat) * 111207)}; }
