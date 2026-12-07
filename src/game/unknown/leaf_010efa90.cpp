/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_game_quaternion.h"

/* derived names: a 32-byte pose, a position then a rotation (FUN_013e7a70
 * copies one whole and rotates by its second half) */
struct Pose010efa90 { /* derived name */
    Float4A position; /* +0x0 */
    Float4A rotation; /* +0x10 */
};

/* derived name: a list of poses, its first pose first (24 bytes) */
struct PoseList010efa90 { /* derived name */
    Pose010efa90 *first;  /* +0x0 */
    u8 unknown8[0x10];
};

/* derived names: a 384-byte segment record: its rest pose at +0x50, a
 * rotation at +0x70 and its length at +0x94 */
struct Segment01431450 { /* derived name */
    u8 unknown0[0x50];
    Pose010efa90 rest; /* +0x50 */
    Float4A rotation;  /* +0x70 */
    u8 unknown80[0x14];
    float length; /* +0x94 */
    u8 unknown98[0xe8];
};

struct Segments01431450 {   /* derived name */
    Segment01431450 *first; /* +0x0 */
};

/* derived names: a chain of segments: each list's first position is a
 * segment's offset, measured into +0x80; FUN_013e7a70 poses the chain from the
 * root at +0x60; then the first seven lengths against their rest lengths */
struct Chain010efa90 { /* derived name */

    void measure(int segment) /* derived name */
    {
        const Float4A &offset = lists[segment].first->position;
        lengths[segment] = sqrtf(offset.x * offset.x + offset.y * offset.y + offset.z * offset.z);
    }

    /* derived name: each of the first seven lengths over its rest length,
     * and the whole after the first over its rest (1 where a rest is zero) */
    void updateStretches() /* derived name */
    {
        total = 0.0f;
        for (int i = 0; i < 7; ++i) {
            total += lengths[i];
            stretches[i] = restLengths[i] < 1e-10f ? 1.0f : lengths[i] / restLengths[i];
        }
        total -= lengths[0];
        stretch = restTotal < 1e-10f ? 1.0f : total / restTotal;
    }

    u8 unknown0[0x28];
    PoseList010efa90 *lists; /* +0x28 */
    u8 unknown30[0x10];
    Pose010efa90 *restPoses; /* +0x40 */
    u8 unknown48[0x18];
    Pose010efa90 root; /* +0x60 */
    float *lengths;    /* +0x80 */
    u8 unknown88[0x10];
    u32 count;     /* +0x98 */
    float total;   /* +0x9c: the lengths after the first */
    float stretch; /* +0xa0: total over restTotal */
    u8 unknowna4[0x24];
    float *restLengths; /* +0xc8 */
    u8 unknownd0[0x10];
    float restTotal; /* +0xe0 */
    u8 unknowne4[0x1c];
    float *stretches; /* +0x100 */
    u8 unknown108[0xa0];
    Segments01431450 segments; /* +0x1a8 */
};

/* derived names: a point turned in place by a rotation (leaf_0134b990.cpp)
 * and a rotation multiplied on the right by another in place
 * (leaf_00616e70.cpp) */
Float4A *FUN_0134b990(const Float4 *rotation, Float4A *point); /* derived name */
void FUN_00616e70(Quaternion *q, const Quaternion *r);         /* derived name */

/* derived name: a local pose placed under its parent: the local position
 * turned by the parent's rotation and added to the parent's position, the
 * rotations multiplied */
static inline Pose010efa90 place(Pose010efa90 parent, const Pose010efa90 &local) /* derived name */
{
    Pose010efa90 placed = parent;
    Float4A offset = local.position;
    FUN_0134b990(reinterpret_cast<const Float4 *>(&placed.rotation), &offset);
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
