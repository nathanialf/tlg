/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_bhvnode.h"
#include "tlg_game_characteranimationext.h"
#include "tlg_game_charactersensorext.h"
#include "tlg_game_normalizeorzero.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_owner00752440.h"
#include "tlg_game_rotationaxis.h"
#include "tlg_libc.h"
#include "tlg_math.h"

extern const Type00503fb0 *D_5814678; /* derived name: CharacterSensorExt's type */

/* NONMATCHING: 964 bytes for 962, 222 of 228 instructions in the base's order (round 2876F,
 * in a mini). Left: the zero stored ahead of the quotient (0x7527ee, 0x7528b5), w read ahead of
 * the choice (0x7528af), and which product is added last (x at 0x75292c, here y).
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
                                                                    : frontOf(rotation));
    heading.y = 0.0f;
    const float headingLength = normalizeOrZero(heading);
    Float4A way(direction);
    way.y = 0.0f;
    const float wayLength = normalizeOrZero(way);
    /* the lanes are read ahead of the test (0x75286c to 0x752879) */
    const float cosine = heading.x * way.x + heading.y * way.y + heading.z * way.z;
    if (headingLength > 0.00001f && wayLength > 0.00001f) {
        const float angle =
            acosf(cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f)) * 57.295776f;
        return angle < owner->GeneralSensor_SameSpaceAcceptInputAngle;
    }
    return 1;
}
