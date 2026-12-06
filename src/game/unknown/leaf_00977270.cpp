/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b16e0.h"

/* FUN_00977270, the complete destructor (tlg_game_object016b16e0.h): the
 * block at +0xc0 given back with delete[] and the pointer cleared when it
 * is not null (the store inside the test), then the members released, last
 * first, and Object016b9108's body. FUN_00977c40, slot 1, is the deleting
 * one. */
// NONMATCHING: in a probe module (c1054/p977.sh) 619/633 instructions, 2511 bytes as the base: the loop over the
// six name arrays at +0x1e0 has the end pointer and the element in rbx and r12 the other way round
Object016b16e0::~Object016b16e0()
{
    if (bufferc0) {
        delete[] bufferc0;
        bufferc0 = 0;
    }
}
