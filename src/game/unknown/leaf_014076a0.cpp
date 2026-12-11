/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_axis01353470.h"
#include "tlg_game_fade013d2490.h"

/* derived names: the fields slot 1 of Object016d5820 and Object016d3460
 * (tlg_game_object016c1400.h, tlg_game_object016c3460.h) writes: slot 1 of
 * the track classes (leaf_013e84b0.cpp) and a second joint's position,
 * rotation and x axis */
struct Track014076a0 { /* derived name */
    void *vptr;
    FadeModel013d4610 *model; /* +0x8 */
    u8 unknown10[0x8];
    int joint;        /* +0x18 */
    Float4A position; /* +0x20 */
    Float4A rotation; /* +0x30 */
    Float4 axisX;     /* +0x40 */
    Float4 axisY;     /* +0x50 */
    u8 unknown60[0x418];
    int joint2; /* +0x478 */
    u8 unknown47c[0x4];
    Float4A position2; /* +0x480 */
    Float4A rotation2; /* +0x490 */
    Float4 axisX2;     /* +0x4a0 */
};

/* derived name: slot 1: the joint's pose read and its axes kept
 * (FUN_013e84b0), then the second joint's pose and its x axis */
// NONMATCHING: module only: equal single-unit (87 instructions, 330 bytes; round 1705E); in a mini that
// holds leaf_013e84b0.cpp and func_004cd040.cpp the link inlines FUN_013e84b0 (and what it inlines) where the
// base calls it: class K (leaf_013e84b0.cpp's note; NOTES round 513D: what keeps them calls is open)
void FUN_014076a0(Track014076a0 *self) /* derived name */
{
    FadeSkeleton013ce2d0 &skeleton = self->model->skeleton;
    const int joint = self->joint;
    FUN_013ce2d0(&skeleton, reinterpret_cast<Vec4 *>(&self->position), joint, skeleton.poses);
    FUN_013ce660(&skeleton, reinterpret_cast<Vec4 *>(&self->rotation), joint, skeleton.poses);
    setAxis(self->axisX, axisX(self->rotation));
    setAxis(self->axisY, axisY(self->rotation));
    FadeSkeleton013ce2d0 &skeleton2 = self->model->skeleton;
    const int joint2 = self->joint2;
    FUN_013ce2d0(&skeleton2, reinterpret_cast<Vec4 *>(&self->position2), joint2, skeleton2.poses);
    FUN_013ce660(&skeleton2, reinterpret_cast<Vec4 *>(&self->rotation2), joint2, skeleton2.poses);
    setAxis(self->axisX2, axisX(self->rotation2));
}
