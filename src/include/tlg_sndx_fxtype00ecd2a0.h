/* src/include/tlg_sndx_fxtype00ecd2a0.h: the sound runtime's table of effect
 * types (game region, the sndx runtime at 0xec18b0 to 0xf15220;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_SNDX_FXTYPE00ECD2A0_H
#define TLG_SNDX_FXTYPE00ECD2A0_H

#include "tlg_types.h"

/* derived names: an effect type: its number, its name and its class
 * (24 bytes; the table at 0x16beb00 holds eleven) */
struct FxType00ecd2a0 {
    s32 type;
    const char *name;    /* +0x8 */
    const void *fxClass; /* +0x10: the class an effect of the type is made from
                          * (FxClass00ecd2a0, 0x57ad660 and on: its records
                          * not typed) */
};

#endif
