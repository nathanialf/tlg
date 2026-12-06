/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include "tlg_types.h"

/* derived names: FUN_001ab6b0's sibling that keeps the offset in bits:
 * stores the bit offset of the element at (x, y, z) of a tiled surface: the
 * element's index inside its 8 by 8 tile (FUN_001ab7e0) times the bits per
 * element at +0x28, plus 8 times the tile's own offset (tiles per row at
 * +0x3c, tile size at +0x38, z over the slices at +0x34 times +0x40 tiles);
 * returns 0, or 0x80d30000 without an output. The record's type is not
 * traced. */
struct Surface001ab750 /* derived name */
{
    u8 unknown0[8];
    u32 unknown8; /* +0x8 */
    u32 unknownc; /* +0xc */
    u8 unknown10[0x18];
    u32 unknown28; /* +0x28: the bits per element */
    u8 unknown2c[8];
    u32 unknown34; /* +0x34 */
    u32 unknown38; /* +0x38: a tile's size */
    u32 unknown3c; /* +0x3c: tiles per row */
    u32 unknown40; /* +0x40 */
};

u32 FUN_001ab7e0(u32 x, u32 y, u32 z, u32 bits, u32 unknownc, u32 unknown8); /* derived name */

// NONMATCHING: FUN_001ab750 (146 of 144 bytes, 24 of 52 instructions): FUN_001ab6b0's residual: the base multiplies
// the element by the spilled bits right after the division's setup (`imul rsi, [rbp - 0x30]`) and adds the slice
// into the tile product (`add rdi, rdx`); this build multiplies last through a copy and adds the other way round
int FUN_001ab750(const Surface001ab750 *self, u64 *out, u32 x, u32 y, u32 z) /* derived name */
{
    if (!out)
        return 0x80d30000;
    const u64 bits = self->unknown28;
    const u32 element = FUN_001ab7e0(x, y, z, self->unknown28, self->unknownc, self->unknown8);
    const u32 slice = z / self->unknown34 * self->unknown40 * self->unknown38;
    const u64 tile = ((x >> 3) + (y >> 3) * (u64)self->unknown3c) * self->unknown38 + slice;
    *out = element * bits + tile * 8;
    return 0;
}
