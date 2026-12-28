/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <algorithm>

#include "tlg_game_grid00342f30.h"
#include "tlg_libc.h"

/* derived names: the point and the length of the cell `cell` of the area
 * `area`, moved towards the cell on the side away from its second point:
 * where that way turns against the second point's, to where the two cells'
 * lengths meet, at most half a cell on; else half a cell on when the other
 * cell's length is the greater. False when the area has no such cell.
 * FUN_00340280 calls it (0x340819). */
// NONMATCHING: 727 bytes for 724, 164 of 171 instructions with registers masked (round 2936D, two texts, in a mini).
// Left: the start's y is read once ahead of both arms in the base (0x33d868) and in each arm here, its w in each arm in
// both; the first two reads of x stand the other way round (0x33d7a9, 0x33d7c3). Both differences taken whole by
// operator-() leave y in the arms and give 732 bytes.
int FUN_0033d700(Grid00342f30 *grid, int area, int cell, Float4A *point,
                 float *length) /* derived name */
{
    const Area00342f30 &from = grid->areas[area];
    const Cell00342f30 *start = &from.cells[cell];
    if (!start)
        return 0;
    const float size = from.width ? (from.max.x - from.min.x) / from.width : 0.0f;
    *point = start->position;
    *length = start->length;
    const float own = start->length;
    const float x = start->other.x - start->position.x;
    const float z = start->other.z - start->position.z;
    const int stepX = (x > 0.0f ? x : -x) > size ? (x >= 0.0f ? -1 : 1) : 0;
    const int stepZ = (z > 0.0f ? z : -z) > size ? (z >= 0.0f ? -1 : 1) : 0;
    int foundArea = 0;
    int foundCell = 0;
    if (!FUN_0033d9e0(grid, area, cell, stepX, stepZ, &foundArea, &foundCell))
        return 1;
    const Cell00342f30 &next = grid->areas[foundArea].cells[foundCell];
    const Float4A &position = start->position;
    const float wayX = next.position.x - position.x;
    const float wayZ = next.position.z - position.z;
    const float square = wayX * wayX + wayZ * wayZ;
    const float scale = square - 1e-5f * 1e-5f > 0.0f ? 1.0f / sqrtf(square) : 0.0f;
    const float unitX = scale * wayX;
    const float unitZ = scale * wayZ;
    if (unitX * x + unitZ * z < 0.0f) {
        const float sum = next.length + own;
        if (sum > 1e-5f) {
            const float half = size * 0.5f;
            const float along = std::min(half, next.length * half / sum);
            point->set(position.x + along * unitX, position.y, position.z + along * unitZ,
                       position.w);
            *length = along + own;
        } else {
            *point = position;
            *length = 0.0f;
        }
    } else if (own < next.length) {
        const float half = size * 0.5f;
        point->set(position.x + unitX * half, position.y, position.z + unitZ * half, position.w);
        *length = half + start->length;
    }
    return 1;
}
