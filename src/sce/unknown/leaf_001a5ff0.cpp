/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_game_format012fd300.h"
#include "tlg_game_gnm.h"
#include "tlg_sce_surface.h"

/* derived names: the fmask's data format word for its samples' and
 * fragments' log2 (leaf_012fd240.cpp), whether the alternate swizzle is set
 * (leaf_012fc090.cpp) and the fmask address's swizzle bits (leaf_012fc460.cpp) */
u32 FUN_012fd240(int first, int second);
u32 FUN_012fc090(const RenderTarget0149a070 *target);
u8 FUN_012fc460(const RenderTarget0149a070 *target);

/* derived names: measures a render target's fmask surface: the parameter
 * block holds the fmask's tile mode, the alternate swizzle, the width from
 * the pitch's tile count (eight elements a tile), the height from the high
 * half of the word at +0x3c, a depth and fragment count of 1, flags 0x40
 * (with 0x2000 for the alternate swizzle), the fmask format's bits per
 * element, whether it is compressed and the fmask's swizzle bits;
 * FUN_001a44e0 fills the result, and the size times the slices of the
 * view, the alignment, the pitch and the height are stored where asked.
 * Returns 0x80d30000 for no target, else FUN_001a44e0's result. */
int FUN_001a5ff0(u64 *size, u32 *alignment, u32 *pitch, u32 *height,
                 const RenderTarget0149a070 *target) /* derived name */
{
    if (!target)
        return 0x80d30000;
    const u32 width = ((target->pitch & 0x7ff) + 1) * 8;
    const u32 view = target->view;
    const u32 rows = target->word3c >> 16;
    Format012fd300 format;
    format.asInt = FUN_012fd240((target->attributes >> 12) & 7, (target->attributes >> 15) & 3);
    const u32 tileMode = (target->attributes >> 5) & 0x1f;
    SurfaceParams001aebe0 params;
    memset(&params, 0, sizeof(params));
    params.unknown4 = FUN_012fc090(target);
    params.bits = FUN_012fd320(&format) / FUN_012fd360(&format);
    params.compressed = FUN_012fd360(&format) > 1;
    params.unknown2d = FUN_012fc460(target);
    params.height = rows;
    params.tileMode = tileMode;
    params.width = width;
    params.depth = 1;
    params.fragments = 1;
    params.pitch = 0;
    params.level = 0;
    params.slice = 0;
    params.flags = (FUN_012fc090(target) == 1) << 13 | 0x40;
    SurfaceInfo001aebe0 info = {};
    int result = FUN_001a44e0(&info, &params);
    if (size)
        *size = (u64)(((view >> 13) & 0x7ff) + 1) * info.size;
    if (alignment)
        *alignment = info.alignment;
    if (pitch)
        *pitch = info.pitch;
    if (height)
        *height = info.height;
    return result;
}
