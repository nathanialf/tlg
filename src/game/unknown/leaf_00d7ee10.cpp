/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016bac08.h"
#include "tlg_game_value00d7ee10.h"

/* derived names: slot 1 of the vtable at 0x16bac08 (its pointer at
 * 0x16bac20; slot 13 counted from 0x16baba8, whose slot 9 is
 * leaf_00d7ee00.cpp), the class of D_57ac8a0 (tlg_game_object016bac08.h), called with an object whose
 * counted reference at +0x248 it fills when empty; its own object is not
 * read. */

/* derived name: the object slot 13 is given: a counted reference another
 * thread may replace at +0x248; nothing else is traced */
struct Target00d7ee10 /* derived name */
{
    u8 unknown0[0x248];
    AtomicRef0045c470<Object016b9108> held248; /* +0x248 */
};

void Object016bac08::FUN_00d7ee10(Target00d7ee10 *target)
{
    if (target->held248.get() == 0)
        target->held248.set(Value00d7ee10::make());
}
