/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b1208.h"

/* derived name: the complete destructor: destroys the entries in place where
 * the array is set and clears the pointer; then Object016ccdf0's destructor
 * is inlined. FUN_00967e80, slot 1, is the deleting one. This unit stores
 * Object016ccdf0's vtable, so it emits that class's vtable and its two
 * destructors (FUN_0137f420, FUN_0137f500). */
Object016b1208::~Object016b1208()
{
    if (entries50 != 0) {
        for (u32 i = 0; i < count58; ++i)
            entries50[i].~Entry016b1208();
        entries50 = 0;
    }
}

/* derived name: slot 23: whether the object at +0x40 of any entry answers
 * nonzero from its slot 13, the entries tested in order. */
int Object016b1208::FUN_00968870() /* derived name */
{
    for (u32 i = 0; i < count58; ++i) {
        Object009597e0 *target = entries50[i].unknown40;
        if (target != 0 && target->slot13() != 0)
            return 1;
    }
    return 0;
}
