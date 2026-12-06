/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include "tlg_types.h"

/* derived names: the size and alignment of a buffer of four bytes per 8x8
 * tile over a target, the target's descriptor as FUN_001a6c50 reads it. The
 * count for the kind in bits 8 to 12 of +0x2c (FUN_001a6f50) scales the
 * block: 64 by 64 when bit 0 of +0x28 is set, else the widest power of two
 * from 512 by 1 that halves while it exceeds twice its height times the
 * count, both times 8 (the height also times the count). Refuses a null
 * descriptor with 0x80d30000 and a block side not a power of two with
 * 0x80d30001. The pitch (bits 0 to 10 of +0x18 plus one, times 8) and the
 * height (+0x32) are rounded up to the block; the size, for the slices
 * (bits 13 to 23 of +0x20 plus one), is rounded up to the count times 2048,
 * the alignment is the count times 256, and the rounded pitch and height
 * are stored; each output only when asked. Returns 0. */
struct Target001a6330 { /* derived name */
    u8 unknown0[0x18];
    u32 unknown18; /* +0x18: bits 0 to 10, the pitch in eights less one */
    u32 unknown1c;
    u32 unknown20; /* +0x20: bits 13 to 23, the slices less one */
    u32 unknown24;
    u32 unknown28; /* +0x28: bit 0 */
    u32 unknown2c; /* +0x2c: bits 8 to 12, a kind */
    u16 unknown30;
    u16 height; /* +0x32 */
};

int FUN_001a6f50(int kind);        /* derived name */
bool FUN_001a6f10(unsigned value); /* derived name */

// NONMATCHING: 77/108, 365 B for 363: the size's product (the base slices x height x pitch, then
// `shl 5; shr 9`; the build slices x pitch x height and one bextr) and its registers; the loop and roundings match
int FUN_001a6330(u64 *size, u32 *alignment, u32 *pitchOut, u32 *heightOut,
                 const Target001a6330 *target) /* derived name */
{
    if (!target)
        return 0x80d30000;
    u32 count = FUN_001a6f50((target->unknown2c >> 8) & 0x1f);
    u32 pitch = ((target->unknown18 & 0x7ff) + 1) * 8;
    u32 height = target->height;
    u32 slices = ((target->unknown20 >> 13) & 0x7ff) + 1;
    u32 width = 64;
    u32 rows = 64;
    if (!(target->unknown28 & 1)) {
        u32 nextWidth = 512;
        u32 nextRows = 1;
        do {
            width = nextWidth;
            rows = nextRows;
            if (width & 1)
                break;
            nextWidth = width >> 1;
            nextRows = rows * 2;
        } while (width > nextRows * count);
        width *= 8;
        rows = rows * count * 8;
    }
    if (!FUN_001a6f10(width) || !FUN_001a6f10(rows))
        return 0x80d30001;
    pitch = (pitch + (width - 1)) & ~(width - 1);
    height = (height + (rows - 1)) & ~(rows - 1);
    if (size) {
        u64 align = (u64)count * 2048;
        u64 bytes = (u64)slices * height * pitch * 32 / 512;
        *size = (bytes + align - 1) & ~(align - 1);
    }
    if (alignment)
        *alignment = count * 256;
    if (pitchOut)
        *pitchOut = pitch;
    if (heightOut)
        *heightOut = height;
    return 0;
}
