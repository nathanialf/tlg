/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_memory.h"

/* FUN_00d98ac0: a collected object of a size and a kind (an upvalue is
 * kind 0x12, FUN_00df0050), null for size 0 (tlg_hks_memory.h's
 * allocateObject). derived name */
// NONMATCHING: 563 bytes for 563, 130/140 in a module with hks_assert.cpp (round 1626E). With
// externalAllocate's report out of line the loop's header (the allocation) is not an exiting block in
// the unit's stage and LoopRotate leaves it (cookbook 17980): every block is the base's in order. Left:
// (1) the threshold's load folded into the compare (`cmp rax, [r12+0x180]`; the base loads it into rcx
// and folds the bytes in use: `threshold < used` written gives the base's loads but `cmp rcx, [rax+0x18]`);
// (2) the head's `or` order: the base's ((size, kind), white) is the source's, here Reassociate's
// ((kind, size), white) (stage-1 IR: `or %kind, %size`).
void *FUN_00d98ac0(lua_State *s, size_t size, unsigned type)
{
    if (!size)
        return 0;
    return allocateObject(s, size, type);
}
