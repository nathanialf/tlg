/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_load.h"

/* derived name: a reference read from the source (eight bytes), its value
 * pushed from the table at index 2 under it as an integer key */
void FUN_00dcbbb0(Source00dce910 *source) /* derived name */
{
    const u64 reference = readValue<u64>(source);
    hksi_lua_rawgeti(source->state, 2, static_cast<int>(reference));
}
