/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a7650.h"
#include "tlg_game_object016aaa40.h"

/* called with the object by the destructor when the pointer at +0xc8 of
 * the object at 0x57c9390 is set (leaf_00500bf0.cpp), and by slot 8
 * without the test; not traced */
void FUN_00507e10(Target00507f80 *target, Object016aaa40 *object); /* derived name */

/* derived name: slot 8 (the classes over this one end theirs with it): the
 * object taken out of what the object at 0x57c9390 holds at +0xc8, slot 28
 * called through the vtable, Object016a9990's slot 8, then the two counted
 * references at +0xb8 and +0xc0 emptied again, the two blocks' pointers
 * cleared and the two pools given up (the one at +0x198 first), as the
 * destructor does */
void Object016aaa40::slot8()
{
    FUN_00507e10(D_57c9390->smallAnimals(), this);
    FUN_00502f90();
    Object016a9990::slot8();
    referenceb8.clear();
    referencec0.clear();
    blockc8 = 0;
    blockd0 = 0;
    pool198.shutdown();
    pool190.shutdown();
}
