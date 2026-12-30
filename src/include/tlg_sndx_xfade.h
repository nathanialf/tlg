/* src/include/tlg_sndx_xfade.h: a crossfade of an object's resource, as the crossfaders (sndx_xfader.c,
 * leaf_00f0d0f0.cpp) and the buss FX (FUN_00ec1250) read it (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_SNDX_XFADE_H
#define TLG_SNDX_XFADE_H

#include "tlg_sndx_block05a8e0d8.h"
#include "tlg_sndx_player.h"
#include "tlg_types.h"

/* derived name: a crossfade of an object's resource */
union XfadeValue00f0d490 { /* derived name */
    float value;
    u32 variable; /* the id of the variable that holds it */
};

struct Xfade00f0d120 { /* derived name */
    u32 flags;         /* +0x0 */
    u32 key;           /* +0x4: what FUN_00f0d120 finds it by */
    u8 unknown8[0x4];
    XfadeValue00f0d490 position; /* +0xc */
    XfadeValue00f0d490 low;      /* +0x10 */
    XfadeValue00f0d490 high;     /* +0x14 */
    u32 timeDown;                /* +0x18: milliseconds for the whole range */
    u32 timeUp;                  /* +0x1c: used for a move up when flag 0x100 is set */
    u8 unknown20[0x4];
    u32 parameterCount; /* +0x24 (FUN_00ec1250, 0xec146d); behind the record, at +0x28, one s32 for each:
                         * its place, an offset from its own slot (0: none) */
};

enum {                               /* derived names: Xfade00f0d120.flags */
       kXfadePositionVariable = 0x1, /* the position is a variable's */
       kXfadePositionGlobal = 0x2,   /* a global variable's */
       kXfadeRangeVariable = 0x4,    /* the range's ends are variables' */
       kXfadeRangeGlobal = 0x8,      /* global variables' */
       kXfadeSmooth = 0x80,          /* its steps smooth the values */
       kXfadeTimeUp = 0x100          /* timeUp is used */
};

/* derived name: the crossfade a crossfader is set on */
static inline Xfade00f0d120 *xfaderXfade(Xfader00f0d330 *xfader) /* derived name */
{
    if (!xfader->xfade)
        return 0;
    return reinterpret_cast<Xfade00f0d120 *>(xfader->xfade +
                                             reinterpret_cast<s64>(xfader->object->base));
}

/* derived name: which parameter of the crossfade has the name `name`, -11 when none has */
int xfadeFindParameter(const Xfade00f0d120 *xfade, const char *name); /* derived name */

#endif
