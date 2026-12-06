/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include "tlg_types.h"
#include "tlg_format_table.h"
#include "tlg_sce_object001a44b0.h"

/* derived name: the format of the same kind as `format` whose field of bits
 * 2 to 5 is `wanted` (the jump tables at 0x14d2c44, 0x14d2c58 and 0x14d2c88;
 * kinds 1 and 4 map `wanted` by one list, written twice) */
int FUN_001a4350(Object001a44b0 *unused, Object001a44b0 *out, u32 format,
                 u32 wanted) /* derived name */
{
    if (!out)
        return 0x80d30000;
    u32 field;
    int result = FUN_001a7090(&field, format);
    if (result != 0)
        return result;
    if (field == wanted) {
        out->format = format;
        return 0;
    }
    u32 kind;
    result = FUN_001a7060(&kind, format);
    if (result != 0)
        return result;
    switch (kind) {
    case 0:
        if (wanted == 2) {
            out->format = 9;
            return 0;
        }
        break;
    case 1:
        switch (wanted) {
        case 2:
            out->format = 13;
            return 0;
        case 3:
            out->format = 19;
            return 0;
        case 4:
            out->format = 14;
            return 0;
        case 5:
            out->format = 16;
            return 0;
        case 6:
            out->format = 17;
            return 0;
        case 7:
            out->format = 20;
            return 0;
        case 11:
            out->format = 18;
            return 0;
        case 12:
            out->format = 15;
            return 0;
        case 13:
            out->format = 21;
            return 0;
        }
        break;
    case 2:
        out->format = 5;
        return 0;
    case 4:
        switch (wanted) {
        case 2:
            out->format = 13;
            return 0;
        case 3:
            out->format = 19;
            return 0;
        case 4:
            out->format = 14;
            return 0;
        case 5:
            out->format = 16;
            return 0;
        case 6:
            out->format = 17;
            return 0;
        case 7:
            out->format = 20;
            return 0;
        case 11:
            out->format = 18;
            return 0;
        case 12:
            out->format = 15;
            return 0;
        case 13:
            out->format = 21;
            return 0;
        }
        break;
    }
    return 0x80d30000;
}
