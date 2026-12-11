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
// Round 1717E (one diagnostic, the machine code after instruction selection): here the high half is the
// counter's own half (the shift by 32 folds away), so its four terms are selected in the macro's order (bit
// 56's `and 255; shl 24` first, bit 24's `shr 24` last) and the two-address pass leaves the LAST one in the
// half's register (`shr rcx, 24`); the base's in-place term is bit 56's (`and r8, 0xff`, 0x13bccc8), so in
// the base's selection order that term's `and` is the half's last use. The or chain's order is the base's
// ((b24 | b8) | b40) | b56, then the low half. With the macro's terms the other way round (before round
// 1715E) this function was 70/92 at the same 396 bytes, so neither order of the one macro is the base's
// here: the next read is which expression gives the half's terms in the order b8, b40, b24, b56.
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
