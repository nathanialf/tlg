/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_types.h"

/* derived names: a point of three floats */
struct Point01015a70 { /* derived name */
    float x;
    float y;
    float z;
};

/* derived name: a point moved onto a plane given by its normal (not
 * normalized; nothing is done for a normal under 1e-10 in every component)
 * and a point of it: the normal normalized, the point moved along it by its
 * distance to the plane */
// NONMATCHING: 223 bytes for 230, 23/48 (round 1437E, 2 compiles): the tests and the normalization (rsqrt
// and its step) are the base's. Left: the base loads the point's x before the normalization, y and z
// after it, forms the distance as -(x*nx) (a vxorps) - y*ny - z*nz + (nx*px + ny*py + nz*pz) with the
// plane's dot product kept whole, and stores the three components together at the end; this build
// loads z first, puts the dot product first and stores each component as it is made (a copy of the
// point read first does not group them: 10/48). Next: the reassociation of the distance (its ranks on
// -print-after=reassociate) and a form whose results are made before the stores.
void FUN_01015a70(Point01015a70 *point, float nx, float ny, float nz, float px, float py,
                  float pz) /* derived name */
{
    if (fabsf(nx) >= 1e-10f || fabsf(ny) >= 1e-10f || fabsf(nz) >= 1e-10f) {
        const float scale = 1.0f / sqrtf(nx * nx + ny * ny + nz * nz);
        nx *= scale;
        ny *= scale;
        nz *= scale;
        const float d = -(point->x * nx + point->y * ny + point->z * nz);
        const float t = d + (nx * px + ny * py + nz * pz);
        point->x += t * nx;
        point->y += t * ny;
        point->z += t * nz;
    }
}
