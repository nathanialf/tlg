/* src/game/sndx/sndx_memory.cpp: the sound runtime's memory compare (game region; docs/TARGETS.md).
 * derived name: the file's name is derived. */
#include "tlg_types.h"

/* derived name: the game's comparison of two blocks by their addresses' and
 * size's alignment, clearMemory's (tlg_game_memory.h) order: four bytes at
 * a time when all three are multiples of 4, else two when none is odd; the
 * unit that differs is then compared a byte at a time (0xf172a0). It has no
 * address of its own: the link inlines it at every call (FUN_00f171c0's
 * seven, each with its three loops rolled), as hks_assert.cpp's report.
 * Its callers are the sound runtime's parsers: FUN_00efd2a0 (0xefe2c5,
 * 0xefe444), FUN_00efe640 (0xefe93d), FUN_00f02670 (four, from 0xf02769),
 * FUN_00f17970 (four, from 0xf17a02) and FUN_00f171c0 */
int compareMemory(const void *a, const void *b, unsigned long size)
{
    const u8 *x = (const u8 *)a;
    const u8 *y = (const u8 *)b;
    unsigned long alignment = (unsigned long)a | (unsigned long)b | size;
    if ((alignment & 3) == 0) {
        for (; size != 0; size -= 4, x += 4, y += 4) {
            if (*(const u32 *)x != *(const u32 *)y) {
                size = 4;
                break;
            }
        }
    } else if ((alignment & 1) == 0) {
        for (; size != 0; size -= 2, x += 2, y += 2) {
            if (*(const u16 *)x != *(const u16 *)y) {
                size = 2;
                break;
            }
        }
    }
    for (; size != 0; size--, x++, y++) {
        if (*x != *y)
            return *x - *y;
    }
    return 0;
}
