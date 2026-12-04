/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_links00c63970.h"

/* derived name: the object FUN_00b5d6e0 posts about, as far as it reads it:
 * an object at +0x28 whose name is posted, a name at +0x70 and a flag at
 * +0x8c (FUN_00b5cf90's layout) */
struct Object00b5d6e0 { /* derived name */
    u8 unknown0[0x28];
    const Object016b9108 *object; /* +0x28 */
    u8 unknown30[0x40];
    Name name70; /* +0x70 */
    u8 unknown74[0x18];
    int unknown8c; /* +0x8c: set once posted */
};

/* the name the guarded static is made from (18 characters, copied into the
 * table: `mov edx, 0x12; xor ecx, ecx` at 0xb5d71d) */
extern const char D_15adff3[19];

/* FUN_00b5d6e0: the function's static name, the object's object's name and
 * its own second name posted, then the flag set (derived name)
 * NONMATCHING (round 609C): the string D_15adff3 is loaded from the GOT
 * where the base forms its address (`lea rdx`), and stock 3.7.1 takes `lea
 * r15` before the load of +0x28 at the first lock (0xb5d774); under
 * lockinc-01 (round 602C) that order is the base's. */
void FUN_00b5d6e0(Object00b5d6e0 *self) /* derived name */
{
    static Name D_5834438(D_15adff3, false);
    const Object016b9108 *object = self->object; /* read before the copies (0xb5d760) */
    Name a(D_5834438);
    Name b(object->name);
    Name c(self->name70);
    D_5938c40->links->send(a, b, c);
    self->unknown8c = 1;
}
