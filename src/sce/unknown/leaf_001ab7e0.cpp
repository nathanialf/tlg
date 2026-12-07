/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include "tlg_types.h"

/* derived names: the index of the element at (x, y, z) inside its 8 by 8
 * micro tile, from the bits per element, the micro tile mode (0 display, 1
 * thin, 2 depth, 3 rotated, 4 thick) and the array mode (the GCN tiling
 * modes: 3, 7, 9, 10, 13 and 15 are 4 slices thick, 8 and 14 are 8, the
 * others 1: `mov ecx, 0xa688; bt ecx, r9d` and `mov ecx, 0x4100`). Each
 * bit of the index is one low bit of x, y or z; the display order differs
 * by the element size, the thick order too; 0 for a mode or size it does
 * not know (FUN_001ab6b0 is its caller). The slice count is a switch on
 * the array mode in each branch that needs it (each is its own pair of bit
 * tests in the base). */
static u32 bit001ab7e0(u32 value, u32 n) /* derived name: bit n of a coordinate */
{
    return (value >> n) & 1;
}

u32 FUN_001ab7e0(u32 x, u32 y, u32 z, u32 bits, u32 microTileMode, u32 arrayMode) /* derived name */
{
    if (microTileMode == 0) {
        switch (bits) {
        case 8:
            return bit001ab7e0(x, 0) | bit001ab7e0(x, 1) << 1 | bit001ab7e0(x, 2) << 2 |
                   bit001ab7e0(y, 1) << 3 | bit001ab7e0(y, 0) << 4 | bit001ab7e0(y, 2) << 5;
        case 16:
            return bit001ab7e0(x, 0) | bit001ab7e0(x, 1) << 1 | bit001ab7e0(x, 2) << 2 |
                   bit001ab7e0(y, 0) << 3 | bit001ab7e0(y, 1) << 4 | bit001ab7e0(y, 2) << 5;
        case 32:
            return bit001ab7e0(x, 0) | bit001ab7e0(x, 1) << 1 | bit001ab7e0(y, 0) << 2 |
                   bit001ab7e0(x, 2) << 3 | bit001ab7e0(y, 1) << 4 | bit001ab7e0(y, 2) << 5;
        case 64:
            return bit001ab7e0(x, 0) | bit001ab7e0(y, 0) << 1 | bit001ab7e0(x, 1) << 2 |
                   bit001ab7e0(x, 2) << 3 | bit001ab7e0(y, 1) << 4 | bit001ab7e0(y, 2) << 5;
        default:
            return 0;
        }
    } else if (microTileMode == 1 || microTileMode == 2) {
        u32 index = bit001ab7e0(x, 0) | bit001ab7e0(y, 0) << 1 | bit001ab7e0(x, 1) << 2 |
                    bit001ab7e0(y, 1) << 3 | bit001ab7e0(x, 2) << 4 | bit001ab7e0(y, 2) << 5;
        switch (arrayMode) {
        case 8:
        case 14: /* 8 slices */
            index |= bit001ab7e0(z, 2) << 8;
            /* fall through */
        case 3:
        case 7:
        case 9:
        case 10:
        case 13:
        case 15: /* 4 slices */
            index |= bit001ab7e0(z, 0) << 6 | bit001ab7e0(z, 1) << 7;
            break;
        }
        return index;
    } else if (microTileMode == 4) {
        u32 index;
        switch (arrayMode) {
        case 3:
        case 7:
        case 9:
        case 10:
        case 13:
        case 15: /* 4 slices */
            index = 0;
            break;
        case 8:
        case 14: /* 8 slices */
            index = bit001ab7e0(z, 2) << 8;
            break;
        default:
            return 0;
        }
        switch (bits) {
        case 8:
        case 16:
            return index | bit001ab7e0(x, 0) | bit001ab7e0(y, 0) << 1 | bit001ab7e0(x, 1) << 2 |
                   bit001ab7e0(y, 1) << 3 | bit001ab7e0(z, 0) << 4 | bit001ab7e0(z, 1) << 5 |
                   bit001ab7e0(x, 2) << 6 | bit001ab7e0(y, 2) << 7;
        case 32:
            return index | bit001ab7e0(x, 0) | bit001ab7e0(y, 0) << 1 | bit001ab7e0(x, 1) << 2 |
                   bit001ab7e0(z, 0) << 3 | bit001ab7e0(y, 1) << 4 | bit001ab7e0(z, 1) << 5 |
                   bit001ab7e0(x, 2) << 6 | bit001ab7e0(y, 2) << 7;
        case 64:
        case 128:
            return index | bit001ab7e0(x, 0) | bit001ab7e0(y, 0) << 1 | bit001ab7e0(z, 0) << 2 |
                   bit001ab7e0(x, 1) << 3 | bit001ab7e0(y, 1) << 4 | bit001ab7e0(z, 1) << 5 |
                   bit001ab7e0(x, 2) << 6 | bit001ab7e0(y, 2) << 7;
        default:
            return index;
        }
    }
    return 0;
}
