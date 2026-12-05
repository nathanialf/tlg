/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_compiler00da5b20.h"
#include "tlg_game_scriptcode.h"

/* derived names: Lua's luaK_setmulret (luaK_setreturns with LUA_MULTRET) by
 * the kinds of FUN_00da77f0: a call (kind 14) made to keep all its results
 * (the low byte of its C cleared), a vararg (kind 15) made to give all its
 * values (its B cleared, the width of B by the opcode's mode) into the next
 * free register, which it takes */
void FUN_00daa450(CodeGen016bb0c0 *self, Expression016bb0c0 *e) /* derived name */
{
    if (e->kind == 14) {
        SCRIPT_CODE(self->functions.top, e) &= 0xffff00ff;
    } else if (e->kind == 15) {
        u32 &i = SCRIPT_CODE(self->functions.top, e);
        switch (D_598aa20[i >> 25].mode) {
        case 2:
        case 4:
            i &= 0xfc01ffff;
            break;
        default:
            i &= 0xfe01ffff;
            break;
        }
        i = (self->functions.top->freeRegister & 0xff) | (i & 0xffffff00);
        reserveRegisters(self, 1);
    }
}
