/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b3a20.h"

/* the two names slot 5 links the reference at +0x28 under
 * (func_00ad6110.cpp) */
extern Name D_582cf54; /* derived name */
extern Name D_582cf58; /* derived name */

/* the complete destructor: the links of the object the reference at +0x28
 * holds taken out, then the base's destructor (FUN_00ad5a00) tail-called.
 * FUN_00ad5ee0, slot 1, is the deleting one (the body inlined there). The
 * destructor is the class's key function, so this file emits the vtable. */
Object016b3a20::~Object016b3a20()
{
    unlinkAll(held28);
}

/* derived name: slot 5 (FUN_00ad5fb0): the reference at +0x28 set to a new
 * object of links with room for 512 (FUN_00c63220), which is then linked
 * under the two names in the links at +0xd0 of the object at 0x5938c40, each
 * with an empty second name made in the call (the zero stored to its own
 * slot after the links are read); Object016b6260's constructor is the same over its own names
 * (leaf_00b48ef0.cpp) */
void Object016b3a20::slot5()
{
    held28.set(FUN_00c63220(0x200));
    FUN_00c633b0(D_5938c40->links, D_582cf54, Name(), held28);
    FUN_00c633b0(D_5938c40->links, D_582cf58, Name(), held28);
}
