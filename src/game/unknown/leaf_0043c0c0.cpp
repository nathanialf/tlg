/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_simplesoldierai2ext.h"

void FUN_0043c0c0(SimpleSoldierAi2Ext *self, u32 code) /* derived name */
{
    if (code <= 0x9a)
        self->codes.push(code);
}
