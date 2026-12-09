/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_memory.h"

/* FUN_013bd790: a block of a size and a kind for a thread, null for size 0
 * (tlg_hks_memory.h's allocateMemory). derived name */
void *FUN_013bd790(lua_State *s, size_t size, int kind)
{
    if (!size)
        return 0;
    return allocateMemory(s, size, kind);
}
