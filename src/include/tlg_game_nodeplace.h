/* src/include/tlg_game_nodeplace.h: a node's rotation and position by value
 * (node_place.cpp; game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_NODEPLACE_H
#define TLG_GAME_NODEPLACE_H

#include "tlg_game_object016b85e0.h"
#include "tlg_game_vector00fdab40.h"

Vector4Loop rotationOf(const Object016b85e0 *node); /* derived name: +0x140 */
Vector4Loop positionOf(const Object016b85e0 *node); /* derived name: +0x120 */

#endif
