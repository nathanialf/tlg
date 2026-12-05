/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: Lua's g_write by its arguments: the arguments from `first`
 * on, `count` of them, written to a file (FUN_00de97e0) */
int FUN_00de97e0(lua_State *state, HksIoFile *file, int first, int count);

/* derived name: Lua's io_write: the arguments written to the default output
 * file (slot 2 of the library's environment) */
int FUN_00de7d70(lua_State *s)
{
    return FUN_00de97e0(s, getIoFile(s, 2), 1, argumentCount(s) - 1);
}
