/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"

/* derived name: the base library's "rawget" (its entry in the table at
 * 0x16bc680): the table argument's value under the second argument, raw */
// NONMATCHING: 15/72, 270 bytes for 261 (round 1693E): hksi_hksL_checktable's type test, leaf_00deda10.cpp's
// residual (41/72 at 268 under the general reader its note describes). Left beside it: setTop's
// end, FUN_00deb930's residual: the base stores the top on both ways out of the loop and reads the base again
// after the store on the loop's way (0xdee32f, 0xdee339). Measured, round 1691E, under the general reader: with hksi_lua_rawget defined
// in another unit and inlined by the link this function is equal in a mini (72 instructions, 261 bytes: the
// link's JumpThreading clones the store before its GVN makes the reload). Not applied: the row FUN_00dbaac0
// holds the same hksi_lua_rawget in line where the link leaves it a call (119 bytes in a mini for 391).
int FUN_00dee290(lua_State *s)
{
    hksi_hksL_checktable(s, 1);
    luaL_checkany(s, 2);
    setTop(s, 2);
    hksi_lua_rawget(s, 1);
    return 1;
}
