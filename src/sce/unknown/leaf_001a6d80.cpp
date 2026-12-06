/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include "tlg_types.h"

/* derived names: FUN_001a6c50's sibling over another descriptor. With no
 * output it returns 0x80d30000; otherwise it passes its two values with the
 * byte count of the 16-bit field at +0x3c (rounded up from bits), whether
 * the surface is linear and whether it is the wide kind (bit 31 of the word
 * at +0x10) to FUN_001a6a60, stores the result and returns 0. In the
 * console's Neo mode (FUN_012fcfd0() == 1) linear is the 2-bit field at bit
 * 29 equal to 1, otherwise bit 19. The field masks' widths are the bytes':
 * the kind's compare and the bit 19 test are 64-bit (`cmp rdx`, the
 * and-then-shift of a zero-extended test), the bit 31 test 32-bit. */
static const u64 kKindMask = 0x60000000; /* derived name: bits 29 and 30 */
static const u64 kKindShift = 29;
static const u64 kTiledMask = 0x80000;   /* derived name: bit 19 */
static const u32 kWideMask = 0x80000000; /* derived name: bit 31 */

struct Descriptor001a6d80 { /* derived name */
    u8 unknown0[0x10];
    u32 flags;
    u8 unknown14[0x28];
    u16 bitsPerElement;
};

int FUN_012fcfd0();                                                /* derived name */
u32 FUN_001a6a60(u32 x, u32 pitch, u32 y, bool linear, bool wide); /* derived name */

int FUN_001a6d80(u32 *out, const Descriptor001a6d80 *descriptor, u32 x, u32 y) /* derived name */
{
    if (!out)
        return 0x80d30000;
    const u32 bytes = (descriptor->bitsPerElement + 7) >> 3;
    const int mode = FUN_012fcfd0();
    const u32 flags = descriptor->flags;
    const bool linear =
        mode == 1 ? ((flags & kKindMask) >> kKindShift) == 1 : (flags & kTiledMask) != 0;
    *out = FUN_001a6a60(x, bytes, y, linear, (flags & kWideMask) != 0);
    return 0;
}
