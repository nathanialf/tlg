/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_objectlist.h"
#include "tlg_game_collector00ce2470.h"
#include "tlg_game_objectlist_update.h"

/* derived names: FUN_013af8f0 and FUN_013afea0 empty a list of components
 * and one of shapes (FUN_00cd9230 calls them on the lists at +0xd8, +0xa0 and
 * +0x30, and on those at +0x148 and +0x110): the lists' own member,
 * instantiated here */
template void ObjectList00ce2900<PhysicsExt>::clear();
template void ObjectList00ce2900<PhysicsShape>::clear();
