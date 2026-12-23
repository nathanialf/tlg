/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_simplesoldierai2ext.h"

/* derived names: slot 194 of the vtable at 0x16b2d80: FUN_0043c0c0 with 126
 * when FUN_004593b0 on the soldier's component returns 0 (FUN_004593b0
 * reads its +0x350, as FUN_004553c0 does). Class and method unknown. */

void FUN_00abec10(SimpleSoldierAi2Ext *self) /* derived name */
{
    if (!FUN_004593b0(self)) {
        FUN_0043c0c0(self, 126);
    }
}
