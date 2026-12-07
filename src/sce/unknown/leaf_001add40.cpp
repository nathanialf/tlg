/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include "tlg_types.h"
#include "tlg_format_table.h"
#include "tlg_game_format012fd300.h"
#include "tlg_game_gnm.h"
#include "tlg_sce_object001a44b0.h"
#include "tlg_sce_surface.h"

/* derived names: whether the alternate swizzle is set (leaf_012fc090.cpp) */
u32 FUN_012fc090(const RenderTarget0149a070 *target);

/* derived names: fills the parameter block of a render target's color
 * surface at a slice, as FUN_001adf20 does a depth target's: 0x80d30000 for
 * no target or a slice past the last (bits 13 to 23 of the view); the tile
 * mode (bits 0 to 4 of the attributes), the alternate swizzle
 * (FUN_012fc090), the bits of an element and whether the format is
 * compressed from the data format (FUN_012fbf10), the swizzle byte
 * (FUN_012fc1e0), the width and height (the halves of +0x3c), a depth of 1,
 * the fragments (1 shifted by bits 15 and 16 of the attributes), the pitch
 * ((bits 0 to 10 of +0x4, plus 1) times 8), level 0 and the slice; the
 * tile mode's kind (FUN_001a7060) chooses the flags of kind 1 or 2
 * (FUN_001a3ac0), bit 13 set or cleared from +0x18 and bit 28 of the color
 * info when the alternate swizzle is 1; then measures the surface
 * (FUN_001a44e0) and rewrites the tile mode for the measured array mode
 * (FUN_001a4350). Returns the first error or FUN_001a4350's result. */
// NONMATCHING: 84/125, 462 of 466 bytes (3 compiles): only bit 13's update differs: the base tests bit 28 of the
// color info as a dword `and` (`mov edx, 0x10000000; and edx, [rbx + 0x10]; je` to the `or`, the `and` falling
// through), this build as a byte (`test byte [rbx + 0x13], 0x10; jne`, the `or` falling through); the condition
// written either way round compiles the same. Next: what gives the `and` a second use (isel keeps AND32rm when the
// and node has another user), e.g. the bit read once into a value the function uses again. Measured (round
// 1372B): the masked word read into a u32 above the two checks makes both edges selects (`cmove` twice, 467 bytes);
// the base keeps the branches, so its read stays inside the second check's block.
int FUN_001add40(SurfaceParams001aebe0 *params, const RenderTarget0149a070 *target,
                 u32 slice) /* derived name */
{
    if (!target)
        return 0x80d30000;
    if (slice > ((target->view >> 13) & 0x7ff))
        return 0x80d30000;
    params->tileMode = target->attributes & 0x1f;
    params->unknown4 = FUN_012fc090(target);
    Format012fd300 format;
    format.asInt = FUN_012fbf10(target);
    params->bits = FUN_012fd320(&format) / FUN_012fd360(&format);
    params->compressed = FUN_012fd360(&format) > 1;
    params->unknown2d = FUN_012fc1e0(target);
    params->width = target->word3c & 0xffff; /* the width in the low half, the height in the high */
    params->height = target->word3c >> 16;
    params->depth = 1;
    params->fragments = 1 << ((target->attributes >> 15) & 3);
    params->pitch = ((target->pitch & 0x7ff) + 1) * 8;
    params->level = 0;
    params->slice = slice;
    u32 kind;
    int result = FUN_001a7060(&kind, target->attributes & 0x1f);
    if (result != 0)
        return result;
    result = FUN_001a3ac0(params->unknown4, &params->flags, kind == 0 ? 1 : 2, 0);
    if (params->unknown4 == 1) {
        u32 flags = params->flags;
        if ((target->word18 & 0x260) != 0x200 && (target->colorInfo & 0x10000000))
            flags &= ~0x2000;
        else
            flags |= 0x2000;
        params->flags = flags;
    }
    if (result != 0)
        return result;
    SurfaceInfo001aebe0 info = {};
    result = FUN_001a44e0(&info, params);
    if (result != 0)
        return result;
    return FUN_001a4350(params->unknown4, &params->tileMode, params->tileMode, info.unknown18);
}
