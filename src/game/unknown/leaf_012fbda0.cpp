/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

/* the channel order of a data format (leaf_012fd3e0.cpp) */
bool FUN_012fd3e0(u32 dataFormat, int *channelOrder);

/* derived names: a render target's description: the colour register at +0x10 (the format in
 * bits 2 to 6, the number type in bits 8 to 10, the channel order in bits 11 and 12, the blend
 * clamp in bit 15, the blend bypass in bit 16 and the round mode in bit 18) */
struct Target012fbda0 { /* derived name */
    u8 unknown0[0x10];
    u32 colorInfo; /* +0x10 */
};

/* derived name: whether a data format's surface format can be a render target's: from 1 to
 * 22 other than 13 and 15, 8 and 9 not with channel type 9 */
static inline bool isTargetSurfaceFormat(u32 dataFormat)
{
    const u32 surfaceFormat = dataFormat & 0xff;
    if (surfaceFormat < 1 || surfaceFormat > 22)
        return false;
    switch (surfaceFormat) {
    case 8:
    case 9:
        if ((dataFormat >> 8 & 0xf) == 9)
            return false;
        break;
    case 13:
    case 15:
        return false;
    default:
        break;
    }
    return true;
}

/* derived name: the register's format field for a data format, 0 when the format cannot be a
 * target's: a surface format that can, a channel type 0, 1, 4, 5, 7 or 9, and channels in one
 * of the orders */
static inline u32 targetFormatField(u32 dataFormat)
{
    if (!isTargetSurfaceFormat(dataFormat))
        return 0;
    switch (dataFormat >> 8 & 0xf) {
    case 0:
    case 1:
    case 4:
    case 5:
    case 7:
    case 9:
        break;
    default:
        return 0;
    }
    if (!FUN_012fd3e0(dataFormat, 0))
        return 0;
    return (dataFormat & 0x1f) << 2;
}

/* derived name: the number type the register takes for a channel type */
static inline u32 numberTypeOf(u32 channelType)
{
    switch (channelType) {
    case 1:
        return 1;
    case 4:
        return 4;
    case 5:
        return 5;
    case 7:
        return 7;
    case 9:
        return 6;
    default:
        return 0;
    }
}

/* derived name: sets the target's colour register from a data format: the number type of the
 * format's channel type, the channel order, the surface format when the format can be a
 * target's (else 0), the blend bypassed for the integer types (4 and 5), clamped for the
 * normalized ones (0, 1 and 6) and the round mode set for the others */
// NONMATCHING: 97/114 at 355 bytes against 354: the association of the register's last `or`s
// only. The base joins (register & mask | format) first and the number type to that, then the
// four other fields (0x12fbea1 to 0x12fbed8); this joins the number type and the format first
// and the masked register to them. The three statements below already keep the four later
// fields a chain of their own (the dead stores give the first sums a second use until late).
void FUN_012fbda0(Target012fbda0 *self, u32 dataFormat) /* derived name */
{
    const u32 numberType = numberTypeOf(dataFormat >> 8 & 0xf);
    bool normalized;
    switch (numberType) {
    case 0:
    case 1:
    case 6:
        normalized = true;
        break;
    default:
        normalized = false;
        break;
    }
    const u32 roundMode = normalized ? 0 : 1;
    const bool integer = numberType == 4 || numberType == 5;
    int channelOrder;
    FUN_012fd3e0(dataFormat, &channelOrder);
    const u32 format = targetFormatField(dataFormat);
    self->colorInfo = (self->colorInfo & ~0x7cu) | format;
    self->colorInfo = (self->colorInfo & ~0x700u) | (numberType & 7) << 8;
    self->colorInfo = (self->colorInfo & ~0x59800u) | (channelOrder & 3) << 11 |
                      (!integer && normalized) << 15 | integer << 16 | roundMode << 18;
}
