/* src/include/tlg_game_gnm.h: the graphics library's inline record setters
 * the game emits, as far as they are traced. Each checks its argument and
 * reports a failure through FUN_012fbca0 (file, line, function, format and
 * values) followed by a debug trap (`DEBUG_BREAK()`, `int 0x41` on
 * the game's target); the file and line are the library header's, named
 * here, since the reports name the library's header and not the unit
 * (DepthRenderTarget's from 0x1499280, 0x149a140 and 0x1496af0). */
#ifndef TLG_GAME_GNM_H
#define TLG_GAME_GNM_H

#include "tlg_debug_break.h"
#include "tlg_format_table.h"
#include "tlg_game_commandbuffer.h"
#include "tlg_game_format012fd300.h"
#include "tlg_game_surface001af030.h"
#include "tlg_types.h"

void FUN_012fbca0(
    const char *file, int line, const char *function, const char *format,
    ...); /* derived name: returns nothing (the canary's check reuses rax after printf) */

/* derived name: a check of the library's headers: the report names the
 * header and its line, the function it expands in, and the message */
#define GNM_ASSERT_MSG(header, line, condition, ...)                                               \
    do {                                                                                           \
        if (!(condition)) {                                                                        \
            FUN_012fbca0(header, line, __FUNCTION__, __VA_ARGS__);                                 \
            DEBUG_BREAK();                                                                         \
        }                                                                                          \
    } while (0)

#define DEPTH_TARGET_HEADER /* derived name */                                                     \
    "C:\\Program Files (x86)\\SCE\\ORBIS SDKs\\3.500\\target\\include_common\\gnm/depthrendertarget.h"

struct DepthRenderTarget01499280; /* derived name, from the header's file name */

/* the SDK objects' functions (src/sce/unknown/) */
bool FUN_001a44c0(u32 value);
int FUN_001a7180(u32 *out, u32 a, u32 b, u32 c);
int FUN_001a72f0(u32 *out, u32 a, u32 b, u32 c);

/* the tables of FUN_012fd1f0 and FUN_012fd300 (leaf_012fd1f0.cpp,
 * leaf_012fd300.cpp) */
extern const u32 D_15574b0[];
extern const unsigned D_15253d0[61];

/* derived name: FUN_012fd360's count for a kind (16, 8 or 1) */
inline u32 kindScale012fd360(u32 kind)
{
    switch (kind) {
    case 0x23:
    case 0x24:
    case 0x25:
    case 0x26:
    case 0x27:
    case 0x28:
    case 0x29:
        return 16;
    case 0x3b:
    case 0x3c:
        return 8;
    default:
        return 1;
    }
}

/* derived names: the setters and getters of the depth and stencil addresses
 * in 256-byte blocks, the swizzle's bits kept (void: no caller reads eax) */
void FUN_012fd790(DepthRenderTarget01499280 *target, u32 zReadAddr256);
void FUN_012fdad0(DepthRenderTarget01499280 *target, u32 zWriteAddr256);
void FUN_012fdbe0(DepthRenderTarget01499280 *target, u32 stencilReadAddr256);
void FUN_012fde80(DepthRenderTarget01499280 *target, u32 stencilWriteAddr256);
u32 FUN_012fd8a0(const DepthRenderTarget01499280 *target);
u32 FUN_012fdcc0(const DepthRenderTarget01499280 *target);
int FUN_012fd770(const DepthRenderTarget01499280 *target);
u8 FUN_012fd9b0(const DepthRenderTarget01499280 *target);
u8 FUN_012fdd90(const DepthRenderTarget01499280 *target);

struct DepthRenderTarget01499280 { /* derived name, from the header's file name */

    void setZReadAddress(void *zReadAddr)
    {
        GNM_ASSERT_MSG(DEPTH_TARGET_HEADER, 321, !(reinterpret_cast<u64>(zReadAddr) & 0xff),
                       "zReadAddr (0x%p) must be 256-byte-aligned!", zReadAddr);
        FUN_012fd790(this, static_cast<u32>(reinterpret_cast<u64>(zReadAddr) >> 8));
    }

    void setZWriteAddress(void *zWriteAddr)
    {
        GNM_ASSERT_MSG(DEPTH_TARGET_HEADER, 339, !(reinterpret_cast<u64>(zWriteAddr) & 0xff),
                       "zWriteAddr (0x%p) must be 256-byte-aligned!", zWriteAddr);
        FUN_012fdad0(this, static_cast<u32>(reinterpret_cast<u64>(zWriteAddr) >> 8));
    }

    void setStencilReadAddress(void *stencilReadAddr)
    {
        GNM_ASSERT_MSG(DEPTH_TARGET_HEADER, 357, !(reinterpret_cast<u64>(stencilReadAddr) & 0xff),
                       "stencilReadAddr (0x%p) must be 256-byte-aligned!", stencilReadAddr);
        FUN_012fdbe0(this, static_cast<u32>(reinterpret_cast<u64>(stencilReadAddr) >> 8));
    }

    void setStencilWriteAddress(void *stencilWriteAddr)
    {
        GNM_ASSERT_MSG(DEPTH_TARGET_HEADER, 375, !(reinterpret_cast<u64>(stencilWriteAddr) & 0xff),
                       "stencilWriteAddr (0x%p) must be 256-byte-aligned!", stencilWriteAddr);
        FUN_012fde80(this, static_cast<u32>(reinterpret_cast<u64>(stencilWriteAddr) >> 8));
    }

    /* derived name: bit 29 of the first word (0x1496af0 sets it from a
     * byte flag) */
    void setFlag29(bool enable)
    {
        word0 = (word0 & ~(1u << 29)) | (static_cast<u32>(enable) << 29);
    }

    void setAddresses(void *zAddr, void *stencilAddr); /* derived name */
    void setArrayView(u32 baseArraySliceIndex, u32 lastArraySliceIndex);

    /* derived names: the bits of an address in 256-byte blocks that the
     * pipe and bank swizzle owns, for a surface of a data format's kind
     * (FUN_001a7180's or, when bits 8 to 12 of +0x2c are 0x12,
     * FUN_001a72f0's count of bits, at bit 3 or 4) */
    u32 swizzleMask(u32 kind) const
    {
        u32 tileMode = (word0 >> 20) & 7;
        bool alternate = (word2c & 0x1f00) == 0x1200;
        u32 bitsPerElement = D_15253d0[kind] * kindScale012fd360(kind);
        u32 fragments = 1u << ((word0 >> 2) & 3);
        u32 bits;
        u32 shift;
        if (alternate) {
            FUN_001a72f0(&bits, tileMode, bitsPerElement, fragments);
            shift = 4;
        } else {
            FUN_001a7180(&bits, tileMode, bitsPerElement, fragments);
            shift = 3;
        }
        return ((1u << (bits + 1)) - 1) << shift;
    }

    /* derived names: whether the depth (format bits 0 and 1) or stencil
     * (bit 0 of +0x4) surface is swizzled: a format and a tile mode
     * FUN_001a44c0 accepts */
    bool zSwizzled() const
    {
        return (word0 & 3) != 0 && FUN_001a44c0((word0 >> 20) & 7);
    }

    bool stencilSwizzled() const
    {
        return (word4 & 1) != 0 && FUN_001a44c0((word0 >> 20) & 7);
    }

    /* derived names: the depth format's data format (the table at 0x15574b0,
     * its low byte the kind) and the stencil format's (its kind the format) */
    u32 zSwizzleMask() const
    {
        return swizzleMask(D_15574b0[word0 & 3] & 0xff);
    }

    u32 stencilSwizzleMask() const
    {
        return swizzleMask(word4 & 1);
    }

    u32 word0; /* +0x0: the depth format in bits 0 and 1, the fragments' log2 in 2 and 3, the tile mode in 20 to 22 */
    u32 word4; /* +0x4: the stencil format in bit 0 */
    u32 zReadAddress256;        /* +0x8 */
    u32 stencilReadAddress256;  /* +0xc */
    u32 zWriteAddress256;       /* +0x10 */
    u32 stencilWriteAddress256; /* +0x14 */
    u32 pitchView; /* +0x18: the pitch in units of 8 less one in bits 0 to 10 (FUN_001adf20) */
    u32 unknown1c;
    u32 sliceView; /* +0x20: the base slice in bits 0 to 10, the last in 13 to 23 */
    u32 word24;    /* +0x24: register 0x5's value (FUN_012fb9c0) */
    u32 word28;    /* +0x28: register 0x2af's value (FUN_012fb9c0) */
    u32 word2c;    /* +0x2c */
    u32 word30;    /* +0x30: the word after the registers' packets (FUN_012fb9c0) */
};

#define RENDER_TARGET_HEADER /* derived name */                                                    \
    "C:\\Program Files (x86)\\SCE\\ORBIS SDKs\\3.500\\target\\include_common\\gnm/rendertarget.h"

struct RenderTarget0149a070; /* derived name, from the header's file name */

/* derived names: the setters and getters of the base and fmask addresses in
 * 256-byte blocks, the swizzle's bits kept (void: no caller reads eax) */
void FUN_012fbf40(RenderTarget0149a070 *target, u32 baseAddr256);
void FUN_012fc330(RenderTarget0149a070 *target, u32 fmaskAddr256);
u32 FUN_012fc0a0(const RenderTarget0149a070 *target);
u8 FUN_012fc1e0(const RenderTarget0149a070 *target);

/* the render target's data format of its format, channel type and order
 * (leaf_012fbf10.cpp): its low byte the kind */
int FUN_012fd020(u32 format, u32 channelType, u32 channelOrder); /* derived name */

/* derived name: the render target's data format, compiled once (leaf_012fbf10.cpp) */
int FUN_012fbf10(const RenderTarget0149a070 *target);

/* the channel order of a data format, false for one it has none for
 * (leaf_012fd3e0.cpp) */
bool FUN_012fd3e0(u32 dataFormat, int *channelOrder); /* derived name */

/* derived name: whether a data format can be a render target's: a surface
 * format from 1 to 22 other than 13 and 15 (8 and 9 not with channel type
 * 9), a channel type 0, 1, 4, 5, 7 or 9, and channels in an order
 * (FUN_012fbda0's and FUN_0131fea0's checks) */
inline bool isRenderTargetFormat(u32 dataFormat)
{
    const u32 surfaceFormat = dataFormat & 0xff;
    if (surfaceFormat < 1 || surfaceFormat > 22)
        return false;
    switch (surfaceFormat) {
    case 8:
    case 9:
        if ((dataFormat >> 8 & 0xf) == 9)
            return false;
        break;
    case 13:
    case 15:
        return false;
    default:
        break;
    }
    switch (dataFormat >> 8 & 0xf) {
    case 0:
    case 1:
    case 4:
    case 5:
    case 7:
    case 9:
        break;
    default:
        return false;
    }
    return FUN_012fd3e0(dataFormat, 0);
}

/* derived name: sets the target's colour register from a data format
 * (leaf_012fbda0.cpp) */
void FUN_012fbda0(RenderTarget0149a070 *target, u32 dataFormat);

struct Texture01499fa0;

struct RenderTarget0149a070 { /* derived name, from the header's file name */

    void setBaseAddress(void *baseAddr)
    {
        if (reinterpret_cast<u64>(baseAddr) & 0xff) {
            FUN_012fbca0(RENDER_TARGET_HEADER, 250, "setBaseAddress",
                         "baseAddr (0x%p) must be 256-byte-aligned!", baseAddr);
            DEBUG_BREAK();
        }
        FUN_012fbf40(this, static_cast<u32>(reinterpret_cast<u64>(baseAddr) >> 8));
    }

    void setCmaskAddress(void *cmaskAddr)
    {
        if (reinterpret_cast<u64>(cmaskAddr) & 0xff) {
            FUN_012fbca0(RENDER_TARGET_HEADER, 491, "setCmaskAddress",
                         "cmaskAddr (0x%p) must be 256-byte-aligned!", cmaskAddr);
            DEBUG_BREAK();
        }
        cmaskAddress = static_cast<u32>(reinterpret_cast<u64>(cmaskAddr) >> 8);
    }

    void setFmaskAddress(void *fmaskAddr)
    {
        if (reinterpret_cast<u64>(fmaskAddr) & 0xff) {
            FUN_012fbca0(RENDER_TARGET_HEADER, 535, "setFmaskAddress",
                         "fmaskAddr (0x%p) must be 256-byte-aligned!", fmaskAddr);
            DEBUG_BREAK();
        }
        FUN_012fc330(this, static_cast<u32>(reinterpret_cast<u64>(fmaskAddr) >> 8));
    }

    void setAddresses(void *baseAddr, void *cmaskAddr, void *fmaskAddr); /* derived name */

    /* the fast clear bit (13) of the format word; not with the linear
     * aligned tile mode (8) */
    void setCmaskFastClearEnable(bool enable)
    {
        if (enable && (attributes & 0x1f) == 8) {
            FUN_012fbca0(RENDER_TARGET_HEADER, 329, "setCmaskFastClearEnable",
                         "Can not enable CMASK if tile mode is kTileModeDisplay_LinearAligned");
            DEBUG_BREAK();
        }
        colorInfo = (colorInfo & ~0x2000u) | (enable ? 0x2000u : 0);
    }

    /* derived name: the target over a texture's surface at a mip level
     * (FUN_0131fea0's, inlined; below the texture's definition) */
    inline bool initFromTexture(const Texture01499fa0 *texture, u32 mipLevel);

    /* the first and last slice of the view (bits 0 to 10 and 13 to 23 of
     * the view word; FUN_0131f630's `and eax, 0xff001800` for 0 and 0),
     * each checked as the depth target's and the texture's are
     * (leaf_01499280.cpp; FUN_0131fea0's reports at 0x132058e, 0x13205bc
     * and 0x13205e7 name lines 261 to 263) */
    void setArrayView(u32 baseArraySliceIndex, u32 lastArraySliceIndex)
    {
        if (!(baseArraySliceIndex < 2048)) {
            FUN_012fbca0(RENDER_TARGET_HEADER, 261, "setArrayView",
                         "baseArraySliceIndex (%u) must be in the range [0..2047].",
                         baseArraySliceIndex);
            DEBUG_BREAK();
        }
        if (!(lastArraySliceIndex < 2048)) {
            FUN_012fbca0(RENDER_TARGET_HEADER, 262, "setArrayView",
                         "lastArraySliceIndex (%u) must be in the range [0..2047].",
                         lastArraySliceIndex);
            DEBUG_BREAK();
        }
        if (!(baseArraySliceIndex <= lastArraySliceIndex)) {
            FUN_012fbca0(
                RENDER_TARGET_HEADER, 263, "setArrayView",
                "baseArraySliceIndex (%u) must not be larger than lastArraySliceIndex (%u)",
                baseArraySliceIndex, lastArraySliceIndex);
            DEBUG_BREAK();
        }
        view = (view & 0xff001800) | (baseArraySliceIndex & 0x7ff) |
               (lastArraySliceIndex & 0x7ff) << 13;
    }

    /* derived names: the data format of the format word, FUN_012fbf10's */
    int dataFormat() const
    {
        return FUN_012fd020((colorInfo >> 2) & 0x1f, (colorInfo >> 8) & 7, (colorInfo >> 11) & 3);
    }

    /* derived name: the bytes of an element of the data format (the format
     * word in a local of its own, the one FUN_001a6890's kind reuses) */
    u32 bytesPerElement() const
    {
        Format012fd300 format;
        format.asInt = FUN_012fbf10(this);
        return FUN_012fd390(&format);
    }

    /* derived names: the bits of an address in 256-byte blocks that the
     * pipe and bank swizzle owns (as the depth target's; the alternate counts
     * when bit 31 of the format word is set; declared inline, as the four
     * setters and getters each hold its body) */
    inline u32 swizzleMask() const
    {
        u32 tileMode = attributes & 0x1f;
        bool alternate = (colorInfo & 0x80000000) != 0;
        u32 kind = dataFormat() & 0xff;
        u32 bitsPerElement = kind > 60 ? 0 : D_15253d0[kind] * kindScale012fd360(kind);
        u32 fragments = 1u << ((attributes >> 15) & 3);
        u32 bits;
        u32 shift;
        if (alternate) {
            FUN_001a72f0(&bits, tileMode, bitsPerElement, fragments);
            shift = 4;
        } else {
            FUN_001a7180(&bits, tileMode, bitsPerElement, fragments);
            shift = 3;
        }
        return ((1u << (bits + 1)) - 1) << shift;
    }

    /* derived names: whether the color surface is swizzled (a format and a
     * tile mode FUN_001a44c0 accepts), and the fmask (samples in bits 12 to
     * 14 of the attributes, its tile mode in 5 to 9) */
    bool swizzled() const
    {
        return (dataFormat() & 0xff) != 0 && FUN_001a44c0(attributes & 0x1f);
    }

    bool fmaskSwizzled() const
    {
        return (attributes & 0x7000) != 0 && FUN_001a44c0((attributes >> 5) & 0x1f);
    }

    /* derived name: the fmask's address in 256-byte blocks without the
     * swizzle bits (FUN_01329d40) */
    u32 fmaskAddress() const
    {
        u32 address = fmaskAddress256;
        if (fmaskSwizzled()) {
            address &= ~swizzleMask();
        }
        return address;
    }

    /* derived names: the fmask's data format for its samples' and
     * fragments' log2 (bits 12 to 14 and 15 and 16 of the attributes), and
     * the bits of its address the swizzle owns (one fragment, its tile mode
     * in bits 5 to 9) */
    u32 fmaskDataFormat() const
    {
        switch (((attributes >> 15) & 3) | ((attributes >> 8) & 0x70)) {
        case 0x10:
            return 0x2c;
        case 0x11:
            return 0x2f;
        case 0x20:
            return 0x2d;
        case 0x21:
            return 0x30;
        case 0x22:
            return 0x31;
        case 0x30:
            return 0x2e;
        case 0x31:
            return 0x33;
        case 0x32:
            return 0x35;
        case 0x33:
            return 0x36;
        case 0x40:
            return 0x32;
        case 0x41:
            return 0x34;
        case 0x42:
            return 0x37;
        case 0x43:
            return 0x38;
        default:
            return 0;
        }
    }

    u32 fmaskSwizzleMask() const
    {
        u32 kind = fmaskDataFormat();
        u32 tileMode = (attributes >> 5) & 0x1f;
        u32 bitsPerElement = D_15253d0[kind];
        u32 bits;
        u32 shift;
        if (colorInfo & 0x80000000) {
            FUN_001a72f0(&bits, tileMode, bitsPerElement, 1);
            shift = 4;
        } else {
            FUN_001a7180(&bits, tileMode, bitsPerElement, 1);
            shift = 3;
        }
        return ((1u << (bits + 1)) - 1) << shift;
    }

    u32 baseAddress256; /* +0x0 */
    u32 pitch;          /* +0x4: the pitch's tile count in bits 0 to 10, the fmask's in 20 to 30 */
    u32 slice;          /* +0x8: the slice's tile count in bits 0 to 21 */
    u32 view;           /* +0xc: the first slice in bits 0 to 10, the last in 13 to 23 */
    u32 colorInfo; /* +0x10: format in bits 2 to 6, channel type 8 to 10, order 11 and 12, fast clear 13, compression 14, the alternate swizzle in 31 */
    u32 attributes; /* +0x14: tile mode in bits 0 to 4, the fmask's 5 to 9, fmask samples 12 to 14, the fragments' log2 15 and 16 */
    u32 word18;     /* +0x18: bits 5, 6 and 9 tested by FUN_001add40 */
    u32 cmaskAddress; /* +0x1c: the cmask address in 256-byte blocks */
    u8 unknown20[0x4];
    u32 fmaskAddress256; /* +0x24 */
    u32 fmaskSlice;      /* +0x28: the fmask's slice tile count in bits 0 to 21 */
    /* +0x2c, +0x30: the clear color's two words (the registers after the
     * fmask slice; FUN_0131f630 sets both) */
    u32 clearWord0;
    u32 clearWord1;
    u32 word34; /* +0x34: a texture's +0x1c (FUN_0131fea0) */
    u8 unknown38[0x4];
    /* +0x3c: the word FUN_012fb8d0 writes in a nop packet after the fourteen
     * registers */
    u32 word3c;
};

/* derived name: sets a render target in a slot of a command buffer
 * (leaf_012fb8d0.cpp; its buffer the one of tlg_game_commandbuffer.h) */
struct CommandBuffer01496a80;
void FUN_012fb8d0(CommandBuffer01496a80 *buffer, u32 slot, const RenderTarget0149a070 *target);

#define TEXTURE_HEADER /* derived name */                                                          \
    "C:\\Program Files (x86)\\SCE\\ORBIS SDKs\\3.500\\target\\include_common\\gnm/texture.h"

/* derived names: the types of a texture (bits 28 to 31 of its fourth
 * register), as CreateResoruce's switch tells them apart (JsTex.cpp) */
enum {
    TEXTURE_TYPE_1D = 8,
    TEXTURE_TYPE_2D = 9,
    TEXTURE_TYPE_3D = 10,
    TEXTURE_TYPE_CUBEMAP = 11,
    TEXTURE_TYPE_1D_ARRAY = 12,
    TEXTURE_TYPE_2D_ARRAY = 13,
    TEXTURE_TYPE_2D_MSAA = 14,
    TEXTURE_TYPE_2D_ARRAY_MSAA = 15,
};

struct Texture01499fa0 { /* derived name, from the header's file name */
    void setArrayView(u32 baseArraySliceIndex, u32 lastArraySliceIndex);

    /* derived names: the bits of an address in 256-byte blocks that the
     * pipe and bank swizzle owns (as the depth target's; the fragments count
     * only for the types from 14 on, the multisampled ones; the alternate
     * counts when bit 24 of +0x18 is set) */
    u32 swizzleMask() const
    {
        u32 tileMode = (word0c >> 20) & 0x1f;
        bool alternate = (word18 & 0x1000000) != 0;
        u32 kind = (word4 >> 20) & 0x3f;
        u32 bitsPerElement = kind > 60 ? 0 : D_15253d0[kind] * kindScale012fd360(kind);
        u32 msaaFragments = 1u << ((word0c >> 16) & 0xf);
        u32 fragments = (word0c >> 28) >= 14 ? msaaFragments : 1;
        u32 bits;
        u32 shift;
        if (alternate) {
            FUN_001a72f0(&bits, tileMode, bitsPerElement, fragments);
            shift = 4;
        } else {
            FUN_001a7180(&bits, tileMode, bitsPerElement, fragments);
            shift = 3;
        }
        return ((1u << (bits + 1)) - 1) << shift;
    }

    /* derived name: whether the surface is swizzled: a format and a tile
     * mode FUN_001a44c0 accepts */
    bool swizzled() const
    {
        return (word4 & 0x3f00000) != 0 && FUN_001a44c0((word0c >> 20) & 0x1f);
    }

    /* derived names: the data format (the surface format in bits 0 to 7,
     * the channel type in 8 to 11, the four channels' selects in 12 to 23)
     * and the fragments' log2 of a multisampled type (14 and up) */
    Format012fd300 dataFormat() const
    {
        Format012fd300 format;
        format.asInt = 0;
        format.kind = word4 >> 20 & 0x3f;
        format.channelType = word4 >> 26 & 0xf;
        format.channelX = word0c & 7;
        format.channelY = word0c >> 3 & 7;
        format.channelZ = word0c >> 6 & 7;
        format.channelW = word0c >> 9 & 7;
        return format;
    }

    u32 numFragmentsLog2() const
    {
        return (word0c >> 28) >= 14 ? (word0c >> 16) & 0xf : 0;
    }

    /* the height, the depth and the last slice, named by CreateResoruce's
     * checks (0x15ce5f0, 0x15ce605, 0x15ce5ce); the others derived names:
     * a multisampled type has one level: it counts its fragments where the
     * others keep their last level */
    u32 getType() const
    {
        return word0c >> 28;
    }

    u32 getWidth() const
    {
        return (word8 & 0x3fff) + 1;
    }

    u32 getHeight() const
    {
        return (word8 >> 14 & 0x3fff) + 1;
    }

    u32 getDepth() const
    {
        return (word10 & 0x1fff) + 1;
    }

    u32 getLastArraySliceIndex() const
    {
        return sliceView >> 13 & 0x1fff;
    }

    u32 getLastMipLevelIndex() const
    {
        return getType() >= TEXTURE_TYPE_2D_MSAA ? 0 : word0c >> 16 & 0xf;
    }

    /* derived name: the first and the last mip level (none for a multisampled
     * type, whose fields are its fragments): the view makers' (0x1324ec5,
     * 0x1322151) */
    void setMipLevelRange(u32 baseLevel, u32 lastLevel)
    {
        if (getType() < TEXTURE_TYPE_2D_MSAA)
            word0c = (word0c & ~0xff000u) | (baseLevel & 0xf) << 12 | (lastLevel & 0xf) << 16;
    }

    u32 baseAddress256; /* +0x0: the base address's low 32 bits in 256-byte blocks */
    u32 word4; /* +0x4: the base address's high bits in bits 0 to 5, the data format's kind in 20 to 25 */
    u32 word8; /* +0x8: the width less one in bits 0 to 13, the height less one in 14 to 27 */
    u32 word0c; /* +0xc: the fragments' log2 in bits 16 to 19, the tile mode in 20 to 24, the type in 28 to 31 */
    u32 word10;    /* +0x10: the depth less one in bits 0 to 12, the pitch less one in 13 to 26 */
    u32 sliceView; /* +0x14: the base slice in bits 0 to 12, the last in 13 to 25 */
    u32 word18;    /* +0x18: bit 21 and the alternate swizzle in bit 24 */
    u32 word1c;    /* +0x1c: copied to a render target's +0x34 (FUN_0131fea0) */
};

/* derived names: the setters and getters of the base address in 256-byte
 * blocks and of its swizzle bits */
void FUN_012fcb30(Texture01499fa0 *texture, u32 baseAddr256);
void FUN_012fcc50(Texture01499fa0 *texture, u8 swizzle);
u32 FUN_012fcd90(const Texture01499fa0 *texture);
u8 FUN_012fceb0(const Texture01499fa0 *texture);

/* the target over the texture's surface at the mip level, false when the
 * texture's format, fragments or surface cannot be a target's (FUN_0131fea0
 * from 0x131fed3 to 0x13204e0): the slices of the texture (a 3D one's
 * depth at the level), its data format, on Neo the texture's bit 21 and
 * +0x1c, the surface's pitch, slice and tile mode, the level's width and
 * height, and the base address of the level with the texture's swizzle */
inline bool RenderTarget0149a070::initFromTexture(const Texture01499fa0 *texture, u32 mipLevel)
{
    const Format012fd300 format = texture->dataFormat();
    const u32 numSamples = texture->numFragmentsLog2();
    if (!isRenderTargetFormat(format.asInt))
        return false;
    if (texture->numFragmentsLog2() > numSamples)
        return false;
    if (FUN_012fcfd0() == 1 && !(texture->word18 & 0x1000000) && texture->word1c != 0)
        return false;
    *this = RenderTarget0149a070();
    if (texture->word18 & 0x1000000)
        word18 |= 0x18;
    u32 arrayMode; /* derived name */
    if (FUN_001a7060(&arrayMode, (texture->word0c >> 20) & 0x1f) != 0)
        return false;
    if ((texture->word0c >> 28) == 10) {
        const u32 levelDepth = ((texture->word10 & 0x1fff) + 1) >> mipLevel;
        const u32 depth = levelDepth > 1 ? levelDepth : 1;
        view = (view & 0xff001800) | ((depth - 1) << 13 & 0xffe000);
    } else {
        view = (view & 0xff001800) | (texture->sliceView & 0xffe7ff);
    }
    FUN_012fbda0(this, texture->dataFormat().asInt);
    colorInfo &= ~0x6000u;
    if (FUN_012fcfd0() == 1 && (texture->word18 & 0x200000)) {
        colorInfo |= 0x10000000;
        const u32 kind = dataFormat() & 0xff;
        const u32 bitsPerElement = kind > 60 ? 0 : D_15253d0[kind];
        const u32 blockSize = bitsPerElement == 8 ? 0 : bitsPerElement == 16 ? 1 : 2;
        word18 = (word18 & ~0x26cu) | blockSize << 2 | 0x200;
        word34 = texture->word1c;
    }
    SurfaceParams001aebe0 params;
    if (FUN_001ada10(&params, texture, mipLevel, 0) != 0)
        return false;
    SurfaceInfo001aebe0 info;
    if (FUN_001a44e0(&info, &params) != 0)
        return false;
    if ((info.pitch | info.height) & 7)
        return false;
    attributes = (attributes & ~0x7000u) | (numSamples & 7) << 12;
    attributes = (attributes & ~0x18000u) | (texture->numFragmentsLog2() & 3) << 15;
    pitch = (pitch & ~0x7ffu) | ((info.pitch / 8 - 1) & 0x7ff);
    slice = (slice & ~0x3fffffu) | ((info.pitch * info.height / 64 - 1) & 0x3fffff);
    const u32 levelWidth = ((texture->word8 & 0x3fff) + 1) >> mipLevel;
    const u32 width = levelWidth > 1 ? levelWidth : 1;
    const u32 levelHeight = (((texture->word8 >> 14) & 0x3fff) + 1) >> mipLevel;
    const u32 height = levelHeight > 1 ? levelHeight : 1;
    word3c = static_cast<u16>(width) | height << 16;
    colorInfo = (colorInfo & 0x7fffffff) | (texture->word18 << 7 & 0x80000000);
    const u32 tileMode = info.tileMode & 0x1f;
    attributes = (attributes & ~0x1fu) | tileMode;
    attributes = (attributes & ~0x3e0u) | tileMode << 5;
    u64 offset = 0;
    u64 size = 0;
    if (FUN_001ae8e0(&offset, &size, texture, mipLevel, 0) != 0)
        return false;
    FUN_012fbf40(this,
                 static_cast<u32>(((static_cast<u64>(FUN_012fcd90(texture)) << 8) + offset) >> 8));
    setCmaskAddress(0);
    setFmaskAddress(0);
    const u8 swizzle = FUN_012fceb0(texture);
    if ((colorInfo & 0x80000000) && swizzled()) {
        const u32 mask = swizzleMask();
        baseAddress256 = (baseAddress256 & ~mask) | (static_cast<u32>(swizzle) << 4 & mask);
    }
    return true;
}

#endif
