/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b8db8.h"

/* derived names: slot 13 of the vtable at 0x16b8db8 (its pointer at
 * 0x16b8e30): stores the record its argument points to at +0x38 and returns
 * 1, the body of slot 5 (FUN_00ca41a0). */
int Object016b8db8::slot13(Target016b8db8 *const *target)
{
    unknown38 = *target;
    return 1;
}
