/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_frame.h"
#include "tlg_game_vector.h"
#include "tlg_math.h"
#include "tlg_game_rotation.h"

struct Owner00ff5b20 /* derived name */
{
    u8 unknown0[0x200];
    Frame016c1128 frame; /* +0x200 */
};

struct Table00ff5b20 /* derived name */
{
    u8 unknown0[0x20];
    Frame016c1128 entries[1]; /* +0x20 */
};

struct Object00ff5b20 /* derived name */
{
    u8 unknown0[8];
    Table00ff5b20 *table; /* +0x8 */
    u8 unknown10[8];
    Owner00ff5b20 *owner; /* +0x18 */
};

Frame016c1128 FUN_00ff49d0(Object00ff5b20 *self, void *source, int index); /* derived name */

/* derived name: a point turned by a frame's rotation, from an aligned copy
 * of its four floats (the entry's read one by one, its alignment not used:
 * 0xff5b7c) */
static inline Float4A rotated(const Frame016c1128 &frame, const Float4Data &point)
{
    Float4A turned(point);
    return *FUN_0134b990(&frame.unknown10.xyzw, &turned);
}

/* derived names: a slot of Object00ff18f0 (vtable 0x16c05d8): the entry of
 * an index made again by FUN_00ff49d0 from the second argument, the entry's
 * position turned by the owner's frame before and after (the results are
 * the debug build's to read; the release build keeps the calls). The third
 * argument is not read. */
void FUN_00ff5b20(Object00ff5b20 *self, void *source, int, int index) /* derived name */
{
    const Frame016c1128 frame = self->owner->frame;
    rotated(frame, self->table->entries[index].unknown0);
    const Frame016c1128 made = FUN_00ff49d0(self, source, index);
    self->table->entries[index] = made;
    rotated(frame, made.unknown0);
}
