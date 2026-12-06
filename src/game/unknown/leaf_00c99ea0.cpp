/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived names: an object handed to FUN_00c99f90 (which enters it in the
 * table at 0x593b140, leaf_00c9aac0.cpp) whose two rectangles at +0xf0 and
 * +0x100 are copied to +0x110 and +0x120, each copy's size (its third and
 * fourth floats) then snapped down to the steps at +0x140 and +0x148 (a step
 * of 1 or less leaves it as copied). FUN_00c99ea0 takes the object as its
 * second argument, FUN_00c9a9d0 as its third; no caller is traced (their
 * addresses are taken), the other arguments are not read. */
struct Object00c99ea0 { /* derived name */
    u8 unknown0[0xf0];
    Float4A rectf0;     /* +0xf0 */
    Float4A rect100;    /* +0x100 */
    Float4A snappedf0;  /* +0x110 */
    Float4A snapped100; /* +0x120 */
    u8 unknown130[0x10];
    float stepf0[2];  /* +0x140 */
    float step100[2]; /* +0x148 */
};

void FUN_00c99f90(Object00c99ea0 *object); /* derived name */

/* the size of a rectangle snapped down to a step in each axis */
static inline void snap(Float4A &snapped, const Float4A &rect,
                        const float step[2]) /* derived name */
{
    snapped = rect;
    const float width = step[0];
    const float height = step[1];
    if (width > 1.0f)
        snapped.z = floorf(width * rect.z) / width;
    if (height > 1.0f)
        snapped.w = floorf(height * rect.w) / height;
}

static inline void update(Object00c99ea0 *object) /* derived name */
{
    FUN_00c99f90(object);
    snap(object->snappedf0, object->rectf0, object->stepf0);
    snap(object->snapped100, object->rect100, object->step100);
}

void FUN_00c99ea0(void *, Object00c99ea0 *object) /* derived name */
{
    update(object);
}

void FUN_00c9a9d0(void *, void *, Object00c99ea0 *object) /* derived name */
{
    update(object);
}
