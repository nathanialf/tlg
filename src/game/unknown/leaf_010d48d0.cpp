/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_query01345900.h"

void FUN_010d4220(View010ef7f0 *batch); /* derived name: leaf_010d4220.cpp */

/* derived names: a callback that passes its argument on to FUN_010d4220 as a
 * tail call; FUN_010c79e0 stores its address at 0x58235b0 beside the values it
 * stores at 0x58235c0 to 0x58235d0 before setting an event flag (a request for
 * another thread). The argument is the batch FUN_010d4220 runs (a pointer at
 * +0x0, ints at +0x8 and +0xc, tlg_game_query01345900.h); the return type is
 * not traced. */
void FUN_010d48d0(View010ef7f0 *batch) /* derived name */
{
    FUN_010d4220(batch);
}
