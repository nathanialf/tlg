/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_profiler.h"

/* derived names: a record started: the ticks since the writer's last record,
 * and where they do not fit in 16 bits a record of tag 0x29 with the full
 * time first (a buffer that came out full handed to FUN_00dca5c0) and no
 * ticks after it; then the tag counted and written as a byte, and the ticks
 * as a big-endian 16-bit value (the counter read as the VM's API timer
 * reads it: its halves kept apart for the swap, 0x13bcc33) */
// NONMATCHING: 70/92, 396 bytes for 397, registers and order only: the entry copies of the writer and
// the tag in the other order, and the counter's high half copied to esi where the base takes r8d
// (0x13bcc33; the one byte is r8's REX prefix)
void FUN_013bcc20(Writer00dcaee0 *writer, unsigned tag)
{
    const u64 now = hksReadTimeStampCounter();
    u64 ticks = now - writer->time;
    writer->time = now;
    if (ticks > 0xffff) {
        ++writer->counts[0x29];
        writer->buffer->write(u8(0x29));
        writer->buffer->write(now);
        if (writer->buffer->full)
            FUN_00dca5c0(writer, 0);
        ticks = 0;
    }
    ++writer->counts[tag];
    writer->buffer->write(u8(tag));
    writer->buffer->write(u16(ticks));
}
