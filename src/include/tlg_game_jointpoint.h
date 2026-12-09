/* src/include/tlg_game_jointpoint.h: the point of a named joint of the model
 * in a slot of the cameras' record, for the files that hold their own
 * VECTOR_W (game region; docs/TARGETS.md). Every name here is derived.
 *
 * Included only by files that include tlg_game_vector.h already (each a
 * copy of the constants and its initializer's stores of them): the
 * function is static, so each file's copy reads that file's VECTOR_W. */
#ifndef TLG_GAME_JOINTPOINT_H
#define TLG_GAME_JOINTPOINT_H

#include "tlg_math.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_name.h"
#include "tlg_game_object016c7d08.h"
#include "tlg_game_vector.h"

/* derived names: the joint the name names in the model of the object in
 * the cameras' slot (leaf_00613440.cpp) */
Joint0148a5e0 *FUN_00613520(Cameras057c9390 *self, u32 slot, const Name *name); /* derived name */

/* derived names: the point (+0x1c0) of the joint the name names in the
 * model in the cameras' slot (0 the player, 1 the creature), the file's
 * VECTOR_W when there is none. The default is copied lane by lane, each
 * half of it read right before its two stores (0x69165f: the point's slot
 * is the caller's, its address handed on later); a point assigned to a
 * member is carried in integer registers to the stores after the test
 * (0x674ad8, 0x674b81: the temporary's lanes only moved) */
static inline Float4A jointPoint(Cameras057c9390 *cameras, u32 slot,
                                 const Name &name) /* derived name */
{
    Float4A point(reinterpret_cast<const Float4Data &>(VECTOR_W));
    if (Joint0148a5e0 *joint = FUN_00613520(cameras, slot, &name))
        point = joint->point1c0();
    return point;
}

#endif
