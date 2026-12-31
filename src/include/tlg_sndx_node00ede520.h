/* src/include/tlg_sndx_node00ede520.h: what is handed down the tree of a
 * player and the players under it (game region, the sndx runtime at 0xec18b0
 * to 0xf15220; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_SNDX_NODE00EDE520_H
#define TLG_SNDX_NODE00EDE520_H

#include "tlg_sndx_player.h"
#include "tlg_types.h"

/* derived name: a flag and a value handed to a player and to every player
 * under it: the flag is forced on when a parameter's group or a slot is
 * marked (+0xdc, +0x248) or the byte at +0x2ad is set; the next child is read
 * before the child is visited */
void FUN_00ede520(Player00edd500 *player, bool flag, float value);
/* derived name: the player reset with every player under it (leaf_00edcf70.cpp) */
void FUN_00edcf70(Player00edd500 *player); /* derived name */

#endif
