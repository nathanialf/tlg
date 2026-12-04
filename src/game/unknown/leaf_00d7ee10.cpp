/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_value00d7ee10.h"

/* derived names: slot 13 of the vtable at 0x16baba8 (its pointer at
 * 0x16bac20; leaf_00d7ee00.cpp has slot 9), called with an object whose
 * counted reference at +0x248 it fills when empty; its own object is not
 * read. Class and method unknown. */
struct Object00d7ee10;

/* derived name: the object slot 13 is given: a counted reference another
 * thread may replace at +0x248; nothing else is traced */
struct Target00d7ee10 /* derived name */
{
    u8 unknown0[0x248];
    AtomicRef0045c470<Object016b9108> held248; /* +0x248 */
};

void FUN_00d7ee10(Object00d7ee10 *self, Target00d7ee10 *target) /* derived name */
{
    if (target->held248.get() == 0)
        target->held248.set(Value00d7ee10::make());
}
