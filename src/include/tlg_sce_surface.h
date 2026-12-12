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
    u8 unknown20[0x14];
    /* +0x34: the tile mode a render target takes (FUN_0131fea0,
     * `mov ecx, [rbp-0x34]` at 0x132036c; the store not read) */
    u32 tileMode;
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

/* derived names: the second object's fields as FUN_001ac870 stores them and
 * FUN_001accb0 reads them. Its surface is cut into blocks of 8 by 8 tiles;
 * a byte offset is spread over memory as: the low interleave bits, then a
 * channel number (FUN_001accb0's choice by +0x10 from bits of x and y),
 * then a group number (by +0x40, from bits of x and y past +0x38 and +0x3c),
 * then the rest of the offset. */
struct Object001ac870 { /* derived name */
    u32 unknown0;       /* +0x0: the block's +0x4 */
    u32 tileMode;       /* +0x4: derived name */
    u32 layout; /* +0x8: derived name: the measure's +0x18; picks +0x64 (FUN_001ac870) and the rotations by slice (FUN_001accb0) */
    u32 kind;   /* +0xc: derived name: the tile mode's kind (FUN_001a7060) */
    u32 channelMode; /* +0x10: derived name: FUN_001a72a0's or FUN_001a70c0's field of the tile mode; FUN_001accb0 switches on 10, 12 and 18 */
    u32 slice;       /* +0x14: derived name: the block's +0x20 */
    u32 width;       /* +0x18: derived name */
    u32 height;      /* +0x1c: derived name */
    u32 depth;       /* +0x20: derived name */
    u32 bits;        /* +0x24: derived name: the block's */
    u32 pitch;       /* +0x28: derived name: the measure's */
    u32 height2c;    /* +0x2c: derived name: the measure's */
    u32 unknown30;   /* +0x30: the measure's +0x8 */
    u32 fragments;   /* +0x34: derived name: the block's */
    u32 groupWidth;  /* +0x38: derived name: 1 << FUN_001a7360's or FUN_001a71f0's first output */
    u32 groupHeight; /* +0x3c: derived name: 1 << the second */
    u32 groups; /* +0x40: derived name: 2 << the fourth; the count FUN_001accb0 switches on (2, 4, 8, 16) */
    u32 aspect;     /* +0x44: derived name: 1 << the third; widens +0x68 and narrows +0x6c */
    u32 splitBytes; /* +0x48: derived name: 256 to 1024; a larger tile of one slice is cut across slices (FUN_001accb0) */
    u32 unknown4c;
    u64 bytes;      /* +0x50: derived name: the elements' bytes packed */
    u64 size;       /* +0x58: derived name: the measure's size */
    u32 channels;   /* +0x60: derived name: FUN_001a6f50 of +0x10 */
    u32 thickness;  /* +0x64: derived name: the slices in a tile by +0x8 (1, 4 or 8) */
    u32 blockWidth; /* +0x68: derived name: +0x38 * +0x60 * +0x44 * 8; the pitch a multiple of it */
    u32 blockHeight; /* +0x6c: derived name: +0x3c * +0x40 * 8 / +0x44; +0x2c a multiple of it */
    u32 interleaveBytes; /* +0x70: derived name: 256 */
    u32 interleaveShift; /* +0x74: derived name: its log2 */
    u32 interleaveMask;  /* +0x78: derived name: the offset's bits below it */
    u32 channelShift;    /* +0x7c: derived name: log2 of +0x60 */
    u32 groupShift;      /* +0x80: derived name: log2 of +0x40 */
    u32 channelMask;     /* +0x84: derived name: (+0x60 - 1) << +0x74 */
    u32 groupOffset;     /* +0x88: derived name: the block's +0x2d, added to the group's rotation */
    u32 channelOffset;   /* +0x8c: derived name: 0, added to the channel's rotation */
};

static_assert(sizeof(Object001ac870) == 0x90, "Object001ac870 is 0x90 bytes");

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
 * coordinates, the bits of an element, the tile mode's kind and the
 * measure's +0x18 (leaf_001aaaf0.cpp) */
u32 FUN_001ab7e0(u32 x, u32 y, u32 z, u32 bits, u32 kind, u32 layout); /* derived name */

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
int FUN_001ac1d0(const Object001ab450 *surface, void *destination, void *source,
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
int FUN_001af110(void *destination, void *source, const SurfaceParams001aebe0 *params,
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
