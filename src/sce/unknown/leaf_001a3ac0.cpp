/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include "tlg_types.h"

/* derived names: flags for a mode of 1 to 12 stored through the second
 * argument (cleared first), 0 returned: none for the modes 1 and 2, 2 for 4,
 * 4 for 5, 0x40 for 6; for 7 to 12 0x2000 when the first argument is 1 and
 * 0x1000 when the fourth is 1, with 0x20 added for 8 and 11 and 0x10 for 9
 * and 12 (a jump table over the modes); 0x80d30000 for no output, the mode 3
 * or another mode. Owner and meaning unknown. */
int FUN_001a3ac0(u32 first, u32 *out, u32 mode, u32 fourth) /* derived name */
{
    if (!out) {
        return 0x80d30000;
    }
    *out = 0;
    switch (mode) {
    case 1:
    case 2:
        break;
    case 4:
        *out = 2;
        break;
    case 5:
        *out = 4;
        break;
    case 6:
        *out = 0x40;
        break;
    case 7:
    case 10:
        *out = (fourth == 1) << 12 | (first == 1) << 13;
        break;
    case 8:
    case 11:
        *out = (fourth == 1) << 12 | (first == 1) << 13 | 0x20;
        break;
    case 9:
    case 12:
        *out = (fourth == 1) << 12 | (first == 1) << 13 | 0x10;
        break;
    default:
        return 0x80d30000;
    }
    return 0;
}
