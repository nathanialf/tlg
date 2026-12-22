/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_game_charactercontrollerext.h"
#include "tlg_game_scripteval00a2efa0.h"

/* derived names: a piece of script code run as the body of a function of the
 * object (leaf_00a2eaa0.cpp) */
int FUN_00a2eaa0(Object016b9108 *self, const char *code, int count,
                 const ScriptArgument00a2efa0 *arguments, int *result); /* derived name */

/* the template's addUnique over names, compiled once in leaf_004cd930.cpp */
extern template void Array05943280<Name>::addUnique(const Name &);

/* slot 11: with a time that is not zero, the command asked for by hand
 * requested while bit 1 of the flags is set, the line of script run while
 * bit 0 is not, then the requested commands made the current ones under the
 * current ones' lock */
void CharacterControllerExt::FUN_0069bb80(float time)
{
    if (fabsf(time) >= 1e-05f) {
        if ((characterControllerFlags & 2) && debugRequestControlCommand.index)
            requestControlCommands.addUnique(debugRequestControlCommand);
        if (!(characterControllerFlags & 1) && callLuaCommandLine.length())
            FUN_00a2eaa0(0, callLuaCommandLine.string(), 0, 0, 0);
        controlCommands.lock.lock();
        controlCommands = requestControlCommands;
        controlCommands.lock.unlock();
    }
}
