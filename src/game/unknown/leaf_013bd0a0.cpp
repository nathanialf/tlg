/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_memory.h"

/* FUN_013bd0a0: a collected object's block of a size and a kind with its
 * head written, not linked in the list of objects (a string is kind 0x1c,
 * FUN_00dd06f0; a userdata 0x1b, FUN_00dba890), null for size 0
 * (tlg_hks_memory.h's allocateHead). derived name */
void *FUN_013bd0a0(lua_State *s, size_t size, unsigned type)
{
    if (!size)
        return 0;
    return allocateHead(s, size, type);
}
