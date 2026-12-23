/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00bedb00.h"

/* derived names: the list at +0xb8 of the object at 0x5938c40: its objects
 * at +0xb8, their count at +0xc0 */
struct List013a4b10 { /* derived name */
    u8 unknown0[0xb8];
    Target00bedad0 **items; /* +0xb8 */
    u32 count;              /* +0xc0 */

    Target00bedad0 *at(int index) const /* derived name */
    {
        return items[index];
    }
};

struct Object05938c40 { /* derived name: the object, seen from here */
    u8 unknown0[0xb8];
    List013a4b10 *unknownb8; /* +0xb8 */
    u8 unknownc0[0xdc];
    float unknown19c; /* +0x19c: the value each task carries */
};

extern Object05938c40 *D_5938c40;

/* derived name: for each object of the list whose +0x30 is set, a job
 * (flags 0) that runs FUN_00bedad0 on it with the value at +0x19c (the count
 * and the value read once, the list's block at each object) */
// NONMATCHING: 305 bytes for 321, 74 of 75 aligned, in a mini with leaf_00bedad0.cpp and leaf_00d6b750.cpp, where the
// link drops the unread -1 for FUN_00d6b750. Left beside it: the release's -1 in edx, the base's ecx
// (leaf_00ce5af0.cpp's residual)
void FUN_013a4b10() /* derived name */
{
    List013a4b10 *list = D_5938c40->unknownb8;
    const u32 count = list->count;
    const float value = D_5938c40->unknown19c;
    for (u32 i = 0; i < count; ++i) {
        Target00bedad0 *target = list->at(i);
        if (!target->unknown30)
            continue;
        Job00d680b0 *job = FUN_00d680b0(JobDescriptor00d680b0(FUN_00bedad0));
        Object00bedb00 *task = new (job->space()) Object00bedb00(target, value);
        job->attach(task);
        job->release();
    }
}
