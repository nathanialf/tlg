/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_scriptcode.h"

/* derived name: finds a name among a function's active locals, the last
 * declared first (Lua's searchvar); when found the expression is made the
 * local (kind 6, its index, the type of its declaration) and, unless asked
 * for the base level, the block the local belongs to is marked as having an
 * upvalue (Lua's markupval); returns 6, or 0 when not found */
int FUN_00db1c80(ScriptFunction016bb0c0 *fs, HksString *name, Expression016bb0c0 *var,
                 int base) /* derived name */
{
    for (int i = fs->activeCount - 1; i >= 0; --i) {
        if (localVariable(fs, i).name != name)
            continue;
        const Slot016bb0c0 &declared = fs->parameterTypes.at(i);
        new (var) Expression016bb0c0(6, i, declared.type, declared.structure);
        if (base)
            return 6;
        for (ChunkStack<BlockScope016bb0c0, 16>::BackIterator it = fs->scopes.last();
             BlockScope016bb0c0 *scope = it.get(); it = fs->scopes.previous(it)) {
            if (scope->activeLocals <= i) {
                scope->upvalues = 1;
                break;
            }
        }
        return 6;
    }
    return 0;
}
