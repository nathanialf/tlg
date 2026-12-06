/* src/include/tlg_sce_surface.h: the parameter block and the result of the
 * SDK objects' surface measure FUN_001a44e0 (src/sce/unknown/; every name
 * here is derived). The fields named are the ones FUN_001a61e0 fills and
 * reads (leaf_001a61e0.cpp). */
#ifndef TLG_SCE_SURFACE_H
#define TLG_SCE_SURFACE_H

#include "tlg_types.h"

struct SurfaceParams001aebe0 { /* derived name: twelve words */
    u32 tileMode;              /* +0x0 */
    u32 unknown4;
    u32 width;     /* +0x8 */
    u32 height;    /* +0xc */
    u32 depth;     /* +0x10 */
    u32 fragments; /* +0x14 */
    u32 pitch;     /* +0x18 */
    u32 level;     /* +0x1c */
    u32 slice;     /* +0x20 */
    u32 flags;     /* +0x24 */
    u32 bits;      /* +0x28: the bits of an element */
    u8 compressed; /* +0x2c */
    u8 unknown2d;  /* +0x2d, then two bytes of padding */
};

struct SurfaceInfo001aebe0 { /* derived name */
    u32 pitch;               /* +0x0 */
    u32 height;              /* +0x4 */
    u8 unknown8[0x8];
    u64 size; /* +0x10 */
    u32 unknown18;
    u32 alignment; /* +0x1c */
    u8 unknown20[0x18];
};

int FUN_001a44e0(SurfaceInfo001aebe0 *info, const SurfaceParams001aebe0 *params); /* derived name */

#endif
