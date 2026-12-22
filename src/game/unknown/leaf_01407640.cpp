/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_simd.h"

/* derived names: clears the ints at +0x10 and +0x18, the 16-byte vectors at
 * +0x20 and +0x30 and the eight floats at +0x40, and sets the float at +0x60
 * to 2.1; slot 0 of the vtable at 0x16d5910 (its pointer at 0x16d5920), stored
 * by FUN_010b0530, slot 1 FUN_0140b610. The fields' meanings are not traced. */
struct Object01407640 { /* derived name */
    u8 unknown0[0x10];
    int unknown10;
    u8 unknown14[4];
    int unknown18;
    u8 unknown1c[4];
    Vec4 unknown20;
    Vec4 unknown30;
    float unknown40[8];
    float unknown60;
};

/* derived name: a vector of three lanes, the fourth not set. The base clears
 * +0x20 and +0x30 with a 16-byte store each (0x1407652, 0x1407657) where the
 * eight floats after them are one 32-byte store: zeros in all four lanes
 * would be cleared with them, as one block */
static inline Vec4 vector3(float x, float y, float z) /* derived name */
{
    Vec4 v;
    lane(v, 0) = x;
    lane(v, 1) = y;
    lane(v, 2) = z;
    return v;
}

void FUN_01407640(Object01407640 *self) /* derived name */
{
    self->unknown10 = 0;
    self->unknown18 = 0;
    self->unknown20 = vector3(0.0f, 0.0f, 0.0f);
    self->unknown30 = vector3(0.0f, 0.0f, 0.0f);
    for (int i = 0; i < 8; ++i)
        self->unknown40[i] = 0.0f;
    self->unknown60 = 2.1f;
}
