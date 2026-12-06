/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* NONMATCHING FUN_00b8e610: the 11,247-byte body is not written (a stack guard, a vcall on the object at 0x5938c40 that skips to +0x87a8, the members from +0x88c0 down, FUN_00bc15b0 at 0xb8ec08 and FUN_00bc1a50 at 0xb8eedb); only the members' destructors and Object016d01a8's are here. */
#include "tlg_game_object016b7148.h"

/* FUN_00b8e610, the complete destructor (tlg_game_object016b7148.h): the
 * members released, then Object016d01a8's destructor (`jmp 0x139dbd0`).
 * FUN_00b91200, slot 1, is the deleting one. */
Object016b7148::~Object016b7148() {}
