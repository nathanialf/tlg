/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include "tlg_types.h"

/* derived names: the offset of the element at (x, y) in a surface, in
 * 4-byte units (its only caller, FUN_001a6c50, stores four times it). A
 * linear surface walks rows of `pitch` bytes; a tiled one has tiles 64
 * bytes wide (128 for the wide kind) and 64 rows high, each 512 bytes of
 * tile index, the rows inside it taken four at a time. The low bits of x
 * and y are swizzled into the byte's low bits, one more for the wide kind. */
// NONMATCHING: FUN_001a6b50 (231 of 248 bytes, register shift from the second push): same IR order and operations; the base clones `test r10b` before each of the three
// selects (each after its own `and 0x3c` / `dec ebx`) and keeps the tile in r15 (four pushes), the build groups the
// three cmovs under one test and needs one register fewer
u32 FUN_001a6b50(u32 x, u32 pitch, u32 y, bool linear, bool wide) /* derived name */
{
    const u32 bits = wide ? 16 : 8;
    const u32 shift = (16 - bits) >> 3;
    const u32 width = bits * 8;
    u32 tile = 0;
    if (!linear) {
        const u32 tilesPerRow = (pitch + width - 1) / width;
        tile = (x / width + tilesPerRow * (y >> 6)) << 9;
    }
    const u32 rowBytes = linear ? pitch : width;
    const u32 row = linear ? y : (y & 0x3c);
    const u32 column = linear ? 0xfffffffc : width - 1;
    const u32 offset = (((rowBytes >> 2) * (row >> 2) + ((x & column) >> 2)) << shift) & 0x3ffffffc;
    const u32 bytes = (((x & 2) | (((x >> 1) ^ y) & 1) | offset) + tile) << 2;
    const u32 crossed = y ^ x;
    u32 swizzle = (crossed & 6) | (((x >> 1) ^ crossed) & 1);
    if (wide)
        swizzle |= ((y * 2) ^ x) & 8;
    return ((bits * (bytes >> 8) << 8) + ((swizzle << 8) | (bytes & 0xff))) >> 2;
}
