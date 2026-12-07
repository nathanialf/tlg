/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b8db8.h"

/* derived names: slot 5 of the vtable at 0x16b8db8 (its pointer at
 * 0x16b8df0) and of the one at 0x16b9048 (its pointer at 0x16b9080): stores
 * the record its argument points to at +0x38 and returns 1. Slot 13
 * (FUN_00ca41b0) has the same body. */
int Object016b8db8::slot5(Target016b8db8 *const *target)
{
    unknown38 = *target;
    return 1;
}
