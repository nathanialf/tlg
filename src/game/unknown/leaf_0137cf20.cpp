/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_holder009530f0.h"

/* derived name: the complete destructor of the session (vtable at
 * 0x16ccc98, config/vtables.derived.base.txt), slot 0 of it: it stores the
 * vtable and closes the session: the block at +0x10 released through
 * FUN_00951740, the two pointers cleared (one 16-byte store). FUN_0137cf60,
 * slot 1, is the deleting one (the clears dead before operator delete). The
 * destructor is the class's key function, so this file emits the vtable. */
Object0137cf20::~Object0137cf20()
{
    close();
}
