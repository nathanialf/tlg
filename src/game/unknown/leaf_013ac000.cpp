/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_objectlist.h"
#include "tlg_game_object016b8db8.h"
#include "tlg_game_object016cc398.h"
#include "tlg_game_objectlist_update.h"

/* derived names: FUN_013ac000 and FUN_013ac4f0 empty the lists of every ModifierGroup and of every
 * ModifierTarget (tlg_game_table00ca41c0.h): the lists' own member, instantiated here */
template void ObjectList00ce2900<Object016cc398>::clear();
template void ObjectList00ce2900<Object016b8db8>::clear();
