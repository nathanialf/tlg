/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_characteranimationext.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_name.h"
#include "tlg_game_namedobject00726360.h"
#include "tlg_game_object0135e680.h"
#include "tlg_game_object016ac7c8.h"
#include "tlg_game_scopedlock059458a4.h"
#include "tlg_game_segment0135ead0.h"
#include "tlg_game_step007755e0.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: FUN_007253f0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5816dd0(D_15cb5dd, false);
Name D_5816dd4(D_15cb5e6, false);

/* derived name: the character's step, under the lock at +0xad0. Without a time or an active node
 * only the queue at +0xb40 is emptied (0x720610 to 0x720647). READ and written to 0x720954: the
 * three flag properties the step changes by name, listed with the object (0x720651 to 0x720710);
 * the node's model and the first association of the clip its CharacterAnimationExt plays, each
 * tested (0x720714 to 0x72084b); a node made inactive leaves here (0x720859); the object at
 * +0x14d0 put back, then stepped; the step's record. */
// NONMATCHING: written to 0x720954 of 0x7204d0 to 0x724a85. Not written: what follows the record's
// call, to 0x7249b1; the three members told at the end by the ints at +0x6334, +0x6338 and +0x633c
// (0x7249b1 to 0x724a04, reached from the failed tests too); and the values read ahead of the
// record's call for the later parts: the node's rotation and position (0x720863, 0x72089c to
// 0x7208aa), VECTOR_W (0x72086b), the entry of +0x680 at the index +0x67c (0x7208e0), the point at
// +0x1760 (0x720913 to 0x720945) and the int zeroed at 0x72066e.
void Object016ac7c8::FUN_007204d0(float elapsed)
{
    ScopedLock059458a4 guard(lockad0);
    /* both answers are ints: each is made in 32 bits where it is asked, the time's ahead of the
     * node's test (0x720624, in eax), the node's on either way (0x72062c, 0x720636, in r14d), and
     * they are joined before the one test (0x72063b) */
    const int noTime = fabsf(elapsed) < 0.00001f;
    const int inactive = node ? !(node->unknown24 & 1) : 1;
    if (noTime | inactive) {
        FUN_01367fa0(unknownb40);
        return;
    }
    const NamedObject00726360 proxyFlags = {"CustomProxyFlags", this};
    const NamedObject00726360 deltaFlags = {"RotPosDeltaFlags", this};
    const NamedObject00726360 physicsFlags = {"PhysicsFlags", this};
    Array05943280<NamedObject00726360> flagProperties;
    flagProperties.push(proxyFlags);
    flagProperties.push(deltaFlags);
    flagProperties.push(physicsFlags);

    /* the node is tested once for all that is asked of it (0x720718). Three answers are bytes set by
     * hand on each way: a node (al: 1 at 0x7207ef and 0x72080f, 0 at 0x7207ce), one of the model's
     * type (r14b: 1 at 0x720769, 0 at 0x720748 and 0x7207d3), an animation (cl: 1 at 0x72080b, 0 at
     * 0x720814). INFERRED: that they are u8 and not bool, from their tests standing in one row with
     * the pointers' (0x720816 to 0x72083b) */
    Object016b85e0 *holder = node;
    u8 hasNode = 0;
    u8 hasModel = 0;
    u8 hasAnimation = 0;
    Model0148a5e0 *model = 0;
    CharacterAnimationExt *animation = 0;
    const AnimationAssociationData *association = 0;
    if (holder) {
        hasNode = 1;
        if (holder->isKindOf(D_59453d8)) {
            model = FUN_00ca2f80(holder);
            hasModel = 1;
        }
        animation = static_cast<CharacterAnimationExt *>(holder->component(D_57db090));
        if (animation) {
            hasAnimation = 1;
            CustomAnimationClip *clip = animation->customAnimationClip.get();
            if (clip && clip->animationAssociationDatas.size())
                association = clip->animationAssociationDatas[0].get();
        }
    }
    if (hasNode && hasModel && model && hasAnimation && association && animation->unknown98) {
        if (!(holder->unknown24 & 1))
            return;
        if (unknownae0 & 4)
            FUN_00214e10(&unknown14d0);
        if (unknown14d0.unknown8)
            unknown14d0.FUN_00216780();
        /* the association is read again by the part not written, at 0x722e0e: with that read the
         * six tests above stand as the base's do (measured by a diagnostic, round 2494F) */
        const Step007755e0 step(this, elapsed);
    }
}

/* derived names: what FUN_00725d60 is handed third: the angle up may lean
 * by before it is turned back, at +0xe0 */
struct Limits00725d60 { /* derived name */
    u8 unknown0[0xe0];
    float lean; /* +0xe0 */
};

/* derived names: the turn that brings this file's VECTOR_Y, seen from the
 * rotation (turned by its inverse), back to within the lean of up: none
 * (VECTOR_W) when it is already up, else the arc from up to it less the
 * lean, kept to [0, 180] degrees (called by FUN_00719c40 and FUN_007204d0) */
// NONMATCHING: 414 bytes for 411: every instruction of the base's and one more, `mov rax, rbx`, the
// result's address handed back. The base's is local (inferred) to the file of its two callers, FUN_00719c40
// (0x71c448) and FUN_007204d0 (0x723e8b), which hand the result on as an operand of a product; the link drops
// that copy there. It waits for one of them to be written (round 2486F).
Float4 FUN_00725d60(const Float4 *rotation, const Limits00725d60 *limits) /* derived name */
{
    Float4 out;
    out = Float4(VECTOR_W);
    Float4A local;
    FUN_01343bb0(&local, Float4A(VECTOR_Y),
                 Float4A(-rotation->x, -rotation->y, -rotation->z, rotation->w));
    const Vector4 &y = VECTOR_Y;
    const float dot = lane(y.v, 0) * local.x + lane(y.v, 1) * local.y + lane(y.v, 2) * local.z;
    if (dot >= 1.0f)
        return out;
    const Float4A turn(Object0020d4b0(y.floats(), local).rotation.xyzw);
    Float4A axis;
    float angle = FUN_0134bb20(turn, axis) - limits->lean;
    angle = angle < 0.0f ? 0.0f : (angle < 180.0f ? angle : 180.0f);
    Object00206a90 back;
    FUN_00206950(&back, axis.x, axis.y, axis.z, angle);
    out = Float4(back.rotation);
    return out;
}

/* derived names: the segment from `from` to `to` set with each end pulled in
 * by the shape's radius along it, with its owner (called twice by
 * FUN_00719c40) */
void FUN_00725f00(Object016cb318 *drawer, const Float4 *from, const Float4 *to, int kind,
                  void *owner) /* derived name */
{
    const float x = from->x;
    const float y = from->y;
    const float z = from->z;
    const float dx = to->x - x;
    const float dy = to->y - y;
    const float dz = to->z - z;
    const float lengthSquared = dx * dx + dy * dy + dz * dz;
    const float scale =
        lengthSquared - VECTOR_EPSILON_SQ_VALUE > 0.0f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
    const Float4 direction(scale * dx, scale * dy, scale * dz, to->w);
    const float radius = drawer->radius();
    const float ox = direction.x * radius;
    const float oy = direction.y * radius;
    const float oz = direction.z * radius;
    setSegment(drawer, Float4A(from->x + ox, from->y + oy, from->z + oz, from->w),
               Float4A(to->x - ox, to->y - oy, to->z - oz, to->w), kind, owner, 0);
}

/* derived names: the same without an owner, the last int the caller's
 * (called twice by FUN_00719c40, once by FUN_00742080). It reads this
 * file's VECTOR_W, 0x5816ca0 */
void FUN_01367e50(Object016cb318 *drawer, const Float4 *from, const Float4 *to, int kind,
                  int unknown2) /* derived name */
{
    const float x = from->x;
    const float y = from->y;
    const float z = from->z;
    const float dx = to->x - x;
    const float dy = to->y - y;
    const float dz = to->z - z;
    const float lengthSquared = dx * dx + dy * dy + dz * dz;
    const float scale =
        lengthSquared - VECTOR_EPSILON_SQ_VALUE > 0.0f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
    const Float4 direction(scale * dx, scale * dy, scale * dz, to->w);
    const float radius = drawer->radius();
    const float ox = direction.x * radius;
    const float oy = direction.y * radius;
    const float oz = direction.z * radius;
    setSegment(drawer, Float4A(from->x + ox, from->y + oy, from->z + oz, from->w),
               Float4A(to->x - ox, to->y - oy, to->z - oz, to->w), kind, 0, unknown2);
}
