/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_compiler00da5b20.h"
#include "tlg_game_scriptcode.h"

/* Lua's luaK_setoneret by its kinds (derived name): a call (kind 14) made
 * to keep its one result in its register (kind 13, the register its
 * instruction's A), a vararg (kind 15) made to give one result (its B
 * set to 2, the width of B by the opcode's mode) and relocatable (kind 12) */
void FUN_00da77f0(Object016bb0c0 *self, Expression016bb0c0 *e) /* derived name */
{
    if (e->kind == 14) {
        e->kind = 13;
        e->info = SCRIPT_CODE(self->functions.top, e) & 0xff;
    } else if (e->kind == 15) {
        const u32 i = SCRIPT_CODE(self->functions.top, e);
        u32 set;
        switch (D_598aa20[i >> 25].mode) {
        case 2:
        case 4:
            set = i & 0xfc01ffff;
            break;
        default:
            set = i & 0xfe01ffff;
            break;
        }
        SCRIPT_CODE(self->functions.top, e) = set | 2 << 17;
        e->kind = 12;
    }
}
