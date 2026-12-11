/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_hks_profiler.h"

/* derived names: a record of tag 0x10 (tlg_hks_profiler.h): FUN_013bcc20
 * starts it, then a 64-bit value and a 32-bit one (big-endian); a buffer
 * that came out full is handed to FUN_00dca5c0. Called from FUN_00d95600,
 * FUN_00d9d220 and FUN_00ded540. */
void FUN_00dcb1e0(Writer00dcaee0 *writer, u64 first, u32 second) /* derived name */
{
    FUN_013bcc20(writer, 0x10);
    writer->buffer->write(first);
    writer->buffer->write(second);
    if (writer->buffer->full)
        FUN_00dca5c0(writer, 0);
}
