/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_memory.h"

/* FUN_00d98ac0: a collected object of a size and a kind (an upvalue is
 * kind 0x12, FUN_00df0050), null for size 0 (tlg_hks_memory.h's
 * allocateObject). derived name */
void *FUN_00d98ac0(lua_State *s, size_t size, unsigned type)
{
    if (!size)
        return 0;
    return allocateObject(s, size, type);
}
