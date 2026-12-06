/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include "tlg_types.h"

/* derived names: the bytes of a surface from its parameter block, without
 * FUN_001a44e0: the bits of an element (a power of two of 1 to 128) times
 * the width, the height, the depth and the count, rounded up to bytes; a
 * compressed surface counts blocks: eight elements of 1 bit across, or four
 * by four of 4 or 8 bits, a dimension of 0 counting one block, and 16 bits
 * as they are. Stores the size and an alignment of 1. Refuses a null
 * pointer, a block whose word at +0x10 is not 1 unless bit 5 of the byte at
 * +0x24 is set (as FUN_001ae240 does), or any other element with 0x80d30000;
 * returns 0. */
struct SurfaceParams001ae2e0 { /* derived name: twelve words */
    u32 unknown0[2];
    u32 width;  /* +0x8 */
    u32 height; /* +0xc */
    u32 depth;  /* +0x10 */
    u32 count;  /* +0x14 */
    u32 unknown18[3];
    u8 unknown24; /* +0x24: bit 5 */
    u8 unknown25[3];
    u32 bits;      /* +0x28: the bits of an element */
    u8 compressed; /* +0x2c */
    u8 unknown2d[3];
};

bool FUN_001a6f10(unsigned value); /* derived name */

// NONMATCHING: FUN_001ae2e0 63/81, 269 B for 269 (round 1122D): scheduling only: the base shifts the bits (`shl r13d, 4`)
// between the width's add and its shift in the 4 and 8 arm, the build after the height; the base loads the depth and the
// count both before the product (`mov edx, [rbx+0x10]; mov esi, [rbx+0x14]`), the build interleaves them with it
int FUN_001ae2e0(u64 *size, u32 *alignment, const SurfaceParams001ae2e0 *params) /* derived name */
{
    if (!size || !alignment || !params)
        return 0x80d30000;
    if (params->depth != 1 && !(params->unknown24 & 0x20))
        return 0x80d30000;
    u32 bits = params->bits;
    if (FUN_001a6f10(bits) && bits >= 1 && bits <= 128) {
        u64 width = params->width;
        u64 height = params->height;
        if (params->compressed) {
            switch (params->bits) {
            case 1:
                width = (width + 7) / 8;
                if (width == 0)
                    width = 1;
                bits = 8;
                break;
            case 4:
            case 8:
                width = (width + 3) / 4;
                if (width == 0)
                    width = 1;
                height = (height + 3) / 4;
                if (height == 0)
                    height = 1;
                bits *= 16;
                break;
            case 16:
                break;
            default:
                return 0x80d30000;
            }
        }
        *size = ((u64)bits * width * height * params->depth * params->count + 7) / 8;
        *alignment = 1;
        return 0;
    }
    return 0x80d30000;
}
