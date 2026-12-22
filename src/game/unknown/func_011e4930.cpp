/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_math.h"
#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_game_axis01353470.h"
#include "tlg_game_fade013d2490.h"
#include "tlg_game_frames013fb310.h"
#include "tlg_game_object016d6730.h"
#include "tlg_game_rotation.h"
#include "tlg_game_placeframe.h"

/* derived names: FUN_011e4930 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 3 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15ca420[7];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5ad7240(D_15ca420, false);
Name D_5ad7244(D_15cb5dd, false);
Name D_5ad7248(D_15cb5e6, false);

/* derived name: slot 3 of the vtable at 0x16d6730 (tlg_game_object016d6730.h):
 * the model kept at +0x8, then every key's list of frames made `frames`
 * frames long, the array's resize in line with this file's VECTOR_W
 * (FUN_014873b0's body, func_0128dc30.cpp, without its two values) */
// The base's loop is split on the frame count being 0 by the unit pipeline's
// LoopUnswitch (tools/patches/llvm-3.7.1-unswitch-01-whole-invariant-branch.patch).
void Object016d6730::FUN_014741f0(FadeModel013d4610 *newModel, unsigned frames)
{
    model = newModel;
    for (unsigned i = 0; i < count; ++i)
        lists28.at(i).resize(frames);
}

/* derived name: tlg_game_placeframe.h's place with only the parent's position
 * kept in a copy: the placed frame is built from it and from the parent's
 * rotation, each lane an integer (0x11dd46f..0x11dd4a6), and the position's
 * lanes are added after the turn from the copy (0x11dd4d4..0x11dd4fb) */
static inline void placeOn(Frame016c1128 &frame, const Frame016c1128 &parent,
                           const Frame016c1128 &local) /* derived name */
{
    Float4A offset;
    const Float4A origin(static_cast<const Float4Data &>(parent.unknown0));
    Frame016c1128 placed(static_cast<const Float4Data &>(origin),
                         static_cast<const Float4Data &>(parent.unknown10.xyzw));
    offset = static_cast<const Float4Data &>(local.unknown0);
    FUN_0134b990(&placed.unknown10.xyzw, &offset);
    const float x = origin.x + offset.x;
    const float y = origin.y + offset.y;
    const float z = origin.z + offset.z;
    placed.unknown0.x = x;
    placed.unknown0.y = y;
    placed.unknown0.z = z;
    FUN_00616e70(&placed.unknown10.xyzw, &local.unknown10.xyzw);
    frame = Frame016c1128(static_cast<const Float4Data &>(placed.unknown0),
                          static_cast<const Float4Data &>(placed.unknown10.xyzw));
}

/* derived name: the pose of the bone at +0x198 taken from the model, its
 * position then its rotation, and kept as the frame at +0x60; the first
 * list's element `root114` placed on it and the x axis of its rotation, as
 * slot 0 keeps them (leaf_01471f40.cpp) */
// NONMATCHING: 110 of 122 aligned, 512 bytes for 510 (rounds 2158D and 2160D, four compiles): the parent's
// three lanes are now added from the integers stored into the placed frame, as the base adds them. Left: the
// base spills the x, y half of the position over the call (0x11dd46f) and keeps z's in r14, here the halves
// are the other way round. In the link stage's IR the base's choice follows from x and y being stored into
// the placed frame before z and w are read; here the copy reads all four lanes first. The order the halves
// are read in changes nothing.
void Object016d6730::takeBonePose()
{
    Frame016c1128 frame;
    FadeSkeleton013ce2d0 &skeleton = model->skeleton;
    const int bone = bone198;
    FUN_013ce2d0(&skeleton, &frame.unknown0, bone, skeleton.poses);
    FUN_013ce660(&skeleton, &frame.unknown10, bone, skeleton.poses);
    frame60 = frame;
    placeOn(frame160, frame, lists28.at(0).at(root114));
    const AxisValue01353470 axis = axisX(frame160.unknown10.xyzw);
    axis180.set(axis.x, axis.y, axis.z, axis.w);
}

/* derived name: the keys' frames made from their positions in the world: the
 * first at its point, each other a length (+0x80) along the direction
 * between its two points (the direction before it where they meet), and
 * each frame's rotation the one before it turned by the arc between the two
 * directions, from the root's kept at +0x170; the last frame takes the
 * rotation of the one before it */
void Object016d6730::turnAlong(const Array05943280<Float4A> &points)
{
    const AxisValue01353470 forward = axisX(frame160.unknown10.xyzw);
    pairs40.at(0).unknown0 = points.at(0);
    Float4A previous(forward);
    Float4A last;
    _mm_store_ps(&last.x, static_cast<const Float4Data &>(frame160.unknown10.xyzw).vector());
    Float4A direction(0.0f, 0.0f, 0.0f, 0.0f);
    Float4A turn;
    _mm_store_ps(&turn.x, VECTOR_W.v);
    for (int i = 1; i < 26; ++i) {
        const Float4A &from = points.at(i - 1);
        const Float4A &to = points.at(i);
        direction.set(to.x - from.x, to.y - from.y, to.z - from.z, to.w);
        const float x = direction.x;
        const float y = direction.y;
        const float z = direction.z;
        const float length = sqrtf(x * x + y * y + z * z);
        if (length < 1e-10f) {
            direction = previous;
        } else {
            const float scale = 1.0f / length;
            direction.x = x * scale;
            direction.y = y * scale;
            direction.z = z * scale;
        }
        const float reach = values80.at(i);
        const Float4A &start = pairs40.at(i - 1).unknown0;
        pairs40.at(i).unknown0.set(start.x + direction.x * reach, start.y + direction.y * reach,
                                   start.z + direction.z * reach, start.w);
        FUN_01401f60(&turn, &previous, direction.unaligned());
        pairs40.at(i - 1).unknown10.xyzw = product(turn, last);
        last = pairs40.at(i - 1).unknown10.xyzw;
        previous = direction;
    }
    pairs40.at(25).unknown10.xyzw = pairs40.at(24).unknown10.xyzw;
}
