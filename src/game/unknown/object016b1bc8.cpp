/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b1bc8.h"

/* derived name: the constructor, out of line in the class's unit as
 * Object016d1f68's is (object016d1f68.cpp; no copy of it is left in the
 * executable): FUN_001bd010 holds it in line at 0x1d88d4, after `operator
 * new(0x58)`: the count, the vptr, the mutex not made, the record and the
 * array empty (two 32-byte clears from +0x1c and +0x28), the array's owner
 * the calling thread's heap, three ints cleared (the one at +0x4c is
 * not modelled: the header). With it the class's
 * vtable and its inline destructors are emitted here. */
Object016b1bc8::Object016b1bc8() : record20(), unknown50(0), unknown54(0) {}
