/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_characteranimationext.h"
#include "tlg_game_object016a8178.h"
#include "tlg_game_object016ab5d0.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_pose0102fae0.h"
#include "tlg_game_rotationproduct.h"
#include "tlg_game_stacks00c09610.h"
#include "tlg_math.h"

extern Type00503fb0 *D_57db6d8; /* derived name: CondorPaVariableExt's type */
extern Name D_57cbb1c;          /* derived name: the slide's state (func_002dc830.cpp) */

void FUN_0134ab60(Float4A *angles, const Float4A *rotation);     /* derived name */
void FUN_0020c3b0(Float4A *rotation, float x, float y, float z); /* derived name */

/* derived names: the turn of a slide, pushed for the machine: while the
 * animation's base layer plays the state D_57cbb1c names, the rotation the
 * machine has is taken off; on the first step the node's heading is kept
 * and handed to its CondorPaVariableExt with the angle asked for; the
 * heading then goes over to the asked angle as the clip runs (whole a tenth
 * of a second before its end) and is pushed relative to the node's own
 * rotation. In any other state the heading and the mark are cleared. */
void Object016a8178::FUN_002dc550(Stacks00c09610 *stacks)
{
    Object016b85e0 *node = this->node;
    if (!node)
        return;
    CharacterAnimationExt *animation =
        static_cast<CharacterAnimationExt *>(node->component(D_57db090));
    if (!animation)
        return;
    if (animation->baseParts.size() && animation->baseParts[0]->name == D_57cbb1c) {
        stacks->popRotation();
        const Quaternion rotation(static_cast<const Float4Data &>(node->unknown140.xyzw));
        if (!unknown15c) {
            if (Object016ab5d0 *variables = static_cast<Object016ab5d0 *>(
                    static_cast<Object016b9108 *>(node->component(D_57db6d8)))) {
                Float4A angles;
                FUN_0134ab60(&angles, &rotation.xyzw);
                unknown158 = angles.y;
                variables->simpleSlideRotTgtOfs = lastReqRotAngle;
                variables->simpleSlideRotCur = unknown158;
            }
        }
        unknown15c = 1;
        const float ratio =
            animation->unknown4a28->time / (animation->customAnimationClip.get()->duration - 0.1f);
        const float part = ratio < 0.0f ? 0.0f : ratio < 1.0f ? ratio : 1.0f;
        Quaternion turn;
        FUN_0020c3b0(&turn.xyzw, 0.0f, part * lastReqRotAngle + unknown158, 0.0f);
        stacks->pushRotation(product(Quaternion(conjugate(rotation.xyzw)), turn).xyzw);
    } else {
        unknown158 = 0.0f;
        unknown15c = 0;
    }
}
