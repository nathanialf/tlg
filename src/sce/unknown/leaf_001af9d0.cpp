/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include "tlg_sce_object001af9d0.h"
#include "tlg_types.h"

/* derived names: returns the first 16-byte entry of the array at +0x58 whose
 * byte at +0x3 is the key, of as many as the byte at +0x28 counts, or null;
 * called twice by FUN_0131e850. Class and method unknown. */
// NONMATCHING: LoopStrengthReduce's choice: the base walks a pointer to the key byte
// (+0x3) and rebuilds the entry from the index at the exit (`shl rsi, 4; add r8,
// rsi`), where this walks one pointer to the entry and returns it.
Entry001af9d0 *FUN_001af9d0(const Object001af9d0 *self, u8 key) /* derived name */
{
    for (int i = 0; i < self->unknown28; i++)
        if (self->unknown58[i].unknown3 == key)
            return &self->unknown58[i];
    return 0;
}
