/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b5608.h"
#include "tlg_game_navvector.h"
#include <float.h>

bool FUN_00b25540(const float *point, const float *corners, const int count, float *distances,
                  float *fractions); /* derived name: leaf_00b25540.cpp */

/* derived names: the point of a face's boundary nearest a point (in x and
 * z): the face's corners copied out, and the point itself when it lies
 * inside (FUN_00b25540), else the point on the nearest edge at the fraction
 * FUN_00b25540 gave. 0x40000000 on success, 0x80000008 for a reference that
 * names no face. The module passes the mesh where the searcher was (its
 * pointer at +0x0, Object009066d0). All names derived. */
static const u32 kFound = 0x40000000;        /* derived name */
static const u32 kBadReference = 0x80000008; /* derived name */
static const int kMaxCorners = 6;            /* derived name */

// NONMATCHING: 4/149 in the whole module (550 against 554 bytes), register allocation from
// the prologue on: the base keeps the corner count in r13 (`xor r13d, r13d` before the copy,
// `mov r13d, r8d` after it; five callee-saved registers, frame 0x98) where the build uses four
// (frame 0x90, the arrays 0x10 higher); the reference's decode is scheduled tile index first in
// the base. The corner copy loop's form is the base's once FUN_00b25540 is in the module
// (nocapture). The lookup out of line in the mesh's file changed nothing (compiled).
u32 FUN_00907180(const Table016b5608 *mesh, u32 ref, const float *point,
                 float *nearest) /* derived name */
{
    const Entry016b5608 *tile = 0;
    const Face016b5608 *face = 0;
    if (!mesh->findFace(ref, &tile, &face))
        return kBadReference;

    float corners[kMaxCorners * 3];
    float distances[kMaxCorners];
    float fractions[kMaxCorners];
    int count = 0;
    for (int i = 0; i < static_cast<int>(face->cornerCount); ++i) {
        navCopyPoint(&corners[count * 3], &tile->points[face->vertices[i] * 3]);
        count++;
    }

    if (FUN_00b25540(point, corners, count, distances, fractions)) {
        navCopyPoint(nearest, point);
    } else {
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
    return kFound;
}
