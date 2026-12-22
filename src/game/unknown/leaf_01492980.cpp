/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_axis01353470.h"
#include "tlg_game_fade013d2490.h"
#include "tlg_game_object01439e30.h"

/* derived name: slot 1 of the vtable at 0x16d7d90 (FUN_0143adc0's copy, leaf_0143adc0.cpp): the first joint's pose and
 * its rotation's axes, as the tracks' slot 1 (FUN_013e84b0) takes them, then
 * the second joint's pose, and the state cleared. The skeleton is named before
 * each joint is read (cookbook 9952). */
void Object016d7d90::FUN_013e84b0()
{
    FadeSkeleton013ce2d0 &skeleton = model->skeleton;
    const int index = joint;
    FUN_013ce2d0(&skeleton, &pose.unknown0, index, skeleton.poses);
    FUN_013ce660(&skeleton, &pose.unknown10, index, skeleton.poses);
    setAxis(axisX, ::axisX(pose.unknown10.xyzw));
    setAxis(axisY, ::axisY(pose.unknown10.xyzw));
    FadeSkeleton013ce2d0 &second = model->skeleton;
    const int secondIndex = joint70;
    FUN_013ce2d0(&second, &pose80.unknown0, secondIndex, second.poses);
    FUN_013ce660(&second, &pose80.unknown10, secondIndex, second.poses);
    pool110.count78 = 0;
    pool110.pair38.unknown0 = 0;
    pool110.pair38.unknown4 = 0;
    pool110.array60.removeAll();
    state2a0.unknown0[0] = -1;
    state2a0.unknown0[1] = -1;
    state2a0.unknown0[2] = 0;
    state2a0.unknown0[3] = 0;
}
