/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_vector.h"
#include "tlg_math.h"

/* derived names: a position and a rotation, 32 bytes (the record at +0x200
 * of the object at +0x18, each entry of the table at +0x8), copied as two
 * 16-byte vectors (`vmovaps`), as leaf_01045f00.cpp's transform */
struct Frame00ff5b20 /* derived name */
{
    Vector4 position; /* +0x0 */
    Vector4 rotation; /* +0x10 */
};

struct Owner00ff5b20 /* derived name */
{
    u8 unknown0[0x200];
    Frame00ff5b20 frame; /* +0x200 */
};

struct Table00ff5b20 /* derived name */
{
    u8 unknown0[0x20];
    Frame00ff5b20 entries[1]; /* +0x20 */
};

struct Object00ff5b20 /* derived name */
{
    u8 unknown0[8];
    Table00ff5b20 *table; /* +0x8 */
    u8 unknown10[8];
    Owner00ff5b20 *owner; /* +0x18 */
};

Float4A *FUN_0134b990(const Float4 *rotation, Float4A *point);             /* derived name */
Frame00ff5b20 FUN_00ff49d0(Object00ff5b20 *self, void *source, int index); /* derived name */

/* derived name: a point turned by a frame's rotation, from an aligned copy */
static inline Float4A rotated(const Frame00ff5b20 &frame, const Vector4 &vector)
{
    const Float4A &point = reinterpret_cast<const Float4A &>(vector);
    Float4A turned(point.x, point.y, point.z, point.w);
    return *FUN_0134b990(reinterpret_cast<const Float4 *>(&frame.rotation), &turned);
}

/* derived names: a slot of Object00ff18f0 (vtable 0x16c05d8): the entry of
 * an index made again by FUN_00ff49d0 from the second argument, the entry's
 * position turned by the owner's frame before and after (the results are
 * the debug build's to read; the release build keeps the calls). The third
 * argument is not read. */
// NONMATCHING: 29/69, 251 bytes against 252: the frame's copies and the
// entry's two stores are the base's; left: the stack guard's address kept in
// r14 to the end (the base loads it again there), so the second argument is
// spilled (frame 0x68, the base's 0x58 with it in r15 and the frame's
// rotation address in r14), and the first point's lanes read from the entry
// as two 64-bit words here, four dwords in the base (the second, from the
// made frame, is two 64-bit words in both)
void FUN_00ff5b20(Object00ff5b20 *self, void *source, int, int index) /* derived name */
{
    const Frame00ff5b20 frame = {self->owner->frame.position, self->owner->frame.rotation};
    rotated(frame, self->table->entries[index].position);
    const Frame00ff5b20 made = FUN_00ff49d0(self, source, index);
    Frame00ff5b20 &entry = self->table->entries[index];
    entry.position = made.position;
    entry.rotation = made.rotation;
    rotated(frame, made.position);
}
