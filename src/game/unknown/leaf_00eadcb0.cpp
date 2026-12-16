/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_lib_unknown.h"
#include "tlg_game_constraint.h"
#include "tlg_game_rigidbodyext.h"

/* derived name: the type of a joint's two targets (ConstraintTargetExt;
 * func_00ccd350.cpp) */
extern Type00503fb0 *D_5945c20;

/* the object a body's user data at +0x88 points to is the body
 * (PhysicsBody00ea20b0, tlg_game_rigidbodyext.h), its component at +0x20 a
 * RigidBodyExt (the class of the references a joint keeps at +0x68 and
 * +0x70: they are compared with it): physicsType 0, 1, or 2 and 3;
 * selfFilter tested against the other's targetFilter; a pair whose
 * nonContactGroups share a bit never collides */

/* derived name: the answer for a pair one of which has the motion type 1:
 * the other of type 2 or 3 collides, one of another type but 0 does not,
 * one of type 0 does unless the first has bit 0 of its flags and the
 * other's flags are clear */
static inline int pairAllowed(const RigidBodyExt *one, const RigidBodyExt *other)
{
    switch (other->physicsType) {
    case 2:
    case 3:
        break;
    case 0:
        if ((one->unknownac & 1) && other->unknownac == 0)
            return 0;
        break;
    default:
        return 0;
    }
    return 1;
}

/* derived names: whether two bodies of a world (their ids) are to collide:
 * both valid and in the broad phase with user data, the groups disjoint and
 * each one's category among what the other collides with; then by the
 * motion types; two of type 0 with a flag beyond bit 1 collide unless a
 * joint among the first one's node's components (the targets' type) holds
 * the two of them, either way round. FUN_013cc180 and FUN_013cc260 call it */
// NONMATCHING: module-only (::isKindOf inlined at the link: a mini with func_00503fb0.cpp), there 628 bytes for
// 640 (round 1504D, 3 compiles). Left: the two infos' registers swapped (r14 the second's here), the third mask
// test `test [b+0x60], ecx` where the base has `mov ecx, [b+0x60]; and ecx, [a+0x5c]` (an and with a use besides
// its flags: X86 EmitTest), the motion tests' return-1 blocks merged into one (the base keeps one per inline
// instance, its case-0 test falling into it: `je` to the exit), and the second search's release placed after
// the loop's exit block
int FUN_00eadcb0(hknpWorld *world, int first, int second)
{
    if (!world->isBodyValid(first) || world->bodyManager.bodies[first].broadPhaseId == u32(-1))
        return 0;
    if (!world->isBodyValid(second) || world->bodyManager.bodies[second].broadPhaseId == u32(-1))
        return 0;
    const PhysicsBody00ea20b0 *ownerA =
        reinterpret_cast<const PhysicsBody00ea20b0 *>(world->bodyManager.bodies[first].userData);
    if (!ownerA)
        return 0;
    const PhysicsBody00ea20b0 *ownerB =
        reinterpret_cast<const PhysicsBody00ea20b0 *>(world->bodyManager.bodies[second].userData);
    if (!ownerB)
        return 0;
    RigidBodyExt *a = static_cast<RigidBodyExt *>(ownerA->ext20);
    RigidBodyExt *b = static_cast<RigidBodyExt *>(ownerB->ext20);
    if (a->nonContactGroup & b->nonContactGroup)
        return 0;
    if (!(a->targetFilter & b->selfFilter))
        return 0;
    if (!(b->targetFilter & a->selfFilter))
        return 0;
    if (a->physicsType == 1)
        return pairAllowed(a, b);
    if (b->physicsType == 1)
        return pairAllowed(b, a);
    if (a->physicsType != 0 || b->physicsType != 0)
        return 1;
    if (!((a->unknownac | b->unknownac) & ~2u))
        return 0;
    Object016b85e0 *node = a->node;
    unsigned next = 0;
    for (Object01343880 *found = node->nextComponent(D_5945c20, next); found;
         found = node->nextComponent(D_5945c20, next)) {
        const Constraint *joint = static_cast<ConstraintTargetExt *>(found)->constraint;
        if (joint->bodyA() == a && joint->bodyB() == b)
            return 0;
        if (joint->bodyA() == b && joint->bodyB() == a)
            return 0;
    }
    return 1;
}
