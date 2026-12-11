/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_types.h"

/* derived names: a slot of the vtable group 0x16b0808 (its pointer at
 * 0x16b0a90): scrolls a target's texture offset by the time step, the offset
 * kept in [0, 1) (each lane less its floor), when the target is set and the
 * scroll enabled. The target's four floats at +0xf0 are copied and written
 * back lane by lane with the last two changed (the first two travel as
 * dwords: the type's own assignment). */
struct Rect00900d50 { /* derived name */

    Rect00900d50 &operator=(const Rect00900d50 &other)
    {
        x = other.x;
        y = other.y;
        u = other.u;
        v = other.v;
        return *this;
    }

    float x, y; /* +0x0, +0x4: copied unchanged */
    float u, v; /* +0x8, +0xc: the offset */
};

struct Target00900d50 { /* derived name */
    u8 unknown0[0xf0];
    Rect00900d50 rect; /* +0xf0 */
};

struct Object00900d50 { /* derived name */
    u8 unknown0[0x50];
    int enabled; /* +0x50 */
    u8 unknown54[4];
    Target00900d50 *target; /* +0x58 */
    float speedU;           /* +0x60 */
    float speedV;           /* +0x64 */
};

void FUN_00900d50(Object00900d50 *self, float step) /* derived name */
{
    Target00900d50 *target = self->target;
    if (!target || !self->enabled)
        return;
    Rect00900d50 rect = target->rect;
    float u = rect.u + step * self->speedU;
    float v = rect.v + step * self->speedV;
    rect.u = u - floorf(u);
    rect.v = v - floorf(v);
    target->rect = rect;
}
