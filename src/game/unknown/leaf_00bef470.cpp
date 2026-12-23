/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_rotation.h"
#include "tlg_game_speed.h"
#include "tlg_libc.h"
#include "tlg_game_vector00fdab40.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: a joint of a pose, 0x40 bytes: its translation, its
 * rotation (a quaternion, a vector of four loops: read with one `vmovups`,
 * assigned whole with one `vmovaps`), its scale and the bits of
 * the three a pose holds (1, 2 and 4) */
struct PoseJoint00bef470 { /* derived name */
    Float4 translation;    /* +0x0 */
    Vector4Loop rotation;  /* +0x10 */
    Float4 scale;          /* +0x20 */
    u32 flags;             /* +0x30 */
};

/* derived names: a pose, its joints from +0x10 */
struct Pose00bef470 { /* derived name */
    u32 count;
    PoseJoint00bef470 joints[1];
};

/* derived names: the joints a blend touches and their weights */
struct JointList00bef470 { /* derived name */
    const u32 *items;
    u32 count;

    const u32 &operator[](int index) const
    {
        return items[index];
    }
};

struct Weights00bef470 { /* derived name */
    const float *items;

    const float &operator[](int index) const
    {
        return items[index];
    }
};

enum {
    POSE_TRANSLATION = 1, /* derived name */
    POSE_ROTATION = 2,    /* derived name */
    POSE_SCALE = 4,       /* derived name */
};

static const float POSE_EPSILON = 1e-10f; /* derived name */

/* derived name: a rotation made of unit length, the identity where it is too
 * short for it: the joint's own rotation is addressed before the test
 * (`lea rcx, [rdi+rax+0x20]` at 0xbef641), the value made on its right */
static Vector4Loop normalizedOrIdentity(const Vector4Loop &q)
{
    const float lengthSquared = dot(q, q);
    if (lengthSquared > POSE_EPSILON)
        return q * (1.0f / sqrtf(lengthSquared));
    return Vector4Loop(0.0f, 0.0f, 0.0f, 1.0f);
}

/* derived name: blends two poses' listed joints into a third by their
 * weights; a part a pose does not hold is taken from the rest pose */
// NONMATCHING: 180 instructions against 181, 752 bytes against 755: only the rotation's address, taken
// in the base before the length's test (`lea rcx, [rdi+rax+0x20]` at 0xbef641, `vmovaps [rcx]` at
// 0xbef6b0), folded into the store here (the whole assignment's address is made again after the test), and
// the list's pointer moved to rbx. Round 2172E, three compiles: translation and scale assigned whole
// (the lerps' order), the joints taken before the weight (the early `shl`), the rotation a vector of
// four loops and the weight read by reference before the maximum (the store's place)
void FUN_00bef470(Pose00bef470 *pose, const Pose00bef470 *from, const Pose00bef470 *to,
                  const Pose00bef470 *rest, const JointList00bef470 *joints,
                  const Weights00bef470 *weights)
{
    const JointList00bef470 list = *joints;
    const u32 poseCount = pose->count;
    for (u32 i = 0; i < list.count; i++) {
        const u32 index = list[i];
        if (index >= poseCount)
            continue;
        const PoseJoint00bef470 &fromJoint = from->joints[index];
        const PoseJoint00bef470 &toJoint = to->joints[index];
        const PoseJoint00bef470 &restJoint = rest->joints[index];
        PoseJoint00bef470 &joint = pose->joints[index];
        const float &weight = (*weights)[i];
        const float maxWeight = 1.0f; /* derived name */
        const float t = clampTo(weight, 0.0f, maxWeight);
        const u32 fromFlags = fromJoint.flags;
        const u32 toFlags = toJoint.flags;
        const u32 flags = fromFlags | toFlags;
        if (flags & POSE_TRANSLATION) {
            const Float4 a = (fromFlags & POSE_TRANSLATION ? fromJoint : restJoint).translation;
            const Float4 b = (toFlags & POSE_TRANSLATION ? toJoint : restJoint).translation;
            joint.translation =
                Float4((b.x - a.x) * t + a.x, (b.y - a.y) * t + a.y, (b.z - a.z) * t + a.z, a.w);
        }
        if (flags & POSE_ROTATION) {
            const Vector4Loop a = (fromFlags & POSE_ROTATION ? fromJoint : restJoint).rotation;
            Vector4Loop b = (toFlags & POSE_ROTATION ? toJoint : restJoint).rotation;
            if (dot(a, b) < 0.0f)
                b = -b;
            joint.rotation = normalizedOrIdentity((b - a) * t + a);
        }
        if (flags & POSE_SCALE) {
            const Float4 a = (fromFlags & POSE_SCALE ? fromJoint : restJoint).scale;
            const Float4 b = (toFlags & POSE_SCALE ? toJoint : restJoint).scale;
            joint.scale =
                Float4((b.x - a.x) * t + a.x, (b.y - a.y) * t + a.y, (b.z - a.z) * t + a.z, a.w);
        }
        joint.flags = flags;
    }
}

/* derived name: adds a pose's listed parts onto a base pose by a weight,
 * every joint: the translation scaled and added, the rotation (turned to
 * the half where w is not negative) blended from the identity, normalized
 * and applied after the base's, the scale blended from one and multiplied;
 * a part a pose does not hold is taken from the rest pose */
// NONMATCHING: 172 instructions against 174, 768 bytes against 784: the translation part's register
// copies and the rest pose's address, first in the base (`lea r10` at 0xbef1ea) and last here. Round
// 2172E, three compiles: the rotation read as a vector of four loops negates lane by lane in integer
// registers (792 bytes), so it stays read whole; the rest joint declared first does not move its address.
// Round 2312C, the product taken over the aligned vector: 700 bytes. The rotation's part is now the
// base's (0xbef279 to 0xbef37d), but the joint's address is a pointer the loop walks where the base
// indexes it (`[rdi+r14+0x10]`): the base copies the product into the joint by the class's own copy,
// so product and the joint's rotation are one class, which this unit does not have yet (a store lane
// by lane: 718 bytes)
void FUN_00bef160(Pose00bef470 *pose, const Pose00bef470 *base, const Pose00bef470 *additive,
                  const Pose00bef470 *rest, float weight)
{
    const u32 count = pose->count;
    const float t = clampTo(weight, 0.0f, 1.0f);
    for (u32 index = 0; index < count; index++) {
        const u32 baseFlags = base->joints[index].flags;
        const u32 addFlags = additive->joints[index].flags;
        const PoseJoint00bef470 &restJoint = rest->joints[index];
        const PoseJoint00bef470 &baseJoint = base->joints[index];
        const PoseJoint00bef470 &addJoint = additive->joints[index];
        PoseJoint00bef470 &joint = pose->joints[index];
        const u32 flags = addFlags | baseFlags;
        if (flags & POSE_TRANSLATION) {
            const Float4 a = (baseFlags & POSE_TRANSLATION ? baseJoint : restJoint).translation;
            const Float4 b = (addFlags & POSE_TRANSLATION ? addJoint : restJoint).translation;
            joint.translation = Float4(a.x + b.x * t, a.y + b.y * t, a.z + b.z * t, a.w);
        }
        if (flags & POSE_ROTATION) {
            const Float4A a((baseFlags & POSE_ROTATION ? baseJoint : restJoint).rotation);
            Float4A product;
            Vec4 b = (addFlags & POSE_ROTATION ? addJoint : restJoint).rotation.vector();
            if (b[3] < 0.0f)
                b = -b;
            const Float4A by(normalizedOrIdentity(
                Vector4Loop(b[0] * t, b[1] * t, b[2] * t, (b[3] - 1.0f) * t + 1.0f)));
            FUN_013439c0(&product, &a, &by);
            joint.rotation = product;
        }
        if (flags & POSE_SCALE) {
            const Float4 a = (baseFlags & POSE_SCALE ? baseJoint : restJoint).scale;
            const Float4 b = (addFlags & POSE_SCALE ? addJoint : restJoint).scale;
            joint.scale = Float4(a.x * ((b.x - 1.0f) * t + 1.0f), a.y * ((b.y - 1.0f) * t + 1.0f),
                                 a.z * ((b.z - 1.0f) * t + 1.0f), a.w);
        }
        joint.flags = flags;
    }
}
