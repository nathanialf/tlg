/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_stretch003df1b0.h"
#include "tlg_libc.h"

/* derived names: the stretch of the path from the first point to the last
 * added to the ring: the box about its left edges, a flat one made 1 high,
 * is looked for among the boxes held: over a smaller one that it touches the
 * stretch takes that one's place, a larger one keeps its own (null) */
// NONMATCHING: 1117 bytes for 1116, 85 of 273 instructions equal in place (round 2944D, r699, in a linked
// mini). Left: two registers of the box's choices (0x3dee1a, 0x3dee22), the first point's number kept over the
// loop's step (0x3dee62 to 0x3dee78), the order in which the two corners are read (0x3deedd) and the addresses
// of a point's two edges, which the base keeps (0x3df007, 0x3df041)
Stretch003df1b0 *FUN_003ded50(Object003df1b0 *self, PathPoints003df1b0 *path, int first,
                              int last) /* derived name */
{
    Stretch003df1b0 *stretch = &self->stretches[self->next];
    Float4A low(0.0f, 0.0f, 0.0f, 0.0f);
    Float4A high(0.0f, 0.0f, 0.0f, 0.0f);
    for (unsigned i = 0; first + i <= (unsigned)last; ++i) {
        const Float4A edge = path->at(first + i).leftEdge;
        if (i == 0) {
            low = edge;
            high = edge;
        } else {
            const float x = edge.x;
            const float y = edge.y;
            const float z = edge.z;
            low =
                Float4A(low.x < x ? low.x : x, low.y < y ? low.y : y, low.z < z ? low.z : z, low.w);
            high = Float4A(high.x > x ? high.x : x, high.y > y ? high.y : y,
                           high.z > z ? high.z : z, high.w);
        }
    }
    const float height = high.y - low.y;
    if ((height > 0.0f ? height : -height) < 1.0f) {
        low.y -= 0.5f;
        high.y += 0.5f;
    }
    const Float4A lowest(low.x < high.x ? low.x : high.x, low.y < high.y ? low.y : high.y,
                         low.z < high.z ? low.z : high.z, low.w);
    const Float4A highest(low.x > high.x ? low.x : high.x, low.y > high.y ? low.y : high.y,
                          low.z > high.z ? low.z : high.z, high.w);
    bool replaced = false;
    for (unsigned i = 0; i < self->count; ++i) {
        Stretch003df1b0 *held = &self->stretches[i];
        if (lowest.x <= held->high.x && highest.x >= held->low.x && lowest.y <= held->high.y &&
            highest.y >= held->low.y && lowest.z <= held->high.z && highest.z >= held->low.z) {
            const float x = highest.x - lowest.x;
            const float y = highest.y - lowest.y;
            const float z = highest.z - lowest.z;
            const float heldX = held->high.x - held->low.x;
            const float heldY = held->high.y - held->low.y;
            const float heldZ = held->high.z - held->low.z;
            if (!(sqrtf(x * x + y * y + z * z) >
                  sqrtf(heldX * heldX + heldY * heldY + heldZ * heldZ)))
                return 0;
            stretch = held;
            replaced = true;
            break;
        }
    }
    stretch->outlineCount = 0;
    stretch->low = lowest;
    stretch->high = highest;
    stretch->count = 0;
    for (unsigned i = first; i <= (unsigned)last; ++i) {
        const PathPoint &point = path->at(i);
        stretch->addToOutline(point.rightEdge);
        if (stretch->count + 1 < Stretch003df1b0::POINTS)
            stretch->points[stretch->count++] = point;
    }
    for (int i = last; i >= first; --i)
        stretch->addToOutline(path->at(i).leftEdge);
    if (!replaced) {
        self->next = self->next + 1 >= Object003df1b0::STRETCHES ? 0 : self->next + 1;
        ++self->count;
    }
    return stretch;
}
