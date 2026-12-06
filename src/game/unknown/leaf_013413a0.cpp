/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

/* derived names: passes the pointer at +0xa8 of the object the pointer at
 * 0x57c9390 holds to FUN_0094d230, a tail call; slot 6 of the vtable at
 * 0x16c6cd0 (its pointer at 0x16c6d10) (slot 5 of the same vtable is
 * FUN_01341380), one of the 109 vtables whose slot 0 is the destructor of
 * Object013a6a50 (FUN_013a6a50). The object itself is not read; the slot's
 * two ints go through untouched as FUN_0094d230's mode and phase
 * (leaf_0094d230.cpp). The callee's answer is not returned: with it
 * returned the link folds the callee's constant 1 into a call and `mov
 * eax, 1` (measured in a mini of the two units). */
class Object013a6a50;     /* derived name */
struct Member057c9390_a8; /* derived name */

struct Object057c9390 { /* derived name */
    u8 unknown0[0xa8];
    Member057c9390_a8 *unknowna8;
};

extern Object057c9390 *D_57c9390;

int FUN_0094d230(Member057c9390_a8 *member, int mode, int phase); /* derived name */

void FUN_013413a0(Object013a6a50 *, int mode, int phase) /* derived name */
{
    FUN_0094d230(D_57c9390->unknowna8, mode, phase);
}
