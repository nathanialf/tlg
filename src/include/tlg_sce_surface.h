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
    u32 unknown8;            /* +0x8 */
    u32 unknownc;
    u64 size; /* +0x10 */
    u32 unknown18;
    u32 alignment; /* +0x1c */
    u8 unknown20[0x18];
};

int FUN_001a44e0(SurfaceInfo001aebe0 *info, const SurfaceParams001aebe0 *params); /* derived name */

/* derived names: an object a parameter block is measured into
 * (FUN_001aaaf0, its complete-object form FUN_001aaae0): the block's words,
 * the measure's pitch, height and +0x8, and the bytes of the surface's
 * elements packed (the bits of one element times the four dimensions,
 * rounded up to bytes); a surface of 1-bit elements is kept as 8-bit ones
 * an eighth as wide. 0x38 bytes. */
struct Object001aaaf0 { /* derived name */
    u32 unknown0;       /* +0x0: the block's +0x4 */
    u32 tileMode;       /* +0x4 */
    u32 unknown8;       /* +0x8: the measure's +0x18 */
    u32 width;          /* +0xc */
    u32 height;         /* +0x10 */
    u32 depth;          /* +0x14 */
    u32 pitch;          /* +0x18: the measure's */
    u32 height1c;       /* +0x1c: the measure's */
    u32 unknown20;      /* +0x20: the measure's +0x8 */
    u32 bits;           /* +0x24 */
    u64 bytes;          /* +0x28 */
    u64 size;           /* +0x30: the measure's size, its low word */
};

/* fills `self` from `params`; 0x80d30000 for no block, FUN_001a44e0's
 * error, or 0 (leaf_001aaaf0.cpp) */
int FUN_001aaaf0(Object001aaaf0 *self, const SurfaceParams001aebe0 *params); /* derived name */

/* derived names: the flags of a surface of a kind (4 a depth target's depth,
 * 5 its stencil) stored through `out` (leaf_001a3ac0.cpp) */
int FUN_001a3ac0(u32 first, u32 *out, u32 mode, u32 fourth);

/* derived names: the parameter block of a depth target's depth surface and of
 * its stencil surface at a slice (leaf_001adf20.cpp, leaf_001ae0b0.cpp) */
struct DepthRenderTarget01499280;
int FUN_001adf20(SurfaceParams001aebe0 *params, const DepthRenderTarget01499280 *target, u32 slice);
int FUN_001ae0b0(SurfaceParams001aebe0 *params, const DepthRenderTarget01499280 *target, u32 slice);

#endif
