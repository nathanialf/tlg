/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_axis01353470.h"
#include "tlg_game_fade013d2490.h"
#include "tlg_game_object01439e30.h"

/* derived name: slot 1 of the vtable at 0x16d5e60: the first joint's pose and
 * its rotation's axes, as the tracks' slot 1 (FUN_013e84b0) takes them, then
 * the second joint's pose, and the state cleared. The skeleton is named before
 * each joint is read (cookbook 9952). */
// NONMATCHING: equal single-unit, 5/90 in the module (land1035 gate): the body holds FUN_013e84b0's, where the
// whole-module link inlines FUN_01353470 and FUN_013533f0 (class K).
void Object016d5e60::slot1()
{
    FadeSkeleton013ce2d0 &skeleton = model->skeleton;
    const int index = joint;
    FUN_013ce2d0(&skeleton, &position, index, skeleton.poses);
    FUN_013ce660(&skeleton, &rotation, index, skeleton.poses);
    setAxis(axisX, ::axisX(reinterpret_cast<const Float4A &>(rotation)));
    setAxis(axisY, ::axisY(reinterpret_cast<const Float4A &>(rotation)));
    FadeSkeleton013ce2d0 &second = model->skeleton;
    const int secondIndex = joint70;
    FUN_013ce2d0(&second, &position80, secondIndex, second.poses);
    FUN_013ce660(&second, &rotation90, secondIndex, second.poses);
    pool110.count78 = 0;
    pool110.pair38.unknown0 = 0;
    pool110.pair38.unknown4 = 0;
    pool110.array60.removeAll();
    state2a0.unknown0[0] = -1;
    state2a0.unknown0[1] = -1;
    state2a0.unknown0[2] = 0;
    state2a0.unknown0[3] = 0;
}
