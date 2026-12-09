/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived names: point moved along the plane's normal (n, made unit length)
 * onto the plane through (px, py, pz); nothing when every component of n is
 * below 1e-10 in size. The base holds this body once per unit that uses it
 * (0xfbd2c0 and eleven copies, the lowest 0xfbd2c0). */
// NONMATCHING: 22/48, 223 bytes for 230 (12/48 before round 1669E): leaf_0101e3a0.cpp's draft
// exactly (the same 230-byte body, this unit's copy) and its residual: the base keeps the point's
// dot negated lane by lane and adds the plane point's dot whole, last: the plane's point was
// loads when the unit's Reassociate ranked the products (taken by reference; the link's argument
// promotion made it floats, cookbook 17023). Written by pointer the body is equal
// (leaf_011b0490.cpp, leaf_00fe1a70.cpp, leaf_00f85580.cpp); here it waits for its callers in the
// unit. Round 1669E, 1 compile: the new point built whole and assigned, as the equal form.
void FUN_00fbd2c0(Float4 &point, float nx, float ny, float nz, float px, float py,
                  float pz) /* derived name */
{
    if (fabsf(nx) < 1e-10f && fabsf(ny) < 1e-10f && fabsf(nz) < 1e-10f)
        return;
    const float scale = 1.0f / sqrtf(nx * nx + ny * ny + nz * nz);
    const float x = nx * scale;
    const float y = ny * scale;
    const float z = nz * scale;
    const float d = -(point.x * x + point.y * y + point.z * z);
    const float distance = (x * px + y * py + z * pz) + d;
    point = Float4(point.x + distance * x, point.y + distance * y, point.z + distance * z, point.w);
}
