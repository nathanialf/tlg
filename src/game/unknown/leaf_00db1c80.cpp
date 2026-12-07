/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_scriptcode.h"

// NONMATCHING: 473 bytes for 480: the walk back over the blocks: the base keeps the step to the chunk
// before ahead of the loop's head (entered by a jump) with its `mov edx, 0xf0` inside, where the build
// hoists the 0xf0 and lays the step out after the test; the stores of the local's type and structure are
// one place apart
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
        int type = declared.type;
        HksStructurePrototype *structure = declared.structure;
        new (var) Expression016bb0c0(6, i, type);
        var->structure = structure;
        if (base || !fs->scopes.top)
            return 6;
        if (BlockScope016bb0c0 *scope = fs->scopes.free) {
            ChunkStack<BlockScope016bb0c0, 16>::Chunk *chunk = fs->scopes.current;
            for (;;) {
                if (scope == chunk->start) {
                    chunk = chunk->prev;
                    if (!chunk)
                        break;
                    scope = chunk->start + 15;
                } else
                    --scope;
                if (scope->activeLocals <= i) {
                    scope->upvalues = 1;
                    break;
                }
            }
        }
        return 6;
    }
    return 0;
}
