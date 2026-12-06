/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_hks.h"
#include "tlg_hks_string.h"

/* FUN_00c89db0: the value at the stack's top stored in the table below it
 * under a string key (nil for a null key), both popped: Lua's lua_setfield
 * of index -2 as tlg_hks_string.h's setField writes it. derived name */
void FUN_00c89db0(lua_State *s, const char *k)
{
    setField(s, k);
}
