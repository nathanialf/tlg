/* src/include/tlg_game_object016c7880.h: the class whose vtable is at
 * 0x16c7880, RagdollNodeConstraint, and the classes over it (game region;
 * docs/TARGETS.md). Names in quotes are the registrations'; every other
 * name here is derived. */
#ifndef TLG_GAME_OBJECT016C7880_H
#define TLG_GAME_OBJECT016C7880_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object01343880.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016d1b90.h"

/* derived names: the component at +0xb0 of the classes below (handed to
 * FUN_00c5a160 when its node at +0x28 is set): two counted references
 * another thread may replace, at +0x68 and +0x70; emptying one sets bit 3
 * of the root class's flags (`or byte [r15+0x20], 8` after each, through
 * the object read before the exchange) */
class Node016c7880 : public Object01343880 /* derived name */
{
  public:
    void clearUnknown68() /* derived name */
    {
        unknown68.clear();
        flags |= 8;
    }

    void clearUnknown70() /* derived name */
    {
        unknown70.clear();
        flags |= 8;
    }

  private:
    u8 unknown34[0x34];
    AtomicRef0045c470<Object016b9108> unknown68; /* +0x68 */
    AtomicRef0045c470<Object016b9108> unknown70; /* +0x70 */
};

/* derived names: the node the classes below follow at +0x40: the first of
 * the references in its array at +0x240 (FUN_007a88e0) */
class Leader016c7880 : public Object016b85e0 /* derived name */
{
  public:
    u8 unknown238[0x8];
    Array01343a80<Ref00503fb0<Object016b85e0>> followed; /* +0x240 */

    /* the first node followed, or none (FUN_007a88e0: the reference copied
     * and dropped around the read) */
    Ref00503fb0<Object016b85e0> first() const /* derived name */
    {
        return followed.size() ? followed.at(0) : Ref00503fb0<Object016b85e0>();
    }
};

/* derived names: a vector added to a position (FUN_007a88e0) */
struct Offset016c7880 { /* derived name */
    float x;
    float y;
    float z;
};

/* RagdollNodeConstraint: the class whose vtable is at 0x16c7880
 * (config/vtables.derived.base.txt, stored by its constructor FUN_007a7110
 * and by its destructor FUN_007a7960). Its type is D_5818878, which
 * FUN_007b3320 registers (FUN_00cbb0e0 at 0x7c5b4b: the name
 * "RagdollNodeConstraint", the size 0x100): the names in quotes below are
 * its field records'. Counted references at +0x38, +0x40, +0x48, +0xa8,
 * +0xc0 and +0xd8 and the node at +0xb0, held by one more. Its destructor
 * (leaf_007a7960.cpp) and the destructors of the classes over it each begin
 * by letting the node go: its two references emptied, then the node handed
 * to FUN_00c5a160 when its pointer at +0x28 is set (`cmp qword [rdi+0x28],
 * 0` before the call at 0x7a9ba9), the node read again from +0xb0 after each
 * reference is emptied; then the references are released, the last first.
 * The destructor is the class's key function, so that unit emits the vtable
 * and the destructors. The constructor (0x7a7110, not written) stores the
 * limits at +0xe4 and +0xec (one 16-byte store with 90.0 at +0xf4) and
 * hands them to the ConstraintRagdoll at +0xa8 (0x7a75ce..0x7a76fd); the
 * classes over it set their own limits after it. The data ends at +0xf8:
 * the classes over it place their first field there, in its tail. */
class RagdollNodeConstraint : public Object016b9108
{
  public:
    RagdollNodeConstraint(const Name &name); /* 0x7a7110 */
    virtual ~RagdollNodeConstraint();

    /* derived name: FUN_007a88e0: the position at +0x60 taken from the
     * node's +0x120, then moved by the mode at +0xcc: 3 by the offset, 2 by
     * the velocity of the first followed node's component times the time,
     * 1 by the node's own the same way */
    void move(float time, const Offset016c7880 *offset);

  protected:
    float transitTime; /* +0x24: "TransitTime" */
    float elapsedTime; /* +0x28: "ElapsedTime" */
    int target;        /* +0x2c: "Target" */
    int isActive;      /* +0x30: "IsActive" */

  private:
    u8 unknown34[0x4];
    Ref00503fb0<Object016b85e0> node38;   /* +0x38 */
    Ref00503fb0<Leader016c7880> leader40; /* +0x40 */

  protected:
    /* +0x48: a scene node, handed to FUN_00c57220 by Object016add18's
     * destructor */
    Ref00503fb0<Object016b85e0> node48;

  private:
    u8 unknown50[0x10];
    Float4A position60; /* +0x60 */
    u8 unknown70[0x38];

  protected:
    Ref00503fb0<Object016d1b90> constraintRagdoll; /* +0xa8: "ConstraintRagdoll" */

    /* +0xb0: the node each destructor of this family lets go first: its
     * two references emptied, then the node handed to FUN_00c5a160 when its
     * pointer at +0x28 is set */
    Ref00503fb0<Node016c7880> unknownb0; /* +0xb0 */

  private:
    u8 unknownb8[0x8];
    Ref00503fb0<Object016b9108> heldc0; /* +0xc0 */
    u8 unknownc8[0x4];
    int mode; /* +0xcc: 1, 2 or 3 (FUN_007a88e0) */
    u8 unknownd0[0x8];
    Ref00503fb0<Object016b9108> heldd8; /* +0xd8 */
    u8 unknowne0[0x4];
    float twistLimits[2]; /* +0xe4: the ConstraintRagdoll's "twistAngleLimits"; derived name */

  protected:
    float planeLimits[2]; /* +0xec: the ConstraintRagdoll's "planeAngleLimits"; derived name */

  private:
    float coneHalfAngle; /* +0xf4: the ConstraintRagdoll's "coneHalfAngle"; derived name */
};

/* RagdollNodeConstraintParent and RagdollNodeConstraintDirect: the classes
 * whose vtables are at 0x16add68 and 0x16ade08
 * (config/vtables.derived.base.txt), registered by FUN_007b3320 (0x7c6485,
 * 0x7c6b25: types D_5818888 and D_5818898, 0x100 bytes, parent
 * RagdollNodeConstraint, no fields of their own). Their constructors are
 * inlined in their creators FUN_007a6a00 and FUN_007a6d40: the target 1 or
 * 3, the plane limits (-5, 5) handed to the ConstraintRagdoll. Each
 * destructor (leaf_007a9a40.cpp) is its class's key function, so that unit
 * emits the vtables; the deleting ones (0x7a9bc0, 0x7abe30) call it out of
 * line. */
class RagdollNodeConstraintParent : public RagdollNodeConstraint
{
  public:
    RagdollNodeConstraintParent(const Name &name) : RagdollNodeConstraint(name)
    {
        target = 1;
        planeLimits[0] = -5.0f;
        planeLimits[1] = 5.0f;
        constraintRagdoll.get()->setPlaneAngleLimits(planeLimits);
    }

    virtual ~RagdollNodeConstraintParent();
};

class RagdollNodeConstraintDirect : public RagdollNodeConstraint
{
  public:
    RagdollNodeConstraintDirect(const Name &name) : RagdollNodeConstraint(name)
    {
        target = 3;
        planeLimits[0] = -5.0f;
        planeLimits[1] = 5.0f;
        constraintRagdoll.get()->setPlaneAngleLimits(planeLimits);
    }

    virtual ~RagdollNodeConstraintDirect();
};

#endif
