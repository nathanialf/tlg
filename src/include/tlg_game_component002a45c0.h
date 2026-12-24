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

extern const Name D_57cb0d8; /* derived name: the key of a node's own record */

/* derived name: the node of the record under the key D_57cb0d8 of `node` or
 * of the nearest above it that has one, null for none. The node is tested on
 * every turn and its parent again behind the call. The walk stands in line at
 * fifteen places of the base: eleven in FUN_002e38f0 (the first at 0x2e3be0),
 * 0x2e6720 in FUN_002e6470, 0x41cb80 and 0x41e5eb in FUN_0041c7c0 and
 * 0x421670 in FUN_004215c0. What is passed is a node alone, one that may be
 * null (0x2e47b6 tests it for the first time). Inferred: a free function, as
 * FUN_002a45c0 is; no byte tells it from a member of the node */
inline Object016b85e0 *recordNode(Object016b85e0 *node)
{
    while (node) {
        if (GameObjectExt *record = FUN_002a45c0(node, &D_57cb0d8, 1))
            return record->node;
        if (!node->parent)
            break;
        node = node->parent;
    }
    return 0;
}

#endif
