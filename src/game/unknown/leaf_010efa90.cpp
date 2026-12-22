/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_game_rotation.h"
#include "tlg_game_quaternion.h"
#include "tlg_game_placeframe.h"
#include "tlg_game_chain010efa90.h"

/* derived names: poses the chain from a root: each segment's pose (the
 * given frame of its set) placed under the one before it, the first under
 * the root, into the frames at +0x40 */
void Chain010efa90::FUN_013e7a70(const Frame016c1128 *root, int pose)
{
    place(frames40.at(0), *root, sets28.at(0).frames.at(pose));
    for (unsigned i = 1; i < count; ++i)
        place(frames40.at(i), frames40.at(i - 1), sets28.at(i).frames.at(pose));
}

/* derived names: measures the chain: every segment's length, the chain posed
 * from its root, then each of the first seven lengths over its rest length
 * and the whole after the first over its rest (1 where a rest is zero);
 * called twice by FUN_010ddf10 */
void Chain010efa90::FUN_010efa90()
{
    for (u32 i = 0; i < count; ++i) {
        measure(i);
    }
    FUN_013e7a70(&frame60, 0);
    updateStretches();
}

/* derived names: sets the chain's seven segments from records: pose
 * `pose` of each list a straight offset of the segment's length turned by
 * the record's rotation, the rest pose and the length, then the stretches;
 * called by 0x111ce41, 0x11308f5 and 0x1132d09 */
// NONMATCHING: 375 bytes against 369 (round 1198S, three compiles): only the position's constant lanes differ; the
// base stores y alone and merges z and w into one 8-byte store (movabs of 0x3f80000000000000 kept in r8, which costs
// it the rbx push), here y and z merge and w is stored alone. MergeConsecutiveStores (DAGCombiner.cpp:10835) takes
// candidates of one memory type sorted by offset: the base's y is not of z and w's type (stored as an i32 with x?).
void Chain010efa90::FUN_01431450(int pose, const Segments01431450 &segments)
{
    for (int i = 0; i < 7; ++i) {
        sets28.at(i).frames.at(pose).unknown0.set(segments.first[i].length, 0.0f, 0.0f, 1.0f);
        sets28.at(i).frames.at(pose).unknown10.xyzw = segments.first[i].rotation;
        const Frame016c1128 &rest = segments.first[i].rest;
        Frame016c1128 &restFrame = frames40.at(i); /* derived name */
        restFrame = rest;
        values80.at(i) = segments.first[i].length;
    }
    updateStretches();
}

/* derived names: the same from the chain's own records at +0x1a8; called by
 * 0x1122d38 and 0x142c364, and the tail jump at 0x142c59a */
void Chain010efa90::FUN_014362f0(int pose)
{
    for (int i = 0; i < 7; ++i) {
        sets28.at(i).frames.at(pose).unknown0.set(segments.first[i].length, 0.0f, 0.0f, 1.0f);
        sets28.at(i).frames.at(pose).unknown10.xyzw = segments.first[i].rotation;
        const Frame016c1128 &rest = segments.first[i].rest;
        Frame016c1128 &restFrame = frames40.at(i); /* derived name */
        restFrame = rest;
        values80.at(i) = segments.first[i].length;
    }
    updateStretches();
}
