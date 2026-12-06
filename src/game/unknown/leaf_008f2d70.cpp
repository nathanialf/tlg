/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object008f3130.h"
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
void FUN_008f2d70(Object008f3130 *self, const float *position) /* derived name */
{
    float width, height;
    if (self && self->unknown50 && self->unknown30 && self->columns54 && self->rows58) {
        width = float(self->columns54);
        height = float(self->rows58);
    } else {
        width = self->width60 < 1.0f ? 1.0f : self->width60;
        height = self->height64 < 1.0f ? 1.0f : self->height64;
    }
    float cellSize = self->cellSize68 > 0.001f ? self->cellSize68 : 0.001f;
    width *= cellSize;
    height *= cellSize;
    float inverseWidth = 1.0f / width;
    float inverseHeight = 1.0f / height;
    float inverseCellSize = 1.0f / cellSize;
    float column = floorf((position[0] - self->origin110[0]) * inverseCellSize);
    float row = floorf((position[2] - self->origin110[2]) * inverseCellSize);
    self->origin110[0] += column * cellSize;
    self->origin110[1] = 0.0f;
    self->origin110[2] += row * cellSize;
    self->inverseSize120[0] = inverseWidth;
    self->inverseSize120[1] = 1.0f;
    self->inverseSize120[2] = inverseHeight;
    self->inverseSize120[3] = inverseCellSize;
    self->width130 = width;
    self->height134 = height;
    self->widtha8 = width;
    self->heightac = height;
    self->centreXb0 = width * 0.5f - self->origin110[0];
    self->centreZb4 = height * 0.5f - self->origin110[2];
    self->columnb8 = int(column);
    self->rowbc = int(row);
}
