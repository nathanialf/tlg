/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: the record at +0x430 (leaf_00acdb40.cpp's Source00acdb40
 * read from its start): a kind first, a reach at +0x10, a value at +0x24
 * the target's +0x8c takes */
struct Source00459a00 { /* derived name */
    int kind;           /* +0x0 */
    u8 unknown4[0xc];
    float reach; /* +0x10 */
    u8 unknown14[0x10];
    int unknown24; /* +0x24 */
};

/* derived names: the record at +0x438 (leaf_00acdb40.cpp's Target00acdb40) */
struct Target00459a00 { /* derived name */
    u8 unknown0[0x8c];
    int unknown8c; /* +0x8c */
};

/* derived names: the object FUN_0044f9e0 works on, as FUN_00459a00 sees it */
struct Object00459a00 { /* derived name */
    u8 unknown0[0x260];
    Float4 position;        /* +0x260 */
    u8 unknown270[0x1c0];   /* +0x270: handed to FUN_0044e770 */
    Source00459a00 *source; /* +0x430 */
    Target00459a00 *target; /* +0x438 */
};

/* derived names: FUN_0044e520 (584 bytes) sets the target from the object;
 * FUN_0044e770 (4714 bytes) works out the point the object goes to from
 * its position; neither written */
void FUN_0044e520(Object00459a00 *self);
Float4 FUN_0044e770(Object00459a00 *self, const Float4 &position, u8 *unknown270,
                    Source00459a00 *source);

/* derived names: whether the object has arrived (called twice by
 * FUN_0044f9e0): a source of kind 0x14 sets the target at once; otherwise
 * the point to go to is within 2 of the position in height and within the
 * source's reach (1 with none) across. */
bool FUN_00459a00(Object00459a00 *self) /* derived name */
{
    Source00459a00 *source = self->source;
    if (source && source->kind == 0x14) {
        FUN_0044e520(self);
        self->target->unknown8c = self->source->unknown24;
        return true;
    }
    const Float4 position = self->position;
    const Float4 goal = FUN_0044e770(self, position, self->unknown270, source);
    const float reach = self->source ? self->source->reach : 1.0f;
    const float dy = position.y - goal.y;
    if (dy > 2.0f || dy < -2.0f)
        return false;
    const float dx = goal.x - position.x;
    const float dz = goal.z - position.z;
    return sqrtf(dx * dx + dz * dz) <= reach;
}
