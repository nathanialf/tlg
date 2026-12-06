/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_types.h"

struct Owner0069af80 { /* derived name */
    u8 unknown0[0x1120];
    void *unknown1120; /* +0x1120 */
};

/* derived names: the object, as far as this function reads it: its owner at
 * +0x28, flags at +0x34, two angles in radians at +0x210 and +0x214 and a
 * mode at +0x304 */
struct Object0069af80 { /* derived name */
    u8 unknown0[0x28];
    Owner0069af80 *owner; /* +0x28, derived name */
    u8 unknown30[0x4];
    u8 flags; /* +0x34 */
    u8 unknown35[0x1db];
    float pitch; /* +0x210, derived name */
    float yaw;   /* +0x214, derived name */
    u8 unknown218[0xec];
    int mode; /* +0x304, derived name */
};

/* derived names: the game's object at 0x5938c40: a time at +0x18c
 * (tlg_game_object01388080.h's) */
struct Game0069af80 { /* derived name */
    u8 unknown0[0x18c];
    float time; /* +0x18c, derived name */
};

extern Game0069af80 *D_5938c40;

/* derived names: what is left of a drawing the retail build does not make:
 * for an object with bit 1 of its flags set and an owner whose pointer at
 * +0x1120 is set, the direction of its two angles is computed (as
 * leaf_0063eb70.cpp's) and, in mode 1, six sines spaced half a unit apart
 * on a wave of period 3 that moves with the game's time; every result is
 * dropped, only the library calls remain. */
// NONMATCHING: 435 bytes against 262: the six-step loop is unrolled here (LoopUnroll's full unroll,
// a constant trip count of 6 and a small body); the base keeps it (`inc ebx; cmp ebx, 6; jne`,
// the counter zeroed before the first call). The head and the four calls before the loop are in
// the base's order. Lead: the results were used by a callee the compile stage could not see into
// (a drawing call of another file, empty in the retail build and inlined away by the link), which
// makes the body too large to unroll and leaves the kernel calls with unused results.
void FUN_0069af80(Object0069af80 *self) /* derived name */
{
    if ((self->flags & 2) && self->owner && self->owner->unknown1120) {
        float pitch = self->pitch;
        float yaw = self->yaw;
        float c = cos(pitch);
        Float4A direction(sin(yaw) * c, sin(-pitch), cos(yaw) * c, 0.0f);
        if (self->mode == 1) {
            float time = D_5938c40->time;
            for (unsigned i = 0; i < 6; ++i)
                sin(fmodf(i * 0.5f + time, 3.0f) * 0.52359879f);
        }
    }
}
