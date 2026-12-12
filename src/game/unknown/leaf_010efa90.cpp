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
void FUN_00616e70(Quaternion *q, const Quaternion *r); /* derived name */

/* derived name: a local pose placed under its parent: the local position
 * turned by the parent's rotation and added to the parent's position, the
 * rotations multiplied */
static inline Pose010efa90 place(Pose010efa90 parent, const Pose010efa90 &local) /* derived name */
{
    Pose010efa90 placed = parent;
    Float4A offset = local.position;
    FUN_0134b990(&placed.rotation, &offset);
    placed.position.x = parent.position.x + offset.x;
    placed.position.y = parent.position.y + offset.y;
    placed.position.z = parent.position.z + offset.z;
    FUN_00616e70(reinterpret_cast<Quaternion *>(&placed.rotation),
                 reinterpret_cast<const Quaternion *>(&local.rotation));
    return placed;
}

/* derived names: poses the chain from a root: each segment's pose (the
 * given pose of its list) placed under the one before it, the first under
 * the root, into the poses at +0x40 */
// NONMATCHING: 686 bytes for 638, 11/147 single-unit (round 1521E, 2 compiles): the base copies the parent
// whole (one ymm load, stored to the placed pose and spilled; the position's lanes then extracted from it) and
// writes each pose out lane by lane (four qword loads, eight dword stores); here the parent is copied lane by
// lane and the pose written out whole. Both locals as trivially assigned copies made the parent scalar (8/147).
void FUN_013e7a70(Chain010efa90 *chain, const Pose010efa90 *root, int pose) /* derived name */
{
    chain->restPoses[0] = place(*root, chain->lists[0].first[pose]);
    for (int i = 1; i < chain->count; ++i)
        chain->restPoses[i] = place(chain->restPoses[i - 1], chain->lists[i].first[pose]);
}

/* derived names: measures the chain: every segment's length, the chain posed
 * from its root, then each of the first seven lengths over its rest length
 * and the whole after the first over its rest (1 where a rest is zero);
 * called twice by FUN_010ddf10 */
void FUN_010efa90(Chain010efa90 *chain) /* derived name */
{
    for (u32 i = 0; i < chain->count; ++i) {
        chain->measure(i);
    }
    FUN_013e7a70(chain, &chain->root, 0);
    chain->updateStretches();
}

/* derived names: sets the chain's seven segments from records: pose
 * `pose` of each list a straight offset of the segment's length turned by
 * the record's rotation, the rest pose and the length, then the stretches;
 * called by 0x111ce41, 0x11308f5 and 0x1132d09 */
// NONMATCHING: 375 bytes against 369 (round 1198S, three compiles): only the position's constant lanes differ; the
// base stores y alone and merges z and w into one 8-byte store (movabs of 0x3f80000000000000 kept in r8, which costs
// it the rbx push), here y and z merge and w is stored alone. MergeConsecutiveStores (DAGCombiner.cpp:10835) takes
// candidates of one memory type sorted by offset: the base's y is not of z and w's type (stored as an i32 with x?).
void FUN_01431450(Chain010efa90 *chain, int pose,
                  const Segments01431450 &segments) /* derived name */
{
    for (int i = 0; i < 7; ++i) {
        chain->lists[i].first[pose].position.set(segments.first[i].length, 0.0f, 0.0f, 1.0f);
        chain->lists[i].first[pose].rotation = segments.first[i].rotation;
        const Pose010efa90 &rest = segments.first[i].rest;
        Pose010efa90 &restPose = chain->restPoses[i];
        restPose.position = rest.position;
        restPose.rotation = rest.rotation;
        chain->lengths[i] = segments.first[i].length;
    }
    chain->updateStretches();
}

/* derived names: the same from the chain's own records at +0x1a8; called by
 * 0x1122d38 and 0x142c364, and the tail jump at 0x142c59a */
// NONMATCHING: 385 bytes against 371 (round 1198S, two compiles): only the position's constant lanes, as
// FUN_01431450's. A shared inline member for the two bodies is not inlined here (5 and 12 bytes, a call).
void FUN_014362f0(Chain010efa90 *chain, int pose) /* derived name */
{
    for (int i = 0; i < 7; ++i) {
        chain->lists[i].first[pose].position.set(chain->segments.first[i].length, 0.0f, 0.0f, 1.0f);
        chain->lists[i].first[pose].rotation = chain->segments.first[i].rotation;
        const Pose010efa90 &rest = chain->segments.first[i].rest;
        Pose010efa90 &restPose = chain->restPoses[i];
        restPose.position = rest.position;
        restPose.rotation = rest.rotation;
        chain->lengths[i] = chain->segments.first[i].length;
    }
    chain->updateStretches();
}
