/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016aac80.h"
#include "tlg_game_object016aaa40.h"

/* called with the object by the destructor when the pointer at +0xc8 of
 * the object at 0x57c9390 is set, as FUN_00507f80 is for Object016aac80;
 * not traced */
void FUN_00507e10(Target00507f80 *target, Object016aaa40 *object); /* derived name */

/* derived name: the complete destructor: the object taken out of what the
 * object at 0x57c9390 holds at +0xc8, the two pools given up (the one at
 * +0x198 first), the part at +0x128, when there is one, stopped and
 * emptied, slot 28 called through the vtable, then the members released,
 * last first, and Object016a9990's destructor (`jmp 0x42ca10`).
 * FUN_00501420 is the deleting one. The destructor is the class's key
 * function, so this file emits the vtable. */
Object016aaa40::~Object016aaa40()
{
    if (Target00507f80 *target = D_57c9390->unknownc8)
        FUN_00507e10(target, this);
    pool198.shutdown();
    pool190.shutdown();
    if (part128.get()) {
        FUN_00516350(part128.get());
        part128.clear();
    }
    FUN_00502f90();
}
