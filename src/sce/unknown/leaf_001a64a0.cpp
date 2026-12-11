/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include "tlg_types.h"

/* derived names: FUN_001a5eb0's sibling for a plane that keeps 32 bits for
 * each 64 elements. The tile starts 8 wide and 1 high (512 wide for the
 * other kind) and is halved in width and doubled in height while the width
 * is even and more than 16 heights; its sides are 8 widths and 64 heights. A
 * side that is not a power of two (FUN_001a6f10) returns 0x80d30001. The
 * width and the height are rounded up to the tile. Each output is optional:
 * the byte count of `slices` planes rounded up to 0x4000, the alignment
 * 0x800, the padded width and the padded height. */
bool FUN_001a6f10(unsigned value); /* derived name */

// NONMATCHING: FUN_001a64a0 (283 of 283 bytes; 78 of 85 instructions, the tile loop and the shifts of the byte
// count are the base's): the base multiplies slices by rows and then by pitch, the build slices by pitch and then
// by rows (Reassociate ranks the rows above the pitch); and after the tile loop `shl ebx, 3` comes before
// `shl r13d, 7`
// Round 1711E (1 compile): `w` declared before `h` swaps the loop's two registers from the entry on
// (18/86): the declarations' order as written is the base's. The base's product is `imul rdx, rcx`
// (slices by rows, 0x1a6559) then `imul rdx, rax` (by pitch): the pitch ranked highest.
int FUN_001a64a0(u64 *outBytes, u32 *outAlignment, u32 *outPitch, u32 *outRows, u32 width,
                 u32 height, u32 slices, bool square) /* derived name */
{
    u32 h = 1;
    u32 w = square ? 8 : 512;
    while ((w & 1) == 0 && w > h * 16) {
        w >>= 1;
        h <<= 1;
    }
    const u32 tileWidth = w * 8;
    const u32 tileHeight = h * 64;
    if (!FUN_001a6f10(tileWidth) || !FUN_001a6f10(tileHeight))
        return 0x80d30001;
    const u32 pitch = (width + tileWidth - 1) & ~(tileWidth - 1);
    const u32 rows = (height + tileHeight - 1) & ~(tileHeight - 1);
    if (outBytes)
        *outBytes = (((u64)pitch * rows * 32 * slices / 64 / 8) + 0x3fff) & ~(u64)0x3fff;
    if (outAlignment)
        *outAlignment = 0x800;
    if (outPitch)
        *outPitch = pitch;
    if (outRows)
        *outRows = rows;
    return 0;
}
