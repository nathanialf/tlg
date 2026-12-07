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

/* derived names: the two other objects a parameter block is measured into
 * for a copy, by the kind of its tile mode (FUN_001aed80): 2 and 3 the
 * first, from 4 the second. Their extents are at +0x10 and +0x18; the
 * first is set up by FUN_001ab450 (8 in +0x2c and +0x30, then
 * FUN_001ab470), the second by FUN_001ac860 (FUN_001ac870). Sizes from the
 * last stores their set-ups make. */
struct Object001ab450 { /* derived name: FUN_001ab470's stores */
    u32 unknown0;       /* +0x0: the block's +0x4 */
    u32 tileMode;       /* +0x4 */
    u32 unknown8;       /* +0x8: the measure's +0x18 */
    u32 kind;           /* +0xc: the tile mode's kind (FUN_001a7060) */
    u32 width;          /* +0x10 */
    u32 height;         /* +0x14 */
    u32 depth;          /* +0x18 */
    u32 pitch;          /* +0x1c: the measure's */
    u32 height20;       /* +0x20: the measure's */
    u32 unknown24;      /* +0x24: the measure's +0x8 */
    u32 bits;           /* +0x28 */
    int unknown2c;      /* +0x2c */
    int unknown30;      /* +0x30 */
    u32 thickness;      /* +0x34: 4 for the measure's +0x18 of 3, else 1 */
    u32 tileBytes;      /* +0x38: an 8 by 8 tile's bytes times the thickness */
    u32 tilesAcross;    /* +0x3c: the pitch over 8 */
    u32 tilesPerSlice;  /* +0x40: at least 1 */
    u32 unknown44;
    u64 bytes; /* +0x48: the elements' bytes packed */
    u64 size;  /* +0x50: the measure's size, its low word */
};

struct Object001ac870 { /* derived name */
    u8 unknown0[0x18];
    u32 width;  /* +0x18 */
    u32 height; /* +0x1c */
    u32 depth;  /* +0x20 */
    u32 bits;   /* +0x24: the block's */
    u8 unknown28[0xc];
    u32 fragments; /* +0x34: the block's */
    u8 unknown38[0x18];
    u64 unknown50; /* +0x50 */
    u64 size;      /* +0x58 */
    u8 unknown60[0x30];
};

int FUN_001ab470(Object001ab450 *self, const SurfaceParams001aebe0 *params);  /* derived name */
int FUN_001ac870(Object001ac870 *self, const SurfaceParams001aebe0 *params);  /* derived name */
void FUN_001ab450(Object001ab450 *self, const SurfaceParams001aebe0 *params); /* derived name */
void FUN_001ac860(Object001ac870 *self, const SurfaceParams001aebe0 *params); /* derived name */

/* derived names: the bit offset of an element's fragment in the second
 * object's surface (x, y, z, then the fragment); 0x80d30000 without an
 * output (FUN_001acc50 gives it in bytes) */
int FUN_001accb0(const Object001ac870 *self, u64 *bits, u32 x, u32 y, u32 z,
                 u32 fragment); /* derived name */

/* derived names: the index of an element inside its 8 by 8 tile from its
 * coordinates, the bits of an element, the micro tile mode and the array mode
 * (leaf_001ab7e0.cpp) */
u32 FUN_001ab7e0(u32 x, u32 y, u32 z, u32 bits, u32 microTileMode,
                 u32 arrayMode); /* derived name */

/* derived names: the part of a surface a copy covers, in elements (or
 * blocks), its ends past the last (FUN_001aace0 refuses an end below its
 * start or past the object's extent) */
struct Box001aac80 { /* derived name */
    u32 left;        /* +0x0 */
    u32 top;         /* +0x4 */
    u32 front;       /* +0x8 */
    u32 right;       /* +0xc */
    u32 bottom;      /* +0x10 */
    u32 back;        /* +0x14 */
};

/* derived names: the copies between a linear buffer and a surface of each
 * object (leaf_001aac80.cpp wraps them for the whole surface): the object,
 * the two buffers, the box, the row pitch and the slice pitch */
int FUN_001aace0(const Object001aaaf0 *surface, void *destination, const void *source,
                 const Box001aac80 *box, u32 rowPitch, u32 slicePitch); /* derived name */
int FUN_001ab100(const Object001aaaf0 *surface, void *destination, const void *source,
                 const Box001aac80 *box, u32 rowPitch, u32 slicePitch); /* derived name */
int FUN_001abaf0(const Object001ab450 *surface, void *destination, const void *source,
                 const Box001aac80 *box, u32 rowPitch, u32 slicePitch); /* derived name */
int FUN_001ac1d0(const Object001ab450 *surface, void *destination, const void *source,
                 const Box001aac80 *box, u32 rowPitch, u32 slicePitch); /* derived name */
int FUN_001ad2b0(const Object001ac870 *surface, void *destination, const void *source,
                 const Box001aac80 *box, u32 rowPitch, u32 slicePitch); /* derived name */
int FUN_001ad690(const Object001ac870 *surface, void *destination, const void *source,
                 const Box001aac80 *box, u32 rowPitch, u32 slicePitch); /* derived name */

/* derived names: the same copies from a parameter block, the object chosen
 * by the kind of its tile mode; a linear surface is one memcpy of its size
 * (leaf_001aaaf0.cpp) */
int FUN_001aed80(void *destination, const void *source, const SurfaceParams001aebe0 *params,
                 const Box001aac80 *box, u32 rowPitch, u32 slicePitch); /* derived name */
int FUN_001af110(void *destination, const void *source, const SurfaceParams001aebe0 *params,
                 const Box001aac80 *box, u32 rowPitch, u32 slicePitch); /* derived name */

/* derived name: the byte offset of an element's fragment in a surface its
 * parameter block describes (leaf_001aaaf0.cpp) */
int FUN_001af4a0(u64 *offset, const SurfaceParams001aebe0 *params, u32 x, u32 y, u32 z,
                 u32 fragment); /* derived name */

/* derived names: the flags of a surface of a kind (4 a depth target's depth,
 * 5 its stencil) stored through `out` (leaf_001a3ac0.cpp) */
int FUN_001a3ac0(u32 first, u32 *out, u32 mode, u32 fourth);

/* derived names: the parameter block of a depth target's depth surface and of
 * its stencil surface at a slice (leaf_001adf20.cpp, leaf_001ae0b0.cpp) */
struct DepthRenderTarget01499280;
int FUN_001adf20(SurfaceParams001aebe0 *params, const DepthRenderTarget01499280 *target, u32 slice);
int FUN_001ae0b0(SurfaceParams001aebe0 *params, const DepthRenderTarget01499280 *target, u32 slice);

/* derived names: the parameter block of a render target's color surface at a
 * slice (leaf_001add40.cpp) */
struct RenderTarget0149a070;
int FUN_001add40(SurfaceParams001aebe0 *params, const RenderTarget0149a070 *target, u32 slice);

#endif
