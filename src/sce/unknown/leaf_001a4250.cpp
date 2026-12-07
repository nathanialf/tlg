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

/* derived names: kinds 4 to 6 have their own size and mode */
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
    case 6:
        *size = 0x40;
        *mode = 1;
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
// NONMATCHING: 244 bytes against 250; the bytes switch, the size's jump table (4 and 5 threaded
// to the call, 3 to the error) and the mode's bit tests (0x1684, 0x900, 1) are the base's. Kind
// 6 differs: the base sends it into the mode-1 block with its size in a phi (`mov r14d, r10d` at
// 0x1a42f4, entered at 0x1a42f7 with r14 0x40, so r14 and rbx are pushed), where here it has its
// own block (`mov r11d, 1; mov ecx, 0x40`). Separate complete size and mode switches thread 4
// to 6 but leave them in the mode switch as a jump table (226 bytes). Round 847B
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
