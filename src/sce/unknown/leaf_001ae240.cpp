/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include "tlg_types.h"

/* derived names: measures a surface from its parameter block (FUN_001a44e0,
 * as FUN_001aebe0 does) and stores the size (+0x10 of the result) and the
 * word at +0x1c of the result. Refuses a null pointer with 0x80d30000, and
 * the same for a block whose word at +0x10 is not 1 unless bit 5 of the
 * byte at +0x24 is set; returns FUN_001a44e0's error, or 0. */
struct SurfaceParams001ae240 { /* derived name: twelve words, two traced */
    u32 unknown0[4];
    u32 unknown10; /* +0x10 */
    u32 unknown14[4];
    u8 unknown24; /* +0x24: bit 5 */
    u8 unknown25[0xb];
};

struct SurfaceInfo001ae240 { /* derived name */
    u8 unknown0[0x10];
    u64 size; /* +0x10 */
    u32 unknown18;
    u32 unknown1c; /* +0x1c */
    u8 unknown20[0x18];
};

int FUN_001a44e0(SurfaceInfo001ae240 *info, const SurfaceParams001ae240 *params); /* derived name */

int FUN_001ae240(u64 *size, u32 *value, const SurfaceParams001ae240 *params) /* derived name */
{
    if (!size || !value || !params)
        return 0x80d30000;
    if (params->unknown10 != 1 && !(params->unknown24 & 0x20))
        return 0x80d30000;
    SurfaceInfo001ae240 info = {};
    int result = FUN_001a44e0(&info, params);
    if (result != 0)
        return result;
    *size = info.size;
    *value = info.unknown1c;
    return 0;
}
