/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"

/* derived names: what the object at 0x57c9390 holds at +0x40, seen from
 * here: a current record at +0x1a0 with its name at +0x68 */
struct Record005b0500 { /* derived name */
    u8 unknown0[0x68];
    Name name; /* +0x68 */
};

struct Holder005b0500 { /* derived name */
    u8 unknown0[0x1a0];
    Record005b0500 *current; /* +0x1a0 */
};

struct Object057c9390 { /* derived name: the object, seen from here */
    u8 unknown0[0x40];
    Holder005b0500 *unknown40; /* +0x40 */
};

extern Object057c9390 *D_57c9390;
extern const char D_1585aa2[17]; /* "GestureGazeTrico" */

/* derived names: slot 17 of the vtable at 0x16abb00 and slot 5 of the one
 * at 0x16cb1a0 (both stored by FUN_005b05b0 and FUN_005b14b0); the object
 * is not read. Whether the current record at 0x57c9390's +0x40 is named
 * "GestureGazeTrico" (a static of the function, looked up once, not
 * interned). */
/* the two pointers are locals of the function, so every exit is a return through their
 * lifetimes to one destination: the failures join one block of 0 (`xor eax, eax`), the
 * compare reaches the return with its 1 (`mov eax, 1` before it) */
int FUN_005b0500(void *) /* derived name */
{
    Holder005b0500 *holder = D_57c9390->unknown40;
    Record005b0500 *current = holder ? holder->current : 0;
    if (current) {
        static Name D_57fd4f8(D_1585aa2, false);
        if (current->name == D_57fd4f8)
            return 1;
    }
    return 0;
}
