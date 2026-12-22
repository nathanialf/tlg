/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */

#include <float.h>

#include "tlg_game_object016b5608.h"
#include "tlg_game_navvector.h"

bool FUN_00b25540(const float *point, const float *corners, const int count, float *distances,
                  float *fractions); /* derived name: leaf_00b25540.cpp */

/* derived names: the point of a face nearest a point. A shortcut's face is
 * the segment between its two points, taken at the share of the point's
 * distances to them. Any other face: the point itself when it lies inside
 * the face across (FUN_00b25540), else the point on the nearest edge; then
 * its height taken from the first of the face's fine triangles that holds
 * it (triangleHeight, FUN_00b25440). Called by FUN_00b26140. */
void Table016b5608::nearestPointOnFace(const Entry016b5608 *tile, u32 index, const float *point,
                                       float *nearest)
{
    const Face016b5608 *face = &tile->faces[index];

    if ((face->kindBits >> 6) == 1) {
        const float *start = &tile->points[face->vertices[0] * 3];
        const float *end = &tile->points[face->vertices[1] * 3];
        const float toStart = navDistance(point, start);
        const float toEnd = navDistance(point, end);
        navInterpolate(nearest, start, end, toStart / (toStart + toEnd));
        return;
    }

    const Detail016b5608 *detail = &tile->details[index];

    float corners[6 * 3];
    float distances[6];
    float fractions[6];
    const int count = face->cornerCount;
    for (int i = 0; i < count; ++i)
        navCopyPoint(&corners[i * 3], &tile->points[face->vertices[i] * 3]);

    navCopyPoint(nearest, point);
    if (!FUN_00b25540(point, corners, count, distances, fractions)) {
        float least = FLT_MAX;
        int edge = -1;
        for (int i = 0; i < count; ++i) {
            if (distances[i] < least) {
                least = distances[i];
                edge = i;
            }
        }
        const float *start = &corners[edge * 3];
        const float *end = &corners[((edge + 1) % count) * 3];
        navInterpolate(nearest, start, end, fractions[edge]);
    }

    for (int j = 0; j < detail->triangleCount; ++j) {
        const u8 *triangle = &tile->detailTriangles[(detail->triangleBase + j) * 4];
        const float *v[3];
        for (int k = 0; k < 3; ++k) {
            if (triangle[k] < face->cornerCount)
                v[k] = &tile->points[face->vertices[triangle[k]] * 3];
            else
                v[k] = &tile->detailPoints[(detail->pointBase + (triangle[k] - face->cornerCount)) *
                                           3];
        }
        float height;
        if (triangleHeight(point, v[0], v[1], v[2], height)) {
            nearest[1] = height;
            break;
        }
    }
}
