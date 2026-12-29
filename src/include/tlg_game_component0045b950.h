/* src/include/tlg_game_component0045b950.h: the component FUN_0045b950
 * looks a joint's child up for (game region; docs/TARGETS.md). Every name
 * here is derived. */
#ifndef TLG_GAME_COMPONENT0045B950_H
#define TLG_GAME_COMPONENT0045B950_H

#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"

struct SimpleSoldierAi2Ext; /* tlg_game_simplesoldierai2ext.h */

/* the child of the joint the name at 0x57d548c names whose record under the
 * key at 0x57d52a0 carries the name at 0x57d5490, or null
 * (leaf_0045b950.cpp) */
Object016b85e0 *FUN_0045b950(const SimpleSoldierAi2Ext *component); /* derived name */

#endif
