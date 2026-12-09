/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b54b8.h"
#include "tlg_libc.h"

/* derived names: lays the grid over the position: the size is the cell
 * counts (when the ints at +0x50 and +0x30 are set and both counts are not
 * 0) or the fallback sizes made at least 1, times the cell size (at least
 * 0.001); the origin is moved by whole cells to the cell holding the
 * position (x and z floored), then the inverse sizes, the sizes, the centre
 * from the origin and the origin's cell stored. Called by FUN_008ef2f0,
 * FUN_008ef5c0 and FUN_008f3130. */
// NONMATCHING: 45/65, 329 bytes as the base, every store in its order (31/65 before round 1674E).
// Landed: the two half sizes made together before their differences. Reading: the sizes' products
// are large local ranges, allocated by size before the short ones (RegAllocGreedy.cpp enqueue); with
// the halves together the width's and the height's ranges are the same length and the width, the
// lower virtual register, takes xmm0 in place as the base has it; the 1.0 then gets xmm4 and the
// post-RA scheduler lifts its load to the base's place. Left (20 lines, registers of the x and z
// paths): the base has the position's x in xmm6 with its floor in place and the floor of z in xmm10,
// the origin's z in xmm7 and the position's z in xmm5; here x's floor is the one in xmm10. Also the
// x sum is origin + product in the base (`vaddss xmm3, xmm3, xmm5`), product + origin here: by
// Reassociate's ranks the origin's x was read again after the floor (a fresh load) when the unit's
// Reassociate ran, as z's is (after x's store). Tried on the link-stage IR through the code generator
// alone (e1674/hand.py, 30 orders): the inverse cell size first (26 lines differ, and the 1.0 is not
// overwritten by its last quotient as the base's is), the halves before each group of stores (19 to
// 22), the two conversions next to their floors or their products (19 to 22): none is the base.
void Object016b0788::FUN_008f2d70(const Float4A *position)
{
    float width, height;
    if (hasGrid(this)) {
        width = float(unknown54);
        height = float(unknown58);
    } else {
        width = tessellation[0] < 1.0f ? 1.0f : tessellation[0];
        height = tessellation[1] < 1.0f ? 1.0f : tessellation[1];
    }
    float cellSize = gridSpace > 0.001f ? gridSpace : 0.001f;
    width *= cellSize;
    height *= cellSize;
    float inverseWidth = 1.0f / width;
    float inverseHeight = 1.0f / height;
    float inverseCellSize = 1.0f / cellSize;
    float column = floorf((position->x - areaPosition.x) * inverseCellSize);
    float row = floorf((position->z - areaPosition.z) * inverseCellSize);
    areaPosition.x += column * cellSize;
    areaPosition.y = 0.0f;
    areaPosition.z += row * cellSize;
    inverseSize120[0] = inverseWidth;
    inverseSize120[1] = 1.0f;
    inverseSize120[2] = inverseHeight;
    inverseSize120[3] = inverseCellSize;
    areaSize[0] = width;
    areaSize[1] = height;
    widtha8 = width;
    heightac = height;
    const float halfWidth = width * 0.5f;
    const float halfHeight = height * 0.5f;
    centreXb0 = halfWidth - areaPosition.x;
    centreZb4 = halfHeight - areaPosition.z;
    columnb8 = int(column);
    rowbc = int(row);
}
