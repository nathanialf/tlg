/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_memory.h"

/* derived names: a record of tag 9: FUN_013bcc20 starts it, then a byte and
 * two 64-bit values (big-endian); a buffer that came out full
 * is handed to FUN_00dca5c0 */
// NONMATCHING: 6/98 (365 bytes, base 382): the swaps' operations are the base's (a 32-bit
// `bswap` of the low half, shifts and masks of the high half, the ors in the base's tree,
// each swap after its test), the schedule not: the base copies the value four times, then
// shifts, masks and ors each as a group (0xff000000 held in r8d for both swaps); the low
// half's operand first in the source gave 58/98 with the copies in the base's other order
/* the block's address and its size, each written as a 64-bit value; declared once, with this
 * signature, in tlg_hks_memory.h (round 1419E) */
void FUN_00dcaee0(Writer00dcaee0 *writer, u64 address, int kind, u64 size) /* derived name */
{
    FUN_013bcc20(writer, 9);
    writer->buffer->write(static_cast<u8>(kind));
    writer->buffer->write(address);
    writer->buffer->write(size);
    if (writer->buffer->full)
        FUN_00dca5c0(writer, 0);
}
