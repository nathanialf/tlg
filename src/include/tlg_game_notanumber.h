/* src/include/tlg_game_notanumber.h: the test for a float that is not a number, by its bits
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_NOTANUMBER_H
#define TLG_GAME_NOTANUMBER_H

#include "tlg_types.h"

/* derived name: the exponent all ones and a mantissa (FUN_008f2f80: `and eax, 0x7f800000; cmp; sete`
 * and `test ecx, 0x7fffff; setne`; FUN_008f05f0: the same two tests as branches, 0x8f066a to
 * 0x8f0683) */
static inline bool isNotANumber(float value)
{
    union {
        float f;
        u32 bits;
    } word;

    word.f = value;
    return (word.bits & 0x7f800000) == 0x7f800000 && (word.bits & 0x7fffff) != 0;
}

#endif
