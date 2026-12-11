/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks_profiler.h"

/* derived names: a record started: the ticks since the writer's last record,
 * and where they do not fit in 16 bits a record of tag 0x29 with the full
 * time first (a buffer that came out full handed to FUN_00dca5c0) and no
 * ticks after it; then the tag counted and written as a byte, and the ticks
 * as a big-endian 16-bit value (the counter read as the VM's API timer
 * reads it: its halves kept apart for the swap, 0x13bcc33) */
// NONMATCHING: 64/92, 396 bytes for 397 (round 1715E, after SWAP32's terms were reordered: the nine
// other users of the 64-bit swap are equal with it): the instructions are the base's; left: the
// counter's high half is copied to r8d in the base (0x13bcc33) and its low half to ecx, here ecx and
// esi (the one byte is r8's REX prefix), and of the swap's four high terms the base forms bit 8's
// in the half's own register (`and r8, 0xff`, 0x13bccc8) with the chain in bit 56's (rsi), here
// bit 56's in place; the entry copies of the writer and the tag are in the other order.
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
