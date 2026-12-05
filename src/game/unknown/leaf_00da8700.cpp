/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

/* derived names: puts an expression in some register and returns it (Lua's
 * luaK_exp2anyreg): a value already in a register stays there (its jumps
 * resolved into it when it is not a local's), else it goes to the next free
 * register */
int FUN_00da8700(CodeGen016bb0c0 *self, Expression016bb0c0 *e) /* derived name */
{
    FUN_00da7fc0(self, e);
    if (e->kind == 13) {
        if (e->trueJumps == e->falseJumps)
            return e->info;
        if ((u32)e->info >= self->functions.top->activeCount) {
            FUN_00db01b0(self, e, e->info);
            return e->info;
        }
    }
    toNextRegister(self, e);
    return e->info;
}
