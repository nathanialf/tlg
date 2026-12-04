/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_value00d7ee10.h"

/* derived names: slot 8 of the vtable at 0x16baba8 (its pointer at
 * 0x16babf8; leaf_00d7ee10.cpp has slot 13): bit 2 of the flags at +0x26
 * set, then the counted reference at +0x248 filled when it is empty, as
 * slot 13 fills its argument's. Class and method unknown. */
struct Object00d7ece0 /* derived name */
{
    u8 unknown0[0x26];
    u8 flags26; /* +0x26 */
    u8 unknown27[0x221];
    AtomicRef0045c470<Object016b9108> held248; /* +0x248 */
};

void FUN_00d7ece0(Object00d7ece0 *self) /* derived name */
{
    self->flags26 |= 4;
    if (self->held248.get() == 0)
        self->held248.set(Value00d7ee10::make());
}
