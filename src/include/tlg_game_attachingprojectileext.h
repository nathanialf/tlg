/* src/include/tlg_game_attachingprojectileext.h: the component class whose
 * type registers as "AttachingProjectileExt" (game region;
 * docs/TARGETS.md). The class and field names in quotes are the
 * registration's strings; every other name here is derived. */
#ifndef TLG_GAME_ATTACHINGPROJECTILEEXT_H
#define TLG_GAME_ATTACHINGPROJECTILEEXT_H

#include <stddef.h>

#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"

/* the class of the type D_5823930 points to: FUN_009f6ea0 registers it
 * (FUN_00cbb0e0 at 0x9f86db: the name "AttachingProjectileExt", the parent
 * "EntityExt", the size 0x90) with the field records "flag" at +0x34,
 * "attachingSpeedThreshold" +0x38, "raycastOffset" +0x3c,
 * "raycastScale_Physics" +0x40, "raycastScale_SkinMesh" +0x44, "SceneRoot"
 * +0x48, "attachOffset" +0x50, "dragLocalOffset" +0x60, "dragScale" +0x70,
 * "dragLinear" +0x74 and "dragSquare" +0x78 */
struct AttachingProjectileExt : Object01343880 {
    /* +0x34: "flag"; the script functions PhysicsSetAPFlag_* set or clear
     * one bit each (FUN_00a14a60: 0x10) */
    unsigned flags34;
    u8 unknown38[0x44];
    /* +0x7c: not a registered field; tested non-zero by the script function
     * PhysicsIsAttachedProjectile (FUN_00a148f0) */
    u8 attached7c;
    u8 unknown7d[0x13];
};

static_assert(offsetof(AttachingProjectileExt, flags34) == 0x34 &&
                  offsetof(AttachingProjectileExt, attached7c) == 0x7c &&
                  sizeof(AttachingProjectileExt) == 0x90,
              "AttachingProjectileExt");

/* the node's component of the class, and through `attached` whether it is
 * attached to something; `attached` is left as it was for a node without one
 * (FUN_00aba0f0: 0xaba161 to 0xaba1c9; the same search and question in
 * FUN_004477a0 before 0x44846e and 0x44869f, not yet written). Defined in
 * leaf_009f6bc0.cpp, beside the class's own slot that searches a node for
 * this type */
AttachingProjectileExt *findAttachingProjectile(Object016b85e0 *node,
                                                bool *attached); /* derived name */

#endif
