/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_rotation.h"
#include "tlg_game_speed.h"
#include "tlg_game_transform00c14000.h"
#include "tlg_libc.h"
#include "tlg_game_vector00fdab40.h"
#include "tlg_math.h"
#include "tlg_types.h"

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

/* derived name: a rotation's four lanes as a vector of four loops, each read
 * with a float's alignment (`vmovups` of a joint's +0x10 at 0xbef287, 0xbef5e5
 * and 0xbef00f, where the assignment of the same member is a `vmovaps`) */
static inline Vector4Loop vectorOf(const Quaternion &q)
{
    Vector4Loop r;
    for (int k = 0; k < 4; ++k)
        r[k] = q.xyzw[k];
    return r;
}

/* derived name: a rotation made of unit length, the identity where it is too
 * short for it */
static Quaternion normalizedOrIdentity(const Vector4Loop &q)
{
    const float lengthSquared = dot(q, q);
    if (lengthSquared > POSE_EPSILON) {
        const Vector4Loop unit = q * (1.0f / sqrtf(lengthSquared));
        return Quaternion(unit[0], unit[1], unit[2], unit[3]);
    }
    return Quaternion(0.0f, 0.0f, 0.0f, 1.0f);
}

/* derived name: blends two poses' listed joints into a third by their
 * weights; a part a pose does not hold is taken from the rest pose */
// NONMATCHING: 752 bytes against 755, two places. The rotation's address is taken in the base before the
// length's test and kept in a register (`lea rcx, [rdi+rax+0x20]` at 0xbef641, `vmovaps [rcx]` at
// 0xbef6b0), folded into the store here: CodeGenPrepare folds an address with one use; the base's
// second use (one that is no load and no store) is not found. The list's pointer is moved to rbx (0xbef48c): r8 is the pose's
// count there while the list's items are still to be read.
void FUN_00bef470(Transforms00beee10 *pose, const Transforms00beee10 *from,
                  const Transforms00beee10 *to, const Transforms00beee10 *rest,
                  const JointList00bef470 *joints, const Weights00bef470 *weights)
{
    const JointList00bef470 list = *joints;
    const u32 poseCount = pose->count;
    for (u32 i = 0; i < list.count; i++) {
        const u32 index = list[i];
        if (index >= poseCount)
            continue;
        const Entry00c14000 &fromJoint = from->entries[index];
        const Entry00c14000 &toJoint = to->entries[index];
        const Entry00c14000 &restJoint = rest->entries[index];
        Entry00c14000 &joint = pose->entries[index];
        const float &weight = (*weights)[i];
        const float maxWeight = 1.0f; /* derived name */
        const float t = clampTo(weight, 0.0f, maxWeight);
        const u32 fromFlags = fromJoint.unknown30;
        const u32 toFlags = toJoint.unknown30;
        const u32 flags = fromFlags | toFlags;
        if (flags & POSE_TRANSLATION) {
            const Float4A a =
                (fromFlags & POSE_TRANSLATION ? fromJoint : restJoint).transform.position;
            const Float4A b = (toFlags & POSE_TRANSLATION ? toJoint : restJoint).transform.position;
            joint.transform.position =
                Float4A((b.x - a.x) * t + a.x, (b.y - a.y) * t + a.y, (b.z - a.z) * t + a.z, a.w);
        }
        if (flags & POSE_ROTATION) {
            const Vector4Loop a =
                vectorOf((fromFlags & POSE_ROTATION ? fromJoint : restJoint).transform.rotation);
            Vector4Loop b =
                vectorOf((toFlags & POSE_ROTATION ? toJoint : restJoint).transform.rotation);
            if (dot(a, b) < 0.0f)
                b = -b;
            joint.transform.rotation = normalizedOrIdentity((b - a) * t + a);
        }
        if (flags & POSE_SCALE) {
            const Float4A a = (fromFlags & POSE_SCALE ? fromJoint : restJoint).transform.scale;
            const Float4A b = (toFlags & POSE_SCALE ? toJoint : restJoint).transform.scale;
            joint.transform.scale =
                Float4A((b.x - a.x) * t + a.x, (b.y - a.y) * t + a.y, (b.z - a.z) * t + a.z, a.w);
        }
        joint.unknown30 = flags;
    }
}

/* derived name: adds a pose's listed parts onto a base pose by a weight,
 * every joint: the translation scaled and added, the rotation (turned to
 * the half where w is not negative) blended from the identity, normalized
 * and applied after the base's, the scale blended from one and multiplied;
 * a part a pose does not hold is taken from the rest pose */
// NONMATCHING: 768 bytes against 784, 171 instructions against 174; all but the translation's block
// (0xbef207 to 0xbef243) is the base's. There the base makes room for the additive's address with one move
// more: the count's piece goes to r12d, the base's joint to rsi; here the count's goes to esi. The three
// products stood before the three sums when the base's registers were given out.
void FUN_00bef160(Transforms00beee10 *pose, const Transforms00beee10 *base,
                  const Transforms00beee10 *additive, const Transforms00beee10 *rest, float weight)
{
    const u32 count = pose->count;
    const float t = clampTo(weight, 0.0f, 1.0f);
    for (u32 index = 0; index < count; index++) {
        const Entry00c14000 &restJoint = rest->entries[index];
        const Entry00c14000 &baseJoint = base->entries[index];
        const Entry00c14000 &addJoint = additive->entries[index];
        Entry00c14000 &joint = pose->entries[index];
        const u32 baseFlags = baseJoint.unknown30;
        const u32 addFlags = addJoint.unknown30;
        const u32 flags = addFlags | baseFlags;
        if (flags & POSE_TRANSLATION) {
            const Float4A a =
                (baseFlags & POSE_TRANSLATION ? baseJoint : restJoint).transform.position;
            const Float4A b =
                (addFlags & POSE_TRANSLATION ? addJoint : restJoint).transform.position;
            joint.transform.position = Float4A(a.x + b.x * t, a.y + b.y * t, a.z + b.z * t, a.w);
        }
        if (flags & POSE_ROTATION) {
            const Float4Data &baseRotation =
                (baseFlags & POSE_ROTATION ? baseJoint : restJoint).transform.rotation.xyzw;
            const Quaternion a(baseRotation);
            Quaternion product;
            const Float4Data &addRotation =
                (addFlags & POSE_ROTATION ? addJoint : restJoint).transform.rotation.xyzw;
            Vec4 b = addRotation.vector();
            if (b[3] < 0.0f)
                b = -b;
            const Quaternion by = normalizedOrIdentity(
                Vector4Loop(b[0] * t, b[1] * t, b[2] * t, (b[3] - 1.0f) * t + 1.0f));
            FUN_013439c0(&product.xyzw, &a.xyzw, &by.xyzw);
            joint.transform.rotation = product;
        }
        if (flags & POSE_SCALE) {
            const Float4A a = (baseFlags & POSE_SCALE ? baseJoint : restJoint).transform.scale;
            const Float4A b = (addFlags & POSE_SCALE ? addJoint : restJoint).transform.scale;
            joint.transform.scale =
                Float4A(a.x * ((b.x - 1.0f) * t + 1.0f), a.y * ((b.y - 1.0f) * t + 1.0f),
                        a.z * ((b.z - 1.0f) * t + 1.0f), a.w);
        }
        joint.unknown30 = flags;
    }
}
