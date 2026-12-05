/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a7a50.h"

/* derived name: the constructor (FUN_00297190): its base Object016aed28 is
 * built from the name passed on (FUN_0083dcb0), the arrays and the name
 * empty; then the name at +0x598 set to "Ai2.Utils.StaticVolume._EnterEntity",
 * interned as a reference (`mov ecx, 1`), and the two registered ints after
 * it cleared (one 8-byte store) */
Object016a7a50::Object016a7a50(const Name &name) : Object016aed28(name)
{
    name598 = Name("Ai2.Utils.StaticVolume._EnterEntity", true);
    charaType = 0;
    overlapSelectRule = 0;
}

/* derived names: the complete destructor FUN_00297320 of the class at
 * 0x16a7a50: the body is empty; the arrays of names at +0x5c0 and +0x5a8,
 * the name at +0x598 and the array at +0x580 are torn down, then the base's
 * destructor 0x83df00 runs as a tail call. FUN_00297570, slot 1, is the
 * deleting one. */
Object016a7a50::~Object016a7a50() {}
