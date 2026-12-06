/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include "tlg_types.h"

/* derived names: FUN_001aac10's kin for a tiled surface: stores the byte
 * offset of the element at (x, y, z): the element's index inside its 8 by 8
 * tile (FUN_001ab7e0, given the words at +0x28, +0xc and +0x8) times the
 * bits per element at +0x28, plus the tile's own offset (tiles per row at
 * +0x3c, tile size at +0x38, z over the slices at +0x34 times +0x40 tiles),
 * the sum in bits shifted down by 3; returns 0, or 0x80d30000 without an
 * output. The record's type is not traced. */
struct Surface001ab6b0 /* derived name */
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

// NONMATCHING: FUN_001ab6b0 (150 of 148 bytes): the tile term's multiplies are the base's; the base multiplies
// the element by the spilled bits right after the division's setup and adds the slice into the tile product
// (`add rdi, rdx; lea rax, [rsi + rdi*8]`), this build multiplies last and adds the other way round
int FUN_001ab6b0(const Surface001ab6b0 *self, u64 *out, u32 x, u32 y, u32 z) /* derived name */
{
    if (!out)
        return 0x80d30000;
    const u64 bits = self->unknown28;
    const u32 element = FUN_001ab7e0(x, y, z, self->unknown28, self->unknownc, self->unknown8);
    const u32 slice = z / self->unknown34 * self->unknown40 * self->unknown38;
    const u64 tile = ((x >> 3) + (y >> 3) * (u64)self->unknown3c) * self->unknown38 + slice;
    *out = (element * bits + tile * 8) >> 3;
    return 0;
}
