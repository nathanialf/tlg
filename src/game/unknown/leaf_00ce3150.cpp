/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_objectlist.h"
#include "tlg_game_collector00ce2470.h"
#include "tlg_game_objectlist_update.h"

/* derived names: FUN_00ce3150 and FUN_00ce3790 bring the queue's lists of
 * shapes and of components up to date (FUN_00cdde30 calls them on the lists
 * at +0x148 and +0x110, and at +0x30, +0xa0 and +0xd8): the lists' own
 * member, instantiated here */
template void ObjectList00ce2900<PhysicsShape>::update();
template void ObjectList00ce2900<PhysicsExt>::update();
