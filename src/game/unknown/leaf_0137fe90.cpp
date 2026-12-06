/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object0096a0a0.h"

/* derived name: the class's destructor, its key function (so this file emits
 * the vtable): the body is empty and the class has no field; the base at
 * +0x10's destructor is inlined (tlg_game_multibase.h). FUN_0137fe90 is the
 * complete destructor, FUN_0137ff30 the deleting one beside it in slot 1. */
Object016cd098::~Object016cd098() {}

/* derived name: FUN_0137fd40, the base-object destructor (D2) of the class
 * over it whose vtable is at 0x16b1508 (tlg_game_object0096a0a0.h): the
 * body is empty; the array at +0x30 and the reference at +0x28 go, then the
 * base's destructor above in line, which is why the two are one unit's: the
 * deleting one (FUN_0137fd20, slot 1) calls this one, too large to inline
 * with the base's in it. The destructor is the class's key function, so
 * this file emits its vtable too. */
Object0096a0a0::~Object0096a0a0() {}
