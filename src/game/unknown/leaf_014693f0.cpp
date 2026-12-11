/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_track013e84b0.h"

/* derived names: a track over leaf_013e84b0.cpp's that reads four more
 * joints, at +0xa0, a position and a rotation each from +0xb0 */
struct Track014693f0 : Track013e84b0 { /* derived name */
    u8 unknown60[0x40];
    int joints[4]; /* +0xa0 */

    struct Pose { /* derived name */
        Float4A position;
        Float4A rotation;
    } poses[4]; /* +0xb0 */
};

/* derived name: slot 1: the first joint's pose and axes as FUN_013e84b0
 * keeps them (in line in the base), then the four other joints' poses, the
 * last call a tail call */
// NONMATCHING: module only: equal in a mini with leaf_013e84b0.cpp; FUN_013e84b0's own note:
// in a module that holds func_004cd040.cpp the link inlines FUN_01353470 and FUN_013533f0 (class K)
void FUN_014693f0(Track014693f0 *self) /* derived name */
{
    FUN_013e84b0(self);
    for (int i = 0; i < 4; ++i) {
        FadeSkeleton013ce2d0 &skeleton = self->model->skeleton;
        const int joint = self->joints[i];
        FUN_013ce2d0(&skeleton, reinterpret_cast<Vec4 *>(&self->poses[i].position), joint,
                     skeleton.poses);
        FUN_013ce660(&skeleton, reinterpret_cast<Vec4 *>(&self->poses[i].rotation), joint,
                     skeleton.poses);
    }
}
