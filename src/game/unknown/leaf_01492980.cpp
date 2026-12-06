/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_axis01353470.h"
#include "tlg_game_fade013d2490.h"
#include "tlg_game_object01439e30.h"

/* derived name: slot 1 of the vtable at 0x16d7d90 (FUN_0143adc0's copy, leaf_0143adc0.cpp): the first joint's pose and
 * its rotation's axes, as the tracks' slot 1 (FUN_013e84b0) takes them, then
 * the second joint's pose, and the state cleared. The skeleton is named before
 * each joint is read (cookbook 9952). */
// NONMATCHING: equal single-unit, 5/90 in the module (land1035 gate): the body holds FUN_013e84b0's, where the
// whole-module link inlines FUN_01353470 and FUN_013533f0 (class K).
void Object016d7d90::slot1()
{
    FadeSkeleton013ce2d0 &skeleton = model->skeleton;
    const int index = joint;
    FUN_013ce2d0(&skeleton, reinterpret_cast<Vec4 *>(&position), index, skeleton.poses);
    FUN_013ce660(&skeleton, reinterpret_cast<Vec4 *>(&rotation), index, skeleton.poses);
    setAxis(axisX, ::axisX(rotation));
    setAxis(axisY, ::axisY(rotation));
    FadeSkeleton013ce2d0 &second = model->skeleton;
    const int secondIndex = joint70;
    FUN_013ce2d0(&second, reinterpret_cast<Vec4 *>(&position80), secondIndex, second.poses);
    FUN_013ce660(&second, reinterpret_cast<Vec4 *>(&rotation90), secondIndex, second.poses);
    unknown188 = 0;
    unknown148 = 0;
    unknown14c = 0;
    unknown178 = 0;
    unknown2a0[0] = -1;
    unknown2a0[1] = -1;
    unknown2a0[2] = 0;
    unknown2a0[3] = 0;
}
