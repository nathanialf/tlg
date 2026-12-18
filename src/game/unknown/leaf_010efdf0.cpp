/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_axis01353470.h"
#include "tlg_math.h"

/* derived name: the z axis of a rotation (FUN_0134b910, func_00315310.cpp) */
void FUN_0134b910(Float4 *out, const Float4A *rotation);

/* derived name: the larger of two */
static inline float larger(float a, float b) /* derived name */
{
    return a > b ? a : b;
}

/* derived names: the half extents along a box's axes (the rotation's x, y
 * and z axes scaled by the extent's x, y and z) as the half extents of the
 * box that holds it, aligned with the world: in each lane the largest of
 * its eight corners; w the x axis's; stored through the pointer, nothing
 * returned (no `mov rax` before 0x10f0058's return). Called by FUN_010ddf10 and
 * FUN_010f0070 (not written) */
// NONMATCHING: 30/148, 667 bytes for 637 (round 2030S, four compiles): every operation and the
// stores' order are the base's (x, y, z, then w, the x axis's, loaded as an integer after the first
// call); left the list scheduler's order of the corner sums and with it the spills (frame 0x88 for
// 0x78): the base computes the +z corners of all three lanes with the x and y pair sums kept in
// registers and spills the pairs the -z corners take (-0x54 to -0x6c), here one lane further on. A
// per-lane form (each lane's eight corners in turn) gives 525 bytes, lane after lane; a corner-major
// Float4 updated in place puts the w store first (its constructor). Twin: FUN_011b8940.
void FUN_010efdf0(Float4 *out, const Float4A &rotation, const Float4 &extent) /* derived name */
{
    const AxisValue01353470 axisXValue = axisX(rotation);
    const Float4 x(extent.x * axisXValue.x, extent.x * axisXValue.y, extent.x * axisXValue.z,
                   axisXValue.w);
    const AxisValue01353470 axisYValue = axisY(rotation);
    const Float4 y(extent.y * axisYValue.x, extent.y * axisYValue.y, extent.y * axisYValue.z,
                   axisYValue.w);
    Float4 axisZValue;
    FUN_0134b910(&axisZValue, &rotation);
    const Float4 z(extent.z * axisZValue.x, extent.z * axisZValue.y, extent.z * axisZValue.z,
                   axisZValue.w);
    /* the eight corners, the x axis's sign turning fastest and z's slowest */
    float largestX = x.x + y.x + z.x;
    float largestY = x.y + y.y + z.y;
    float largestZ = x.z + y.z + z.z;
    largestX = larger(largestX, -x.x + y.x + z.x);
    largestY = larger(largestY, -x.y + y.y + z.y);
    largestZ = larger(largestZ, -x.z + y.z + z.z);
    largestX = larger(largestX, x.x - y.x + z.x);
    largestY = larger(largestY, x.y - y.y + z.y);
    largestZ = larger(largestZ, x.z - y.z + z.z);
    largestX = larger(largestX, -x.x - y.x + z.x);
    largestY = larger(largestY, -x.y - y.y + z.y);
    largestZ = larger(largestZ, -x.z - y.z + z.z);
    largestX = larger(largestX, x.x + y.x - z.x);
    largestY = larger(largestY, x.y + y.y - z.y);
    largestZ = larger(largestZ, x.z + y.z - z.z);
    largestX = larger(largestX, -x.x + y.x - z.x);
    largestY = larger(largestY, -x.y + y.y - z.y);
    largestZ = larger(largestZ, -x.z + y.z - z.z);
    largestX = larger(largestX, x.x - y.x - z.x);
    largestY = larger(largestY, x.y - y.y - z.y);
    largestZ = larger(largestZ, x.z - y.z - z.z);
    largestX = larger(largestX, -x.x - y.x - z.x);
    largestY = larger(largestY, -x.y - y.y - z.y);
    largestZ = larger(largestZ, -x.z - y.z - z.z);
    out->x = largestX;
    out->y = largestY;
    out->z = largestZ;
    out->w = x.w;
}
