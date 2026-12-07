/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include "tlg_types.h"

/* derived names (leaf_001a4100.cpp) */
int FUN_001a3e00(
    int first, void *a, u32 b, u32 c, u32 d, u32 e,
    u32 f); /* derived name: the first a 32-bit int (FUN_001a3e00 stores edi as a dword; FUN_001a4130 passes its own int in it) */

/* derived names: the three values FUN_001a4130 hands FUN_001a3e00 for a
 * kind from 1 to 12, as leaf_001a4250.cpp's, each through an out parameter
 * with a status (0, or 0x80d30000 for a kind without one); here the sizes
 * of kinds 7 to 12 carry bit 13 when the first argument is 1 */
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

static u32 tilingOf(int first) /* derived name */
{
    return u32(first == 1) << 13;
}

static int sizeOf(u32 kind, int first, u32 *size) /* derived name */
{
    switch (kind) {
    case 1:
    case 2:
        *size = 0;
        return 0;
    case 7:
    case 10:
        *size = tilingOf(first);
        return 0;
    case 8:
    case 11:
        *size = tilingOf(first) | 0x20;
        return 0;
    case 9:
    case 12:
        *size = tilingOf(first) | 0x10;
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
static int layoutOf(u32 kind, int first, u32 *size, u32 *mode) /* derived name */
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
        int result = sizeOf(kind, first, size);
        if (result != 0)
            return result;
        return modeOf(kind, mode);
    }
    }
}

/* derived names: FUN_001a3e00 with the first two arguments, the three
 * values of the kind and the last two arguments; called by FUN_01306590,
 * FUN_01307080 and FUN_01309e50 */
// NONMATCHING: 83/85, 284 bytes as the base: leaf_001a4250.cpp's one order, `xor r10d, r10d`
// before `mov r11d, 2` in the size switch's block (the base's mode copy first, 0x1a41a0). The
// bit 13 as `u32(first == 1) << 13` keeps the base's `sete; movzx; shl; or` per case (a select
// of constants folds the `or` into `cmove`); cases 1 and 2 moved last in sizeOf give 82/85; the
// mode written before the size in layoutOf's kinds 4 and 5 changes nothing (round 1475B).
int FUN_001a4130(int first, void *a, u32 kind, u32 c, u32 count) /* derived name */
{
    u32 bytes;
    int result = bytesOf(kind, count, &bytes);
    if (result != 0)
        return result;
    u32 size, mode;
    result = layoutOf(kind, first, &size, &mode);
    if (result != 0)
        return result;
    return FUN_001a3e00(first, a, bytes, size, c, count, mode);
}
