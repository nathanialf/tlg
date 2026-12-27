/* src/include/tlg_sndx_request00ecd8d0.h: what the sndx runtime's voice and
 * rack callbacks are given (game region, 0xec18b0 to 0xf15220;
 * docs/TARGETS.md), as FUN_00ecd8d0, FUN_00ecd5e0 and FUN_00ecc9a0 read it.
 * Every name here is derived. */
#ifndef TLG_SNDX_REQUEST00ECD8D0_H
#define TLG_SNDX_REQUEST00ECD8D0_H

#include "tlg_types.h"

struct Request00ecd8d0 { /* derived name */
    void *unknown0;      /* +0x0: the channels' samples, a pointer each */
    void *unknown8;      /* +0x8: what the callback was set with */
    u8 unknown10[0x10];
    unsigned unknown20; /* +0x20: nothing is done when a bit of 0xc is set */
    u8 unknown24[0x4];
    u32 sampleCount; /* +0x28: the samples of a channel (FUN_00ecc9a0) */
};

#endif
