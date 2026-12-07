/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

/* derived names: the function at 0x16bb290, beside FUN_00daba20 (0x16bb288)
 * in the same table: declares the script's implicit "arg" parameter of a
 * vararg function, as Lua 5.1's parser does under LUA_COMPAT_VARARG: the
 * name "arg" made in the state's table of names, declared at the parameter
 * count with type -1, the count raised and the vararg byte set to 7 (Lua's
 * VARARG_HASARG | VARARG_NEEDSARG | VARARG_ISVARARG). */
void FUN_00dabe70(CodeGen016bb0c0 *self) /* derived name */
{
    declareLocal(self, "arg", 3, self->functions.top->parameterCount, -1);
    ++self->functions.top->parameterCount;
    self->functions.top->vararg = 7;
}
