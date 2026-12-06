/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_axis01353470.h"
#include "tlg_game_fade013d2490.h"

/* derived names: the fields slot 1 of the track classes (the vtables at
 * 0x16d4xxx to 0x16d7xxx, tlg_game_fade013e7030.h) writes: the joint's
 * position and rotation taken from the model's skeleton and the rotation's
 * x and y axes */
struct Track013e84b0 { /* derived name */
    void *vptr;
    FadeModel013d4610 *model; /* +0x8 */
    u8 unknown10[0x8];
    int joint;        /* +0x18 */
    Float4A position; /* +0x20 */
    Float4A rotation; /* +0x30 */
    Float4 axisX;     /* +0x40 */
    Float4 axisY;     /* +0x50 */
};

/* derived name: slot 1: the joint's pose read and its axes kept. The skeleton
 * is named before the joint is read (cookbook 9952: the joint, defined later,
 * takes r15 and the skeleton r14). */
// NONMATCHING: module only: equal single-unit (62 instructions, 210 bytes); in a module that holds
// func_004cd040.cpp the link inlines FUN_01353470 and FUN_013533f0 (class K, NOTES round 513D:
// what keeps them calls in the base is open)
void FUN_013e84b0(Track013e84b0 *self) /* derived name */
{
    FadeSkeleton013ce2d0 &skeleton = self->model->skeleton;
    const int joint = self->joint;
    FUN_013ce2d0(&skeleton, reinterpret_cast<Vec4 *>(&self->position), joint, skeleton.poses);
    FUN_013ce660(&skeleton, reinterpret_cast<Vec4 *>(&self->rotation), joint, skeleton.poses);
    setAxis(self->axisX, axisX(self->rotation));
    setAxis(self->axisY, axisY(self->rotation));
}
