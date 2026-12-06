/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object0096a0a0.h"

/* derived names: slot 6 of the vtable at 0x16b1508 (its pointer at
 * 0x16b1548; tlg_game_object0096a0a0.h): asks the object the reference at
 * +0x28 holds for its slot 6 with -1 and, when that is not 0, passes it to
 * FUN_0137f740 with the object, returning the answer (0 without the
 * object). It overrides slot 0 of the base at +0x10, Object016cc450's (the
 * vtable's part at offset to top -0x10, whose slot 0 is the thunk
 * 0x137f9d0, the body inlined; cookbook 1192). */
void FUN_0137f740(const Object0096a0a0 *self, Class137ba70 *target); /* derived name */

// The thunk 0x137f9d0 is not matched: the base reloads the pointer for the call from the
// adjusted object (`add rbx, -0x10; mov rsi, [rbx + 0x28]`), this from the first load's address
// before the adjustment (`mov rsi, [rbx + 0x18]`): InstCombine gives both loads one GEP here.
int Object0096a0a0::FUN_0137ba60() const
{
    int result = 0;
    if (unknown28.get()) {
        int value = unknown28.get()->FUN_00004340(-1);
        if (value) {
            FUN_0137f740(this, unknown28.get());
            result = value;
        }
    }
    return result;
}
