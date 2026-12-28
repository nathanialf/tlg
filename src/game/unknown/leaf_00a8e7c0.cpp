/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_name.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_object016b2930.h"

/* derived names: the names of the two joints Ai2Ext's slot 17 looks for
 * (func_00a918e0.cpp) */
extern Name D_5829500;
extern Name D_5829504;

/* derived name: where the model has the joint the name names, its position
 * and the x axis of its rotation (+0x140), made of unit length through the
 * rotation's squared length, w 1 */
static inline void jointFrame(const Skeleton0148a5e0 &skeleton, const Name &name, Float4A &position,
                              Float4A &direction)
{
    const s16 index = skeleton.jointIndex(name);
    if (index < skeleton.model->joints.size()) {
        const Joint0148a5e0 *joint = skeleton.model->joints.at(index).get();
        position = joint->unknown120;
        const float x = joint->unknown140.xyzw.x;
        const float y = joint->unknown140.xyzw.y;
        const float z = joint->unknown140.xyzw.z;
        const float w = joint->unknown140.xyzw.w;
        const float inverse = 1.0f / (x * x + y * y + z * z + w * w);
        direction.set((x * x - y * y - z * z + w * w) * inverse, 2.0f * (w * z + x * y) * inverse,
                      2.0f * (x * z - w * y) * inverse, 1.0f);
    }
}

/* slot 17 of Ai2Ext (Object016b2930): SimpleAi2Ext's first, then the eyes
 * and the body's front at the position and heading, each moved to its joint
 * where the node's model has it (the names D_5829500 and D_5829504) */
// NONMATCHING: mini (joints.cpp) 108/173, 795 bytes against 793: the blocks, loads, stores and
// operations are the base's; the rotation's products are scheduled apart (the base computes w*z
// between the x axis's second and third terms, then y*x, z*x, w*y; here w*z and z*x come before
// the squared length's last add) with the registers that follow, and the bucket index in ecx for
// eax. Order of the y and z terms tried both ways, the unnormalised axis before the inverse
// (more registers): reverted. Round 1647B.
void Object016b2930::FUN_0042da30()
{
    SimpleAi2Ext::FUN_0042da30();
    eyePos = pos;
    eyeDir = dirXZ;
    bodyFrontPos = pos;
    bodyFrontDir = dirXZ;
    if (Model0148a5e0 *model = referencec0.get()) {
        const Skeleton0148a5e0 skeleton = {model};
        jointFrame(skeleton, D_5829500, eyePos, eyeDir);
        jointFrame(skeleton, D_5829504, bodyFrontPos, bodyFrontDir);
    }
}
