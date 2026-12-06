/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_grid00342f30.h"

/* derived names: the cell `dx` columns and `dy` rows from the cell `cell`
 * of the area `area`: within the area, that cell; past its edge, the point
 * that far from the cell's (the area's cell size a step) placed among the
 * nine areas by its offset from the middle area's centre over that area's
 * width (rounded to -1, 0 or 1 each way), then the cell of that area under
 * it. The area is written first, then the cell; false where there is
 * none (an area out of use or empty, the grid's middle area out of use or
 * of no width, a place off the areas). */
// NONMATCHING: 64/122, 467 bytes both (three compiles; landed: the place's two lanes converted
// unsigned, `index > 8 ? -1 : index`, the width on the left of the in-area compares). Left: the
// in-area tests come out in the reverse of the source's order (row against the width, the
// column, then the merged signs) where the base tests the signs, the column, the row; the middle's
// halves (`* 0.5`) are made before the cell's point is read here, after it in the base, with the
// registers that follow.
int FUN_0033d9e0(Grid00342f30 *grid, int area, int cell, int dx, int dy, int *foundArea,
                 int *foundCell)
{
    const Area00342f30 &from = grid->areas[area];
    if (!from.used)
        return 0;
    *foundArea = area;
    const u32 width = from.width;
    if (width == 0)
        return 0;
    const int column = cell % width + dx;
    const int row = cell / width + dy;
    if (column >= 0 && row >= 0 && (int)width > column && (int)width > row) {
        *foundCell = row * width + column;
        return 1;
    }
    const Area00342f30 &middle = grid->areas[4];
    if (!middle.used)
        return 0;
    const float span = middle.max.x - middle.min.x;
    if (span == 0.0f)
        return 0;
    const float size = (from.max.x - from.min.x) / width;
    const float x = size * dx + from.cells[cell].position.x;
    const float z = size * dy + from.cells[cell].position.z;
    const float scale = 1.0f / span;
    const float offsetX = (x - (middle.min.x + middle.max.x) * 0.5f) * scale;
    const float offsetZ = (z - (middle.min.z + middle.max.z) * 0.5f) * scale;
    const u32 across = (u32)(offsetX + (offsetX > 0.0f ? 0.5f : -0.5f));
    const u32 down = (u32)(offsetZ + (offsetZ > 0.0f ? 0.5f : -0.5f));
    const int index = across + down * 3 + 4;
    *foundArea = index > 8 ? -1 : index;
    if (*foundArea < 0)
        return 0;
    const Area00342f30 &to = grid->areas[*foundArea];
    if (to.width == 0)
        return 0;
    const float inverse = 1.0f / ((to.max.x - to.min.x) / to.width);
    const int toColumn = (int)((x - to.min.x) * inverse);
    if (toColumn < 0)
        return 0;
    const int toRow = (int)((z - to.min.z) * inverse);
    if (toRow >= (int)to.width || toColumn >= (int)to.width || toRow < 0)
        return 0;
    *foundCell = toRow * to.width + toColumn;
    return 1;
}
