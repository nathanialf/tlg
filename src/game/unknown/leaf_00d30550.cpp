/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00d30550.h"

struct Holder0139d9f0;                                   /* derived name; not traced */
void FUN_0139d9f0(Holder0139d9f0 *holder, void *object); /* derived name; not traced */

struct Object05938c40 { /* derived name */
    u8 unknown0[0x48];
    Holder0139d9f0 *unknown48; /* +0x48 */
};

extern Object05938c40 *D_5938c40;

/* derived names: Object016ba268's destructor (0xd30550, the deleting one
 * 0xd30630): the object at +0x38 handed back and forgotten (FUN_00d66530's
 * form), the object taken out of its list, then Object016b9108's destructor
 * (leaf_00cb65f0.cpp; the link inlines it: the names at +0x10 and +0xc
 * released). */
Object016ba268::~Object016ba268()
{
    if (unknown38 && D_5938c40->unknown48)
        FUN_0139d9f0(D_5938c40->unknown48, unknown38);
    unknown38 = 0;
    unlink();
}
