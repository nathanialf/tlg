/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_axis01353470.h"
#include "tlg_game_track013e84b0.h"

/* derived name: slot 1: the joint's pose read and its axes kept. The skeleton
 * is named before the joint is read (cookbook 9952: the joint, defined later,
 * takes r15 and the skeleton r14). */
void FUN_013e84b0(Track013e84b0 *self) /* derived name */
{
    FadeSkeleton013ce2d0 &skeleton = self->model->skeleton;
    const int joint = self->joint;
    FUN_013ce2d0(&skeleton, &self->position, joint, skeleton.poses);
    FUN_013ce660(&skeleton, &self->rotation, joint, skeleton.poses);
    setAxis(self->axisX, axisX(self->rotation.xyzw));
    setAxis(self->axisY, axisY(self->rotation.xyzw));
}
