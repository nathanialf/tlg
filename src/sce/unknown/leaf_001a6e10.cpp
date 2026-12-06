/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include "tlg_types.h"

/* derived names: FUN_001a6b50's kin for another tile layout: stores at `out`
 * the byte offset of the element at (a, b) of a surface `pitch` bytes wide,
 * linear or tiled (tiles of 64 by 32, 256 units each), and returns 0, or
 * 0x80d30000 with no output. The low bits of a and b are swizzled into the
 * offset's bits 9 to 11. Which coordinate is the row is not traced. */
// NONMATCHING: FUN_001a6e10 (211 of 205 bytes): the tile term is the base's; the three selects' registers and
// the column mask's constant (the base materializes 0xfffffffc before `and 0x3c` and keeps 0x1c as the cmov's
// destination) differ by the select order, not traced
int FUN_001a6e10(u32 *out, u32 a, u32 b, u32 pitch, bool linear) /* derived name */
{
    if (!out)
        return 0x80d30000;
    u32 tile = 0;
    if (!linear) {
        const u32 tilesPerRow = (pitch + 63) >> 6;
        tile = ((a >> 6) + (b >> 5) * tilesPerRow) << 8;
    }
    const u32 column = linear ? 0xfffffffc : 0x1c;
    const u32 rowUnits = linear ? pitch >> 2 : 16;
    const u32 row = linear ? a : (a & 0x3c);
    const u32 offset = ((((b & column) >> 2) * rowUnits + (row >> 2)) * 2) & 0xfffffffc;
    const u32 units = ((a & 2) | (((a >> 1) ^ b) & 1) | offset) + tile;
    const u32 crossed = b ^ a;
    const u32 swizzle = (crossed & 6) | (((a >> 1) ^ crossed) & 1);
    *out = (units & 1) | (swizzle << 9) | (units & 0x1fe) | ((units << 3) & 0xfffff000);
    return 0;
}
