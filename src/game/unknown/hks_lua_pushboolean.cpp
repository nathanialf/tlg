/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* Lua's lua_pushboolean: the int pushed as a boolean (tag 1), true for any
 * value but 0. It has no address of its own: the link inlines it at every
 * call. Out of line in its own unit, the push is a call at the caller's unit
 * stage, so the store of the stack's top that ends it is not there for the
 * caller's passes to merge with another path's: in FUN_0046b820 the three
 * nils' top stores are then one (the unit's dead store elimination sees all
 * three in one block) and the link merges the last with the push's (`add
 * rax, 0x30; jmp` to the shared `mov [r14+0x48], rax` at 0x46b9be). With
 * tlg_hks.h's inline pushBoolean the unit's InstCombine merges the third
 * nil's store into the join first and the second survives (round 1662E). */
void lua_pushboolean(lua_State *L, int b)
{
    HksObject *top = L->top;
    top->value.boolean = b != 0;
    top->type = 1;
    L->top = top + 1;
}
