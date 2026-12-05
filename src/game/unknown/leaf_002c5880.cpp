/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_links00c63970.h"
#include "tlg_game_object003319f0.h"
#include "tlg_game_object016a7ea8.h"
#include "tlg_game_object016a8110.h"

extern Type00503fb0 *D_57cb390; /* derived name: the volume's type (leaf_002b0b70.cpp) */

/* derived name: the second name of every link the object makes and takes
 * out (func_00c64800.cpp) */
extern Name D_59396f0;

/* slot 10 (FUN_002c5880): each volume among the object's children has its
 * state bits advanced, slot 9 or slot 8 asked for it as they say; then each
 * name at +0x30 not at +0x48 linked under D_59396f0 in the object the
 * reference at +0x28 holds, a name at both taken out of +0x48 instead, the
 * links of the names left at +0x48 taken out, and the names at +0x30 copied
 * to +0x48 */
// NONMATCHING: 92/179 in the module, 673 bytes against 689: the volumes' loop is equal; in the
// names' part the base keeps &names48 in a stack slot and &D_59396f0 in r15 across the first
// loop, loads names30's block in each arm of the search (`mov r8, [r12+0x30]` twice) and zeroes
// ebx before the first count's test; here &names48 is in r14 and the block is loaded once above
void Object016a8110::slot10(Object003319f0 *object, void *argument)
{
    Holder003319f0 *holder = object->holder;
    const unsigned count = holder->children.size();
    for (unsigned i = 0; i < count; ++i) {
        Object016b85e0 *child = holder->children.at(i);
        if (!child->isKindOf(D_57cb390))
            continue;
        Object016a7ea8 *volume = static_cast<Object016a7ea8 *>(child);
        if (volume->flags288 & 8) {
            if (volume->flags288 & 6)
                volume->flags288 &= ~8u;
            if (!(volume->flags288 & 4))
                volume->flags288 |= 2;
        }
        if (volume->flags288 & 0x10) {
            if (volume->flags288 & 4)
                volume->flags288 &= ~0x10u;
            volume->flags288 |= 4;
        }
        if (volume->flags288 & 4) {
            slot9(object, argument, volume);
            volume->flags288 &= ~4u;
            if (!(volume->flags288 & 0x10))
                volume->flags288 &= ~0x200u;
        } else if ((volume->flags288 & 2) && !(volume->unknown24 & 0x80)) {
            slot8(object, argument, volume);
            volume->flags288 &= ~2u;
            if (unknown60)
                volume->flags288 |= 0x200;
        }
        volume->flags288 &= ~0x18u;
    }
    for (unsigned i = 0; i < names30.size(); ++i) {
        if (!names48.removeSwapFirst(names30.at(i)))
            FUN_00c633b0(D_5938c40->links, D_59396f0, names30.at(i), held28);
    }
    for (unsigned i = 0; i < names48.size(); ++i)
        FUN_00c63970(D_5938c40->links, &D_59396f0, &names48.at(i), &held28);
    names48 = names30;
}
