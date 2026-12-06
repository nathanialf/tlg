/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016aad50.h"

/* derived names: the complete destructor of Object016aad50
 * (tlg_game_object016aad50.h): the members released, last first, then the
 * base's destructor. FUN_00507df0, slot 1, is the deleting one (it calls
 * this one). The destructor is the class's key function, so this file emits
 * the vtable. */
// NONMATCHING: the body before the members is not written: the base first
// walks the 128 lists of the object the reference at +0x188 holds (its +0x110,
// each entry passed to FUN_002049f0 with 2 and 0), closes its +0x108 and
// calls FUN_00c5a160 on it (0x5077fc to 0x50786a), under a stack guard.
Object016aad50::~Object016aad50() {}
