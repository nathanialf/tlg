/* src/include/tlg_game_object016d1b90.h: the class whose vtable is at
 * 0x16d1b90 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016D1B90_H
#define TLG_GAME_OBJECT016D1B90_H

#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object00cef280.h"
#include "tlg_game_object00ccfd00.h"
#include "tlg_math.h"

/* derived names: the class whose vtable is at 0x16d1b90
 * (config/vtables.derived.base.txt, stored by its creator FUN_00cd3940,
 * leaf_00cd3940.cpp, and its destructor FUN_013af0a0), derived from
 * Object00ccfd00: its five slots are the two destructors and the root's
 * three. 0x110 bytes: from the constructor: the points (0, 0, 0, 1) at
 * +0x60 and +0x70, three empty counted references from +0x80, null at
 * +0xa0, 0 at +0xa8, (1, 0, 0, 1) at +0xac, 0 at +0xbc, (0, 0, 1, 0) at
 * +0xc0, (0, 1, 0, 0) at +0xd0 and at +0xe0 (an aligned 16-byte store:
 * the class is 16-byte aligned), (-90, 90, -90, 90) at +0xf0, 30 at
 * +0x100, 0 at +0x104 and 0.8 at +0x108. The destructor is implicit: the
 * complete one, FUN_013af070, is a jump to the base-object one,
 * FUN_013af0a0 (the references released last to first, then a tail call
 * of the base's destructor FUN_00ccfd00), and the deleting one,
 * FUN_013af080, calls it: its cost is over the inline limit of 325 (the
 * inline hint). The class has no key function, so the creator's unit
 * emits the vtable with them. Its type is D_5945de0 (the creator leaves it
 * for the root's constructor), which FUN_00cd3b40 registers (FUN_00cbb0e0
 * at 0xcd51d5: the name "ConstraintRagdoll", the parent "ConstraintPivot",
 * the size 0x110): the names in quotes below are its field records'; the
 * constructor's values above fall on them as the motor angle (0, 0, 0, 1),
 * the plane axes (0, 0, 1, 0), the twist axes (0, 1, 0, 0) and the two
 * pairs of limits (-90, 90). */
class Object016d1b90 : public Object00ccfd00 /* derived name */
{
  public:
    Object016d1b90(const Name &name)
        : Object00ccfd00(name, 6), pivot0(0.0f, 0.0f, 0.0f, 1.0f), pivot1(0.0f, 0.0f, 0.0f, 1.0f),
          motorAngle(0.0f, 0.0f, 0.0f, 1.0f), planeAxis0(0.0f, 0.0f, 1.0f, 0.0f),
          planeAxis1(0.0f, 0.0f, 1.0f, 0.0f), twistAxis0(0.0f, 1.0f, 0.0f, 0.0f),
          twistAxis1(0.0f, 1.0f, 0.0f, 0.0f), coneHalfAngle(30.0f), maxFrictionTorque(0.0f),
          angularLimitsTauFactor(0.8f)
    {
        planeAngleLimits[0] = -90.0f;
        planeAngleLimits[1] = 90.0f;
        twistAngleLimits[0] = -90.0f;
        twistAngleLimits[1] = 90.0f;
    }

    /* derived name: the plane angle limits taken when either differs from
     * the given by more than 0.0001, the object then marked (bit 0 of its
     * flags; RagdollNodeConstraint's constructor at 0x7a764e and the
     * creators of the classes over it, 0x7a6b35): both differences taken
     * before the test (the mask of their magnitudes loaded once, 0x7a6b4c,
     * and the second's reads sunk after the first branch) */
    void setPlaneAngleLimits(const float *limits)
    {
        const float change0 = magnitude(planeAngleLimits[0] - limits[0]);
        const float change1 = magnitude(planeAngleLimits[1] - limits[1]);
        if (change0 > 0.0001f || change1 > 0.0001f) {
            planeAngleLimits[0] = limits[0];
            planeAngleLimits[1] = limits[1];
            flags |= 1;
        }
    }

    /* derived name: the size of a difference (the constructor at 0x7a75df:
     * both subtractions and a blend on 0 < d) */
    static float magnitude(float d)
    {
        return d > 0.0f ? d : -d;
    }

    u8 unknown58[0x8];
    Float4 pivot0;                         /* +0x60: "pivot0" */
    Float4 pivot1;                         /* +0x70: "pivot1" */
    Ref00503fb0<Target00ea8480> unknown80; /* +0x80: "ConstraintMotor" */
    Ref00503fb0<Target00ea8480> unknown88; /* +0x88: "ConstraintMotor" */
    Ref00503fb0<Target00ea8480> unknown90; /* +0x90: "ConstraintMotor" */
    u8 unknown98[0x8];
    Float4 motorAngle;            /* +0xa0: "motorAngle" */
    Float4A planeAxis0;           /* +0xb0: "planeAxis0" (FUN_01225d40 reads it with vmovaps) */
    Float4 planeAxis1;            /* +0xc0: "planeAxis1" */
    Float4 twistAxis0;            /* +0xd0: "twistAxis0" */
    Float4A twistAxis1;           /* +0xe0: "twistAxis1" (an aligned store) */
    float planeAngleLimits[2];    /* +0xf0: "planeAngleLimits" (record kind 5) */
    float twistAngleLimits[2];    /* +0xf8: "twistAngleLimits" (record kind 5) */
    float coneHalfAngle;          /* +0x100: "coneHalfAngle" */
    float maxFrictionTorque;      /* +0x104: "maxFrictionTorque" */
    float angularLimitsTauFactor; /* +0x108: "angularLimitsTauFactor" */
};

static_assert(__builtin_offsetof(Object016d1b90, pivot0) == 0x60 &&
                  __builtin_offsetof(Object016d1b90, motorAngle) == 0xa0 &&
                  __builtin_offsetof(Object016d1b90, planeAxis0) == 0xb0 &&
                  __builtin_offsetof(Object016d1b90, twistAxis1) == 0xe0 &&
                  __builtin_offsetof(Object016d1b90, planeAngleLimits) == 0xf0 &&
                  __builtin_offsetof(Object016d1b90, coneHalfAngle) == 0x100 &&
                  __builtin_offsetof(Object016d1b90, angularLimitsTauFactor) == 0x108 &&
                  sizeof(Object016d1b90) == 0x110,
              "ConstraintRagdoll");

#endif
