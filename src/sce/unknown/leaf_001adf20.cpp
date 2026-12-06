/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include "tlg_types.h"
#include "tlg_game_format012fd300.h"
#include "tlg_game_gnm.h"
#include "tlg_sce_object001a44b0.h"
#include "tlg_sce_surface.h"

/* derived names: fills the parameter block of a depth target's depth surface
 * at a slice: 0x80d30000 for no target or a slice past the last (bits 13 to
 * 23 of +0x20); the tile mode (bits 20 to 22 of the first word), the second
 * word (FUN_012fd770), the bits of an element and whether the format is
 * compressed from the depth format's format word (FUN_012fd1f0 of bits 0 and
 * 1), the swizzle byte (FUN_012fd9b0), the width and height (the halves of
 * +0x30), a depth of 1, the fragments (1 shifted by bits 2 and 3), the pitch
 * ((bits 0 to 10 of +0x18, plus 1) times 8), level 0 and the slice; the
 * flags of kind 4 (FUN_001a3ac0), bit 13 added when the second word is 1;
 * then measures the surface (FUN_001a44e0) and rewrites the tile mode for the
 * measured array mode (FUN_001a4350, +0x18 of the result). Returns the first
 * error or FUN_001a4350's result. */
int FUN_001adf20(SurfaceParams001aebe0 *params, const DepthRenderTarget01499280 *target,
                 u32 slice) /* derived name */
{
    if (!target)
        return 0x80d30000;
    if (slice > ((target->sliceView >> 13) & 0x7ff))
        return 0x80d30000;
    params->tileMode = (target->word0 >> 20) & 7;
    params->unknown4 = FUN_012fd770(target);
    Format012fd300 format = FUN_012fd1f0(target->word0 & 3);
    params->bits = FUN_012fd320(&format) / FUN_012fd360(&format);
    params->compressed = FUN_012fd360(&format) > 1;
    params->unknown2d = FUN_012fd9b0(target);
    u32 size = target->word30; /* the width in the low half, the height in the high */
    params->width = size & 0xffff;
    params->height = size >> 16;
    params->depth = 1;
    params->fragments = 1 << ((target->word0 >> 2) & 3);
    params->pitch = ((target->pitchView & 0x7ff) + 1) * 8;
    params->level = 0;
    params->slice = slice;
    int result = FUN_001a3ac0(params->unknown4, &params->flags, 4, 0);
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
