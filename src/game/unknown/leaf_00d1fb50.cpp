/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_pool00d24810.h"

// NONMATCHING: 83/116: the block's byte count. The base multiplies by a second 4-byte load of
// the record size (`mov edi, [0x59481ac]; imul edi, ebx` at 0xd1fc46) beside the 8-byte load of
// count and size that feeds the loop (`shr r9, 0x20` after the call); the build takes the size
// from that 8-byte load for both (GVN's widening of the count's load, then InstCombine evaluates
// the zero-extended product in 64 bits), so the shift stays before the call.

/* derived names: a record's storage taken from the pool: under the pool's
 * lock, the first free record, the pool grown by a block when none is free
 * (the creators FUN_0081b200 and FUN_00d1fe60 construct their objects in
 * it) */
void *FUN_00d1fb50()
{
    D_5948194.lock();
    PoolRecord00d24810 *record = D_5948198.allocate();
    D_5948194.unlock();
    return record;
}
