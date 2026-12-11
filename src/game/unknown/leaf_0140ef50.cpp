/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_axis01353470.h"
#include "tlg_game_fade013d2490.h"

/* derived names: the object at +0x250 of the model, whose rows at +0x3f0
 * and +0x400 slot 1 copies (aligned 16-byte moves); the rest is not traced */
struct FadeFrame0140ef50 { /* derived name */
    u8 unknown0[0x3f0];
    Float4A unknown3f0; /* +0x3f0 */
    Float4A unknown400; /* +0x400 */
};

/* derived names: the fields slot 1 of Object016d59e0 (vtable 0x16d59e0,
 * tlg_game_object016c1520.h) writes: slot 1 of the track classes
 * (leaf_013e84b0.cpp) and then the model's two rows and the second row's
 * y axis */
struct Track0140ef50 { /* derived name */
    void *vptr;
    FadeModel013d4610 *model; /* +0x8 */
    u8 unknown10[0x8];
    int joint;        /* +0x18 */
    Float4A position; /* +0x20 */
    Float4A rotation; /* +0x30 */
    Float4 axisX;     /* +0x40 */
    Float4 axisY;     /* +0x50 */
    u8 unknown60[0x20];
    Float4A row80;  /* +0x80 */
    Float4A row90;  /* +0x90 */
    Float4 axisY90; /* +0xa0 */
};

/* derived name: slot 1 of Object016d59e0: the joint's pose read and its axes
 * kept (FUN_013e84b0), then the model's rows copied and the second's y axis
 * kept */
// NONMATCHING: module only: equal single-unit (80 instructions, 316 bytes; round 1705E); in a mini that
// holds leaf_013e84b0.cpp and func_004cd040.cpp the link inlines FUN_013e84b0 (and what it inlines) where the
// base calls it: class K (leaf_013e84b0.cpp's note; NOTES round 513D: what keeps them calls is open)
void FUN_0140ef50(Track0140ef50 *self) /* derived name */
{
    FadeSkeleton013ce2d0 &skeleton = self->model->skeleton;
    const int joint = self->joint;
    FUN_013ce2d0(&skeleton, reinterpret_cast<Vec4 *>(&self->position), joint, skeleton.poses);
    FUN_013ce660(&skeleton, reinterpret_cast<Vec4 *>(&self->rotation), joint, skeleton.poses);
    setAxis(self->axisX, axisX(self->rotation));
    setAxis(self->axisY, axisY(self->rotation));
    self->row80 = self->model->frame250->unknown3f0;
    self->row90 = self->model->frame250->unknown400;
    setAxis(self->axisY90, axisY(self->row90));
}
