/* src/include/tlg_game_object00cf14d0.h: the rigid-body snooper (game
 * region; docs/TARGETS.md). derived names throughout. */
#ifndef TLG_GAME_OBJECT00CF14D0_H
#define TLG_GAME_OBJECT00CF14D0_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_linkedext.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_rigidbodyext.h"

/* derived names: the snooper the script functions "RBSnooper_Suspend" and
 * "RBSnooper_Resume" take (FUN_00cf2930, FUN_00cf29f0: an object of the
 * type D_5946918 points to, or one derived from it). The type registers as
 * "RBSnoopExt" under "EntityExt" (0xcf0ac1: 0x68 bytes; the field names in
 * quotes are its): while it is enabled it holds a locked array of rigid
 * bodies, counted references (the raise in the append at 0x7269ce, the
 * release of the element taken out at 0x726c2f). Four functions set a word
 * of every body under the array's lock: active (FUN_00cf1790,
 * FUN_00cf18e0) and simulation (FUN_00cf1630, FUN_00cf14d0). */
class Object00cf14d0 : public LinkedExt013b2e90 /* derived name */
{
  public:
    int enable; /* +0x48: "enable" */
    /* +0x4c: "flags": what the holder is asked to do with the snooper at its next
     * pass (FUN_00cf2540): bit 0 suspend and then mark bit 1, bit 2
     * suspend, bit 3 resume, bit 4 and bit 5 the word at +0x58 of each
     * element set or cleared */
    u32 requests4c;
    Array01343a80<AtomicRef0045c470<RigidBodyExt>> elements; /* +0x50: "RigidBodyExt" */
};

void FUN_00cf14d0(Object00cf14d0 *self); /* derived name: suspends the elements */
void FUN_00cf1630(Object00cf14d0 *self); /* derived name: resumes the elements */
/* derived name: the node's rigid body entered in the snooper's array, its children's too where
 * `children` is set (leaf_00cf0e60.cpp) */
void FUN_00cf0e60(Object00cf14d0 *snooper, Object016b85e0 *node, int children);
void FUN_00cf1790(Object00cf14d0 *self); /* derived name: the elements' word at +0x58 set */
void FUN_00cf18e0(Object00cf14d0 *self); /* derived name: the elements' word at +0x58 cleared */

#endif
