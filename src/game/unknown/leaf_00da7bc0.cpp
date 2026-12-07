/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

typedef ChunkStack<ScriptFunction016bb0c0, 4, 4>::Chunk FunctionChunk016bb0c0; /* derived name */

/* derived name: the index of an upvalue of a function, the variable it is
 * (a local or an upvalue of the function around it, and its index there)
 * looked up among the upvalues it has and added after them when it is not
 * one of them (Lua's indexupvalue) */
static inline int indexUpvalue(ScriptFunction016bb0c0 *fs, Name016bb0c0 *name,
                               const Expression016bb0c0 *var)
{
    int kind = var->kind;
    int info = var->info;
    if (fs->upvalues.top) {
        ChunkStack<Upvalue016bb0c0, 8>::Chunk *chunk = fs->upvalues.first;
        Upvalue016bb0c0 *upvalue = chunk->start;
        int i = 0;
        while (upvalue) {
            if (upvalue->local == (kind == 6) && upvalue->index == info)
                return i;
            if (upvalue == chunk->start + 7) {
                chunk = chunk->next;
                upvalue = chunk ? chunk->start : 0;
            } else
                ++upvalue;
            if (upvalue == fs->upvalues.free) {
                upvalue = 0;
                chunk = 0;
            }
            ++i;
        }
    }
    Upvalue016bb0c0 *added = fs->upvalues.free;
    added->name = name;
    added->index = info;
    added->local = kind == 6;
    fs->upvalues.push();
    return fs->upvalues.count - 1;
}

/* derived names: resolves a name into a variable (Lua's singlevar with
 * singlevaraux, walked without recursion): the functions being compiled
 * searched from the innermost out for a local of the name (FUN_00db1c80,
 * the innermost at the base level); found in an enclosing function, the
 * local is made an upvalue of each function from the one inside it up to
 * the innermost; found nowhere, the name is a global (kind 8, the name's
 * string constant). Called by slot 50 (FUN_00dadfd0) and FUN_00da7ba0 */
// NONMATCHING: 206 instructions for 213 single-unit (3 compiles): the searches and the global are the base's;
// residual: the forward walk (the base compares the next function with the next free one and then tests it
// for null on every path, where this build keeps a second copy of it), the upvalues' walk is dac4d0's class in
// reverse (the base compares a second copy of the next upvalue with the next free one, this build one copy;
// zeroing only the element there was compiled in round 1388D: 199 for 213, the base zeroes both with two cmoves
// after the chunk's step, so the copy comes from the chunk step's own compare, not from the zeroing), the name
// kept on the stack in the base ([rbp-0x48]) and the expression moved to r10 for the upvalues' walk
void FUN_00da7bc0(Object016bb0c0 *self, Name016bb0c0 *name, Expression016bb0c0 *var)
{
    var->unknown28 = 0;
    FunctionChunk016bb0c0 *chunk = 0;
    ScriptFunction016bb0c0 *fs = 0;
    if (self->functions.top) {
        chunk = self->functions.current;
        if (ScriptFunction016bb0c0 *free = self->functions.free) {
            if (free == chunk->start) {
                chunk = chunk->prev;
                fs = chunk ? chunk->start + 3 : 0;
            } else
                fs = free - 1;
        }
    }
    if (!FUN_00db1c80(fs, name, var, 1)) {
        do {
            if (fs) {
                if (fs == chunk->start) {
                    chunk = chunk->prev;
                    fs = chunk ? chunk->start + 3 : 0;
                } else
                    --fs;
            }
            if (!fs) {
                Constant016bb0c0 constant;
                constant.type = 4;
                constant.object = name;
                initExpression(var, 8, FUN_00da9130(self, &constant), -1);
                return;
            }
        } while (!FUN_00db1c80(fs, name, var, 0));
    }
    if (fs == self->functions.top)
        return;
    while (fs) {
        if (fs == chunk->start + 3) {
            chunk = chunk->next;
            fs = chunk ? chunk->start : 0;
        } else
            ++fs;
        if (fs == self->functions.free)
            fs = 0;
        if (!fs)
            break;
        var->info = indexUpvalue(fs, name, var);
        var->kind = 7;
    }
}
