/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include "tlg_types.h"
#include "tlg_sce_surface.h"

/* derived names: the size of a surface's level and of n of them: refuses a
 * null record with 0x80d30000, fills a 0x30-byte parameter block from the
 * record and the level (FUN_001adf20), clears a 0x38-byte result, refuses a
 * level past the last one (bits 13 to 23 of +0x20), measures the surface
 * (FUN_001a44e0, its result not read) and stores the level count times the
 * size (+0x10 of the result) and the size; returns 0. FUN_001aecb0
 * is the same over FUN_001ae0b0's record, FUN_001aeb10 over FUN_001add40's
 * with the levels at +0xc. */
struct Surface001aebe0 { /* derived name */
    u8 unknown0[0x20];
    u32 unknown20; /* +0x20: the last level in bits 13 to 23 */
};

int FUN_001adf20(SurfaceParams001aebe0 *params, const Surface001aebe0 *surface,
                 u32 level); /* derived name */

int FUN_001aebe0(u64 *total, u64 *size, const Surface001aebe0 *surface,
                 u32 level) /* derived name */
{
    if (!surface)
        return 0x80d30000;
    SurfaceParams001aebe0 params;
    FUN_001adf20(&params, surface, level);
    SurfaceInfo001aebe0 info = {};
    if (level >= ((surface->unknown20 >> 13) & 0x7ff) + 1)
        return 0x80d30000;
    FUN_001a44e0(&info, &params);
    u64 levelSize = info.size;
    if (total)
        *total = (u64)level * levelSize;
    if (size)
        *size = levelSize;
    return 0;
}

struct Surface001aecb0 { /* derived name */
    u8 unknown0[0x20];
    u32 unknown20; /* +0x20: the last level in bits 13 to 23 */
};

struct Surface001aeb10 { /* derived name */
    u8 unknown0[0xc];
    u32 unknownc; /* +0xc: the last level in bits 13 to 23 */
};

int FUN_001ae0b0(SurfaceParams001aebe0 *params, const Surface001aecb0 *surface,
                 u32 level); /* derived name */
int FUN_001add40(SurfaceParams001aebe0 *params, const Surface001aeb10 *surface,
                 u32 level); /* derived name */

int FUN_001aecb0(u64 *total, u64 *size, const Surface001aecb0 *surface,
                 u32 level) /* derived name */
{
    if (!surface)
        return 0x80d30000;
    SurfaceParams001aebe0 params;
    FUN_001ae0b0(&params, surface, level);
    SurfaceInfo001aebe0 info = {};
    if (level >= ((surface->unknown20 >> 13) & 0x7ff) + 1)
        return 0x80d30000;
    FUN_001a44e0(&info, &params);
    u64 levelSize = info.size;
    if (total)
        *total = (u64)level * levelSize;
    if (size)
        *size = levelSize;
    return 0;
}

int FUN_001aeb10(u64 *total, u64 *size, const Surface001aeb10 *surface,
                 u32 level) /* derived name */
{
    if (!surface)
        return 0x80d30000;
    SurfaceParams001aebe0 params;
    FUN_001add40(&params, surface, level);
    SurfaceInfo001aebe0 info = {};
    if (level >= ((surface->unknownc >> 13) & 0x7ff) + 1)
        return 0x80d30000;
    FUN_001a44e0(&info, &params);
    u64 levelSize = info.size;
    if (total)
        *total = (u64)level * levelSize;
    if (size)
        *size = levelSize;
    return 0;
}
