/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_hks.h"
#include "tlg_game_object016bba90.h"

/* derived names: the profile library's graphheap (its name from the
 * library's table at 0x16bce60): the script heap written to the file its
 * string argument names by a writer (tlg_game_object016bba90.h) made and
 * destroyed here; returns no result */
// NONMATCHING: equal in the whole module (round 786D); its call to the writer's constructor
// resolves only through FUN_00dd2650's row, which is a draft
int FUN_00de4790(lua_State *s)
{
    Object016bba90 writer(s, hksi_luaL_checklstring(s, 1, 0));
    return 0;
}
