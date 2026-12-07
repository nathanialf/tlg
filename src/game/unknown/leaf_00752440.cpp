/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_name.h"
#include "tlg_math.h"

/* derived names: the record the callers (FUN_00733dc0, FUN_0073ea20,
 * FUN_0076cec0) hand from +0x2010 of their object: the point at +0x610 a
 * joint that is not found gives */
struct Owner00752440 { /* derived name */
    u8 unknown0[0x610];
    Float4 point610; /* +0x610 */
};

/* derived names: what names the joint: the mode at +0x88 (non-zero, the
 * pose's point is taken) and the joint's name at +0x8c */
struct Target00752440 { /* derived name */
    u8 unknown0[0x88];
    int mode88; /* +0x88 */
    Name name;  /* +0x8c */
};

/* derived names: a pose of 64 bytes per joint, its point first */
struct Pose00752440 { /* derived name */
    Float4 point;     /* +0x0 */
    u8 unknown10[0x30];
};

void FUN_01343bb0(Float4A *out, const Float4A &point, const Float4A &q); /* derived name */

/* derived name: into `out`, the point of the target's joint in the model: the pose's
 * point when the target's mode is set, else the joint's position less the
 * point (x, y, z) turned back by the rotation; the owner's point when there
 * is no target, name, model or joint of that name */
// NONMATCHING: 42/97, 389 bytes for 385, in a mini with src/game/joints.cpp (jointIndex inlined
// there; four compiles). Left: the base has ONE store of the point, `vmovups` (out 4-aligned),
// in a block of two predecessors whose loads (the pose's, the owner's +0x610) stay in them
// (InstCombine's merge of two stores into their successor); here each way stores its own
// `vmovaps` (three predecessors at the exit), and the bucket's index takes ebx for eax. One
// store through a pointer chosen first kept the pointer's phi (the loads not split). Lead: the
// out type (Float4, so FUN_01343bb0's out too) and an if/else whose join holds only the store.
void FUN_00752440(Float4A *out, const Owner00752440 *owner, const Float4A &rotation,
                  const Target00752440 *target, Skeleton0148a5e0 skeleton,
                  const Pose00752440 *poses, float x, float y, float z) /* derived name */
{
    if (target && target->name.index && skeleton.model) {
        const s16 index = skeleton.jointIndex(target->name);
        if (index >= 0) {
            if (target->mode88) {
                const Float4 &point = poses[index].point;
                out->set(point.x, point.y, point.z, point.w);
                return;
            }
            const Float4 &position = skeleton.model->joints.at(index)->position();
            const Float4A offset(position.x - x, position.y - y, position.z - z, position.w);
            const Float4A back(-rotation.x, -rotation.y, -rotation.z, rotation.w);
            FUN_01343bb0(out, offset, back);
            return;
        }
    }
    const Float4 &point = owner->point610;
    out->set(point.x, point.y, point.z, point.w);
}
