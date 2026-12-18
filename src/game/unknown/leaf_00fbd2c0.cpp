/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived names: a point (x, y and z of a four-float value: its callers,
 * FUN_00fab090 and FUN_00fab2b0, pass locals whose w they copy) moved onto a
 * plane given by its normal and a point of it, along the normal made unit
 * length; nothing is done for a normal whose three components are all under
 * 1e-10 in size. The base holds this body once per unit that uses it (0xfbd2c0
 * and eleven copies; leaf_0124b740.cpp is its copy, byte for byte). Never
 * inlined (D106): every call site a call (0xfab205, 0xfab231, 0xfab425,
 * 0xfab451, 0xfb9230), and its 1e-10f (0x14db754) is read only here. */

// NONMATCHING: leaf_0124b740.cpp's residual, the distance's sum (22/48): the base negates the
// point's first product and subtracts the other two (`vxorps; vsubss; vsubss`), then adds the
// plane point's dot product summed on its own
NOINLINE void FUN_00fbd2c0(Float4 *point, float nx, float ny, float nz, float px, float py,
                           float pz) /* derived name */
{
    if (fabsf(nx) >= 1e-10f || fabsf(ny) >= 1e-10f || fabsf(nz) >= 1e-10f) {
        const float scale = 1.0f / sqrtf(nx * nx + ny * ny + nz * nz);
        nx *= scale;
        ny *= scale;
        nz *= scale;
        const float x = point->x;
        const float y = point->y;
        const float z = point->z;
        const float distance = (nx * px + ny * py + nz * pz) - (x * nx + y * ny + z * nz);
        point->x = nx * distance + x;
        point->y = ny * distance + y;
        point->z = nz * distance + z;
    }
}
