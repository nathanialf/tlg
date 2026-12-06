/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include "tlg_types.h"
#include "tlg_sce_surface.h"

/* derived names: a texture's eight words, two traced: the type in bits 28
 * to 31 of +0xc (0xa a volume, 0xb a cube, 0xe and on one level only) with
 * the last level in bits 16 to 19, the last slice in bits 0 to 12 of +0x10
 * and the pitch less one in bits 13 to 26 */
struct Texture001ae3f0 { /* derived name */
    u32 unknown0[3];
    u32 word3; /* +0xc */
    u32 word4; /* +0x10 */
    u32 unknown14[3];
};

int FUN_001ada10(SurfaceParams001aebe0 *params, const Texture001ae3f0 *texture, u32 unknown2,
                 u32 unknown3); /* derived name */
u32 FUN_001a6ee0(u32 value);    /* derived name: leaf_001a6ee0.cpp */

/* derived names: the bytes of every level of a texture and the largest
 * alignment among them: the parameter block of level 0 (FUN_001ada10), then
 * for each level the block with the dimensions halved (none below 1), the
 * pitch and the level, measured (FUN_001a44e0) and its size times the slices
 * (six faces each for a cube, one for a volume, rounded up to a power of
 * two with bit 12 of the flags) added; stops after the last level or the
 * first level of one element. Refuses a null pointer, and a level deeper
 * than 1 without bit 5 of the flags, with 0x80d30000; returns
 * FUN_001a44e0's error, or 0. */
// NONMATCHING: 59/140, 549 bytes both: registers (the base keeps the texture in rbx and
// spills the level count, the slices in r15) and the level counted from 1 here (`lea ecx,
// [r14 - 1]`) where the base counts from 0 (r12); the three compares at the loop's end and
// the level count's cmov are the base's.
int FUN_001ae3f0(u64 *size, u32 *alignment, const Texture001ae3f0 *texture) /* derived name */
{
    if (!size || !alignment || !texture)
        return 0x80d30000;
    SurfaceParams001aebe0 base;
    FUN_001ada10(&base, texture, 0, 0);
    *size = 0;
    *alignment = 1;
    SurfaceParams001aebe0 params = base;
    u64 slices = (texture->word3 & 0xf0000000) == 0xa0000000 ? 1 : (texture->word4 & 0x1fff) + 1;
    u32 type = texture->word3 >> 28;
    u64 count = type == 0xb ? slices * 6 : (type == 0xa ? 1 : slices);
    u32 lastLevel = (texture->word3 >> 16) & 0xf;
    u32 levels = type >= 0xe ? 1 : lastLevel + 1;
    if (base.flags & 0x1000)
        count = FUN_001a6ee0(count);
    u32 level = 0;
    do {
        u32 width = base.width >> level;
        params.width = width ? width : 1;
        u32 height = base.height >> level;
        params.height = height ? height : 1;
        u32 depth = base.depth >> level;
        params.depth = depth ? depth : 1;
        params.pitch = ((texture->word4 >> 13) & 0x3fff) + 1;
        params.level = level;
        if (params.depth != 1 && !(params.flags & 0x20))
            return 0x80d30000;
        SurfaceInfo001aebe0 info = {};
        int result = FUN_001a44e0(&info, &params);
        if (result != 0)
            return result;
        *size += info.size * count;
        *alignment = *alignment < info.alignment ? info.alignment : *alignment;
        bool larger = params.width != 1 || params.height != 1 || params.depth != 1;
        if (++level >= levels || !larger)
            break;
    } while (true);
    return 0;
}
