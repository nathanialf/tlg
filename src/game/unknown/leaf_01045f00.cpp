/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_axis01353470.h"
#include "tlg_game_object016c0ed8.h"

/* slot 0 of the vtable at 0x16c0f58 (the address stored at 0x16c0f68): the
 * frame set from a copy of the argument, and its rotation's y axis
 * (FUN_013533f0) kept beside it, as FUN_0128cf70 does */
void Foot016c0f58::FUN_01045f00(const Frame016c1128 &source)
{
    Frame016c1128 placed(source);
    frame = placed;
    const AxisValue01353470 up = axisY(placed.unknown10.xyzw);
    axis.set(up.x, up.y, up.z, up.w);
}
