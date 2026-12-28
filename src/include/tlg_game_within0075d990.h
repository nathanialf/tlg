/* src/include/tlg_game_within0075d990.h: the test FUN_0075d990 and
 * FUN_0075de10 add an object by, and the two functions (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_WITHIN0075D990_H
#define TLG_GAME_WITHIN0075D990_H

#include "tlg_game_counted00760920.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived name: the joint an object is measured from (func_007606f0.cpp) */
extern Name D_5817360;

/* derived name: the owner of a component (leaf_00d500c0.cpp) */
Object016b85e0 *FUN_00d500c0(Object01343880 *component); /* derived name */

/* derived name: a reference to the object added to `out`: always for a
 * negative radius, else when the object lies within the radius of the
 * position, measured from the joint D_5817360 names in the model of the
 * object's owner (FUN_00d500c0, FUN_00ca2f80) or, without one, from the
 * object's node (+0x120 of either). FUN_0075d990 holds it in line
 * (0x75da72 on): its own passes saw the object as an argument, so the
 * reference's slot is not read back after the raise (BasicAA: a phi of the
 * searches' phis is MayAlias, an argument is not). FUN_0075de10 writes the
 * same test in its own loop (0x75df77 on): its references keep slots of
 * their own (rbp-0x78, rbp-0x80), as temporaries of the function do, where
 * the inliner's lifetime markers on a helper's would let them share the
 * lock waits' slots (InlineFunction.cpp:1139 of 3.7.1; round 1980S) */
static inline void addWithin(Array00760920 *out, Counted00760920 *object, const Float4A &position,
                             float radius) /* derived name */
{
    if (radius < 0.0f) {
        out->push(Ref00503fb0<Counted00760920>(object));
        return;
    }
    s16 index = -1;
    Skeleton0148a5e0 skeleton = {0};
    if (Object016b85e0 *owner = FUN_00d500c0(object)) {
        skeleton.model = FUN_00ca2f80(owner);
        if (skeleton.model)
            index = skeleton.jointIndex(D_5817360);
    }
    const Object016b85e0 *from = index < 0 ? object->node : skeleton.model->joints.at(index).get();
    const float x = position.x - from->unknown120.x;
    const float y = position.y - from->unknown120.y;
    const float z = position.z - from->unknown120.z;
    if (sqrtf(x * x + y * y + z * z) < radius)
        out->push(Ref00503fb0<Counted00760920>(object));
}

void FUN_0075d990(Array00760920 *out, Object016b85e0 *node, const Float4A &position,
                  float radius);                                              /* derived name */
void FUN_0075de10(Array00760920 *out, const Float4A &position, float radius); /* derived name */

#endif
