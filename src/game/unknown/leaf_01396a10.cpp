/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cf260.h"

/* FUN_01396a10 (slot 0): the seven vptrs stored (the four at +0x38 to
 * +0x50 in one 32-byte store), the array at +0xd0 released, then
 * Object016c7ae8's destructor in line (RefHolder013974c0's part) and
 * Object016cc6c0's 0x137be20 as a tail call; FUN_01396b60, slot 1, the
 * deleting one. The destructor is the class's key function, so this file
 * emits the vtable and, with it, slot 11 and its thunk (FUN_01396630,
 * FUN_01395c90: tlg_game_object016cf260.h). */
Object016cf260::~Object016cf260() {}
