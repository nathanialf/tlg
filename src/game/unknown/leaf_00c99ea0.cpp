/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_string01331840.h"

/* derived names: an object handed to FUN_00c99f90 (which enters it in the
 * table at 0x593b140, leaf_00c9aac0.cpp) whose two rectangles at +0xf0 and
 * +0x100 are copied to +0x110 and +0x120, each copy's size (its third and
 * fourth floats) then snapped down to the steps at +0x140 and +0x148 (a step
 * of 1 or less leaves it as copied). FUN_00c99ea0 takes the object as its
 * second argument, FUN_00c9a9d0 as its third; no caller is traced (their
 * addresses are taken), the other arguments are not read. Its layer at
 * +0x40 and the flags at +0x130 (one for each size of the two rectangles)
 * are FUN_00c9a770's. */
struct Layer00c9a770; /* derived name */

struct Object00c99ea0 : Object016b9108 { /* derived name */
    u8 unknown28[0x18];
    Layer00c9a770 *layer; /* +0x40 */
    u8 unknown48[0xa8];
    Float4A rectf0;     /* +0xf0 */
    Float4A rect100;    /* +0x100 */
    Float4A snappedf0;  /* +0x110 */
    Float4A snapped100; /* +0x120 */
    Float4A clears130;  /* +0x130 */
    float stepf0[2];    /* +0x140 */
    float step100[2];   /* +0x148 */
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

/* derived names: the object's layer, renamed after it: a rectangle at +0x30
 * and the flags of its two sizes at +0x40 */
struct Layer00c9a770 : Object016b9108 { /* derived name */
    u8 unknown28[8];
    Float4A rect30;    /* +0x30 */
    float clears40[2]; /* +0x40 */
};

/* derived name: slot 9: the rectangles' sizes cleared where the flags at
 * +0x130 are set (nothing when none is), each lane from a zero rectangle or
 * its own, both worked out before either is stored; the layer's by its own
 * flags, and the layer renamed "<the object's name>_layer" */
// NONMATCHING: 139 instructions as the base's, not yet equal (3 compiles, round 1443D, single unit): the
// lanes' selects (`cmovne` of the zero rectangle's address or the rectangle's, then the load), the
// stores and the rename are the base's; left: (1) each rectangle's x and y read as one quadword here
// (`mov rcx, [rsi+0xf0]; shr rcx, 32`; the assignment's 16-byte copy split by SROA), two dwords in the
// base; (2) the guard: the base reads +0x130 alone, branches, and reads +0x134 again on its work path
// (0xc9a7d0), this build reads three flags first; (3) the frame: the zero rectangle at -0x1050 and the
// text at -0x1038 in the base (0x1038 bytes), the text 8 bytes lower here
void FUN_00c9a770(void *, Object00c99ea0 *object) /* derived name */
{
    const Float4A &clears = object->clears130;
    if (clears.x != 0.0f || clears.y != 0.0f || clears.z != 0.0f || clears.w != 0.0f) {
        const Float4A zero(0.0f, 0.0f, 0.0f, 0.0f);
        const Float4A &a = object->rectf0;
        const Float4A &b = object->rect100;
        const Float4A first(a.x, a.y, (clears.x != 0.0f ? zero : a).z,
                            (clears.y != 0.0f ? zero : a).w);
        const Float4A second(b.x, b.y, (clears.z != 0.0f ? zero : b).z,
                             (clears.w != 0.0f ? zero : b).w);
        object->rectf0 = first;
        object->rect100 = second;
    }
    if (Layer00c9a770 *layer = object->layer) {
        const Float4A zero(0.0f, 0.0f, 0.0f, 0.0f);
        const Float4A &rect = layer->rect30;
        layer->rect30 = Float4A(rect.x, rect.y, (layer->clears40[0] != 0.0f ? zero : rect).z,
                                (layer->clears40[1] != 0.0f ? zero : rect).w);
        String01331840 text;
        FUN_01331840(&text, "%s_layer", object->name.string());
        FUN_00cbc2d0(D_5945a38, layer, Name(text));
    }
}
