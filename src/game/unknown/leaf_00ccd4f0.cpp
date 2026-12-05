/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* NONMATCHING FUN_00ccd4f0: 78/248 in the module, the instructions and the length the base's; the release of the reference at +0x80 after the second child is taken out: the base keeps the pointer its test read on the path that took no lock (`mov r15, [r14+0x80]` at 0xccd5bc, used at 0xccd693; the two ends of the registry's unlock meet in one block at 0xccd67c first), the module reads it again where the three paths meet. Not the reference held as an array of five, nor the unlock out of line (the link inlines it: further off). */
#include "tlg_game_object016b92a0.h"

Object016b92a0::~Object016b92a0()
{
    detach(targets[0]);
    detach(targets[1]);
}
