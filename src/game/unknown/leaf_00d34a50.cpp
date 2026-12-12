/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00d34a50.h"
#include "tlg_game_object01388080.h"
#include "tlg_libc.h"

/* derived names: the collector's first list filled from the object's first
 * list, each item that draws with its distance from the view to the middle
 * of its shape's box, under the world's read lock; or FUN_00d338a0's fill.
 * The totals, when given, gain the thirteen lists' counts. FUN_00d34e50
 * calls it (0xd36541, 0xd365d1). */
// NONMATCHING: 13/224 single-unit, 1059 bytes against 1009 (two compiles). The model, the tests, the box's middle
// (`low + high`: the base loads the high corner and adds the low one), sqrtf's estimate, pushOwned and the thirteen
// totals are the base's. Left: (1) the base KEEPS the outer loop of one pass (`xor r13d, r13d` at 0xd34a7a, `inc r13;
// cmp r13d, 1; jne 0xd34ab0` at 0xd34cf0: a 64-bit counter compared as 32 bits, never used in the body, the world
// read again and the lock taken and given back inside it); this build removes a loop whose bound is the constant 1,
// so the bound was not a constant when the loop passes ran (a count handed in and folded later is the lead); the
// constants hoisted before the item loop here follow from it; (2) the base tests the shape's count (0xd34b26) before
// the flags' second mask (`and edx, 0x101200` at 0xd34b33); this build tests the mask first in both forms tried
// (`continue` lines, nested ifs).
void Object00d34a50::FUN_00d34a50(Collector00d34a50 *collector, int sorted, Totals00d34a50 *totals)
{
    if (sorted != 0) {
        const float x = collector->view->x;
        const float y = collector->view->y;
        const float z = collector->view->z;
        for (unsigned list = 0; list != 1; ++list) {
            D_5938c40->world->lockRead();
            for (unsigned i = 0; i < lists[list].size(); ++i) {
                Item00d34a50 *item = lists[list].at(i);
                if (item->count30 != 0 && !(item->flags & 0x101)) {
                    const Shape00d34a50 *shape = item->shape;
                    if (shape != 0 && shape->count21c != 0 && !(item->flags & 0x101200)) {
                        const float dx = (shape->lowX + shape->highX) * 0.5f - x;
                        const float dy = (shape->lowY + shape->highY) * 0.5f - y;
                        const float dz = (shape->lowZ + shape->highZ) * 0.5f - z;
                        collector->lists[list].pushOwned(
                            Entry00d34a50(item, sqrtf(dx * dx + dy * dy + dz * dz)));
                    }
                }
            }
            D_5938c40->world->unlockRead();
        }
    } else {
        FUN_00d338a0(collector, 1, "", 1);
    }
    collector->filled6d0 = 1;
    if (totals != 0) {
        for (int i = 0; i < 13; ++i) {
            totals->items += lists[i].size();
            totals->entries += collector->lists[i].size();
        }
    }
}
