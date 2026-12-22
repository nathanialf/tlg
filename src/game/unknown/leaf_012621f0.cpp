/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_frame.h"
#include "tlg_game_vector.h"
#include "tlg_math.h"
#include "tlg_game_rotation.h"

struct Owner012621f0 /* derived name */
{
    u8 unknown0[0x200];
    Frame016c1128 frame; /* +0x200 */
};

struct Table012621f0 /* derived name */
{
    u8 unknown0[0x20];
    Frame016c1128 entries[1]; /* +0x20 */
};

struct Object012621f0 /* derived name */
{
    u8 unknown0[8];
    Table012621f0 *table; /* +0x8 */
    u8 unknown10[8];
    Owner012621f0 *owner; /* +0x18 */
};

Frame016c1128 FUN_012610a0(Object012621f0 *self, void *source, int index); /* derived name */

/* derived name: a point turned by a frame's rotation, from an aligned copy
 * of its four floats (the entry's read one by one, its alignment not used:
 * 0x126224c) */
static inline Float4A rotated(const Frame016c1128 &frame, const Float4Data &point)
{
    Float4A turned(point);
    return *FUN_0134b990(&frame.unknown10.xyzw, &turned);
}

/* derived names: the twin of leaf_00ff5b20.cpp's FUN_00ff5b20 (the same body, FUN_012610a0 for FUN_00ff49d0): the entry of
 * an index made again by FUN_012610a0 from the second argument, the entry's
 * position turned by the owner's frame before and after (the results are
 * the debug build's to read; the release build keeps the calls). The third
 * argument is not read. */
void FUN_012621f0(Object012621f0 *self, void *source, int, int index) /* derived name */
{
    const Frame016c1128 frame = self->owner->frame;
    rotated(frame, self->table->entries[index].unknown0);
    const Frame016c1128 made = FUN_012610a0(self, source, index);
    self->table->entries[index] = made;
    rotated(frame, made.unknown0);
}
