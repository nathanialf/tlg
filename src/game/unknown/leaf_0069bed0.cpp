/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cb648.h"

/* the names the constructor gives the object (D_1594000 is also the name of
 * func_004b6900.cpp's file name) */
extern const char D_158d940[16];
extern const char D_1594000[11];

/* derived names: the class's constructor, out of line (its creator
 * FUN_0069bd70 calls it): the root built from the name, the names empty, the
 * locks free, the arrays empty with their owner's index and the words
 * cleared; then the
 * object at +0x28 made and sized, and the two names given. Defining it here
 * emits the vtable and the inline destructor with it. */
Object016cb648::Object016cb648(const Name &name)
    : Object016b9108(name), debugFlags(0), sleepMsecForPrepareTick(0),
      sleepMsecForAnimationPostPhysics(0), sleepMsecForProxyPostPhysics(0)
{
    object28 = new Object00d25a10;
    FUN_00d273a0(object28, 0x4000);
    name30 = Name(D_158d940, false);
    name34 = Name(D_1594000, false);
}
