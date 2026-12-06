/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include "tlg_types.h"
#include "tlg_game_format012fd300.h"
#include "tlg_game_gnm.h"
#include "tlg_sce_object001a44b0.h"
#include "tlg_sce_surface.h"

/* derived names: fills the parameter block of a depth target's stencil
 * surface at a slice, as FUN_001adf20 does its depth surface: the format word
 * is the stencil format's (FUN_012fd220 of bit 0 of the second word and 7),
 * the swizzle byte FUN_012fdd90's, the pitch 0 and the flags of kind 5;
 * then measures the surface (FUN_001a44e0) and rewrites the tile mode for the
 * measured array mode (FUN_001a4350, +0x18 of the result). Returns the first
 * error or FUN_001a4350's result. */
int FUN_001ae0b0(SurfaceParams001aebe0 *params, const DepthRenderTarget01499280 *target,
                 u32 slice) /* derived name */
{
    if (!target)
        return 0x80d30000;
    if (slice > ((target->sliceView >> 13) & 0x7ff))
        return 0x80d30000;
    params->tileMode = (target->word0 >> 20) & 7;
    params->unknown4 = FUN_012fd770(target);
    Format012fd300 format = FUN_012fd220(target->word4 & 1, 7);
    params->bits = FUN_012fd320(&format) / FUN_012fd360(&format);
    params->compressed = FUN_012fd360(&format) > 1;
    params->unknown2d = FUN_012fdd90(target);
    u32 size = target->word30; /* the width in the low half, the height in the high */
    params->width = size & 0xffff;
    params->height = size >> 16;
    params->depth = 1;
    params->fragments = 1 << ((target->word0 >> 2) & 3);
    params->pitch = 0;
    params->level = 0;
    params->slice = slice;
    int result = FUN_001a3ac0(params->unknown4, &params->flags, 5, 0);
    if (params->unknown4 == 1)
        params->flags |= 0x2000;
    if (result != 0)
        return result;
    SurfaceInfo001aebe0 info = {};
    result = FUN_001a44e0(&info, params);
    if (result != 0)
        return result;
    return FUN_001a4350(params->unknown4, &params->tileMode, params->tileMode, info.unknown18);
}
