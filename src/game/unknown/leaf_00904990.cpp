/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b0b08.h"

/* derived name: under the lock of the records' array at +0x1a0 (its word at
 * +0x1b4, 0x9049c0), the records' ints at +0x18 summed, each shifted left by
 * 16, from the count (`vmovd xmm0, edx`, the count, as the sum's first lane at
 * 0x904aa8; 0x904a7e to 0x904b6f) */
// NONMATCHING: 70/151, 677 of 533 bytes: the vectorised sum is interleaved four times here (16 records a pass), twice in the
// base (8 a pass, 0x904ae0 to 0x904b39): the loop vectoriser's interleave count; the registers before it follow (round 1846S)
int Object016b0b08::FUN_00904990()
{
    records1a0.lock.lock();
    int total = records1a0.size();
    for (const Record01374420 *record = records1a0.begin(); record != records1a0.end(); ++record)
        total += record->unknown18 << 16;
    records1a0.lock.unlock();
    return total;
}
