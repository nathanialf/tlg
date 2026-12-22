/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_game_axis01353470.h"
#include "tlg_game_fade013d2490.h"
#include "tlg_game_object016d6730.h"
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

/* derived name: tlg_game_placeframe.h's place for a parent nothing writes
 * meanwhile: it is read where it is used, without a copy of its own. Each
 * lane goes into the placed frame as it is read (0x11dd46f..0x11dd4a6), and
 * the position's are added after the turn (0x11dd4d4..0x11dd4fb) */
static inline void placeOn(Frame016c1128 &frame, const Frame016c1128 &parent,
                           const Frame016c1128 &local) /* derived name */
{
    Float4A offset;
    Frame016c1128 placed(static_cast<const Float4Data &>(parent.unknown0),
                         static_cast<const Float4Data &>(parent.unknown10.xyzw));
    offset = static_cast<const Float4Data &>(local.unknown0);
    FUN_0134b990(&placed.unknown10.xyzw, &offset);
    const float x = parent.unknown0.x + offset.x;
    const float y = parent.unknown0.y + offset.y;
    const float z = parent.unknown0.z + offset.z;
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
// NONMATCHING: 499 bytes for 510, 109 of 120 (round 2158D, three compiles): the flow, the reads' order and
// the lanes' order are the base's. Left: the base adds all three of the parent's lanes from the integers it
// stored into the placed frame (y the shifted half, 0x11dd4d4), here y is read from memory again after the
// call: GVN joins x's and y's reads into one of 64 bits, and a later read of y is not forwarded from the wider
// one (MemoryDependenceAnalysis.cpp, the disabled partial-alias case). So the base's position is a copy taken
// lane by lane together with the stores. A copy of the parent first (tlg_game_placeframe.h's place) reads
// all eight lanes before the first store (106 of 123); a copy taken from the placed frame is floats before
// the call (96 of 125).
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
