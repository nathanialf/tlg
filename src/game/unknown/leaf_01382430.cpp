/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object0098dc40.h"

/* derived names: the lowest and the highest of two points, lane by lane,
 * with the second's w: the box has the third
 * corner's (0x13824df) and a quad's box its own (0x1382576). The second point
 * is read first: the loop's pointer stands at the quad flag, +0x40
 * (0x13824c7) */
static inline Float4A lowest(const Float4A &a, const Float4A &b) /* derived name */
{
    return Float4A(b.x > a.x ? a.x : b.x, b.y > a.y ? a.y : b.y, b.z > a.z ? a.z : b.z, b.w);
}

static inline Float4A highest(const Float4A &a, const Float4A &b) /* derived name */
{
    return Float4A(b.x < a.x ? a.x : b.x, b.y < a.y ? a.y : b.y, b.z < a.z ? a.z : b.z, b.w);
}

/* derived names: makes the query's boxes once, one per face: the lowest and
 * the highest of its three corners, of the fourth too for a quad, each with
 * the third corner's w */
void FUN_01382430(Object0098dc40 *object) /* derived name */
{
    if (object->boxed)
        return;
    unsigned count = object->faces.size();
    if (count) {
        object->boxes.resize(count);
        const Entry01347230 *face = object->faces.begin();
        Box0098dc40 *box = object->boxes.begin();
        for (; count; --count, ++face, ++box) {
            box->low = lowest(lowest(face->points[0], face->points[1]), face->points[2]);
            box->high = highest(highest(face->points[0], face->points[1]), face->points[2]);
            if (face->unknown40) {
                box->low = lowest(face->points[3], box->low);
                box->high = highest(face->points[3], box->high);
            }
        }
    }
    object->boxed = 1;
}
