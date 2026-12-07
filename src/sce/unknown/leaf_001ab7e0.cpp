/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include "tlg_types.h"

/* derived names: the index of the element at (x, y, z) inside its 8 by 8
 * micro tile, from the bits per element, the micro tile mode (0 display, 1
 * thin, 2 depth, 3 rotated, 4 thick) and the array mode (the GCN tiling
 * modes: 3, 7, 9, 10, 13 and 15 are 4 slices thick, 8 and 14 are 8, the
 * others 1: `mov ecx, 0xa688; bt ecx, r9d` and `mov ecx, 0x4100`). Each
 * bit of the index is one low bit of x, y or z; the display order differs
 * by the element size, the thick order too; 0 for a mode or size it does
 * not know (FUN_001ab6b0 is its caller). */
static u32 thickness001ab7e0(u32 arrayMode) /* derived name */
{
    switch (arrayMode) {
    case 3:
    case 7:
    case 9:
    case 10:
    case 13:
    case 15:
        return 4;
    case 8:
    case 14:
        return 8;
    default:
        return 1;
    }
}

// NONMATCHING: FUN_001ab7e0 (586 of 677 bytes, 0/203): the low bits of x, y and z are taken once at the entry and
// held across every branch (five pushes, `mov eax, 0x101`); the base has no frame and takes each bit in its
// branch (`lea eax, [rdi + rdi]; and eax, 4` per case, the thickness's bit tests inside the thin and thick
// branches). Next: each bit written where it is used, per case, from x, y and z.
u32 FUN_001ab7e0(u32 x, u32 y, u32 z, u32 bits, u32 microTileMode, u32 arrayMode) /* derived name */
{
    const u32 x0 = x & 1;
    const u32 x1 = (x >> 1) & 1;
    const u32 x2 = (x >> 2) & 1;
    const u32 y0 = y & 1;
    const u32 y1 = (y >> 1) & 1;
    const u32 y2 = (y >> 2) & 1;
    const u32 z0 = z & 1;
    const u32 z1 = (z >> 1) & 1;
    const u32 z2 = (z >> 2) & 1;
    if (microTileMode == 0) {
        switch (bits) {
        case 8:
            return x0 | x1 << 1 | x2 << 2 | y1 << 3 | y0 << 4 | y2 << 5;
        case 16:
            return x0 | x1 << 1 | x2 << 2 | y0 << 3 | y1 << 4 | y2 << 5;
        case 32:
            return x0 | x1 << 1 | y0 << 2 | x2 << 3 | y1 << 4 | y2 << 5;
        case 64:
            return x0 | y0 << 1 | x1 << 2 | x2 << 3 | y1 << 4 | y2 << 5;
        default:
            return 0;
        }
    } else if (microTileMode == 1 || microTileMode == 2) {
        u32 index = x0 | y0 << 1 | x1 << 2 | y1 << 3 | x2 << 4 | y2 << 5;
        const u32 thickness = thickness001ab7e0(arrayMode);
        if (thickness > 1)
            index |= z0 << 6 | z1 << 7;
        if (thickness == 8)
            index |= z2 << 8;
        return index;
    } else if (microTileMode == 4) {
        const u32 thickness = thickness001ab7e0(arrayMode);
        u32 index = 0;
        if (thickness == 8)
            index = z2 << 8;
        else if (thickness != 4)
            return 0;
        switch (bits) {
        case 8:
        case 16:
            return index | x0 | y0 << 1 | x1 << 2 | y1 << 3 | z0 << 4 | z1 << 5 | x2 << 6 | y2 << 7;
        case 32:
            return index | x0 | y0 << 1 | x1 << 2 | z0 << 3 | y1 << 4 | z1 << 5 | x2 << 6 | y2 << 7;
        case 64:
        case 128:
            return index | x0 | y0 << 1 | z0 << 2 | x1 << 3 | y1 << 4 | z1 << 5 | x2 << 6 | y2 << 7;
        default:
            return index;
        }
    }
    return 0;
}
