/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_scriptcode.h"

/* derived names: slot 34 of the vtable at 0x16bb0c0 (its pointer at 0x16bb1e0):
 * the numeric for's default step (Lua's fornum): the constant 1
 * loaded into the next register (opcode 0x19), the register taken, the
 * loop's hidden variables counted from 1 */
/* derived name: the constant set with its value before its type, as Lua's
 * setnvalue */
int numberConstant(Object016bb0c0 *self, float number)
{
    HksObject constant;
    constant.value.number = number;
    constant.type = 3;
    return FUN_00da9130(self, &constant);
}

/* derived name: as setsvalue */
int stringConstant(Object016bb0c0 *self, void *string)
{
    HksObject constant;
    constant.value.pointer = string;
    constant.type = 4;
    return FUN_00da9130(self, &constant);
}

/* derived name: the slot of a global in the function cache of globals: the
 * one its table holds, else two nil constants are added for it and the
 * first one is set in the table */
u32 globalSlot(Object016bb0c0 *self, u32 index)
{
    ScriptFunction016bb0c0 *fs = self->functions.top;
    HksObject key;
    key.value.integer = index;
    key.type = 2;
    HksObject found = FUN_00d9bf30(static_cast<HksTable *>(fs->unknown10), &key);
    u32 slot;
    if ((found.type & 0xf) == 2) {
        slot = found.value.boolean;
    } else {
        HksObject nil;
        nil.type = 0;
        slot = fs->constants.push(nil);
        self->functions.top->constants.push(nil);
        HksObject value;
        value.value.integer = slot;
        value.type = 2;
        FUN_00d9c0e0(static_cast<HksTable *>(fs->unknown10),
                     reinterpret_cast<lua_State *>(self->state), &key, &value);
    }
    return slot;
}

/* derived name: the step back of a walk over the chunks */
template <class T, int N, int Kept>
typename ChunkStack<T, N, Kept>::BackIterator ChunkStack<T, N, Kept>::previous(BackIterator it)
{
    T *e = it.get();
    if (e == it.chunk->start) {
        it.chunk = it.chunk->prev;
        it.element = it.chunk ? it.chunk->start + (N - 1) : 0;
    } else
        it.element = e - 1;
    return it;
}

template ChunkStack<Expression016bb0c0, 4>::BackIterator
    ChunkStack<Expression016bb0c0, 4>::previous(BackIterator);
template ChunkStack<BlockScope016bb0c0, 16>::BackIterator
    ChunkStack<BlockScope016bb0c0, 16>::previous(BackIterator);
template ChunkStack<Slot016bb0c0, 4>::BackIterator
    ChunkStack<Slot016bb0c0, 4>::previous(BackIterator);

void FUN_00daf320(Object016bb0c0 *self) /* derived name */
{
    codeABx(self, 0x19, self->functions.top->freeRegister, numberConstant(self, 1.0f));
    reserveRegisters(self, 1);
    self->functions.top->loops.top->hidden = 1;
}
