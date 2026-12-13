/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_types.h"

/* derived names: resets the state at +0x18 to zero and the floats at +0x1c
 * and +0x20 to minus infinity (the two floats as one 64-bit store); slot 5 of
 * the vtable at 0x16b3910 (its pointer at 0x16b3948), the vtable stored by
 * FUN_00abf490. The state is an int: slot 2 (FUN_00acd550) compares it with 4
 * (0xacd562) and slot 6 (FUN_00acd5b0) switches on it (0xacd5df) and stores
 * 1 to 4 (0xacd61a, 0xacd6d0, 0xacd6f3, 0xacd724); the floats are times it
 * subtracts (`vsubss` at 0xacd657, 0xacd714). Class and method unknown. */
struct Object00acd590 { /* derived name */
    u8 unknown0[0x18];
    int unknown18;
    float unknown1c;
    float unknown20;
};

void FUN_00acd590(Object00acd590 *self) /* derived name */
{
    self->unknown18 = 0;
    self->unknown1c = -HUGE_VALF;
    self->unknown20 = -HUGE_VALF;
}
