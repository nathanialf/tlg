/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_objectlist.h"
#include "tlg_game_object016ae1c0.h"

/* derived names: the object at +0x70 of the one the pointer at 0x57c9390
 * holds, as far as this file reads it: a list of the objects of the class at
 * 0x16ae1c0 at +0xa0 (its lock at +0xd4) */
struct Member057c9390_70 { /* derived name */
    u8 unknown0[0xa0];
    ObjectList00ce2900<Object016ae1c0> objectsa0; /* +0xa0 */
};

/* derived name: an object in no list (neither link set, 0x7f1122) is put
 * first in the member's list, which keeps a reference of its own (the count
 * raised without a null test, 0x7f113e); slot 8 of the class (FUN_00805330)
 * calls it */
void FUN_007f1100(Member057c9390_70 *member, Object016ae1c0 *object) /* derived name */
{
    if (object->next || object->pprev)
        return;
    addReference(object);
    member->objectsa0.add(object);
}
