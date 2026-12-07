/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_lib_unknown.h"
#include "tlg_game_object016b92a0.h"

/* derived name: the type of a joint's two targets (ConstraintTargetExt;
 * func_00ccd350.cpp) */
extern Type00503fb0 *D_5945c20;

/* derived names: the object a body's user data at +0x88 points to, as far
 * as its RigidBodyExt at +0x20 (the class of the references a joint keeps
 * at +0x68 and +0x70: they are compared with it) */
class RigidBodyExt : public Object016b9108
{
  public:
    u8 unknown24[4];
    Object016b85e0 *node; /* +0x28: the node it is a component of */
    u8 unknown30[0x20];
    int motionType; /* +0x50: 0, 1, or 2 and 3 (derived name) */
    u8 unknown54[8];
    unsigned collidesWith; /* +0x5c: tested against the other's category (derived name) */
    unsigned category;     /* +0x60 (derived name) */
    unsigned group;        /* +0x64: a pair sharing a bit never collides (derived name) */
    u8 unknown68[0x44];
    unsigned flagsAc; /* +0xac (derived name) */
};

struct BodyOwner00eadcb0 { /* derived name */
    u8 unknown0[0x20];
    RigidBodyExt *rigidBody; /* +0x20 */
};

/* derived name: the answer for a pair one of which has the motion type 1:
 * the other of type 2 or 3 collides, one of another type but 0 does not,
 * one of type 0 does unless the first has bit 0 of its flags and the
 * other's flags are clear */
static inline int pairAllowed(const RigidBodyExt *one, const RigidBodyExt *other)
{
    switch (other->motionType) {
    case 2:
    case 3:
        break;
    case 0:
        if ((one->flagsAc & 1) && other->flagsAc == 0)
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
    const BodyOwner00eadcb0 *ownerA =
        reinterpret_cast<const BodyOwner00eadcb0 *>(world->bodyManager.bodies[first].userData);
    if (!ownerA)
        return 0;
    const BodyOwner00eadcb0 *ownerB =
        reinterpret_cast<const BodyOwner00eadcb0 *>(world->bodyManager.bodies[second].userData);
    if (!ownerB)
        return 0;
    RigidBodyExt *a = ownerA->rigidBody;
    RigidBodyExt *b = ownerB->rigidBody;
    if (a->group & b->group)
        return 0;
    if (!(a->category & b->collidesWith))
        return 0;
    if (!(b->category & a->collidesWith))
        return 0;
    if (a->motionType == 1)
        return pairAllowed(a, b);
    if (b->motionType == 1)
        return pairAllowed(b, a);
    if (a->motionType != 0 || b->motionType != 0)
        return 1;
    if (!((a->flagsAc | b->flagsAc) & ~2u))
        return 0;
    Object016b85e0 *node = a->node;
    unsigned next = 0;
    for (Component00503fb0 *found = node->nextComponent(D_5945c20, next); found;
         found = node->nextComponent(D_5945c20, next)) {
        const Object016b92a0 *joint =
            static_cast<Child016b92a0 *>(static_cast<Object016b9108 *>(found))->unknown38;
        if (joint->bodyA() == a && joint->bodyB() == b)
            return 0;
        if (joint->bodyA() == b && joint->bodyB() == a)
            return 0;
    }
    return 1;
}
