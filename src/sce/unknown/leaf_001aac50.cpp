/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include "tlg_types.h"

/* derived names: slot 8 of the vtable at 0x16ae1c0: the byte offset of the
 * element (x, y, z), with the element size at +0x24, the width at +0x18 and
 * the height at +0x1c, stored to the output; returns 0. Class and method
 * unknown. */
struct Object001aac50 { /* derived name */
    u8 unknown0[0x18];
    u32 width;  /* derived name */
    u32 height; /* derived name */
    u8 unknown20[4];
    u32 elementSize; /* derived name */
};

/* The three terms are computed before they are summed: the first sum comes
 * after z's product in the IR, so two-address ties the last sum to it
 * (`add rdx, rdi`, 0x1aac75). */
int FUN_001aac50(const Object001aac50 *self, u64 *offset, u32 x, u32 y, u32 z) /* derived name */
{
    const u32 rowPitch = self->width * self->elementSize;
    const u64 rowOffset = static_cast<u64>(rowPitch) * y;
    const u32 columnOffset = self->elementSize * x;
    const u64 sliceOffset = static_cast<u64>(rowPitch * self->height) * z;
    *offset = rowOffset + columnOffset + sliceOffset;
    return 0;
}
