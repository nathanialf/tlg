/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_axis01353470.h"
#include "tlg_game_object016c2e58.h"

struct Target0128cf70 { /* derived name */
    u8 unknown0[0x24];
    float height; /* +0x24 */
};

/* derived names: slot 0 of the vtable at 0x16c2ed8 (stored by FUN_01287fd0): the
 * foot is set from a copy of a frame, its rotation's y axis kept beside it, as
 * Foot016c0f58::FUN_01045f00 does; with kind 4 the position's height is taken
 * from the target's less the axis's y scaled by the model's _ray_offs_land */
void Foot016c2ed8::FUN_0128cf70(const JointFrame &source, const Target0128cf70 *target, int kind)
{
    JointFrame placed;
    placed = source;
    if (kind == 4) {
        const AxisValue01353470 up = axisY(source.unknown10);
        placed.position.y = target->height - up.y * track->instance()->landOffset();
    }
    frame = placed;
    const AxisValue01353470 up = axisY(placed.unknown10);
    axis.set(up.x, up.y, up.z, up.w);
}
