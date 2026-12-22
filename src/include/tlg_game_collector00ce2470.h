/* src/include/tlg_game_collector00ce2470.h: the collector FUN_00ce2470
 * fills with physics shapes (game region; docs/TARGETS.md): the home of the
 * collector and FUN_013b0c60's declaration, for
 * leaf_00ce2470.cpp, leaf_013b0c60.cpp and the callers of FUN_00ce2470.
 * Every name here is derived. */
#ifndef TLG_GAME_COLLECTOR00CE2470_H
#define TLG_GAME_COLLECTOR00CE2470_H

#include "tlg_game_array.h"
#include "tlg_game_objectlist.h"
#include "tlg_game_node.h"
#include "tlg_game_physicsshape.h"

/* derived name: the shape taken into the queue at its front under the
 * queue's lock, a reference to it held there (leaf_013b0c60.cpp) */
void FUN_013b0c60(ObjectList00ce2900<PhysicsShape> *queue, PhysicsShape *shape);

struct Collector00ce2470 { /* derived name */
    u8 unknown0[0x110];
    ObjectList00ce2900<PhysicsShape> queue110; /* +0x110 */
    ObjectList00ce2900<PhysicsShape> queue148; /* +0x148 */
};

/* derived names: a shape in no list (neither link set) is taken into the queue at
 * +0x148 when it is a compound, with each of its children after it, into the
 * one at +0x110 otherwise (leaf_00ce2470.cpp) */
void FUN_00ce2470(Collector00ce2470 *collector, const Ref00503fb0<PhysicsShape> &shape);

#endif
