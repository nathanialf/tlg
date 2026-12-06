/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_multibase.h"

/* derived name: FUN_0137e6e0, the base-object destructor (D2) of the class
 * whose vtable is at 0x16c7b78 (the row keeps the name the stand-ins of
 * leaf_0137e230.cpp and leaf_0137e260.cpp call it by, D15): the body is
 * empty; the five vptrs are stored, the members released last first, then
 * the base at +0x140's reference, and the primary base's destructor
 * 0xd237d0 runs as a tail call. Slot 0 of the vtable (0x137e230) is a jump
 * here and slot 1 (0x137e240) the deleting one: the separate complete
 * destructor the game compiler emits for an inline destructor (D45), where
 * this out-of-line one aliases the two. Kept out of line until the class's
 * own unit is found. */
Object016c7b78::~Object016c7b78() {}
