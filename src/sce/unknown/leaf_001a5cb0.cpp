/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include "tlg_types.h"
#include "tlg_game_commandbuffer.h"
#include "tlg_game_gnm.h"

/* derived names: leaf_001a72a0.cpp's readers of the format word (bits 27 to
 * 31 and 6 to 10), the count of a kind (leaf_001a6f50.cpp) and whether a
 * value is a power of two (leaf_001a6f10.cpp) */
int FUN_001a72a0(u32 *out, u32 format);
int FUN_001a70c0(u32 *out, u32 format);
int FUN_001a6f50(int kind);
bool FUN_001a6f10(unsigned value);

/* derived names: the size of a render target's cmask, four bits for each
 * 8x8 tile, as FUN_001a6330 measures a buffer: the kind the target's tile
 * mode selects (from bits 27 to 31 of its format word with the alternate
 * swizzle, else 6 to 10) gives the count (FUN_001a6f50). The block is 64 by
 * 64 when the target asks for it (bits 29 and 30 of its format word 1 in
 * Neo mode, else bit 19), else the widest of 256 by 1 halved while it
 * exceeds twice its height times the count, both times 8 (the height also
 * times the count). A block side not a power of two returns 0x80d30001. The
 * pitch (the pitch's tile count plus one, times 8) and the height (the high
 * half of the word at +0x3c) are rounded up to the block, and the height
 * grows by one block until the byte count is a multiple of the alignment,
 * the count times 256. Each output is optional: the byte count of the
 * view's slices, the alignment, the padded pitch and the padded height.
 * Returns 0x80d30000 for no target, the kind's error, or 0. */
// NONMATCHING: 499 bytes against 498 (two compiles): the block choice is a select here (`bextr`
// of bit 19 and `cmovne`) where the base branches on the Neo test and takes `and 0x80000; shr 19`
// on its own arm, with the 0x60000000 test made in 64 bits (`cmp rdx, 0x20000000`: a 64-bit
// view of the word at +0x10 not traced); the block loop tests the width's parity first where the
// base compares first (the operands swapped peel the loop: 675 bytes); the rest is the base's
int FUN_001a5cb0(u64 *size, u32 *alignment, u32 *pitch, u32 *height,
                 const RenderTarget0149a070 *target) /* derived name */
{
    if (!target)
        return 0x80d30000;
    const u32 tileMode = target->attributes & 0x1f;
    u32 kind;
    const int result = (target->colorInfo & 0x80000000) ? FUN_001a72a0(&kind, tileMode)
                                                        : FUN_001a70c0(&kind, tileMode);
    if (result != 0)
        return result;
    const u32 count = FUN_001a6f50(kind);
    const u32 rowsIn = target->word3c >> 16;
    const u32 width = ((target->pitch & 0x7ff) + 1) * 8;
    const u32 slices = ((target->view >> 13) & 0x7ff) + 1;
    const bool whole = FUN_012fcfd0() == 1 ? (target->colorInfo & 0x60000000) == 0x20000000
                                           : (target->colorInfo >> 19) & 1;
    u32 tileWidth = 64;
    u32 tileHeight = 64;
    if (!whole) {
        u32 w = 256;
        u32 h = 1;
        while (w > h * 2 * count && (w & 1) == 0) {
            w >>= 1;
            h *= 2;
        }
        tileWidth = w * 8;
        tileHeight = h * count * 8;
    }
    if (!FUN_001a6f10(tileWidth) || !FUN_001a6f10(tileHeight))
        return 0x80d30001;
    const u32 align = count * 256;
    const u32 padded = (width + tileWidth - 1) & ~(tileWidth - 1);
    u32 rows = (rowsIn + tileHeight - 1) & ~(tileHeight - 1);
    u64 bytes;
    for (;; rows += tileHeight) {
        bytes = (u64)rows * padded * 4 >> 9;
        if (bytes % align == 0)
            break;
    }
    if (size)
        *size = bytes * slices;
    if (alignment)
        *alignment = align;
    if (pitch)
        *pitch = padded;
    if (height)
        *height = rows;
    return 0;
}
