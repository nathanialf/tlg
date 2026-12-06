/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a7650.h"

/* derived name: the pointer to the game's record (its destructor clears it) */
extern Object016a7650 *D_57c9390;

/* derived name: the game's record made and kept at 0x57c9390 */
// NONMATCHING: the stores after the references: the base stores the speeds as one 16-byte constant (`vmovaps` from 0x15263f8), +0x150 and +0x154 as one quad, a memset of +0x158 to +0x184 and +0x184, +0x188, +0x18c (16 bytes), +0x19c apart; the unit merges +0x154 to +0x1a0 into one memset and the speeds into integer stores
void FUN_00203010() /* derived name */
{
    D_57c9390 = new Object016a7650;
}
