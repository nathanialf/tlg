/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include "tlg_types.h"

int FUN_001a6f30(unsigned value); /* derived name */

/* derived names: the low `count` bits set, every bit from 64 up. */
static inline u64 lowBits(u32 count)
{
    return count > 63 ? ~0ULL : (1ULL << count) - 1;
}

/* derived names: bits `low` to `high` of a value, at the bottom. */
static inline u64 extractBits(u64 value, u32 low, u32 high)
{
    if (high < low) {
        return 0;
    }
    return (value >> low) & lowBits(high - low + 1);
}

/* derived names: the value with bits `low` to `high` taken out and the bits
 * above them moved down. */
static inline u64 removeBits(u64 value, u32 low, u32 high)
{
    if (high < low) {
        return value;
    }
    return (value & lowBits(low)) | (extractBits(value, high + 1, 63) << low);
}

/* derived names: the value with `bits` put in at `low` to `high` and the bits
 * from `low` up moved above them. */
static inline u64 insertBits(u64 value, u64 bits, u32 low, u32 high)
{
    if (high < low) {
        return value;
    }
    return (value & lowBits(low)) | ((bits & lowBits(high - low + 1)) << low) |
           (extractBits(value, low, 63) << (high + 1));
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
// NONMATCHING: 716 bytes for 714, 221 instructions for 220 (round 2052X). Every block, the product and the frame
// are the base's; left, one class, registers: the first field bit past the pipe's (interleave + banks) is spilled
// where it is made and bankBits sits in r10d, where the base keeps the sum in r10d (spilled only around the last
// call, 0x1a66b8, 0x1a66c5) and bankBits in eax, then r12 (0x1a660b, 0x1a662f)
u64 FUN_001a65c0(u64 address, u64 base, u64 slice, u32 pipes, u32 bits, u32 elements, u32 bankBits,
                 u32 samples) /* derived name */
{
    int interleave = FUN_001a6f30(0x100);
    int banks = FUN_001a6f30(0x10);
    if (pipes == 0) {
        return 0;
    }
    const u32 bankCount = bankBits + 1;                                        /* derived name */
    const u64 baseOffset = base & (~0ULL << (interleave + banks + bankCount)); /* derived name */
    const u64 sliceOffset = slice * elements * 8 / pipes;                      /* derived name */
    u64 offset = address - baseOffset + sliceOffset;
    u64 bank = extractBits(offset, interleave + banks, interleave + banks + (bankCount - 1));
    u64 pipe = extractBits(offset, interleave, interleave + (banks - 1));
    offset = removeBits(offset, interleave, interleave + banks + (bankCount - 1));
    if (elements == 0) {
        return 0;
    }
    offset /= elements;
    u32 rowBytes = bits * 64 / 8 * samples / elements;
    int shift = 0;
    if (rowBytes != 0) {
        shift = FUN_001a6f30(rowBytes);
    }
    offset = insertBits(offset, bank, shift, shift + (bankCount - 1));
    return insertBits(offset * 2 * pipes / 8, pipe, interleave + 1, interleave + banks);
}
