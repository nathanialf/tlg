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
// NONMATCHING: scheduling and registers only (329 bytes as the base, every store in its order): the
// base loads the 1.0 for the inverses right after +0x68 and the origin's z before the position's z,
// the x path in xmm6; this build loads the 1.0 after the two products (source order with the
// inverse cell size first moves it up but grows the function to 332)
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
    centreXb0 = width * 0.5f - areaPosition.x;
    centreZb4 = height * 0.5f - areaPosition.z;
    columnb8 = int(column);
    rowbc = int(row);
}
