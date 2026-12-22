/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_loader013b7c50.h"

/* derived name: what both queues hold together; FUN_013a3080 calls it
 * when the int at +0x30 is zero and stores whether it is not zero
 * (0x13a3629). Class and method unknown. */
// NONMATCHING: 529 bytes for 527 (round 2160C): with the queue's counts volatile the four loads are in the base's
// order; left: the base takes the second read count from memory in the subtraction before the unlock (`sub r15d,
// [rax+0x10048]`, 0x13b7e25), this build loads it there and subtracts after the stack guard's test.
int FUN_013b7c50(Loader013b7c50 *loader) /* derived name */
{
    return loader->queues[0].pending() + loader->queues[1].pending();
}
