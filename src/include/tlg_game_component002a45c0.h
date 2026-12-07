/* src/include/tlg_game_component002a45c0.h: a node's component of the type
 * D_581b510 points to (GameObjectExt) found by its name (game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_COMPONENT002A45C0_H
#define TLG_GAME_COMPONENT002A45C0_H

#include "tlg_game_gameobjectext.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"

/* the first component of `node` of the type D_581b510 points to whose int
 * at +0x30 is non-zero and whose name at +0x54 is `name`; with `skipMarked`
 * one with bit 0 of its flags at +0x5c set is passed over; null without a
 * node (leaf_002a45c0.cpp) */
GameObjectExt *FUN_002a45c0(Object016b85e0 *node, const Name *name,
                            int skipMarked); /* derived name */

#endif
