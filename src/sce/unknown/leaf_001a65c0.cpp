/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include "tlg_types.h"

int FUN_001a6f30(unsigned value); /* derived name */

/* derived names: the low `count` bits set, every bit from 64 up. */
static inline u64 lowBits(u32 count)
{
    return count > 63 ? ~0ULL : (1ULL << count) - 1;
}

/* derived names: `count` bits of a value from bit `low`, at the bottom; 0
 * when the range wraps. */
static inline u64 extractBits(u64 value, u32 low, u32 count)
{
    if (low + count - 1 < low) {
        return 0;
    }
    return (value >> low) & lowBits(count);
}

/* derived names: the value with bits `low` to `high` taken out and the bits
 * above them moved down. */
static inline u64 removeBits(u64 value, u32 low, u32 high)
{
    if (high < low) {
        return value;
    }
    return (value & lowBits(low)) | (extractBits(value, high + 1, 63 - high) << low);
}

/* derived names: the value with `bits` put in at `low` to `high` and the bits
 * from `low` up moved above them. */
static inline u64 insertBits(u64 value, u64 bits, u32 low, u32 high)
{
    if (high < low) {
        return value;
    }
    return (value & lowBits(low)) | ((bits & lowBits(high - low + 1)) << low) |
           (extractBits(value, low, 64 - low) << (high + 1));
}

/* derived names: re-addresses an offset from one interleave to another: the
 * offset (`address` less the part of `base` above the pipe, bank and
 * `bankBits` fields, plus `slice` times `elements` times 8 over `pipes`) has
 * its bank (bits log2(256) + log2(16) up, `bankBits` + 1 wide) and pipe (bits
 * log2(256) up, log2(16) wide) fields taken out; the rest is divided by
 * `elements`, the bank field put back at the log2 of `bits` * 64 / 8 *
 * `samples` / `elements`, the product with `pipes` halved into bytes and the
 * pipe field put back one bit higher. 0 for no pipes or no elements. Class and
 * method unknown; no caller in the executable. */
// NONMATCHING: every block in the base's shape (13/227 by position, 728 bytes for 714) but two: the product
// `offset * pipes * 2 / 8` is `shl 1; shr 3` in the base (`add rbx, rbx; shr rax, 3`) where this compiler folds it
// to `shr 2; and` (the class of FUN_001a3c50's row bytes), and the frame is 0x28 for 0x18 (`elements` and `pipes`
// spilled where the base keeps them in r8/r9 and r11); registers follow (round 1545B)
u64 FUN_001a65c0(u64 address, u64 base, u64 slice, u32 pipes, u32 bits, u32 elements, u32 bankBits,
                 u32 samples) /* derived name */
{
    int interleave = FUN_001a6f30(0x100);
    int banks = FUN_001a6f30(0x10);
    if (pipes == 0) {
        return 0;
    }
    u64 offset = address - (base & (~0ULL << (interleave + banks + bankBits + 1))) +
                 slice * elements * 8 / pipes;
    u64 bank = extractBits(offset, interleave + banks, bankBits + 1);
    u64 pipe = extractBits(offset, interleave, banks);
    offset = removeBits(offset, interleave, interleave + banks + bankBits);
    if (elements == 0) {
        return 0;
    }
    offset /= elements;
    u32 rowBytes = bits * 64 / 8 * samples / elements;
    int shift = 0;
    if (rowBytes != 0) {
        shift = FUN_001a6f30(rowBytes);
    }
    offset = insertBits(offset, bank, shift, shift + bankBits);
    return insertBits(offset * pipes * 2 / 8, pipe, interleave + 1, interleave + banks);
}
