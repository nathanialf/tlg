/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_axis01353470.h"
#include "tlg_game_object016c2e58.h"

/* derived names: slot 0 of the vtable at 0x16c2ed8 (stored by FUN_01287fd0): the
 * foot is set from a copy of a frame, its rotation's y axis kept beside it, as
 * Foot016c0f58::FUN_01045f00 does; with kind 4 the position's height is taken
 * from the target's less the axis's y scaled by the model's _ray_offs_land */
void Foot016c2ed8::FUN_0128cf70(Frame016c1128 source, const Entry01288cff *target, int kind)
{
    JointFrame placed;
    placed.position = source.unknown0;
    placed.unknown10 = source.unknown10.xyzw;
    if (kind == 4) {
        const AxisValue01353470 up = axisY(source.unknown10.xyzw);
        placed.position.y = target->unknown20.y - up.y * track->instance()->landOffset();
    }
    frame.unknown0 = placed.position;
    frame.unknown10.xyzw = placed.unknown10;
    const AxisValue01353470 up = axisY(placed.unknown10);
    axis.set(up.x, up.y, up.z, up.w);
}
