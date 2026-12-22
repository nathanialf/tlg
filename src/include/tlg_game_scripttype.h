/* src/include/tlg_game_scripttype.h: the game's numbering of the script
 * values' types (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_SCRIPTTYPE_H
#define TLG_GAME_SCRIPTTYPE_H

#include "tlg_hks.h"
#include "tlg_hks_index.h"

/* derived name: the game's type of each of the VM's tags 0 to 8 (nil 0,
 * boolean 1, number 2, string 3, table 4, function 5, light userdata 6,
 * userdata 7, thread 8; leaf_0047cbc0.cpp); one table for seven functions of
 * several files (FUN_0047dea0 at 0x47dfa5, FUN_008ecf10 at 0x8ed030) */
extern const int D_151e510[9];

/* derived name: the type of the value at an index in the game's numbering
 * (D_151e510), -1 outside the frame or for a tag past 8 */
static inline int gameType(lua_State *s, int index)
{
    const int type = typeAtUnchecked(s, index);
    return (unsigned)type <= 8 ? D_151e510[type] : -1;
}

#endif
