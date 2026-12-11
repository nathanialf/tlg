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

// NONMATCHING: 9/14, 44 bytes of 44 (round 1715E). The slice pitch written inside the sum (no
// local) puts its product behind y's in the IR, so the row pitch dies at it and the height's
// load stays folded (0x1aac65); each product's and sum's tied operand is the one defined later
// before two-address (TwoAddressInstructionPass.cpp isProfitableToCommute: LastDefC > LastDefB),
// which this operand order gives for `add rdx, rcx` (0x1aac6c) and for z (0x1aac6f). Left: the
// base forms z's zero extension before the first sum and ties the last sum to the first
// (`add rdx, rdi`, 0x1aac75): the first sum is defined after z's product in the selection order.
int FUN_001aac50(const Object001aac50 *self, u64 *offset, u32 x, u32 y, u32 z) /* derived name */
{
    u32 rowPitch = self->width * self->elementSize;
    *offset = static_cast<u64>(rowPitch) * y + self->elementSize * x +
              static_cast<u64>(rowPitch * self->height) * z;
    return 0;
}
