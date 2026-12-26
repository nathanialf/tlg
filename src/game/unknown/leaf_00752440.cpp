/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_name.h"
#include "tlg_math.h"

/* derived names: the record the callers (FUN_00733dc0, FUN_0073ea20,
 * FUN_0076cec0) hand from +0x2010 of their object: the point at +0x610 a
 * joint that is not found gives, four plain floats */
struct Owner00752440 { /* derived name */
    u8 unknown0[0x610];
    Float4Data point610; /* +0x610 */
};

/* derived names: what names the joint: the mode at +0x88 (non-zero, the
 * pose's point is taken) and the joint's name at +0x8c */
struct Target00752440 { /* derived name */
    u8 unknown0[0x88];
    int mode88; /* +0x88 */
    Name name;  /* +0x8c */
};

/* derived names: a pose of 64 bytes per joint, its point first, four plain floats */
struct Pose00752440 { /* derived name */
    Float4Data point; /* +0x0 */
    u8 unknown10[0x30];
};

void FUN_01343bb0(Float4A *out, const Float4A &point, const Float4A &q); /* derived name */

/* derived name: into `out`, the point of the target's joint in the model: the pose's
 * point when the target's mode is set, else the joint's position less the
 * point (x, y, z) turned back by the rotation; the owner's point when there
 * is no target, name, model or joint of that name. A point is copied whole
 * as plain floats (`vmovups` at 0x7524ff, 0x752507 and 0x75250f) */
// NONMATCHING: round 2574C: each way stores the point itself; the base stores it once behind
// the two ways' join (0x752505 `jmp`, 0x75250f).
void FUN_00752440(Float4A *out, const Owner00752440 *owner, const Float4A &rotation,
                  const Target00752440 *target, Skeleton0148a5e0 skeleton,
                  const Pose00752440 *poses, float x, float y, float z) /* derived name */
{
    if (target && target->name.index && skeleton.model) {
        const s16 index = skeleton.jointIndex(target->name);
        if (index >= 0) {
            if (target->mode88) {
                out->data() = poses[index].point;
                return;
            }
            const Float4 &position = skeleton.model->joints.at(index)->position();
            const Float4A offset(position.x - x, position.y - y, position.z - z, position.w);
            const Float4A back(-rotation.x, -rotation.y, -rotation.z, rotation.w);
            FUN_01343bb0(out, offset, back);
            return;
        }
    }
    out->data() = owner->point610;
}
