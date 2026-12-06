/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived names: an array of points, each with a value in its w */
struct Points011b62f0 { /* derived name */
    Float4A *points;    /* +0x0 */
    int count;          /* +0x8 */
};

/* derived names: a point with a flag before it (0x20 bytes), the element
 * FUN_011b86b0 works on; made a zero point, its flag not set */
struct Item011b62f0 { /* derived name */

    Item011b62f0() : point(0.0f, 0.0f, 0.0f, 0.0f) {}

    bool used;     /* +0x0 */
    Float4A point; /* +0x10 */
};

int FUN_011b86b0(Item011b62f0 *items, int last, float unknown); /* derived name */

/* derived name: FUN_011b86b0's result over a copy of the points from the
 * first one (after the first) whose w is not at most -2, every copy
 * flagged; 1 when there are fewer than two points, when the last point's w
 * is under -2 or when fewer than two points are left. */
int FUN_011b62f0(Points011b62f0 *self) /* derived name */
{
    const int count = self->count;
    if (count < 2)
        return 1;
    if (self->points[count - 1].w < -2.0f)
        return 1;
    int first = 0;
    for (int i = 1; i < count; ++i) {
        if (!(self->points[i].w <= -2.0f)) {
            first = i;
            break;
        }
    }
    const int left = count - first;
    if (left < 2)
        return 1;
    Item011b62f0 *items = new Item011b62f0[left];
    for (int i = 0; i < left; ++i) {
        items[i].point = self->points[first + i];
        items[i].used = true;
    }
    const int result = FUN_011b86b0(items, left - 1, 10.0f);
    delete[] items;
    return result;
}
