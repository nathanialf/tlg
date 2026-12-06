/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_grid00342f30.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: the owner of the grid as FUN_0033e3a0, FUN_0033f700 and
 * FUN_003417e0 hand it here: the grid at +0x28; the rest not traced */
struct Owner0033e8b0 { /* derived name */
    u8 unknown0[0x28];
    Grid00342f30 *grid; /* +0x28 */
};

/* derived names: a walk along the grid's cells in the horizontal plane:
 * the point it is at (+0x0), its direction (+0x10), the area and the cell
 * it is in (+0x20, +0x24), the area and the cell of the next step and
 * whether there is one (+0x28, +0x2c, +0x30) and where the step leaves the
 * cell (+0x40) */
struct Walk0033e8b0 { /* derived name */
    Float4 origin;    /* +0x0 */
    Float4 direction; /* +0x10 */
    int area;         /* +0x20 */
    u32 cell;         /* +0x24 */
    int nextArea;     /* +0x28 */
    int nextCell;     /* +0x2c */
    int found;        /* +0x30 */
    u8 unknown34[0xc];
    Float4 exit; /* +0x40 */
};

/* derived name: a box by its lowest and its highest corner */
struct Box0033e8b0 { /* derived name */

    Box0033e8b0() {}

    Box0033e8b0(const Float4 &min_, const Float4 &max_) : min(min_), max(max_) {}

    Float4 min;
    Float4 max;
};

/* derived names: the box of the area's cell (the area's width over its
 * cells a side, its height half way between the area's), an empty box
 * where the area has no cells */
static inline Box0033e8b0 cellBox(const Area00342f30 &area, u32 cell)
{
    Box0033e8b0 box;
    const u32 width = area.width;
    if (width) {
        const float size = (area.max.x - area.min.x) / width;
        const float x = (cell % width + 0.5f) * size + area.min.x;
        const float z = (cell / width + 0.5f) * size + area.min.z;
        const float y = (area.max.y + area.min.y) * 0.5f;
        const float half = size * 0.5f;
        box = Box0033e8b0(Float4(x - half, y, z - half, area.min.w),
                          Float4(x + half, y, z + half, area.min.w));
    } else {
        box = Box0033e8b0(Float4(1e9f, 1e9f, 1e9f, 1.0f), Float4(-1e9f, -1e9f, -1e9f, 1.0f));
    }
    return box;
}

/* derived names: one step of the walk: the side of its cell the direction
 * leaves by first (x or z, towards the direction's sign), the point it
 * leaves at, and the cell one over on that side (FUN_0033d9e0) */
// NONMATCHING: 3/125, 394 bytes for 513: the base holds the box as one 8-float vector (the cell's built by
// vinsertps and vinsertf128, the empty one a 32-byte constant) and picks a half of it by each sign
// (vextractf128, vpermilpd for z); here SROA splits the box into scalars and selects them lane by lane
// (the same with the box assigned whole from a temporary in each arm). The arithmetic is the base's.
void FUN_0033e8b0(Owner0033e8b0 *self, Walk0033e8b0 *walk) /* derived name */
{
    const Box0033e8b0 box = cellBox(self->grid->areas[walk->area], walk->cell);
    const Float4 &origin = walk->origin;
    const float dirX = walk->direction.x;
    const float edgeX = (dirX < 0.0f ? box.min.x : box.max.x) - origin.x;
    const float dirZ = walk->direction.z;
    const float edgeZ = (dirZ < 0.0f ? box.min.z : box.max.z) - origin.z;
    const float alongZ = dirZ * (edgeX / dirX);
    int dx;
    int dz;
    if (edgeZ >= 0.0f ? alongZ < edgeZ : alongZ > edgeZ) {
        dx = edgeX >= 0.0f ? 1 : -1;
        dz = 0;
        walk->exit = Float4(origin.x + edgeX, origin.y, origin.z + alongZ, 1.0f);
    } else {
        const float alongX = edgeZ / dirZ * dirX;
        dx = 0;
        dz = edgeZ >= 0.0f ? 1 : -1;
        walk->exit = Float4(origin.x + alongX, origin.y, origin.z + edgeZ, 1.0f);
    }
    walk->found =
        FUN_0033d9e0(self->grid, walk->area, walk->cell, dx, dz, &walk->nextArea, &walk->nextCell);
}
