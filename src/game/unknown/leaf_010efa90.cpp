/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_game_rotation.h"
#include "tlg_game_quaternion.h"
#include "tlg_game_chain010efa90.h"

/* derived names: a point turned in place by a rotation (leaf_0134b990.cpp)
 * and a rotation multiplied on the right by another in place
 * (leaf_00616e70.cpp) */
void FUN_00616e70(Float4A *q, const Float4A *r); /* derived name */

/* derived name: a local frame placed under its parent into frame: the local
 * position turned by the parent's rotation and added to the parent's
 * position, the rotations multiplied. The parent is taken by value and the
 * placed frame built from it lane by lane (the two copies one 32-byte move
 * each, 0x13e7ab5..0x13e7acb), the offset's lanes copied as integers
 * (0x13e7ad1), the frame written back through the Float4Data constructor
 * (four quadwords read, eight dwords stored, 0x13e7b50) */
static inline void place(Frame016c1128 &frame, Frame016c1128 parent,
                         const Frame016c1128 &local) /* derived name */
{
    Float4A offset;
    Frame016c1128 placed(static_cast<const Float4Data &>(parent.unknown0),
                         static_cast<const Float4Data &>(parent.unknown10.xyzw));
    offset = static_cast<const Float4Data &>(local.unknown0);
    FUN_0134b990(&placed.unknown10.xyzw, &offset);
    const float px = parent.unknown0.x;
    const float py = parent.unknown0.y;
    const float pz = parent.unknown0.z;
    const float x = px + offset.x;
    const float y = py + offset.y;
    const float z = pz + offset.z;
    placed.unknown0.x = x;
    placed.unknown0.y = y;
    placed.unknown0.z = z;
    FUN_00616e70(&placed.unknown10.xyzw, &local.unknown10.xyzw);
    frame = Frame016c1128(static_cast<const Float4Data &>(placed.unknown0),
                          static_cast<const Float4Data &>(placed.unknown10.xyzw));
}

/* derived names: poses the chain from a root: each segment's pose (the
 * given frame of its set) placed under the one before it, the first under
 * the root, into the frames at +0x40 */
// NONMATCHING: 768 bytes for 638, 9/165 single-unit (round 2112C): the loop's body is the base's (0x13e7ba0..:
// the parent copied as one 32-byte move to the placed frame and a spill, its lanes extracted after FUN_0134b990,
// the frame written back as four quadwords and eight dwords). Left: the first placement, under the root: GVN
// widens the copy's lanes into four quadword loads (MemoryDependenceAnalysis.cpp:282: integer loads aligned 16
// and 8 off one base, the root an argument, which never aliases the placed frame, BasicAliasAnalysis.cpp:1343),
// so nothing is left for SLP to bundle and the halves are spilled (frame 0xc0 for 0xa0). In the loop each lane's
// address carries the variable index, so no two share a base and the lanes stay. FUN_013e6620 copies its first
// parent from this+0x60 (0x13e68c8) as one move too: the base's copy is never widened. The parent taken by
// reference (lanes read before the call) keeps the root's move but loses the loop's bundle and puts the
// extracts before the call (compile 2). Lead: the form whose copy reaches GVN as lanes that are not 8-aligned
// integers off one base (the copy's alignment or type), with the lanes kept across the call as values.
void Chain010efa90::FUN_013e7a70(const Frame016c1128 *root, int pose)
{
    place(frames40.at(0), *root, sets28.at(0).frames.at(pose));
    for (int i = 1; i < count; ++i)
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
