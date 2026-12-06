/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include "tlg_types.h"

/* derived names: FUN_001a6e10's sibling for 64 by 64 tiles of 512 units:
 * stores at `out` the byte offset of the element at (x, y) of a surface
 * `pitch` bytes wide, linear or tiled, and returns 0, or 0x80d30000 with no
 * output. The low bits of x and y are swizzled into the offset's bits 8 to
 * 10. */
// NONMATCHING: FUN_001a6cb0 (199 of 194 bytes, FUN_001a6b50's class): the base re-tests `linear` before the
// row and column selects (`test r8b` twice, two cmovs after the second) where this build groups the three cmovs
// under one test
int FUN_001a6cb0(u32 *out, u32 x, u32 y, u32 pitch, bool linear) /* derived name */
{
    if (!out)
        return 0x80d30000;
    u32 tile = 0;
    if (!linear) {
        const u32 tilesPerRow = (pitch + 63) >> 6;
        tile = ((x >> 6) + (y >> 6) * tilesPerRow) << 9;
    }
    const u32 rowUnits = linear ? pitch >> 2 : 16;
    const u32 row = linear ? y : (y & 0x3c);
    const u32 column = linear ? 0x7ffffffc : 0x3c;
    const u32 offset = (((row >> 2) * rowUnits + ((x & column) >> 2)) * 2) & 0x3ffffffc;
    const u32 units = ((x & 2) | (((x >> 1) ^ y) & 1) | offset) + tile;
    const u32 crossed = y ^ x;
    const u32 swizzle = (crossed & 6) | (((x >> 1) ^ crossed) & 1);
    *out = ((units & 0xffffffc0) << 5) | (swizzle << 8) | ((units & 0x3f) << 2);
    return 0;
}
