/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_bhvnode.h"
#include "tlg_game_characteranimationext.h"
#include "tlg_game_charactersensorext.h"
#include "tlg_game_front0042da30.h"
#include "tlg_game_normalizeorzero.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_owner00752440.h"
#include "tlg_libc.h"
#include "tlg_math.h"

extern const Type00503fb0 *D_5814678; /* derived name: CharacterSensorExt's type */

/* derived name: a vector made of unit length in place, zero where it is
 * shorter than 0.00001, its w kept, and the length it had. The zero is made
 * ahead of the quotient's lanes and chosen against it by address: here twice
 * (0x7527ee and 0x752847, 0x7528b5 and 0x7528c3) and in FUN_0051f2d0, not
 * written yet (0x51f3af and 0x51f411). normalizeOrZero()
 * (tlg_game_normalizeorzero.h) makes its zero last (0x75401e) */
static inline float makeUnit(Float4A &v)
{
    const float length = sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
    const bool tiny = length < 0.00001f;
    const Float4A divisor = select(Float4A(length, length, length, length), FLOAT4_ONE, tiny);
    Float4A quotient(v);
    const Float4A zero(0.0f, 0.0f, 0.0f, 0.0f);
    quotient.x /= divisor.x;
    quotient.y /= divisor.y;
    quotient.z /= divisor.z;
    quotient.w /= divisor.w;
    const Float4A &unit = tiny ? zero : quotient;
    v = Float4A(unit.x, unit.y, unit.z, v.w);
    return length;
}

/* derived names: the direction a rotation turns the z axis to: the third row
 * of the matrix FUN_01343890 builds (leaf_01343890.cpp), each entry divided
 * by the rotation's squared length, as a point (w 1). It has no address of
 * its own: FUN_007525d0 below has it in line, and the link inlines it at its
 * calls from other units (FUN_0042da30 and FUN_004affb0, the same 40
 * instructions). */
Float4A rotationFront(const Float4A &q) /* derived name */
{
    const float inv = 1.0f / (q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w);
    return Float4A(2.0f * (q.x * q.z + q.w * q.y) * inv, 2.0f * (q.y * q.z - q.w * q.x) * inv,
                   (q.z * q.z - q.x * q.x - q.y * q.y + q.w * q.w) * inv, 1.0f);
}

/* NONMATCHING: 962 bytes for 962, every instruction in the base's order, 217 of 228 equal (round
 * 2890F, in a mini). Left, registers only: 3.0 (0x7527b7; the base xmm11, here xmm9), heading's y and
 * z (0x752870, 0x752879; xmm9 and xmm10, here xmm10 and xmm11), and the first quotient's x and w
 * (0x752832, 0x75283b).
 * derived name: whether the way asked for lies within the accepted angle of
 * the direction the character is steered to on the ground: the stick's while
 * it is moved past the playing clip's threshold (0.2 without one), else what
 * is in front of the rotation; 1 where either has no length on the ground, 0
 * for a node with no sensor */
int FUN_007525d0(const Owner00752440 *owner, Object016b85e0 *node, const Float4A &rotation,
                 const Float4A &direction) /* derived name */
{
    const CharacterSensorExt *sensor =
        static_cast<CharacterSensorExt *>(node->component(D_5814678));
    if (!sensor)
        return 0;
    const AnimationAssociationData *association = 0;
    if (CharacterAnimationExt *animation =
            static_cast<CharacterAnimationExt *>(node->component(D_57db090))) {
        CustomAnimationClip *clip = animation->customAnimationClip.get();
        if (clip && clip->animationAssociationDatas.size())
            association = clip->animationAssociationDatas[0].get();
    }
    const Member01362e30 &state = *sensor;
    const float threshold = association ? association->YawRotationValidThreshold : 0.2f;
    Float4A heading(state.AnalogStickLeft_NormMagnitude > threshold ? state.stickDirection()
                                                                    : rotationFront(rotation));
    heading.y = 0.0f;
    const float headingLength = makeUnit(heading);
    Float4A way(direction);
    way.y = 0.0f;
    const float wayLength = makeUnit(way);
    /* the lanes are read ahead of the test (0x75286c to 0x752879) */
    const float cosine = heading.x * way.x + heading.y * way.y + heading.z * way.z;
    if (headingLength > 0.00001f && wayLength > 0.00001f) {
        const float angle =
            acosf(cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f)) * 57.295776f;
        return angle < owner->GeneralSensor_SameSpaceAcceptInputAngle;
    }
    return 1;
}
