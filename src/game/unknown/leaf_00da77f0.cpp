/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_compiler00da5b20.h"

/* derived names: an expression as FUN_00da77f0 reads it: its kind and the
 * instruction it was compiled to (its index among the function's) */
struct Expression00da77f0 { /* derived name */
    int kind;
    int unknown4;
    u32 info; /* +0x8 */
};

/* derived name: Lua's getcode: the instruction an expression was compiled
 * to, found in the last block or walked to from the first */
static inline u32 &getCode(FuncState00da5b20 *fs, const Expression00da77f0 *e)
{
    const u32 slot = e->info & 0xff;
    const u32 block = e->info >> 8;
    CodeBlock00da77f0 *b;
    if (fs->pc >> 8 == block) {
        b = fs->lastBlock;
    } else {
        b = fs->firstBlock;
        for (u32 i = 0; i < block; ++i)
            b = b->next;
    }
    return b->code[slot];
}

/* Lua's luaK_setoneret by its kinds (derived name): a call (kind 14) made
 * to keep its one result in its register (kind 13, the register its
 * instruction's A), a vararg (kind 15) made to give one result (its B
 * set to 2, the width of B by the opcode's mode) and relocatable (kind 12) */
// NONMATCHING: 17/81, 317 bytes against 336 (round 1217S, one compile): the slot taken before the
// block, as leaf_00dacb80.cpp's instructionAt, gives the base's `movzx r9d, cl` in the entry. Left:
// the base forms the instruction's address as a value after the walks' join (`lea rdi, [r9*4]; add
// rdi, [rdx + 0x400]`, at all three uses, the byte read too) where this build folds it into each
// access (`[rdx + r8*4]`); the switch and the walks are the base's
void FUN_00da77f0(Compiler00da5b20 *self, Expression00da77f0 *e) /* derived name */
{
    if (e->kind == 14) {
        e->kind = 13;
        e->info = getCode(self->funcState, e) & 0xff;
    } else if (e->kind == 15) {
        const u32 i = getCode(self->funcState, e);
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
        getCode(self->funcState, e) = set | 2 << 17;
        e->kind = 12;
    }
}
