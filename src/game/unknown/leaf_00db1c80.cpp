/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_scriptcode.h"

// NONMATCHING: 473 bytes for 480, 92/120: the walk back over the blocks only. Read in round 1776S (0
// compiles): two things differ and both are decided before register allocation. (1) The base makes the
// chunk's last element in the step block as `mov edx, 0xf0; add rdx, [rcx + 0x100]` (0xdb1e27): the constant
// is defined there and killed by the add, so machine LICM did not hoist it; this build hoists it (`mov esi,
// 0xf0` before the loop) and the two-address pass unfolds the load (`mov rcx, [start]; add rcx, rsi`).
// MachineLICM hoists a rematerializable constant from any block of an outermost loop with a preheader, so
// in the base the step block is not in such a loop when LICM runs. (2) The base's layout is step, compare,
// decrement, test (the chain compare, decrement, test, step rotated at the test): block placement put the
// test after the decrement, which it does only when the step's edge into the test is cold against the
// decrement's (MachineBlockPlacement's CFG conflict test); here the chain is compare, decrement, step,
// test. Lead: both say the step is colder or outside the loop in the base: the walk's shape in the source
// (the step to the chunk before as the outer part of two loops, or as the exit of the element loop), not
// registers. The stores of the local's type and structure are one place apart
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
