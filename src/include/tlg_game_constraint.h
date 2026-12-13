/* src/include/tlg_game_constraint.h: the classes whose types register as
 * "Constraint", "ConstraintTargetExt", "ConstraintData" and
 * "ConstraintPivot" (game region; docs/TARGETS.md). The class names and the
 * names in quotes are the registrations' strings; every other name here is
 * derived. */
#ifndef TLG_GAME_CONSTRAINT_H
#define TLG_GAME_CONSTRAINT_H

#include <stddef.h>

#include "tlg_game_rigidbodyext.h"
#include "tlg_math.h"
#include "tlg_game_object00ccfd00.h"

/* FUN_00ccdee0 registers it (FUN_00cbb0e0 at 0xccec84: the name
 * "ConstraintData", the root as its parent, the size 0x58; the type at
 * D_5945c80) with the field records "type" (+0x38), "maxLinearImpulse"
 * (+0x48), "maxAngularImpulse" (+0x4c) and "inertiaStabilizationFactor"
 * (+0x50): the class of tlg_game_object00ccfd00.h (its constructor 0xccfbe0
 * stores the type at +0x38 and 1e9 at +0x48 and +0x4c), named there by its
 * destructor's address (its rows name it so, D15) */
typedef Object00ccfd00 ConstraintData;

/* FUN_00ccee50 registers it (FUN_00cbb0e0 at 0xccf407: the name
 * "ConstraintPivot", the parent "ConstraintData", the size 0x80; the type
 * at D_5945c88) with the field records "pivot0" at +0x60 and "pivot1" at
 * +0x70: a point per body, read unaligned (`vmovups` at 0x758004,
 * FUN_00757f20). Built in line by the creators of the classes over it, each
 * point the origin (w 1: the 32-byte constant stored at +0x60 by
 * FUN_00ccfe60 0xccff85, FUN_00ccd940 0xccda7e, FUN_00cd5380 0xcd54a8,
 * FUN_00e903d0 0xe904f8, after 0xccfbe0) */
class ConstraintPivot : public ConstraintData
{
  public:
    ConstraintPivot(const Name &name, int type)
        : ConstraintData(name, type),
          pivots{Float4(0.0f, 0.0f, 0.0f, 1.0f), Float4(0.0f, 0.0f, 0.0f, 1.0f)}
    {
    }

    u8 unknown58[0x8];
    Float4 pivots[2]; /* +0x60: "pivot0", +0x70: "pivot1" */
};

class ConstraintTargetExt;

/* FUN_00ccbc40 registers it (FUN_00cbb0e0 at 0xccca19: the name
 * "Constraint", the parent "PhysicsExt", the size 0x90; the type at
 * D_5945c18) with the field records "ConstraintData" at +0x60,
 * "RigidBodyExt" at +0x68 and +0x70, "ConstraintTargetExt" at +0x78 and
 * +0x80, "broken" +0x88 and "userData" +0x8c */
class Constraint : public PhysicsExt
{
  public:
    u8 unknown5c[0x4];
    ConstraintData *data;            /* +0x60 */
    RigidBodyExt *bodies[2];         /* +0x68; derived name */
    ConstraintTargetExt *targets[2]; /* +0x78: the target of each body; derived name */
    int broken;                      /* +0x88: "broken" (record kind 0) */
    unsigned userData;               /* +0x8c: "userData" (record kind 1) */
};

/* FUN_00cccd40 registers it (FUN_00cbb0e0 at 0xccd1a5: the name
 * "ConstraintTargetExt", the parent "EntityExt", the size 0x40; the type at
 * D_5945c20) with the
 * field record "Constraint" at +0x38 */
class ConstraintTargetExt : public Component00503fb0
{
  public:
    u8 unknown34[0x4];
    Constraint *constraint; /* +0x38 */
};

static_assert(offsetof(ConstraintData, maxLinearImpulse) == 0x48 &&
                  sizeof(ConstraintData) == 0x58 && offsetof(ConstraintPivot, pivots) == 0x60 &&
                  sizeof(ConstraintPivot) == 0x80 && offsetof(Constraint, data) == 0x60 &&
                  offsetof(Constraint, targets) == 0x78 && offsetof(Constraint, userData) == 0x8c &&
                  sizeof(Constraint) == 0x90 && offsetof(ConstraintTargetExt, constraint) == 0x38 &&
                  sizeof(ConstraintTargetExt) == 0x40,
              "Constraint");

#endif
