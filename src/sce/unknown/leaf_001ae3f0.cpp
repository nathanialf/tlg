/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include "tlg_types.h"
#include "tlg_sce_surface.h"

/* derived names: a texture's eight words, two traced: the type in bits 28
 * to 31 of +0xc (0xa a volume, 0xb a cube, 0xe and on one level only) with
 * the last level in bits 16 to 19, the last slice in bits 0 to 12 of +0x10
 * and the pitch less one in bits 13 to 26; bit 25 of +0xc rounds the slices up
 * to a power of two (FUN_001ae8e0) */
struct Texture001ae3f0 { /* derived name */
    u32 unknown0[2];
    u32 word2; /* +0x8: the width less one in bits 0 to 13, the height less one in 14 to 27 */
    u32 word3; /* +0xc */
    u32 word4; /* +0x10 */
    u32 unknown14[3];
};

int FUN_001ada10(SurfaceParams001aebe0 *params, const Texture001ae3f0 *texture, u32 unknown2,
                 u32 unknown3);    /* derived name */
u32 FUN_001a6ee0(u32 value);       /* derived name: leaf_001a6ee0.cpp */
bool FUN_001a6f10(unsigned value); /* derived name: a power of two */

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

/* derived names: the bytes of every level of a texture packed, with no
 * measure: per level the dimensions halved (none below 1), the bits of an
 * element a power of two up to 128, a block compressed format counted in
 * blocks (1 bit a block of 8 across of 8 bits, 4 and 8 bits a block of 4 by
 * 4, 16 bits one element), the bytes of the level's fragments rounded up
 * times the slices added and an alignment of 1 kept; the same refusals and
 * the same stop as FUN_001ae3f0. */
// NONMATCHING: 22/238, 901 of 690 bytes (round 1362B): the loop is unswitched on `compressed` here (two copies); the base keeps
// one loop and tests the spilled byte each level. The base also reads the block's fragments, bits, flags and
// compressed byte right after `*alignment = 1`, before the texture's words, and counts the level from 0 in ebx
// (FUN_001ae3f0's residual). Round 1368B: the four reads moved above the slices: 17/242, 930 bytes, still
// unswitched (LoopUnswitch's size threshold admits this body; the base's loop holds more per level). Next: what
// the base's loop holds beyond this one (its instruction count per level against this copy's).
int FUN_001ae620(u64 *size, u32 *alignment, const Texture001ae3f0 *texture) /* derived name */
{
    if (!size || !alignment || !texture)
        return 0x80d30000;
    SurfaceParams001aebe0 base;
    FUN_001ada10(&base, texture, 0, 0);
    *size = 0;
    *alignment = 1;
    const u64 fragments = base.fragments;
    const u32 elementBits = base.bits;
    const u32 flags = base.flags;
    const bool compressed = base.compressed;
    u64 slices = (texture->word3 & 0xf0000000) == 0xa0000000 ? 1 : (texture->word4 & 0x1fff) + 1;
    u32 type = texture->word3 >> 28;
    u64 count = type == 0xb ? slices * 6 : (type == 0xa ? 1 : slices);
    u32 lastLevel = (texture->word3 >> 16) & 0xf;
    u32 levels = type >= 0xe ? 1 : lastLevel + 1;
    u32 level = 0;
    do {
        u32 width = base.width >> level;
        width = width ? width : 1;
        u32 height = base.height >> level;
        height = height ? height : 1;
        u32 depth = base.depth >> level;
        depth = depth ? depth : 1;
        if (depth != 1 && !(flags & 0x20))
            return 0x80d30000;
        if (!FUN_001a6f10(elementBits) || elementBits < 1 || elementBits > 128)
            return 0x80d30000;
        u64 columns = width;
        u64 rows = height;
        u32 bits = elementBits;
        if (compressed) {
            switch (elementBits) {
            case 1:
                columns = (columns + 7) / 8;
                columns = columns ? columns : 1;
                bits = 8;
                break;
            case 4:
            case 8:
                columns = (columns + 3) / 4;
                columns = columns ? columns : 1;
                rows = (rows + 3) / 4;
                rows = rows ? rows : 1;
                bits = elementBits * 16;
                break;
            case 16:
                break;
            default:
                return 0x80d30000;
            }
        }
        *size += (depth * fragments * columns * bits * rows + 7) / 8 * count;
        const u32 levelAlignment = 1;
        *alignment = *alignment < levelAlignment ? levelAlignment : *alignment;
        bool larger = width != 1 || height != 1 || depth != 1;
        if (++level >= levels || !larger)
            break;
    } while (true);
    return 0;
}

/* derived names: the byte offset of a slice of a level of a texture and the
 * level's size: 0x80d30000 for no texture, a level past the last (none for
 * the types from 0xe) or a slice past the slices (six faces each for a cube,
 * one for a volume, rounded up to a power of two with bit 25 of +0xc); the
 * parameter block of the slice (FUN_001ada10), then for each level up to the
 * one asked the dimensions from the texture's words halved (none below 1),
 * the pitch and the level measured (FUN_001a44e0, its result not read), the
 * earlier levels' sizes times the slices summed; the offset is that sum plus
 * the slice times the level's size. Returns 0. */
int FUN_001ae8e0(u64 *offset, u64 *size, const Texture001ae3f0 *texture, u32 level,
                 u32 slice) /* derived name */
{
    if (!texture)
        return 0x80d30000;
    const u32 type = texture->word3 >> 28;
    const u32 lastLevel = type >= 0xe ? 0 : (texture->word3 >> 16) & 0xf;
    if (level > lastLevel)
        return 0x80d30000;
    const u32 word2 = texture->word2;
    const u32 depth = type == 0xa ? (texture->word4 & 0x1fff) + 1 : 1;
    SurfaceParams001aebe0 params;
    FUN_001ada10(&params, texture, 0, slice);
    SurfaceInfo001aebe0 info = {};
    u32 slices = (texture->word3 & 0xf0000000) == 0xa0000000 ? 1 : (texture->word4 & 0x1fff) + 1;
    u32 count = type == 0xb ? slices * 6 : (type == 0xa ? 1 : slices);
    if (texture->word3 & 0x2000000)
        count = FUN_001a6ee0(count);
    if (slice >= count)
        return 0x80d30000;
    u32 height = (word2 >> 14) & 0x3fff; /* stored less one */
    u32 width = word2 & 0x3fff;
    ++width;
    ++height;
    u64 total = 0;
    u64 levelSize = 0;
    for (u32 l = 0; l <= level; ++l) {
        total += levelSize * count;
        const u32 levelWidth = width >> l;
        params.width = levelWidth ? levelWidth : 1;
        const u32 levelHeight = height >> l;
        params.height = levelHeight ? levelHeight : 1;
        const u32 levelDepth = depth >> l;
        params.depth = levelDepth ? levelDepth : 1;
        params.pitch = ((texture->word4 >> 13) & 0x3fff) + 1;
        params.level = l;
        FUN_001a44e0(&info, &params);
        levelSize = info.size;
    }
    if (offset)
        *offset = (u64)slice * levelSize + total;
    if (size)
        *size = levelSize;
    return 0;
}
