/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include "tlg_types.h"

/* derived names: returns 4, 1 or 8 for the kinds 3 to 15 and 1 for any other:
 * a switch of returns that SimplifyCFG turns into a lookup table (0x14d2e20,
 * thirteen ints, after `kind - 3` and an unsigned range test). FUN_001a3c50,
 * FUN_001a3e00 and FUN_001a44e0 call it; FUN_001a3e00 passes 0x20 for 0x60.
 * The kinds' meaning is not traced. */
int FUN_001a7000(int kind) /* derived name */
{
    switch (kind) {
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

/* derived names: the kind to use for a surface of `width` elements of
 * `kind`: when a row is wider than 0x2000 bytes (64 elements of the kind's
 * size), the kinds 3, 7, 8, 9, 10, 13, 14 and 15 are swapped for others,
 * two of them by whether it reaches 0x4010; any other kind is returned as
 * it is. FUN_001a7000 is inlined here (its table, 0x14d2e20, read in
 * place), so this function is in its file. The kinds are not traced. */
int FUN_001a6f70(int kind, u32 width) /* derived name */
{
    const int size = FUN_001a7000(kind);
    if (size > 1) {
        const u32 bytes = width * size * 64;
        if (bytes > 0x2000) {
            switch (kind) {
            case 9:
                return 5;
            case 3:
                return 3;
            case 8:
                if (bytes < 0x4010)
                    return 7;
                /* fall through */
            case 7:
                return 4;
            case 10:
                return 6;
            case 14:
                if (bytes < 0x4010)
                    return 13;
                /* fall through */
            case 13:
                return 12;
            case 15:
                return 11;
            }
        }
    }
    return kind;
}
