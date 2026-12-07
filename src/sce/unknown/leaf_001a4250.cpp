/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include "tlg_types.h"

/* derived names (leaf_001a4100.cpp) */
int FUN_001a3e00(
    int first, void *a, u32 b, u32 c, u32 d, u32 e,
    u32 f); /* derived name: the first a 32-bit int (FUN_001a3e00 stores edi as a dword; FUN_001a4130 passes its own int in it) */

/* derived names: the three values FUN_001a4250 hands FUN_001a3e00 for a
 * kind from 1 to 12, each through an out parameter with a status (0, or
 * 0x80d30000 for a kind without one) */
static int bytesOf(u32 kind, u32 count, u32 *bytes) /* derived name */
{
    switch (kind) {
    case 1:
    case 2:
    case 4:
    case 5:
    case 6:
        *bytes = 4;
        return 0;
    case 7:
    case 9:
    case 10:
    case 12:
        *bytes = count > 1 ? 4 : 2;
        return 0;
    case 8:
    case 11:
        *bytes = 3;
        return 0;
    default:
        return 0x80d30000;
    }
}

static int sizeOf(u32 kind, u32 *size) /* derived name */
{
    switch (kind) {
    case 1:
    case 2:
    case 7:
    case 10:
        *size = 0;
        return 0;
    case 8:
    case 11:
        *size = 0x20;
        return 0;
    case 9:
    case 12:
        *size = 0x10;
        return 0;
    case 6:
        *size = 0x40;
        return 0;
    default:
        return 0x80d30000;
    }
}

static int modeOf(u32 kind, u32 *mode) /* derived name */
{
    switch (kind) {
    case 1:
        *mode = 0;
        return 0;
    case 2:
    case 6:
    case 7:
    case 9:
    case 10:
    case 12:
        *mode = 1;
        return 0;
    case 8:
    case 11:
        *mode = 4;
        return 0;
    default:
        return 0x80d30000;
    }
}

/* derived names: kinds 4 and 5 have their own size and mode */
static int layoutOf(u32 kind, u32 *size, u32 *mode) /* derived name */
{
    switch (kind) {
    case 4:
        *size = 2;
        *mode = 2;
        return 0;
    case 5:
        *size = 4;
        *mode = 2;
        return 0;
    default: {
        int result = sizeOf(kind, size);
        if (result != 0)
            return result;
        return modeOf(kind, mode);
    }
    }
}

/* derived names: FUN_001a3e00 with a null first argument, the first
 * argument, the three values of the kind and the last two arguments; no
 * caller traced */
// NONMATCHING: 70/73, 250 bytes as the base: one order in the size switch's block, the copies for
// its successors' phis `xor r10d, r10d` (kinds 1 and 2's size) before `mov r11d, 2` (kinds 4 and
// 5's mode) where the base has the mode's first (0x1a42c0). Kind 6 in the size and mode switches
// (not in layoutOf) is the base's: jump threading sends it to the mode-1 block with its size in a
// phi (`mov r14d, 0x40` hoisted). The locals declared `mode, size` change nothing (round 1473B);
// the mode written before the size in layoutOf's kinds 4 and 5 changes nothing (round 1475B).
int FUN_001a4250(void *a, u32 kind, u32 c, u32 count) /* derived name */
{
    u32 bytes;
    int result = bytesOf(kind, count, &bytes);
    if (result != 0)
        return result;
    u32 size, mode;
    result = layoutOf(kind, &size, &mode);
    if (result != 0)
        return result;
    return FUN_001a3e00(0, a, bytes, size, c, count, mode);
}
