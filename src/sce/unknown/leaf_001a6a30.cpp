/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include "tlg_types.h"

/* derived names: the pipe of the element at (x, y): bit 0 the parity of x's
 * bits 0 and 1 and y's bit 0, bits 1 and 2 those of x and y combined, and with
 * 16 pipes bit 3 x's bit 3 against y's bit 2. The four functions below hold
 * it inline. */
u32 FUN_001a6a30(u32 x, u32 y, int pipes) /* derived name */
{
    const u32 crossed = y ^ x;
    u32 pipe = (((x >> 1) ^ crossed) & 1) | (crossed & 6);
    if (pipes == 16) {
        pipe |= (x ^ (y << 1)) & 8;
    }
    return pipe;
}

/* derived names: FUN_001a6b50's counterpart for FUN_001a6d80's surfaces, in
 * half bytes: a tiled surface has tiles 64 wide and 32 rows high (64 with 16
 * pipes), 256 half bytes each, `pitch` rounded up to whole tiles giving the
 * tiles of a row; a linear one walks rows of a quarter of `pitch` words. The
 * pipe goes between the low byte of the offset and the rest. */
u32 FUN_001a6a60(u32 x, u32 pitch, u32 y, bool linear, bool wide) /* derived name */
{
    const u32 pipes = wide ? 16 : 8;
    const u32 shift = (16 - pipes) >> 3;
    const u32 height = pipes * 4;
    u32 tile = 0;
    if (!linear) {
        const u32 tilesPerRow = (pitch + 63) >> 6;
        const u32 tileRow = y / height;
        const u32 tileColumn = x >> 6;
        tile = (tileRow * tilesPerRow + tileColumn) << 8;
    }
    const u32 column = (linear ? x : (x & 0x3c)) >> 2;
    const u32 row = (y & (linear ? 0xfffffffc : height - 1)) >> 2;
    const u32 rowWords = linear ? pitch >> 2 : 16;
    const u32 offset = ((row * rowWords + column) << shift) & 0xfffffffc;
    const u32 units = ((((x >> 1) ^ y) & 1) | (x & 2) | offset) + tile;
    const u32 half = units >> 1;
    const u32 pipe = FUN_001a6a30(x, y, pipes);
    return ((((half & 0xff) | (pipe << 8)) + (pipes * (half >> 8) << 8)) << 1) | (units & 1);
}

/* derived names: the offset of the element at (x, y) in a surface, in
 * 4-byte units (its only caller, FUN_001a6c50, stores four times it). A
 * linear surface walks rows of `pitch` bytes; a tiled one has tiles 64
 * wide (128 with 16 pipes) and 64 rows high, 512 units each. The pipe goes
 * between the low byte of the byte offset and the rest. */
u32 FUN_001a6b50(u32 x, u32 pitch, u32 y, bool linear, bool wide) /* derived name */
{
    const u32 pipes = wide ? 16 : 8;
    const u32 shift = (16 - pipes) >> 3;
    const u32 width = pipes * 8;
    u32 tile = 0;
    if (!linear) {
        const u32 tilesPerRow = (pitch + width - 1) / width;
        tile = (x / width + tilesPerRow * (y >> 6)) << 9;
    }
    const u32 column = (x & (linear ? 0xfffffffc : width - 1)) >> 2;
    const u32 row = (linear ? y : (y & 0x3c)) >> 2;
    const u32 rowWords = (linear ? pitch : width) >> 2;
    const u32 offset = ((row * rowWords + column) << shift) & 0xfffffffc;
    const u32 bytes = ((((((x >> 1) ^ y) & 1) | (x & 2) | offset) + tile) << 2);
    const u32 pipe = FUN_001a6a30(x, y, pipes);
    return (((bytes & 0xff) | (pipe << 8)) + (pipes * (bytes >> 8) << 8)) >> 2;
}

/* derived names: FUN_001a6b50 for 8 pipes: stores at `out` the byte offset
 * of the element at (x, y) of a surface `pitch` bytes wide, linear or in
 * tiles of 64 by 64, and returns 0, or 0x80d30000 with no output. */
int FUN_001a6cb0(u32 *out, u32 x, u32 y, u32 pitch, bool linear) /* derived name */
{
    if (!out)
        return 0x80d30000;
    u32 tile = 0;
    if (!linear) {
        const u32 tilesPerRow = (pitch + 63) >> 6;
        tile = ((x >> 6) + (y >> 6) * tilesPerRow) << 9;
    }
    const u32 column = (x & (linear ? 0xfffffffc : 0x3c)) >> 2;
    const u32 row = (linear ? y : (y & 0x3c)) >> 2;
    const u32 rowWords = linear ? pitch >> 2 : 16;
    const u32 offset = ((row * rowWords + column) << 1) & 0xfffffffc;
    const u32 bytes = ((((((x >> 1) ^ y) & 1) | (x & 2) | offset) + tile) << 2);
    const u32 pipe = FUN_001a6a30(x, y, 8);
    *out = ((bytes & 0xff) | (pipe << 8)) + (8 * (bytes >> 8) << 8);
    return 0;
}

/* derived names: FUN_001a6a60 for 8 pipes, tiles of 64 by 32: stores the
 * offset at `out` and returns 0, or 0x80d30000 with no output. */
int FUN_001a6e10(u32 *out, u32 x, u32 y, u32 pitch, bool linear) /* derived name */
{
    if (!out)
        return 0x80d30000;
    u32 tile = 0;
    if (!linear) {
        const u32 tilesPerRow = (pitch + 63) >> 6;
        tile = ((x >> 6) + (y >> 5) * tilesPerRow) << 8;
    }
    const u32 column = (linear ? x : (x & 0x3c)) >> 2;
    const u32 row = (y & (linear ? 0xfffffffc : 0x1c)) >> 2;
    const u32 rowWords = linear ? pitch >> 2 : 16;
    const u32 offset = ((row * rowWords + column) << 1) & 0xfffffffc;
    const u32 units = ((((x >> 1) ^ y) & 1) | (x & 2) | offset) + tile;
    const u32 half = units >> 1;
    const u32 pipe = FUN_001a6a30(x, y, 8);
    *out = ((((half & 0xff) | (pipe << 8)) + (8 * (half >> 8) << 8)) << 1) | (units & 1);
    return 0;
}
