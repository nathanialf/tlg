/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_load.h"

/* derived name: the loader's value on the stack's top kept: a copy stored
 * in the table of kept values (argument 2) under the next count */
void FUN_00dcde90(Source00dce910 *loader)
{
    hksi_lua_pushvalue(loader->state, -1);
    hksi_lua_rawseti(loader->state, 2, ++loader->keptCount);
}
