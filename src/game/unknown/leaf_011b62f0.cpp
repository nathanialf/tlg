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

/* derived names: the points' heights (their y) classified along their
 * order, each step `unknown / last` apart: 8 when a rise of more than 1
 * between two used points is steeper than 60 degrees, 16 when such a fall
 * is, else by the first pair of used points more than cos(30 degrees)
 * apart: 2 when it rises more steeply than 30 degrees, 4 when it falls so,
 * 1 otherwise (and when there are no points). From each used point the
 * points after it are compared until one is further than the larger of
 * 1 / tan(60 degrees) and cos(30 degrees). */
// NONMATCHING: 465 bytes for 465, 62/113 single-unit (round 1511E, 3 compiles): blocks and float code the
// base's (sin and cos by their float overloads: sinf and cosf fold as builtins). Left: the indices in other
// registers (i in rsi, j in rdx; the base rdx, rdi), the first point's y addressed as point +4 in the base
// (`lea r8, [item+0x10]`, here +0x14), and the first-pair test's order (the base `result == 1` first, this
// build the flag first, either way the source is written).
int FUN_011b86b0(Item011b62f0 *items, int last, float unknown) /* derived name */
{
    const float steep = tanf(1.04719758f);
    const float cosLimit = cos(0.52359879f);
    const float sinLimit = sin(0.52359879f);
    int result = 1;
    if (last < 0)
        return result;
    const float step = 1.0f / last * unknown;
    const float slopeLimit = sinLimit / cosLimit;
    const float reach = 1.0f / steep > cosLimit ? 1.0f / steep : cosLimit;
    for (int i = 0; i <= last; ++i) {
        if (!items[i].used)
            continue;
        bool compared = false;
        for (int j = i + 1; j <= last; ++j) {
            if (!items[j].used)
                continue;
            const float rise = items[j].point.y - items[i].point.y;
            const float run = step * (j - i);
            const float slope = rise / run;
            if ((rise > 0.0f ? rise : -rise) > 1.0f) {
                if (slope > steep)
                    return 8;
                if (slope < -steep)
                    return 16;
            }
            if (result == 1 && !compared && run > cosLimit) {
                compared = true;
                if (slope > slopeLimit)
                    result = 2;
                else if (slope < -slopeLimit)
                    result = 4;
            }
            if (run > reach)
                break;
        }
    }
    return result;
}
