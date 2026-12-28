/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_links002e1b30.h"
#include "tlg_game_object016c7d08.h"
#include "tlg_game_objectlist.h"
#include "tlg_game_objectlist_update.h"
#include "tlg_game_simpleai2ext.h"

/* a character taken off the third list: out of the world's list of its own type as well (0x134794c) */
inline void objectUnshared(SimpleAi2Ext *object)
{
    FUN_002210c0(D_57c9390->world38, object);
}

/* derived name: FUN_013475a0 empties the world's list of characters (tlg_game_links002e1b30.h): the
 * lists' own member, instantiated here */
template void ObjectList00ce2900<SimpleAi2Ext>::clear();
