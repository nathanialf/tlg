/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_hks_profiler.h"

/* derived names: a record of tag 8, FUN_00dcaee0's twin (tag 9,
 * leaf_00dcaee0.cpp): FUN_013bcc20 starts it, then a byte and two 64-bit
 * values (big-endian); a buffer that came out full is handed to
 * FUN_00dca5c0 */
// NONMATCHING: FUN_00dcaee0's residual, byte for byte the same body but the tag (round 911E, 1 compile): the
// swaps' operations, the hoisted 0xff000000 and the second swap's two masks are the base's; the order is
// not: the base makes the four copies of the value, then the four shifts, the three masks and the ors,
// each as a group (0xdcb0d9 to 0xdcb124), this build each term in turn (shift, mask, or).
void FUN_00dcb060(Writer00dcaee0 *writer, u64 first, int kind, u64 second) /* derived name */
{
    FUN_013bcc20(writer, 8);
    writer->buffer->write(static_cast<u8>(kind));
    writer->buffer->write(first);
    writer->buffer->write(second);
    if (writer->buffer->full)
        FUN_00dca5c0(writer, 0);
}
