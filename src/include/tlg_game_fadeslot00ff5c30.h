/* src/include/tlg_game_fadeslot00ff5c30.h: what the conditions over an
 * object's fade read (slots 64 and 69 of the classes whose vtables are at
 * 0x16c05d8 and 0x16c2738: leaf_00ff5c30.cpp, leaf_01262300.cpp), and the
 * fade's first target entry they take (game region; docs/TARGETS.md). Every
 * name here is derived. The helpers are static, one copy in each unit, as
 * the base holds them (each unit reads its own constants). */
#ifndef TLG_GAME_FADESLOT00FF5C30_H
#define TLG_GAME_FADESLOT00FF5C30_H

#include "tlg_math.h"
#include "tlg_types.h"
#include "tlg_game_object016d5140.h"

struct Source00ff5c30 { /* derived name */
    u8 unknown0[0x30];
    Float4 unknown30; /* +0x30 */
};

struct Target00ff5c30 { /* derived name */
    u8 unknown0[0x10];
    u8 unknown10; /* type not traced; its address is passed */
};

/* the object (Object00ff18f0) as these slots read it; its fade's class is
 * taken as this stretch's (0xff6950, beside these slots, is Object016d5140's
 * destructor), not proven */
struct Object00ff5c30 { /* derived name */
    u8 unknown0[0x10];
    Object016d5140 *fade; /* +0x10 */
};

const Float4 *FUN_0134b990(void *field, const Float4A *point);             /* derived name */
const Float4 *FUN_0135b050(const Float4A *rotation, const Float4A *point); /* derived name */
void FUN_01353470(Float4Data &axis,
                  const Float4A &rotation); /* derived name: the rotation's axis */

/* derived name: the fade's first target entry, its position and rotation
 * computed from the model's pose on first use. The skeleton is named before
 * the index is read, as joint() in func_00fba4b0.cpp and the model in the
 * other units' lazy poses: the index, defined later, is the heavier range and
 * keeps r13d across the pose calls, the skeleton's address spilled. */
static inline FadeTargetEntry013d2490 &rootEntry(Object016d5140 *fade)
{
    FadeTarget013d2490 *target = fade->owner->target;
    FadeTargetEntry013d2490 &entry = target->entries[0];
    if (!entry.unknown90) {
        FadeSkeleton013ce2d0 &skeleton = fade->model->skeleton;
        const int index = target->unknown28[0];
        FUN_013ce2d0(&skeleton, &entry.unknown50, index, skeleton.poses);
        FUN_013ce660(&skeleton, &entry.unknown60, index, skeleton.poses);
        entry.unknown90 = 1;
    }
    return entry;
}

/* derived name: the rotation of the fade's first target entry */
static inline const Float4A &rootRotation(Object016d5140 *fade)
{
    return reinterpret_cast<const Float4A &>(rootEntry(fade).unknown60);
}

/* derived name: the position and the rotation of the fade's first target
 * entry, the two vectors from +0x50 */
static inline const Float4A *rootPose(Object016d5140 *fade)
{
    return reinterpret_cast<const Float4A *>(&rootEntry(fade).unknown50);
}

/* derived name: the target's vector for a position, looked up through
 * FUN_0134b990 from an aligned copy of the position */
static inline const Float4 &lookup(Target00ff5c30 *target, const Float4 &position)
{
    Float4A point(position.x, position.y, position.z, position.w);
    return *FUN_0134b990(&target->unknown10, &point);
}

#endif
