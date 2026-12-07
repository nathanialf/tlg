/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"

/* derived names: a callback whose address FUN_00858550 takes (lea at
 * 0x858583) and hands to FUN_00cb8790 with a Name: when the Name is in the
 * object's array of names (the data at +0x38, the count at +0x40), calls
 * FUN_002178a0 on the object and clears bit 2 of the flags byte at +0x34;
 * returns 1. The array's lookup gives the index or -1. */
struct Object00218650 /* derived name */
{
    u8 unknown0[0x34];
    u8 unknown34; /* +0x34: flags */
    u8 unknown35[3];
    Name *names38;    /* +0x38 */
    unsigned count40; /* +0x40 */

    int indexOf(const Name &name) const /* derived name */
    {
        for (int i = 0; i < count40; ++i) {
            if (names38[i] == name)
                return i;
        }
        return -1;
    }
};

void FUN_002178a0(Object00218650 *self); /* derived name */

/* the visitor's type is FUN_00cb8790's (leaf_00858550.cpp): one signature (round 1241E) */
int FUN_00218650(Object00218650 *self, const Name &name) /* derived name */
{
    if (self->indexOf(name) >= 0) {
        FUN_002178a0(self);
        self->unknown34 &= ~4;
    }
    return 1;
}
