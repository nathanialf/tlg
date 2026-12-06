/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_hks.h"
#include "tlg_game_object016bba90.h"

/* derived names: the profile library's graphheap (its name from the
 * library's table at 0x16bce60): the script heap written to the file its
 * string argument names by a writer (tlg_game_object016bba90.h) made and
 * destroyed here; returns no result */
/* equal in a module with leaf_00dd2820.cpp and leaf_013c84c0.cpp (the writer's
 * constructor and its base's destructor, inlined by the link; round 1219B) */
int FUN_00de4790(lua_State *s)
{
    Object016bba90 writer(s, hksi_luaL_checklstring(s, 1, 0));
    return 0;
}
