/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_rotation.h"
#include "tlg_game_speed.h"
#include "tlg_libc.h"
#include "tlg_game_vector00fdab40.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: a joint of a pose, 0x40 bytes: its translation, its
 * rotation (a quaternion, stored with `vmovaps`), its scale and the bits of
 * the three a pose holds (1, 2 and 4) */
struct PoseJoint00bef470 { /* derived name */
    Float4 translation;    /* +0x0 */
    Float4A rotation;      /* +0x10 */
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

/* derived names: a joint's rotation as a vector of four, and back */
static Vector4Loop vectorOf(const Float4A &q)
{
    Vector4Loop r;
    for (int k = 0; k < 4; ++k)
        r.v[k] = (&q.x)[k];
    return r;
}

static Float4A float4Of(const Vector4Loop &v)
{
    return Float4A(v.v[0], v.v[1], v.v[2], v.v[3]);
}

/* derived name: blends two poses' listed joints into a third by their
 * weights; a part a pose does not hold is taken from the rest pose */
// NONMATCHING: 179 instructions against 181, registers: the base keeps the count spilled and the from pose in rsi, loads the from flags before the to flags and shifts the index before the weight; the loop's movsxd (u32 counter through int indexers), the guard (the named maximum's lifetime) and the loads-first lerps are the base's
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
        const float maxWeight = 1.0f; /* derived name */
        const float t = clampTo((*weights)[i], 0.0f, maxWeight);
        const u32 fromFlags = from->joints[index].flags;
        const u32 toFlags = to->joints[index].flags;
        const PoseJoint00bef470 &fromJoint = from->joints[index];
        const PoseJoint00bef470 &toJoint = to->joints[index];
        const PoseJoint00bef470 &restJoint = rest->joints[index];
        PoseJoint00bef470 &joint = pose->joints[index];
        const u32 flags = fromFlags | toFlags;
        if (flags & POSE_TRANSLATION) {
            const Float4 a = (fromFlags & POSE_TRANSLATION ? fromJoint : restJoint).translation;
            const Float4 b = (toFlags & POSE_TRANSLATION ? toJoint : restJoint).translation;
            joint.translation.x = (b.x - a.x) * t + a.x;
            joint.translation.y = (b.y - a.y) * t + a.y;
            joint.translation.z = (b.z - a.z) * t + a.z;
            joint.translation.w = a.w;
        }
        if (flags & POSE_ROTATION) {
            const Vector4Loop a =
                vectorOf((fromFlags & POSE_ROTATION ? fromJoint : restJoint).rotation);
            Vector4Loop b = vectorOf((toFlags & POSE_ROTATION ? toJoint : restJoint).rotation);
            if (dot(a, b) < 0.0f) {
                for (int k = 0; k < 4; ++k)
                    b.v[k] = -b.v[k];
            }
            const Vector4Loop q = (b - a) * t + a;
            const float lengthSquared = dot(q, q);
            Vector4Loop rotation; /* the identity where the blend is too short to normalize */
            rotation.v[0] = 0.0f;
            rotation.v[1] = 0.0f;
            rotation.v[2] = 0.0f;
            rotation.v[3] = 1.0f;
            if (lengthSquared > POSE_EPSILON)
                rotation = q * (1.0f / sqrtf(lengthSquared));
            joint.rotation = float4Of(rotation);
        }
        if (flags & POSE_SCALE) {
            const Float4 a = (fromFlags & POSE_SCALE ? fromJoint : restJoint).scale;
            const Float4 b = (toFlags & POSE_SCALE ? toJoint : restJoint).scale;
            joint.scale.x = (b.x - a.x) * t + a.x;
            joint.scale.y = (b.y - a.y) * t + a.y;
            joint.scale.z = (b.z - a.z) * t + a.z;
            joint.scale.w = a.w;
        }
        joint.flags = flags;
    }
}

/* derived name: adds a pose's listed parts onto a base pose by a weight,
 * every joint: the translation scaled and added, the rotation (turned to
 * the half where w is not negative) blended from the identity, normalized
 * and applied after the base's, the scale blended from one and multiplied;
 * a part a pose does not hold is taken from the rest pose */
// NONMATCHING: 172 instructions against 174 (round 1468D): `from` built from a Vec4 load (one vmovups/vmovaps as the base) and the product declared before `by` (the base's frame) land; left: the translation part's register copies (the base parks the base pose in rcx and swaps rsi with r12 around the products, one `lea r10` earlier), the length's sum reassociated (fast-math) as x*x + (y*y + z*z) where the base adds x*x + z*z first, and the y and z products in the other order
void FUN_00bef160(Pose00bef470 *pose, const Pose00bef470 *base, const Pose00bef470 *additive,
                  const Pose00bef470 *rest, float weight)
{
    const u32 count = pose->count;
    const float t = clampTo(weight, 0.0f, 1.0f);
    for (u32 index = 0; index < count; index++) {
        const u32 baseFlags = base->joints[index].flags;
        const u32 addFlags = additive->joints[index].flags;
        const PoseJoint00bef470 &baseJoint = base->joints[index];
        const PoseJoint00bef470 &addJoint = additive->joints[index];
        const PoseJoint00bef470 &restJoint = rest->joints[index];
        PoseJoint00bef470 &joint = pose->joints[index];
        const u32 flags = addFlags | baseFlags;
        if (flags & POSE_TRANSLATION) {
            const Float4 a = (baseFlags & POSE_TRANSLATION ? baseJoint : restJoint).translation;
            const Float4 b = (addFlags & POSE_TRANSLATION ? addJoint : restJoint).translation;
            joint.translation.x = a.x + b.x * t;
            joint.translation.y = a.y + b.y * t;
            joint.translation.z = a.z + b.z * t;
            joint.translation.w = a.w;
        }
        if (flags & POSE_ROTATION) {
            const Vec4 a =
                _mm_loadu_ps(&(baseFlags & POSE_ROTATION ? baseJoint : restJoint).rotation.x);
            const Float4A from(a[0], a[1], a[2], a[3]);
            Float4A product;
            Vec4 b = _mm_loadu_ps(&(addFlags & POSE_ROTATION ? addJoint : restJoint).rotation.x);
            if (b[3] < 0.0f)
                b = -b;
            const float x = b[0] * t;
            const float y = b[1] * t;
            const float z = b[2] * t;
            const float w = (b[3] - 1.0f) * t + 1.0f;
            const float lengthSquared = x * x + y * y + z * z + w * w;
            Float4A by(0.0f, 0.0f, 0.0f,
                       1.0f); /* the identity where the blend is too short to normalize */
            if (lengthSquared > POSE_EPSILON) {
                const float scale = 1.0f / sqrtf(lengthSquared);
                by = Float4A(x * scale, y * scale, z * scale, w * scale);
            }
            FUN_013439c0(&product, &from, &by);
            joint.rotation = product;
        }
        if (flags & POSE_SCALE) {
            const Float4 a = (baseFlags & POSE_SCALE ? baseJoint : restJoint).scale;
            const Float4 b = (addFlags & POSE_SCALE ? addJoint : restJoint).scale;
            joint.scale.x = a.x * ((b.x - 1.0f) * t + 1.0f);
            joint.scale.y = a.y * ((b.y - 1.0f) * t + 1.0f);
            joint.scale.z = a.z * ((b.z - 1.0f) * t + 1.0f);
            joint.scale.w = a.w;
        }
        joint.flags = flags;
    }
}
