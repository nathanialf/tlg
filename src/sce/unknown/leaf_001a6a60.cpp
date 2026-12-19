/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include "tlg_types.h"

/* derived names: FUN_001a6b50's counterpart for FUN_001a6d80's surfaces, in
 * 2-byte units: a tiled surface has tiles 64 wide and 32 rows high (64 for
 * the wide kind), each 256 units of tile index, the second value rounded
 * up to whole tiles giving the tiles of a row; a linear one walks rows of a
 * quarter of the second value. The low bits of x and y are swizzled into
 * the low bits, one more for the wide kind (FUN_001a6a30's code). */
// NONMATCHING: FUN_001a6a60 (221 of 229 bytes): FUN_001a6b50's class: the base clones `test r10b` before each of the
// three selects and keeps the wide flag in ebx; the build groups the cmovs under one test (the IR already has each
// select after its own operand, in the base's order, and the `if` form gives the same IR: round 2082S). Round
// 2082S: units >> 1 computed before the swizzle gives the base's `shr` before the wide test and `movzx` after it.
u32 FUN_001a6a60(u32 x, u32 pitch, u32 y, bool linear, bool wide) /* derived name */
{
    const u32 bits = wide ? 16 : 8;
    const u32 shift = (16 - bits) >> 3;
    const u32 height = bits * 4;
    u32 tile = 0;
    if (!linear)
        tile = ((y / height) * ((pitch + 63) >> 6) + (x >> 6)) << 8;
    const u32 rowWords = linear ? pitch >> 2 : 16;
    const u32 row = linear ? 0xfffffffc : height - 1;
    const u32 column = linear ? x : (x & 0x3c);
    const u32 offset = ((((y & row) >> 2) * rowWords + (column >> 2)) << shift) & 0xfffffffc;
    const u32 units = ((x & 2) | (((x >> 1) ^ y) & 1) | offset) + tile;
    const u32 half = units >> 1;
    const u32 crossed = y ^ x;
    u32 swizzle = (crossed & 6) | (((x >> 1) ^ crossed) & 1);
    if (wide)
        swizzle |= ((y * 2) ^ x) & 8;
    return (((bits * (units >> 9) << 8) + ((swizzle << 8) | (half & 0xff))) << 1) | (units & 1);
}
