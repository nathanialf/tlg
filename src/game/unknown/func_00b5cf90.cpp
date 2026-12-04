/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_links00c63970.h"

/* derived name: the object FUN_00b5cf90 posts about, as far as it reads it:
 * its name at +0xc, a second name at +0x70 and a flag at +0x8c */
struct Object00b5cf90 { /* derived name */
    u8 unknown0[0xc];
    Name name; /* +0xc */
    u8 unknown10[0x60];
    Name name70; /* +0x70 */
    u8 unknown74[0x18];
    int unknown8c; /* +0x8c: set once posted */
};

/* the name the guarded static is made from (21 characters, copied into the
 * table: `mov edx, 0x15; xor ecx, ecx` at 0xb5cfcd) */
extern const char D_15adfac[22];

/* FUN_00b5cf90: the function's static name, the object's two names posted,
 * then the flag set (derived name)
 * NONMATCHING (round 609C): one instruction: the string D_15adfac is
 * loaded from the GOT where the base forms its address (`lea rdx`). */
void FUN_00b5cf90(Object00b5cf90 *self) /* derived name */
{
    static Name D_5834408(D_15adfac, false);
    Name a(D_5834408);
    Name b(self->name);
    Name c(self->name70);
    D_5938c40->links->send(a, b, c);
    self->unknown8c = 1;
}
