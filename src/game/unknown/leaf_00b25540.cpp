/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */

/* derived name: the squared distance in x and z from a point to the segment
 * from `start` to `end`, the fraction along the segment of its nearest point
 * (clamped to 0 to 1) written to `along` */
static float segmentDistanceSquared(const float *point, const float *start, const float *end,
                                    float &along) /* derived name */
{
    const float sx = end[0] - start[0];
    const float sz = end[2] - start[2];
    float dx = point[0] - start[0];
    float dz = point[2] - start[2];
    const float length = sx * sx + sz * sz;
    along = sx * dx + sz * dz;
    if (length > 0)
        along /= length;
    if (along < 0)
        along = 0;
    else if (along > 1)
        along = 1;
    dx = start[0] + along * sx - point[0];
    dz = start[2] + along * sz - point[2];
    return dx * dx + dz * dz;
}

/* derived names: whether a point lies inside a polygon in x and z (the
 * crossings of a ray along +x with the edges counted, each crossing flipping
 * the answer), with each edge's squared distance from the point and the
 * fraction along it of the nearest point written per edge (the edge from
 * point j to point i, at index j). All names derived. */
bool FUN_00b25540(const float *point, const float *corners, const int count, float *distances,
                  float *fractions) /* derived name */
{
    bool inside = false;
    for (int i = 0, j = count - 1; i < count; j = i++) {
        const float *ci = &corners[i * 3];
        const float *cj = &corners[j * 3];
        if (((ci[2] > point[2]) != (cj[2] > point[2])) &&
            (point[0] < (cj[0] - ci[0]) * (point[2] - ci[2]) / (cj[2] - ci[2]) + ci[0]))
            inside = !inside;
        distances[j] = segmentDistanceSquared(point, cj, ci, fractions[j]);
    }
    return inside;
}
