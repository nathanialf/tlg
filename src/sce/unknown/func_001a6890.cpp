/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include "tlg_game_format012fd300.h"
#include "tlg_game_gnm.h"
#include "tlg_types.h"

int FUN_001a7000(int kind);             /* derived name */
bool FUN_001a7040(u32 value);           /* derived name */
int FUN_001a7060(u32 *out, u32 format); /* derived name */
int FUN_001a7090(u32 *out, u32 format); /* derived name */
int FUN_001a70f0(u32 *out, u32 format); /* derived name */
int FUN_001a7120(u32 *out, u32 format); /* derived name */

/* derived names: a render target's size and alignment: a slice's bytes
 * (its tile count + 1 times 64 elements of the format's bytes, times the
 * fragments) in 256-byte blocks, rounded up to 0x1000 blocks unless it is a
 * multiple of the alignment, times the slices; the alignment 0x2000 shifted
 * by FUN_001a72f0's bits for the tile mode, the format's bits and the
 * fragments. 0x80d30000 without a target or for a tile mode whose kind
 * FUN_001a7040 refuses, a reader's status otherwise. */
// NONMATCHING: 108/117, 413 bytes as the base: the bits kept as read and the alignment's shift made after
// FUN_001a7000 gives the base's end; the blocks before the alignment give its `shr` before the `shl` (round
// 2082S); left: registers: the size pointer in rdi (base rsi) and the product's destination (`imul rsi, rax`,
// base `imul rax, rcx`: the IR's `mul` has the select first, the slices' zext second, as the base must too).
int FUN_001a6890(u64 *size, u32 *align, const RenderTarget0149a070 *target) /* derived name */
{
    if (!target)
        return 0x80d30000;
    const u32 tileMode = target->attributes & 0x1f;
    Format012fd300 format;
    format.asInt = FUN_012fbf10(target);
    const u32 bitsPerElement = FUN_012fd300(&format);
    const u32 fragments = 1u << ((target->attributes >> 15) & 3);
    const u32 bytesPerElement = target->bytesPerElement();
    const u32 sliceBytes = (((target->slice & 0x3fffff) + 1) * 64 * bytesPerElement)
                           << ((target->attributes >> 15) & 3);
    const u32 slices = ((target->view >> 13) & 0x7ff) + 1;
    u32 kind;
    int status = FUN_001a7090(&kind, tileMode);
    if (status != 0)
        return status;
    if (!FUN_001a7040(kind))
        return 0x80d30000;
    u32 tileShift;
    status = FUN_001a70f0(&tileShift, tileMode);
    if (status != 0)
        return status;
    u32 shift;
    status = FUN_001a7120(&shift, tileMode);
    if (status != 0)
        return status;
    u32 bankBits;
    status = FUN_001a72f0(&bankBits, tileMode, bitsPerElement, fragments);
    if (status != 0)
        return status;
    const u32 bits = bankBits;
    u32 mode;
    status = FUN_001a7060(&mode, tileMode);
    if (status != 0)
        return status;
    FUN_001a7000(kind);
    const u64 blocks = (sliceBytes + 0xff) >> 8;
    const u32 alignment = 0x2000u << bits;
    if (size)
        *size = slices * ((blocks & (alignment - 1)) == 0 ? blocks : (blocks + 0xfff) & ~0xfffull);
    if (align)
        *align = alignment;
    return 0;
}
