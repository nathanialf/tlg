/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_characteranimationext.h"
#include "tlg_game_object016a8178.h"
#include "tlg_game_object016ab5d0.h"
#include "tlg_game_object016b85e0.h"

/* the type "CondorPaVariableExt" registers (FUN_00537dd0, 0x546e6a) */
extern Type00503fb0 *D_57db6d8;

/* derived name: the complete destructor: the body is empty; the members
 * are released, last first, then the base's destructor FUN_0042ca10 runs as
 * a tail call. FUN_002dbdf0, slot 1, is the deleting one. The destructor is
 * the class's key function, so this file emits the vtable. */
Object016a8178::~Object016a8178() {}

/* derived names: slot 10: with a node, SimpleAi2Ext's slot 17 first; the
 * base layer's playing state kept as the last and read again from the
 * node's CharacterAnimationExt with whether its clip's first association
 * is a demo (proxy state 36 to 38); out of a demo the position and
 * direction are kept for it; the interest and gaze names handed to the
 * node's CondorPaVariableExt with whether each is the player; the rotation
 * request kept as the last. */
void Object016a8178::slot10(float)
{
    Object016b85e0 *node = static_cast<Object016b85e0 *>(unknown28);
    if (!node)
        return;
    Object016a9990::FUN_0042da30();
    lastPlayingBaseAnimState = playingBaseAnimState;
    if (CharacterAnimationExt *animation =
            static_cast<CharacterAnimationExt *>(node->component(D_57db090))) {
        playingBaseAnimState = animation->baseParts.size() ? animation->baseParts[0]->name : Name();
        if (CustomAnimationClip *clip = animation->customAnimationClip.get()) {
            const AnimationAssociationData *data = clip->animationAssociationDatas.size()
                                                       ? clip->animationAssociationDatas[0].get()
                                                       : 0;
            isDemoPlaying = data && data->proxyState >= 36 && data->proxyState <= 38;
        }
    }
    if (!isDemoPlaying) {
        aiLclDemoPos = pos;
        aiLclDemoDir = dirXZ;
    }
    if (Object016ab5d0 *variables = static_cast<Object016ab5d0 *>(static_cast<Object016b9108 *>(
            static_cast<Object016b85e0 *>(unknown28)->component(D_57db6d8)))) {
        variables->actTargetName = interestEntityName;
        static Name D_57cbb08("Player", false);
        variables->actTargetType = interestEntityName == D_57cbb08;
        variables->gazeTargetName = gazeEntityName;
        static Name D_57cbb18("Player", false);
        variables->gazeTargetType = gazeEntityName == D_57cbb18;
    }
    lastReqRotAngle = reqRotAngle;
}
