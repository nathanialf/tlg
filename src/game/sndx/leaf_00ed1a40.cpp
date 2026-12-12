/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_types.h"

/* derived name: the runtime's own copy of `size` bytes that may overlap:
 * nothing for the same address; from the end down when the buffer starts
 * inside the data, from the start up otherwise; in 4-byte units when both
 * addresses and the size are multiples of four, in 2-byte units when they
 * are even, else byte by byte. Returns nothing (rax is a counter at the
 * return, 0xed1fb0). The overlap test and the wide units' ends are sums of
 * the addresses as integers (the test's `lea rcx, [rsi + rdx]` is the
 * source's end in the 2- and 4-byte loops, their bounds taken from the ends:
 * `sub rbx, rax` at 0xed1ab3); the byte loops step pointers (their bounds
 * folded onto the arguments: `lea rax, [rdi + rdx - 1]; cmp rax, rsi` at
 * 0xed1c37); each loop's count is declared before its two pointers (the
 * order of the three copies before each remainder loop, 0xed1aca). */
void FUN_00ed1a40(void *buffer, const void *data, u64 size) /* derived name */
{
    const u64 to = reinterpret_cast<u64>(buffer);
    const u64 from = reinterpret_cast<u64>(data);
    if (to == from)
        return;
    if (from < to && to < from + size) {
        if (((from | to | size) & 3) == 0) {
            u64 count = size / 4;
            u32 *d = reinterpret_cast<u32 *>(to + size);
            const u32 *s = reinterpret_cast<const u32 *>(from + size);
            for (; count; --count)
                *--d = *--s;
        } else if (((from | to | size) & 1) == 0) {
            u64 count = size / 2;
            u16 *d = reinterpret_cast<u16 *>(to + size);
            const u16 *s = reinterpret_cast<const u16 *>(from + size);
            for (; count; --count)
                *--d = *--s;
        } else {
            u64 count = size;
            u8 *d = static_cast<u8 *>(buffer) + size;
            const u8 *s = static_cast<const u8 *>(data) + size;
            for (; count; --count)
                *--d = *--s;
        }
    } else {
        if (((from | to | size) & 3) == 0) {
            u64 count = size / 4;
            u32 *d = reinterpret_cast<u32 *>(to);
            const u32 *s = reinterpret_cast<const u32 *>(from);
            for (; count; --count)
                *d++ = *s++;
        } else if (((from | to | size) & 1) == 0) {
            u64 count = size / 2;
            u16 *d = reinterpret_cast<u16 *>(to);
            const u16 *s = reinterpret_cast<const u16 *>(from);
            for (; count; --count)
                *d++ = *s++;
        } else {
            u64 count = size;
            u8 *d = static_cast<u8 *>(buffer);
            const u8 *s = static_cast<const u8 *>(data);
            for (; count; --count)
                *d++ = *s++;
        }
    }
}
