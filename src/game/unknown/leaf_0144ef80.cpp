/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_axis01353470.h"
#include "tlg_game_object016c18c8.h"
#include "tlg_game_rotation.h"
#include "tlg_libc.h"

/* derived names: the angle the fifth key's rotation keeps between frame
 * `unknownc4` and frame `unknownc0` once its x axis is brought back onto the
 * former's: the latter's rotation relative to the fourth key's, turned by
 * the turn between the two x axes, then the angle between the two y axes in
 * degrees. The two limits at +0x120 and +0x124 (5 degrees apart) are raised
 * to it. */
void Track016d6298::FUN_0144ef80()
{
    slot6();
    const Float4 forward(axisX(sets28.at(4).frames.at(unknownc4).unknown10.xyzw));
    const AxisValue01353470 up = axisY(sets28.at(4).frames.at(unknownc4).unknown10.xyzw);
    const Float4A &parent = sets28.at(3).frames.at(unknownc0).unknown10.xyzw; /* derived name */
    Float4A rest;                                                             /* derived name */
    rest = product(Float4A(-parent.x, -parent.y, -parent.z, parent.w),
                   sets28.at(4).frames.at(unknownc0).unknown10.xyzw);
    Float4A turn;
    const AxisValue01353470 from = axisX(rest);
    FUN_01401f60(&turn, &from, forward);
    FUN_013cf1d0(&rest, turn);
    const AxisValue01353470 side = axisY(rest); /* derived name */
    const float cosine = up.x * side.x + up.y * side.y + up.z * side.z;
    const float angle =
        acosf(cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f)) * 57.295776f;
    if (angle > unknown120) {
        unknown120 = angle;
        if (angle + 5.0f > unknown124)
            unknown124 = angle + 5.0f;
    }
}
