/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_format01327490.h"

/* derived names: the fourth entry of the function table at 0x16c5570 (the
 * second is FUN_01328ed0): converts four ints to floats, each less half its
 * range, the range's bit counts the bytes at +0x6 to +0x9 of its third
 * argument (the int plus the complement of the mask of one bit fewer). The
 * types are not traced. */
// NONMATCHING: 136 bytes as the base, 15/40 (round 1213S): the mask as a 64-bit shift truncated before its decrement (`1ULL << n`, the base's `shl rax; dec eax; not eax; add`) is landed; left the schedule: the base loads the next element's bit count before the previous float's store (the byte load not ordered after the float store: leaf_01328ef0.cpp's class), the build after it. The four values computed before the four stores give 124 bytes (measured).
// Round 1671E, no source compile; this unit's link-stage IR reordered and run through the code
// generator alone (e1671/var_1328f60.py, epoch_1328f60.py): the base's bytes come out of exactly
// one of 36 orderings of the loads against the stores: bits[0], bits[1], bits[2], in[0], in[1]
// read before out[0] is stored; in[2] and bits[3] between out[0] and out[1]; in[3] between out[1]
// and out[2] (a width read two elements ahead of the store, a value one ahead), with each
// conversion after the previous element's store. Every form with all the loads first, or the
// values or the widths alone first, is not the base (eleven orders). FUN_01328ef0's base reads
// the other way: bits[1] and in[0] before out[0], bits[2] and in[1] before out[1], the rest
// before out[2] (a width ONE ahead, the value with its own store): the two lags differ by the
// conversion's stage, which a shared source idiom would not give, so the stagger looks made
// after the IR (the loads not chained behind the stores when the block was scheduled), not
// written. A classifier (e1671/aadiag.sh: `noalias` on the destination, with and without
// -combiner-alias-analysis, -combiner-global-alias-analysis, -enable-aa-sched-mi) changes
// nothing in this build's code generator. Open, region-wide: what unchains a load from an
// earlier store through another argument in the base (the six converters of the two tables at
// 0x16c54b0 / 0x16c5570 are the witnesses).
void FUN_01328f60(float *out, const u32 *packed, const Format01327490 *format) /* derived name */
{
    const int *in = reinterpret_cast<const int *>(packed); /* signed values */
    out[0] = static_cast<float>(in[0] + ~static_cast<int>((1ULL << (format->bits[0] - 1)) - 1));
    out[1] = static_cast<float>(in[1] + ~static_cast<int>((1ULL << (format->bits[1] - 1)) - 1));
    out[2] = static_cast<float>(in[2] + ~static_cast<int>((1ULL << (format->bits[2] - 1)) - 1));
    out[3] = static_cast<float>(in[3] + ~static_cast<int>((1ULL << (format->bits[3] - 1)) - 1));
}
