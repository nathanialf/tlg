/* src/include/tlg_sndx_decibels.h: a gain in decibels as a linear factor, as
 * the sndx runtime computes it (game region; docs/TARGETS.md). Every name here
 * is derived. */
#ifndef TLG_SNDX_DECIBELS_H
#define TLG_SNDX_DECIBELS_H

#include "tlg_types.h"

/* derived names: the decibel tables of the sndx runtime (leaf_00ecd8d0.cpp):
 * 10^(dB/20) in whole decibels from -144 dB, and 10^(f/20) in 128ths of a
 * decibel */
extern const f32 D_15208f0[289];
extern const f32 D_1520d80[128];

/* derived name: a gain in decibels as a linear factor: 0 dB is exactly 1,
 * -96 dB and below is silence; in line in FUN_00ecd5e0 (0xecd5fc) and in
 * FUN_00ec18b0 (0xec2362, 0xec28bc, 0xec2b84, 0xec2c0c) */
static inline f32 gainOfDecibels(f32 decibels) /* derived name */
{
    f32 position;
    int whole;
    int fraction;
    if (decibels == 0.0f)
        return 1.0f;
    if (decibels <= -96.0f)
        return 0.0f;
    decibels = decibels > -144.0f ? decibels : -144.0f;
    decibels = 144.0f < decibels ? 144.0f : decibels;
    position = decibels + 144.0f;
    whole = static_cast<int>(position);
    fraction = static_cast<int>((position - static_cast<f32>(whole)) * 128.0f);
    return D_15208f0[whole] * D_1520d80[fraction];
}

#endif
