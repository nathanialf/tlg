/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* hksi_lua_setmetatable out of line (its body tlg_hks.h's inline): the
 * value at an index given the stack's top value as its metatable, which is
 * popped; nothing done when the index reaches no value */
void FUN_00ddb270(lua_State *s, int index)
{
    hksi_lua_setmetatable(s, index);
}
