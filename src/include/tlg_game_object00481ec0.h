/* src/include/tlg_game_object00481ec0.h: the holder of the soldiers
 * (FUN_00481a70 adds one, FUN_00481ec0 takes one off, FUN_00481c10 puts one
 * in a group by name) (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_OBJECT00481EC0_H
#define TLG_GAME_OBJECT00481EC0_H

#include <stddef.h>

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_simplesoldierai2ext.h"
#include "tlg_game_soldiers00481ec0.h"
#include "tlg_game_target004ad600.h"

/* the soldier put in the group of the name, the group made when there is
 * none (leaf_00481c10.cpp) */
void FUN_00481c10(Object00481ec0 *holder, SimpleSoldierAi2Ext *soldier,
                  const Name &name); /* derived name */

#endif
