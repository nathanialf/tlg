/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived names: the binary chunk loader's state as FUN_00dcde90 reads
 * it: its script state and the count of values it has kept (each in the
 * table at the frame's second slot under its count) */
struct ChunkLoader00dcde90 {
    lua_State *state;
    u8 unknown8[0x20];
    u64 keptCount; /* +0x28 */
};

/* derived name: the loader's value on the stack's top kept: a copy stored
 * in the table of kept values (argument 2) under the next count */
void FUN_00dcde90(ChunkLoader00dcde90 *loader)
{
    hksi_lua_pushvalue(loader->state, -1);
    hksi_lua_rawseti(loader->state, 2, ++loader->keptCount);
}
