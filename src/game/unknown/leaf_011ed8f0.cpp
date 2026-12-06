/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_simd.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"

/* derived names: an entry of the target's first array, 0x60 bytes: a counted
 * reference at +0x58 is all its destructor lets go; the rest is not traced */
struct Entry011ed8f0 { /* derived name */
    u8 unknown0[0x58];
    Ref00503fb0<Object016b9108> held58; /* +0x58 */
};

/* derived names: the object FUN_011ed8f0 resets: an array of entries at
 * +0x8 and one of counted references at +0x20, an int at +0x38 and two
 * vectors at +0x40 and +0x50, the second four equal ints. Its class is not
 * traced. */
struct Target011ed8f0 { /* derived name */

    /* the four ints are made by the caller before the vector is read, and
     * both before either store (0x11ed9c8: `vmovd xmm0`, then the vector in
     * xmm1) */
    void set(const Vec4 &value, __m128i numbers) /* derived name */
    {
        unknown40 = value;
        unknown50 = numbers;
        unknown38 = 1;
    }

    u8 unknown0[0x8];
    Array01343a80<Entry011ed8f0> entries8;                /* +0x8 */
    Array01343a80<Ref00503fb0<Object016b9108>> unknown20; /* +0x20 */
    int unknown38;                                        /* +0x38 */
    u8 unknown3c[0x4];
    Vec4 unknown40;    /* +0x40 */
    __m128i unknown50; /* +0x50 */
};

struct Object011ed8f0 { /* derived name */
    u8 unknown0[0x10];
    Vec4 unknown10; /* +0x10 */
    int unknown20;  /* +0x20 */
    u8 unknown24[0x4];
    Target011ed8f0 *target; /* +0x28 */
};

void FUN_0098de00(Target011ed8f0 *target, int unknown); /* derived name */
void FUN_0098e470(Target011ed8f0 *target, int unknown); /* derived name */
void FUN_01382430(Target011ed8f0 *target);              /* derived name */

/* derived name: the target's entries emptied (the block kept), its vectors
 * set from the object's vector at +0x10 and int at +0x20, its references
 * emptied, then the target handed to FUN_0098de00 and FUN_0098e470, each
 * with 0, and to FUN_01382430 (a tail call). FUN_00d68e90 is the same
 * emptying over one object. No caller is traced. */
void FUN_011ed8f0(Object011ed8f0 *self) /* derived name */
{
    Target011ed8f0 *target = self->target;
    target->entries8.removeAll();
    target->set(self->unknown10, _mm_set1_epi32(self->unknown20));
    target->unknown20.removeAll();
    FUN_0098de00(target, 0);
    FUN_0098e470(target, 0);
    FUN_01382430(target);
}
