/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_object016b2c50.h"
#include "tlg_game_name.h"
#include "tlg_game_object00774560.h"
#include "tlg_game_simpleai2ext.h"
#include "tlg_game_rotation.h"
#include "tlg_game_vector.h"

/* derived names: FUN_00a9ac20 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15a70b0[15];

Name D_5829de8(D_15a70b0);
Name D_582a1bc;

/* derived name: the locator's settings put back as its constructor (0xa99d90)
 * leaves the name at +0x23c, the rest cleared, both vectors VECTOR_W (this
 * file's copy, 0x5829df0) and -1 at +0x27c; the module inlines it in
 * FUN_00ab1d60, its one caller */
void Object016b2c50::resetSettings()
{
    locatorName = D_5829de8;
    attributes = 0;
    subAttributes = 0;
    subAttributesStr = Name();
    offsetPos = VECTOR_W;
    offsetRot = VECTOR_W;
    angle = 0.0f;
    priority = 0;
    parentBoneAssetName = Name();
    parentBoneIndex = -1;
    systemAttributes = 0;
}

extern const Type00503fb0 *D_57d49c0; /* derived name: SimpleAi2Ext's type (leaf_00236cb0.cpp) */

/* derived names: the place of a locator under a target node: when the
 * locator names a joint (+0x278), the joint of that name in the model of
 * the target's AI component (D_57d49c0's type; its model at +0xc0), its
 * index found once and kept at +0x27c (-1 when there is none); else, or
 * with no such component or joint, the target itself (FUN_00ab1a60). On
 * the node found: the rotation the product of the node's (+0x140) and the
 * locator's own turn (+0x260), the position the node's point (+0x120) moved
 * by the locator's offset (+0x250) turned by that rotation, w the node's;
 * each arm with temporaries of its own (-0x40 / -0x50 and -0x60 / -0x70) */
// NONMATCHING: 141/144, 615 bytes as the base (round 2038S, mini with src/game/joints.cpp and func_00503fb0.cpp;
// 2 compiles): the bucket's index in the link-inlined jointIndex is made in edx here (`mov edx, ecx; and edx,
// 0x3f`), in eax in the base (0xa9a305), the rest the base's. c1 with the two arms as one inline helper: one merged
// tail (the inliner's lifetime markers colour the temporaries together), 515 bytes
void FUN_00a9a240(Object016b2c50 *locator, Object016b85e0 *target, Float4A *position,
                  Float4A *rotation)
{
    if (locator->parentBoneAssetName.index != 0) {
        if (SimpleAi2Ext *ai = static_cast<SimpleAi2Ext *>(target->component(D_57d49c0))) {
            const Skeleton0148a5e0 skeleton = {ai->model()};
            int index = locator->parentBoneIndex;
            if (index < 0)
                locator->parentBoneIndex = index =
                    skeleton.jointIndex(locator->parentBoneAssetName);
            if (index >= 0 && index < int(skeleton.model->joints.size())) {
                const Object016b85e0 *joint = skeleton.model->joints.at(index);
                *rotation = product(joint->unknown140.xyzw, locator->offsetRot);
                *position =
                    joint->unknown120 + Vector0077bac0(FUN_01343bb0(locator->offsetPos, *rotation));
                return;
            }
        }
    }
    *rotation = product(target->unknown140.xyzw, locator->offsetRot);
    *position = target->unknown120 + Vector0077bac0(FUN_01343bb0(locator->offsetPos, *rotation));
}
