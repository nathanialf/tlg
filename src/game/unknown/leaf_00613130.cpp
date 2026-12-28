/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_object016c7d08.h"

/* derived names: a point given in the space of the node the cameras follow
 * (+0x210): the node's place and the offset through its rows, or, with bit 5
 * of the debug flags set and a model under the node, the place of the model's
 * root joint and a tenth above it; zeros without a node. Called by the
 * cameras (0x60d788, 0x60f28d, 0x61c512, 0x61ca73) */
// NONMATCHING: 833 bytes for 778, 9/180 instructions (linked mini, round 2920D). Returned by value: the
// base keeps the result's lanes in registers over the calls (0x6131e5 to 0x6131ef). It sets no rax
// (0x61342b): local to the link, its four callers with it, none of them written.
Float4A FUN_00613130(Cameras057c9390 *cameras, const Float4A &offset) /* derived name */
{
    Object016b85e0 *target = cameras->target210;
    Float4A shift(offset);
    Float4A point(0.0f);
    if (!target)
        return point;
    if (!(cameras->dbgFlags & 0x20)) {
        point = target->unknown120;
    } else {
        point = reinterpret_cast<const Float4 &>(target->unknown1c0);
        if (Object016b9108 *owner = kindOf(target, D_59453d8)) {
            Skeleton0148a5e0 skeleton = {FUN_00ca2f80(owner)};
            if (skeleton.model) {
                const s16 index = skeleton.jointIndex(Name("jt_Root"));
                if (index != -1) {
                    point = skeleton.model->joints.at(index)->point1c0();
                    shift = Float4A(0.0f, 0.1f, 0.0f, 1.0f);
                }
            }
        }
    }
    const Float4 &side = reinterpret_cast<const Float4 &>(target->unknown190);
    const Float4 &up = reinterpret_cast<const Float4 &>(target->unknown1a0);
    const Float4 &front = reinterpret_cast<const Float4 &>(target->unknown1b0);
    const float x = (side.x * shift.x + up.x * shift.y) + (front.x * shift.z + point.x);
    const float y = (side.y * shift.x + up.y * shift.y) + (front.y * shift.z + point.y);
    const float z = (side.z * shift.x + up.z * shift.y) + (front.z * shift.z + point.z);
    point.x = x;
    point.y = y;
    point.z = z;
    return point;
}
