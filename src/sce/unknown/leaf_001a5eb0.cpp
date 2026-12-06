/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include "tlg_types.h"

/* derived names: the size of a tiled plane that keeps 4 bits for each 64
 * elements. The tile starts 8 wide and 1 high (256 wide for the other kind)
 * and is halved in width and doubled in height while the width is more than
 * 16 heights and even; its sides are 8 widths and 64 heights. A side that is
 * not a power of two (FUN_001a6f10) returns 0x80d30001. The width and the
 * height are rounded up to the tile, and the height grows by one tile until
 * the byte count is a multiple of the alignment, 0x800. Each output is
 * optional: the byte count of `slices` planes, the alignment, the padded
 * width and the padded height. */
bool FUN_001a6f10(unsigned value); /* derived name */

static const u32 kAlignment = 0x800; /* derived name */

// NONMATCHING: FUN_001a5eb0 (307 of 307 bytes, 49 of 92 instructions; the tile loop is the base's): after the second loop the base
// stores `rows_next + (-tileHeight)` with the negation the height mask already holds (`add eax, ecx`, eax live
// through the loop), the build `sub eax, r13d` from a fresh negation folded in the exit block; tileHeight then
// outlives the pitch and takes rbx against the base's r14 (the register names of the whole body follow)
int FUN_001a5eb0(u64 *outBytes, u32 *outAlignment, u32 *outPitch, u32 *outRows, u32 width,
                 u32 height, u32 slices, bool square) /* derived name */
{
    u32 w = square ? 8 : 256;
    u32 h = 1;
    while (w > h * 16 && (w & 1) == 0) {
        w >>= 1;
        h <<= 1;
    }
    const u32 tileWidth = w * 8;
    const u32 tileHeight = h * 64;
    if (!FUN_001a6f10(tileWidth) || !FUN_001a6f10(tileHeight))
        return 0x80d30001;
    const u32 pitch = (width + tileWidth - 1) & ~(tileWidth - 1);
    u32 rows = (height + tileHeight - 1) & ~(tileHeight - 1);
    u64 bytes;
    for (;; rows += tileHeight) {
        bytes = (u64)rows * pitch * 4 >> 9;
        if ((bytes & (kAlignment - 1)) == 0)
            break;
    }
    if (outBytes)
        *outBytes = bytes * slices;
    if (outAlignment)
        *outAlignment = kAlignment;
    if (outPitch)
        *outPitch = pitch;
    if (outRows)
        *outRows = rows;
    return 0;
}
