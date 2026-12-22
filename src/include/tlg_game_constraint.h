/* src/include/tlg_game_constraint.h: the classes whose types register as
 * "Constraint", "ConstraintTargetExt", "ConstraintData" and
 * "ConstraintPivot" (game region; docs/TARGETS.md). The class names and the
 * names in quotes are the registrations' strings; every other name here is
 * derived. */
#ifndef TLG_GAME_CONSTRAINT_H
#define TLG_GAME_CONSTRAINT_H

#include <stddef.h>

#include "tlg_game_node.h"
#include "tlg_game_rigidbodyext.h"
#include "tlg_math.h"
#include "tlg_game_object00ccfd00.h"
#include "tlg_game_object016b85e0.h"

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
    /* out of line (constraintpivot.cpp), inlined by the link: FUN_00cd3940's stores after it
     * are paired in sixteens from the vptr's (0xcd3a82), so its unit did not see the pivots' */
    ConstraintPivot(const Name &name, int type);

    /* derived names: a body's point taken when one of its x, y and z is
     * 0.0001 or more from the given one's, the object then marked (bit 0 of
     * its flags). Defined in leaf_013af040.cpp: the base's one caller,
     * FUN_0076c070, copies the point it hands over lane by lane as integers
     * (`mov rcx, [0x5817760]` at 0x76c370, `vmovd` for each compare), so its
     * unit saw a call; the link inlines both */
    void setPivot(int index, const Float4 &point);

    /* derived name: the size of a difference (0x76c38a: both subtractions
     * and a blend on 0 < d), as Object016d1b90's */
    static float magnitude(float d)
    {
        return d > 0.0f ? d : -d;
    }

    u8 unknown58[0x8];
    Float4 pivots[2]; /* +0x60: "pivot0", +0x70: "pivot1" */
};

class Constraint;

/* FUN_00cccd40 registers it (FUN_00cbb0e0 at 0xccd1a5: the name
 * "ConstraintTargetExt", the parent "EntityExt", the size 0x40; the type at
 * D_5945c20) with the field record "Constraint" at +0x38. Its vtable is at
 * 0x16d19b0 (config/vtables.derived.base.txt); its destructors are the
 * root's (slots 0 and 1 are 0x1386090 and 0x1386110, folded), so the
 * constraint is held by plain pointer: the constraint that makes the target
 * stores itself there (FUN_00ccd350) and clears it before it takes the
 * target out of its node (FUN_00ccd4f0). Built in line by its creator
 * FUN_00cccbd0: the base built from the name, then the pointer cleared
 * (0xccccfe) */
class ConstraintTargetExt : public Object01343880
{
  public:
    ConstraintTargetExt(const Name &name) : Object01343880(name), constraint(0) {}

    virtual ~ConstraintTargetExt() {}

    u8 unknown34[0x4];
    Constraint *constraint; /* +0x38: "Constraint" */
};

/* FUN_00ccbc40 registers it (FUN_00cbb0e0 at 0xccca19: the name
 * "Constraint", the parent "PhysicsExt", the size 0x90; the type at
 * D_5945c18) with the field records "ConstraintData" at +0x60,
 * "RigidBodyExt" at +0x68 and +0x70, "ConstraintTargetExt" at +0x78 and
 * +0x80, "broken" +0x88 and "userData" +0x8c. Its vtable is at 0x16b92a0
 * (config/vtables.derived.base.txt), stored by its constructor FUN_00ccd350
 * and its complete destructor FUN_00ccd4f0, which tail-calls PhysicsExt's
 * (0xced570). The destructor takes each target that has a node out of it
 * under the world's write lock (its constraint cleared first); then the
 * references are released and the base's destructor runs. FUN_00ccd920,
 * slot 1, is the deleting one. The constructor makes the two targets in a
 * loop (`lea r14, [r15+r13*8+0x78]`, `cmp r13, 2`). The destructor is the
 * class's key function, so its file emits the vtable; its other slots are
 * not traced. */
class Constraint : public PhysicsExt
{
  public:
    /* FUN_00ccd350 (func_00ccd350.cpp); its creator FUN_00ccbae0 calls it
     * (0x90 bytes) */
    Constraint(const Name &name);
    virtual ~Constraint();

    /* the two bodies (FUN_00eadcb0 compares them with a pair's) */
    RigidBodyExt *bodyA() const /* derived name */
    {
        return bodies[0].get();
    }

    RigidBodyExt *bodyB() const /* derived name */
    {
        return bodies[1].get();
    }

    /* derived names: a body let go by compare-and-swap, the constraint then
     * marked (bit 3 of its flags; FUN_0076c070 at 0x76c4d0 and 0x76c580) */
    void clearBodyA()
    {
        bodies[0].clear();
        flags |= 8;
    }

    void clearBodyB()
    {
        bodies[1].clear();
        flags |= 8;
    }

    void setData(ConstraintData *value);               /* derived name; FUN_0134c610 */
    void setBody(unsigned index, RigidBodyExt *value); /* derived name; FUN_0134c6f0 */

    /* the body at an index let go, the same bit set (the ragdoll node
     * constraints' destructors, tlg_game_object016c7880.h: `or byte
     * [r15+0x20], 8` after each of the two) */
    void clearBody(unsigned index) /* derived name */
    {
        bodies[index].clear();
        flags |= 8;
    }

    u8 unknown5c[0x4];
    AtomicRef0045c470<ConstraintData> data;    /* +0x60: "data" */
    AtomicRef0045c470<RigidBodyExt> bodies[2]; /* +0x68: "body0", +0x70: "body1" */
    AtomicRef0045c470<ConstraintTargetExt>
        targets[2];    /* +0x78: "ConstraintTargetExt"; derived name */
    int broken;        /* +0x88: "broken" (record kind 0) */
    unsigned userData; /* +0x8c: "userData" (record kind 1) */

  private:
    /* the target taken out of its node under the world's write lock: the
     * target and its node are read before the lock is taken (`mov rbx,
     * [r15+0x28]` before `call 0xd8f040`), the reference read again after
     * the store at +0x38 (`mov r15, [r14+0x78]` at 0xccd525) */
    static inline void
    detach(const AtomicRef0045c470<ConstraintTargetExt> &target); /* derived name */

    /* detach and removeLocked are defined with the destructor
     * (leaf_00ccd4f0.cpp), where the world's lock is known: the physics
     * units that read the class through this header (FUN_00eadcb0) cannot
     * include the script registry's header with Havok's (each declares the
     * placement new) */
    static inline void removeLocked(Object016b85e0 *node,
                                    ConstraintTargetExt *target); /* derived name */
};

static_assert(offsetof(ConstraintData, maxLinearImpulse) == 0x48 &&
                  sizeof(ConstraintData) == 0x58 && offsetof(ConstraintPivot, pivots) == 0x60 &&
                  sizeof(ConstraintPivot) == 0x80 && offsetof(Constraint, data) == 0x60 &&
                  offsetof(Constraint, targets) == 0x78 && offsetof(Constraint, userData) == 0x8c &&
                  sizeof(Constraint) == 0x90 && offsetof(ConstraintTargetExt, constraint) == 0x38 &&
                  sizeof(ConstraintTargetExt) == 0x40,
              "Constraint");

#endif
