/* src/include/tlg_sndx_player.h: what a player of the sound runtime holds
 * (game region, the sndx runtime at 0xec18b0 to 0xf15220; docs/TARGETS.md):
 * its parameters (FUN_00edb7d0) and its crossfaders (sndx_xfader.c). Every
 * name here is derived. */
#ifndef TLG_SNDX_PLAYER_H
#define TLG_SNDX_PLAYER_H

#include "tlg_types.h"

struct Object00efb0a0;

/* derived names: the parameters' marks: one bit per parameter in two sets
 * (+0x0 and +0x10) and one per group in two words (+0x20, +0x24); the
 * values follow at the offsets the table gives */
struct Parameters00edb7d0 { /* derived name */
    u32 dirty[4];
    u32 changed[4];    /* +0x10 */
    u32 dirtyGroups;   /* +0x20 */
    u32 changedGroups; /* +0x24 */
};

void FUN_00edb7d0(Parameters00edb7d0 *self, u32 id, f32 value); /* derived name */

/* derived names: a step a crossfader has taken from the record at
 * 0x5aa21e8 (leaf_00f0d0f0.cpp) */
struct Step00f0d330 {   /* derived name */
    Step00f0d330 *next; /* +0x0 */
    float from;         /* +0x8: where the value it smooths was when the crossfader last moved */
    float value;        /* +0xc */
};

/* derived names: a crossfader (sndx_xfader.c, named by the file's report
 * FUN_00f0dcc0): the object it holds a place in, its crossfade's place in
 * the object's resource and the steps it has taken from the record */
struct Xfader00f0d330 {     /* derived name */
    Object00efb0a0 *object; /* +0x0 */
    s64 xfade;              /* +0x8: from the object's base */
    u16 position;           /* +0x10: of 32768; 0xffff while it is idle */
    u16 remaining;          /* +0x12: what is left of the move it is making */
    u8 unknown14[0x4];
    Step00f0d330 *steps; /* +0x18 */
};

void FUN_00f0d330(Xfader00f0d330 *xfader); /* derived name */
int FUN_00f0d120(Xfader00f0d330 *xfader, u32 id, u32 group, u32 key,
                 const char *name); /* derived name */

#endif
