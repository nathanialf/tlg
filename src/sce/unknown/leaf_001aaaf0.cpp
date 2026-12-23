/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include <tmmintrin.h>

#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_format_table.h"
#include "tlg_sce_object001a44b0.h"
#include "tlg_sce_surface.h"

bool FUN_001a6f10(unsigned value);      /* derived name: a power of two (leaf_001a6f10.cpp) */
int FUN_001a70c0(u32 *out, u32 format); /* derived name (leaf_001a72a0.cpp) */
int FUN_001a70f0(u32 *out, u32 format); /* derived name (leaf_001a72a0.cpp) */
int FUN_001a7120(u32 *out, u32 format); /* derived name (leaf_001a72a0.cpp) */
int FUN_001a72a0(u32 *out, u32 format); /* derived name (leaf_001a72a0.cpp) */
int FUN_001a71f0(u32 a, u32 b, u32 c, u32 *out0, u32 *out2, u32 *out4,
                 u32 *out6); /* derived name (leaf_001a72a0.cpp) */
int FUN_001a7360(u32 a, u32 b, u32 c, u32 *out0, u32 *out8, u32 *out10,
                 u32 *out12);     /* derived name (leaf_001a72a0.cpp) */
int FUN_001a6f50(int kind);       /* derived name (leaf_001a6f50.cpp) */
int FUN_001a6f30(unsigned value); /* derived name: log2 (leaf_001a6f30.cpp) */

/* derived names: a row's element address (below, behind its first user), and the tiling kernels, which
 * stand at the end of the file: FUN_001abaf0 and FUN_001ac1d0 choose among them. */
int FUN_001ab020(u64 *out, u32 x, u32 y, u32 z, u32 fragment, u32 pitch, u32 slicePitch,
                 u32 bitsPerFragment, u32 fragments);                /* derived name */
void FUN_001a7410(__m128i *out, const u8 *src, u32 pitch);           /* derived name */
void FUN_001a74a0(__m128i *out, const u8 *src, u32 pitch);           /* derived name */
void FUN_001a7530(__m128i *out, const u8 *src, u32 pitch);           /* derived name */
void FUN_001a7670(__m128i *out, const u8 *src, u32 pitch);           /* derived name */
void FUN_001a7840(__m128 *dst, const u8 *src, u32 pitch);            /* derived name */
void FUN_001a7bd0(__m128i *out, const u8 *src, u32 pitch, u32 step); /* derived name */
void FUN_001a7d50(__m128i *out, const u8 *src, u32 pitch, u32 step); /* derived name */
void FUN_001a7fb0(__m128i *out, const u8 *src, u32 pitch, u32 step); /* derived name */
void FUN_001a82f0(u8 *dst, const u8 *src, u32 pitch, u32 step);      /* derived name */
void FUN_001a87d0(__m128 *dst, const u8 *src, u32 pitch, u32 step);  /* derived name */
void FUN_001a8f50(u8 *dst, const __m128i *src, u32 pitch);           /* derived name */
void FUN_001a8ff0(u8 *dst, const __m128i *src, u32 pitch);           /* derived name */
void FUN_001a9090(u8 *dst, const __m128i *src, u32 pitch);           /* derived name */
void FUN_001a91d0(u8 *dst, const __m128i *src, u32 pitch);           /* derived name */
void FUN_001a93a0(u8 *dst, const __m128 *src, u32 pitch);            /* derived name */
void FUN_001a9730(u8 *dst, const __m128i *src, u32 pitch, u32 step); /* derived name */
void FUN_001a98e0(u8 *dst, const __m128i *src, u32 pitch, u32 step); /* derived name */
void FUN_001a9ad0(u8 *dst, const __m128i *src, u32 pitch, u32 step); /* derived name */
void FUN_001a9e10(u8 *dst, const u8 *src, u32 pitch, u32 step);      /* derived name */
void FUN_001aa350(u8 *dst, const __m128 *src, u32 pitch, u32 step);  /* derived name */

/* derived name: an empty function with no caller, no stored address and no
 * vtable slot in the executable, so nothing shows its parameters: void with
 * none. */
void FUN_001aaad0() /* derived name */ {}

/* derived names: passes its arguments on to FUN_001aaaf0 as a tail call, the
 * only reference to that function, which follows it in the file at +0x10; no
 * reference (the base-object form is not called either). FUN_001aaaf0 fills
 * the object's ints at +0x0 to +0x24 and pointers at +0x28 and +0x30 from the
 * parameter block its second argument points to (tlg_sce_surface.h). The
 * shape of a complete-object constructor delegating to the base-object one,
 * emitted on its own as clang 3.3 does for a linkonce definition (NOTES,
 * rounds 74A and 73B on 0x195fe0); written as a free function on that object
 * until the class is modelled. */
void FUN_001aaae0(Object001aaaf0 *self, const SurfaceParams001aebe0 *params) /* derived name */
{
    FUN_001aaaf0(self, params);
}

/* derived names: the block measured (FUN_001a44e0) and its words, the
 * measure's and the packed bytes kept in `self` (tlg_sce_surface.h) */
int FUN_001aaaf0(Object001aaaf0 *self, const SurfaceParams001aebe0 *params) /* derived name */
{
    if (!params)
        return 0x80d30000;
    SurfaceInfo001aebe0 info = {};
    int result = FUN_001a44e0(&info, params);
    if (result != 0)
        return result;
    self->unknown0 = params->unknown4;
    self->tileMode = params->tileMode;
    self->unknown8 = info.unknown18;
    self->width = params->width;
    self->height = params->height;
    self->depth = params->depth;
    self->bits = params->bits;
    self->height1c = info.height;
    self->unknown20 = info.unknown8;
    self->pitch = info.pitch;
    if (self->bits == 1) {
        self->bits = 8;
        const u32 width = (self->width + 7) / 8;
        self->width = width ? width : 1;
        const u32 pitch = (self->pitch + 7) / 8;
        self->pitch = pitch ? pitch : 1;
    }
    self->bytes = (self->width * self->height * self->depth * self->bits + 7) / 8;
    self->size = static_cast<u32>(info.size);
    return 0;
}

/* derived names: stores the byte offset of the element at (x, y, z) of the
 * first object's surface: the bits per element times x, plus y rows (the
 * pitch times the bits per element) and z slices (a row times the height at
 * +0x1c), the bit sum shifted down by 3, and returns 0; returns 0x80d30000
 * without an output, as the format table's readers in leaf_001a72a0.cpp do.
 * The three offsets are computed before they are summed, as FUN_001aac50's
 * (leaf_001aac50.cpp): slice, row, column in the copies in line (0x1af6fe,
 * 0x1af709, 0x1af712), the row's bits 64 wide before the slice's product
 * (0x1af6f6, 0x1aae9b). */
int FUN_001aac10(const Object001aaaf0 *self, u64 *out, u32 x, u32 y, u32 z) /* derived name */
{
    if (!out) {
        return 0x80d30000;
    }
    const u64 rowBits = self->pitch * self->bits;
    const u64 sliceBits = self->pitch * self->bits * self->height1c;
    const u64 sliceOffset = z * sliceBits;
    const u64 rowOffset = y * rowBits;
    const u64 columnOffset = x * self->bits;
    *out = (columnOffset + rowOffset + sliceOffset) >> 3;
    return 0;
}

/* derived names: copies the box of the first object's surface from a
 * linear buffer of the given row and slice pitches (FUN_001aace0) or back
 * (FUN_001ab100), element by element (1, 2, 4, 8 or 16 bytes; another size
 * copies nothing): 0x80d30000 for a missing argument, an end below its
 * start or past the surface, a row past the row pitch or a slice past the
 * slice pitch; 0 for an empty box; 0x80d30001 for an element past the
 * surface's size. */
// The checks are FUN_001abaf0's. The depth is written in the outer loop: its 64-bit form is made with the
// subtraction (0x1aad64, 0x1aad67), the width's and the height's ahead of the loops (0x1aae0e, 0x1aae15).
int FUN_001aace0(const Object001aaaf0 *surface, void *destination, const void *source,
                 const Box001aac80 *box, u32 rowPitch, u32 slicePitch) /* derived name */
{
    if (!destination || !source || !box)
        return 0x80d30000;
    const u32 left = box->left;
    const u32 top = box->top;
    const u32 front = box->front;
    const u32 right = box->right;
    const u32 bottom = box->bottom;
    const u32 back = box->back;
    if (right < left || bottom < top || back < front)
        return 0x80d30000;
    if (right == left || bottom == top || back == front)
        return 0;
    const u32 width = right - left;
    const u32 height = bottom - top;
    if (right > surface->width || bottom > surface->height || back > surface->depth)
        return 0x80d30000;
    if (width > rowPitch || width * height > slicePitch)
        return 0x80d30000;
    const u64 bytes = surface->bits / 8;
    /* no first value: 0x1aae31 stores a register that was never set for it;
     * FUN_001ab020 writes it for every element (its result is not read) */
    u64 sourceOffset;
    for (u32 z = 0; z < back - front; ++z) {
        for (u32 y = 0; y < height; ++y) {
            for (u32 x = 0; x < width; ++x) {
                u64 offset;
                FUN_001aac10(surface, &offset, left + x, top + y, front + z);
                FUN_001ab020(&sourceOffset, x, y, z, 0, rowPitch, slicePitch, surface->bits, 1);
                if (offset + bytes > surface->size)
                    return 0x80d30001;
                u8 *to = static_cast<u8 *>(destination) + offset;
                const u8 *from = static_cast<const u8 *>(source) + sourceOffset;
                switch (bytes) {
                case 1:
                    *to = *from;
                    break;
                case 2:
                    *reinterpret_cast<u16 *>(to) = *reinterpret_cast<const u16 *>(from);
                    break;
                case 4:
                    *reinterpret_cast<u32 *>(to) = *reinterpret_cast<const u32 *>(from);
                    break;
                case 8:
                    *reinterpret_cast<u64 *>(to) = *reinterpret_cast<const u64 *>(from);
                    break;
                case 16:
                    reinterpret_cast<u64 *>(to)[0] = reinterpret_cast<const u64 *>(from)[0];
                    reinterpret_cast<u64 *>(to)[1] = reinterpret_cast<const u64 *>(from)[1];
                    break;
                }
            }
        }
    }
    return 0;
}

/* derived names: the bit offset of fragment `fragment` of the element at (x, y, z) of a
 * linear surface with `pitch` elements a row and `slicePitch` a slice, each fragment
 * `bitsPerFragment` bits, `fragments` of them (a power of two, at most 8), in bytes;
 * 0x80d30000 without an output or with a bad fragment count. */
// FUN_001aace0, FUN_001ab100, FUN_001ad2b0 and FUN_001ad690 inline it. The element and the bits of an
// element are 64 bits wide from their definitions (0x1ab020 to 0x1ab09f).
int FUN_001ab020(u64 *out, u32 x, u32 y, u32 z, u32 fragment, u32 pitch, u32 slicePitch,
                 u32 bitsPerFragment, u32 fragments) /* derived name */
{
    int result = 0x80d30000;
    if (out && FUN_001a6f10(fragments) && fragments <= 8) {
        const u64 element = z * slicePitch + y * pitch + x;
        const u64 bitsPerElement = (u64)bitsPerFragment * fragments;
        *out = (bitsPerElement * element + fragment * bitsPerFragment) >> 3;
        result = 0;
    }
    return result;
}

/* derived names: FUN_001aace0's twin, the copy out of the surface. */
int FUN_001ab100(const Object001aaaf0 *surface, void *destination, const void *source,
                 const Box001aac80 *box, u32 rowPitch, u32 slicePitch) /* derived name */
{
    if (!destination || !source || !box)
        return 0x80d30000;
    const u32 left = box->left;
    const u32 top = box->top;
    const u32 front = box->front;
    const u32 right = box->right;
    const u32 bottom = box->bottom;
    const u32 back = box->back;
    if (right < left || bottom < top || back < front)
        return 0x80d30000;
    if (right == left || bottom == top || back == front)
        return 0;
    const u32 width = right - left;
    const u32 height = bottom - top;
    if (right > surface->width || bottom > surface->height || back > surface->depth)
        return 0x80d30000;
    if (width > rowPitch || width * height > slicePitch)
        return 0x80d30000;
    const u64 bytes = surface->bits / 8;
    /* no first value: 0x1ab251 stores a register that was never set for it;
     * FUN_001ab020 writes it for every element (its result is not read) */
    u64 sourceOffset;
    for (u32 z = 0; z < back - front; ++z) {
        for (u32 y = 0; y < height; ++y) {
            for (u32 x = 0; x < width; ++x) {
                u64 offset;
                FUN_001aac10(surface, &offset, left + x, top + y, front + z);
                FUN_001ab020(&sourceOffset, x, y, z, 0, rowPitch, slicePitch, surface->bits, 1);
                if (offset + bytes > surface->size)
                    return 0x80d30001;
                u8 *to = static_cast<u8 *>(destination) + sourceOffset;
                const u8 *from = static_cast<const u8 *>(source) + offset;
                switch (bytes) {
                case 1:
                    *to = *from;
                    break;
                case 2:
                    *reinterpret_cast<u16 *>(to) = *reinterpret_cast<const u16 *>(from);
                    break;
                case 4:
                    *reinterpret_cast<u32 *>(to) = *reinterpret_cast<const u32 *>(from);
                    break;
                case 8:
                    *reinterpret_cast<u64 *>(to) = *reinterpret_cast<const u64 *>(from);
                    break;
                case 16:
                    reinterpret_cast<u64 *>(to)[0] = reinterpret_cast<const u64 *>(from)[0];
                    reinterpret_cast<u64 *>(to)[1] = reinterpret_cast<const u64 *>(from)[1];
                    break;
                }
            }
        }
    }
    return 0;
}

/* derived names: the second object's set-up: 8 in the ints at +0x2c and
 * +0x30 (one 64-bit store), then FUN_001ab470 on the block as a tail call.
 * Class and method unknown. */
void FUN_001ab450(Object001ab450 *self, const SurfaceParams001aebe0 *params) /* derived name */
{
    self->unknown2c = 8;
    self->unknown30 = 8;
    FUN_001ab470(self, params);
}

/* derived names: measures a parameter block into the second object (one
 * fragment only; 0x80d30000 otherwise, or FUN_001a44e0's error): the
 * block's words, the measure's pitch, height and +0x8 and +0x18, the tile
 * mode's kind; a block compressed format counted in blocks (1 bit a block of
 * 8 across of 8 bits, linear only; 4 and 8 bits a block of 4 by 4; 16 bits
 * one element; another 0x80d30000); then the packed bytes, the thickness (4
 * for an array mode of 3), an 8 by 8 tile's bytes, the tiles across and per
 * slice. 0x80d30001 for a pitch or height not a whole number of tiles, a
 * +0x24 not a multiple of the thickness or a slice not a whole number of
 * 256-byte blocks; else 0. The checks are remainders: the base's `or
 * edx(pitch), ecx(height)` and `test r8d(+0x24), edx(thickness - 1)` keep
 * the source's operand order, which the late SimplifyCFG and InstCombine
 * fold (after GVN; no Reassociate after them) into one `or` and one `and`. */
int FUN_001ab470(Object001ab450 *self, const SurfaceParams001aebe0 *params) /* derived name */
{
    if (!params || params->fragments != 1)
        return 0x80d30000;
    SurfaceInfo001aebe0 info = {};
    int result = FUN_001a44e0(&info, params);
    if (result != 0)
        return result;
    self->unknown0 = params->unknown4;
    u32 kind;
    FUN_001a7060(&kind, params->tileMode);
    self->tileMode = params->tileMode;
    self->unknown8 = info.unknown18;
    self->kind = kind;
    self->width = params->width;
    self->height = params->height;
    self->depth = params->depth;
    self->bits = params->bits;
    self->pitch = info.pitch;
    self->height20 = info.height;
    self->unknown24 = info.unknown8;
    if (params->compressed) {
        switch (self->bits) {
        case 1: {
            if (self->kind != 0)
                return 0x80d30000;
            self->bits = 8;
            const u32 width = (self->width + 7) / 8;
            self->width = width ? width : 1;
            const u32 pitch = (self->pitch + 7) / 8;
            self->pitch = pitch ? pitch : 1;
            break;
        }
        case 4:
        case 8: {
            self->bits *= 16;
            const u32 width = (self->width + 3) / 4;
            self->width = width ? width : 1;
            const u32 height = (self->height + 3) / 4;
            self->height = height ? height : 1;
            const u32 pitch = (self->pitch + 3) / 4;
            self->pitch = pitch ? pitch : 1;
            const u32 height20 = (self->height20 + 3) / 4;
            self->height20 = height20 ? height20 : 1;
            break;
        }
        case 16:
            break;
        default:
            return 0x80d30000;
        }
    }
    self->bytes = (self->width * self->height * self->depth * self->bits + 7) / 8;
    self->size = static_cast<u32>(info.size);
    self->thickness = self->unknown8 == 3 ? 4 : 1;
    self->tileBytes = 8 * 8 * self->bits * self->thickness / 8; /* an 8 by 8 tile */
    self->tilesAcross = self->pitch / 8;
    const u32 tiles = self->height20 / 8 * self->tilesAcross;
    self->tilesPerSlice = tiles ? tiles : 1;
    if (self->pitch % 8 != 0 || self->height20 % 8 != 0)
        return 0x80d30001;
    if (self->unknown24 % self->thickness != 0)
        return 0x80d30001;
    if (self->pitch * self->height20 * self->thickness * self->bits / 8 % 256 != 0)
        return 0x80d30001;
    return 0;
}

/* derived names: FUN_001aac10's kin for the second object's surface: stores
 * the byte offset of the element at (x, y, z): the element's index inside
 * its 8 by 8 tile (FUN_001ab7e0) times the bits per element, plus the tile's
 * own offset (the tiles across, the tile's bytes, z over the thickness
 * times the tiles of a slice), the sum in bits shifted down by 3; returns 0,
 * or 0x80d30000 without an output. */
// FUN_001af4a0 inlines it. The element is multiplied by the bits (0x1ab70e) before the tile's offset is summed.
int FUN_001ab6b0(const Object001ab450 *self, u64 *out, u32 x, u32 y, u32 z) /* derived name */
{
    if (!out)
        return 0x80d30000;
    const u64 element = FUN_001ab7e0(x, y, z, self->bits, self->kind, self->unknown8);
    const u64 slice = z / self->thickness * self->tilesPerSlice * self->tileBytes;
    const u64 elementOffset = element * self->bits;
    const u64 tile = ((x >> 3) + (y >> 3) * (u64)self->tilesAcross) * self->tileBytes + slice;
    *out = (elementOffset + tile * 8) >> 3;
    return 0;
}

/* derived names: FUN_001ab6b0's twin that leaves the offset in bits; returns
 * 0, or 0x80d30000 without an output. No caller in the executable. */
int FUN_001ab750(const Object001ab450 *self, u64 *out, u32 x, u32 y, u32 z) /* derived name */
{
    if (!out)
        return 0x80d30000;
    const u64 element = FUN_001ab7e0(x, y, z, self->bits, self->kind, self->unknown8);
    const u64 slice = z / self->thickness * self->tilesPerSlice * self->tileBytes;
    const u64 elementOffset = element * self->bits;
    const u64 tile = ((x >> 3) + (y >> 3) * (u64)self->tilesAcross) * self->tileBytes + slice;
    *out = elementOffset + tile * 8;
    return 0;
}

/* derived names: the index of the element at (x, y, z) inside its 8 by 8
 * tile, from the bits per element, the tile mode's kind (0, 1, 2 and 4 are
 * read) and the measure's +0x18 (3, 7, 9, 10, 13 and 15 give 4 slices to a
 * tile, 8 and 14 give 8, the others 1: `mov ecx, 0xa688; bt ecx, r9d` and
 * `mov ecx, 0x4100`). Each bit of the index is one low bit of x, y or z; kind
 * 0 orders them by the element size, kind 4 by the element size and the
 * slices; 0 for a kind or size it does not know. The slice count is a switch
 * on +0x18 in each branch that needs it (each is its own pair of bit tests
 * in the base). Defined here beside its callers (moved from leaf_001ab7e0.cpp
 * in round 1446B): FUN_001abaf0's base keeps the bits it read before the call
 * in a register after it, so the call is known not to write memory, which
 * the compiler learns only from a body in the same file. */
static u32 bit001ab7e0(u32 value, u32 n) /* derived name: bit n of a coordinate */
{
    return (value >> n) & 1;
}

u32 FUN_001ab7e0(u32 x, u32 y, u32 z, u32 bits, u32 kind, u32 layout) /* derived name */
{
    if (kind == 0) {
        switch (bits) {
        case 8:
            return bit001ab7e0(x, 0) | bit001ab7e0(x, 1) << 1 | bit001ab7e0(x, 2) << 2 |
                   bit001ab7e0(y, 1) << 3 | bit001ab7e0(y, 0) << 4 | bit001ab7e0(y, 2) << 5;
        case 16:
            return bit001ab7e0(x, 0) | bit001ab7e0(x, 1) << 1 | bit001ab7e0(x, 2) << 2 |
                   bit001ab7e0(y, 0) << 3 | bit001ab7e0(y, 1) << 4 | bit001ab7e0(y, 2) << 5;
        case 32:
            return bit001ab7e0(x, 0) | bit001ab7e0(x, 1) << 1 | bit001ab7e0(y, 0) << 2 |
                   bit001ab7e0(x, 2) << 3 | bit001ab7e0(y, 1) << 4 | bit001ab7e0(y, 2) << 5;
        case 64:
            return bit001ab7e0(x, 0) | bit001ab7e0(y, 0) << 1 | bit001ab7e0(x, 1) << 2 |
                   bit001ab7e0(x, 2) << 3 | bit001ab7e0(y, 1) << 4 | bit001ab7e0(y, 2) << 5;
        default:
            return 0;
        }
    } else if (kind == 1 || kind == 2) {
        u32 index = bit001ab7e0(x, 0) | bit001ab7e0(y, 0) << 1 | bit001ab7e0(x, 1) << 2 |
                    bit001ab7e0(y, 1) << 3 | bit001ab7e0(x, 2) << 4 | bit001ab7e0(y, 2) << 5;
        switch (layout) {
        case 8:
        case 14: /* 8 slices */
            index |= bit001ab7e0(z, 2) << 8;
            /* fall through */
        case 3:
        case 7:
        case 9:
        case 10:
        case 13:
        case 15: /* 4 slices */
            index |= bit001ab7e0(z, 0) << 6 | bit001ab7e0(z, 1) << 7;
            break;
        }
        return index;
    } else if (kind == 4) {
        u32 index;
        switch (layout) {
        case 3:
        case 7:
        case 9:
        case 10:
        case 13:
        case 15: /* 4 slices */
            index = 0;
            break;
        case 8:
        case 14: /* 8 slices */
            index = bit001ab7e0(z, 2) << 8;
            break;
        default:
            return 0;
        }
        switch (bits) {
        case 8:
        case 16:
            return index | bit001ab7e0(x, 0) | bit001ab7e0(y, 0) << 1 | bit001ab7e0(x, 1) << 2 |
                   bit001ab7e0(y, 1) << 3 | bit001ab7e0(z, 0) << 4 | bit001ab7e0(z, 1) << 5 |
                   bit001ab7e0(x, 2) << 6 | bit001ab7e0(y, 2) << 7;
        case 32:
            return index | bit001ab7e0(x, 0) | bit001ab7e0(y, 0) << 1 | bit001ab7e0(x, 1) << 2 |
                   bit001ab7e0(z, 0) << 3 | bit001ab7e0(y, 1) << 4 | bit001ab7e0(z, 1) << 5 |
                   bit001ab7e0(x, 2) << 6 | bit001ab7e0(y, 2) << 7;
        case 64:
        case 128:
            return index | bit001ab7e0(x, 0) | bit001ab7e0(y, 0) << 1 | bit001ab7e0(z, 0) << 2 |
                   bit001ab7e0(x, 1) << 3 | bit001ab7e0(y, 1) << 4 | bit001ab7e0(z, 1) << 5 |
                   bit001ab7e0(x, 2) << 6 | bit001ab7e0(y, 2) << 7;
        default:
            return index;
        }
    }
    return 0;
}

/* derived name: one tile's copy, called with the row and slice pitches (the
 * one-slice loops take only the first) */
typedef void (*TileCopy001abaf0)(void *dst, const void *src, u32 rowPitch, u32 slicePitch);

/* derived names: the copies of FUN_001aace0 and FUN_001ab100 for the first
 * of the other two objects: FUN_001abaf0 copies the linear buffer at
 * `source` into the surface at `destination`, FUN_001ac1d0 the surface at
 * `source` into the linear buffer at `destination`. A box of whole 8 by 8
 * tiles and whole slices of tiles, on a surface 16-byte aligned, of 8 to
 * 128-bit elements and the tile kind 1 or 4, is copied a tile at a time by
 * the tile copy for its element size; any other element by element. */
// The tile path and the element path share the tests; the element's offset in the tiled surface is FUN_001ab6b0
// in line, the linear one FUN_001ab020 (both called with the box's coordinates, 0x1abdb0 to 0x1abe2c).
int FUN_001abaf0(const Object001ab450 *surface, void *destination, const void *source,
                 const Box001aac80 *box, u32 rowPitch, u32 slicePitch) /* derived name */
{
    if (!destination || !source || !box)
        return 0x80d30000;
    const u32 left = box->left;
    const u32 top = box->top;
    const u32 front = box->front;
    const u32 right = box->right;
    const u32 bottom = box->bottom;
    const u32 back = box->back;
    if (right < left || bottom < top || back < front)
        return 0x80d30000;
    if (right == left || bottom == top || back == front)
        return 0;
    const u32 width = right - left;
    const u32 height = bottom - top;
    const u32 depth = back - front;
    if (right > surface->width || bottom > surface->height || back > surface->depth)
        return 0x80d30000;
    if (width > rowPitch || width * height > slicePitch)
        return 0x80d30000;
    const bool wholeTiles = ((left | top | right | bottom) & 7) == 0;
    TileCopy001abaf0 copy = 0;
    const u32 kind = surface->kind;
    const u32 elementBits = surface->bits;
    const u32 elementBytes = elementBits / 8;
    if (kind == 1) {
        switch (elementBits) {
        case 8:
            copy = reinterpret_cast<TileCopy001abaf0>(FUN_001a7410);
            break;
        case 16:
            copy = reinterpret_cast<TileCopy001abaf0>(FUN_001a74a0);
            break;
        case 32:
            copy = reinterpret_cast<TileCopy001abaf0>(FUN_001a7530);
            break;
        case 64:
            copy = reinterpret_cast<TileCopy001abaf0>(FUN_001a7670);
            break;
        case 128:
            copy = reinterpret_cast<TileCopy001abaf0>(FUN_001a7840);
            break;
        }
    } else if (kind == 4) {
        switch (elementBits) {
        case 8:
            copy = reinterpret_cast<TileCopy001abaf0>(FUN_001a7bd0);
            break;
        case 16:
            copy = reinterpret_cast<TileCopy001abaf0>(FUN_001a7d50);
            break;
        case 32:
            copy = reinterpret_cast<TileCopy001abaf0>(FUN_001a7fb0);
            break;
        case 64:
            copy = reinterpret_cast<TileCopy001abaf0>(FUN_001a82f0);
            break;
        case 128:
            copy = reinterpret_cast<TileCopy001abaf0>(FUN_001a87d0);
            break;
        }
    }
    if (copy && (reinterpret_cast<u64>(destination) & 0xf) == 0 && wholeTiles &&
        front % surface->thickness == 0 && back % surface->thickness == 0) {
        const u32 thickness = surface->thickness;
        const u32 tileLeft = left / 8;
        const u32 tileTop = top / 8;
        const u32 tileFront = front / thickness;
        const u32 tileBack = back / thickness;
        const u32 tileBottom = bottom / 8;
        const u32 tileRight = right / 8;
        const u64 bits = surface->bits;
        const u64 element = FUN_001ab7e0(tileLeft * 8, tileTop * 8, tileFront * thickness,
                                         surface->bits, surface->kind, surface->unknown8);
        const u64 slice = tileFront * surface->tilesPerSlice * surface->tileBytes;
        const u64 elementOffset = element * bits;
        const u64 tile =
            (tileLeft + tileTop * (u64)surface->tilesAcross) * surface->tileBytes + slice;
        u8 *const start = static_cast<u8 *>(destination) + ((elementOffset + tile * 8) >> 3);
        for (u32 z = 0; z < tileBack - tileFront; ++z) {
            for (u32 y = 0; y < tileBottom - tileTop; ++y) {
                const u8 *from =
                    static_cast<const u8 *>(source) +
                    (y * 8 * rowPitch + z * slicePitch * surface->thickness) * surface->bits / 8;
                u8 *to = start + (z * surface->tilesPerSlice + y * surface->tilesAcross) *
                                     surface->tileBytes;
                for (u32 x = 0; x < tileRight - tileLeft; ++x) {
                    copy(to, from, rowPitch, slicePitch);
                    to += surface->tileBytes;
                    from += 8 * surface->bits / 8;
                }
            }
        }
        return 0;
    }
    const u64 bytes = elementBytes;
    /* no first value: 0x1abd5f stores a register that was never set for it;
     * FUN_001ab020 writes it for every element (its result is not read) */
    u64 sourceOffset;
    for (u32 z = 0; z < depth; ++z) {
        for (u32 y = 0; y < height; ++y) {
            for (u32 x = 0; x < width; ++x) {
                u64 offset;
                FUN_001ab6b0(surface, &offset, left + x, top + y, front + z);
                FUN_001ab020(&sourceOffset, x, y, z, 0, rowPitch, slicePitch, surface->bits, 1);
                if (offset + bytes > surface->size)
                    return 0x80d30001;
                u8 *to = static_cast<u8 *>(destination) + offset;
                const u8 *from = static_cast<const u8 *>(source) + sourceOffset;
                switch (bytes) {
                case 1:
                    *to = *from;
                    break;
                case 2:
                    *reinterpret_cast<u16 *>(to) = *reinterpret_cast<const u16 *>(from);
                    break;
                case 4:
                    *reinterpret_cast<u32 *>(to) = *reinterpret_cast<const u32 *>(from);
                    break;
                case 8:
                    *reinterpret_cast<u64 *>(to) = *reinterpret_cast<const u64 *>(from);
                    break;
                case 16:
                    reinterpret_cast<u64 *>(to)[0] = reinterpret_cast<const u64 *>(from)[0];
                    reinterpret_cast<u64 *>(to)[1] = reinterpret_cast<const u64 *>(from)[1];
                    break;
                }
            }
        }
    }
    return 0;
}

// FUN_001abaf0's twin, the copy out of the surface: `source` is the tiled surface (tested for its alignment at
// 0x1ac3df and read at 0x1ac57b ff.), `destination` the linear buffer (written at 0x1ac58a ff.).
int FUN_001ac1d0(const Object001ab450 *surface, void *destination, void *source,
                 const Box001aac80 *box, u32 rowPitch, u32 slicePitch) /* derived name */
{
    if (!destination || !source || !box)
        return 0x80d30000;
    const u32 left = box->left;
    const u32 top = box->top;
    const u32 front = box->front;
    const u32 right = box->right;
    const u32 bottom = box->bottom;
    const u32 back = box->back;
    if (right < left || bottom < top || back < front)
        return 0x80d30000;
    if (right == left || bottom == top || back == front)
        return 0;
    const u32 width = right - left;
    const u32 height = bottom - top;
    const u32 depth = back - front;
    if (right > surface->width || bottom > surface->height || back > surface->depth)
        return 0x80d30000;
    if (width > rowPitch || width * height > slicePitch)
        return 0x80d30000;
    const bool wholeTiles = ((left | top | right | bottom) & 7) == 0;
    TileCopy001abaf0 copy = 0;
    const u32 kind = surface->kind;
    const u32 elementBits = surface->bits;
    const u32 elementBytes = elementBits / 8;
    if (kind == 1) {
        switch (elementBits) {
        case 8:
            copy = reinterpret_cast<TileCopy001abaf0>(FUN_001a8f50);
            break;
        case 16:
            copy = reinterpret_cast<TileCopy001abaf0>(FUN_001a8ff0);
            break;
        case 32:
            copy = reinterpret_cast<TileCopy001abaf0>(FUN_001a9090);
            break;
        case 64:
            copy = reinterpret_cast<TileCopy001abaf0>(FUN_001a91d0);
            break;
        case 128:
            copy = reinterpret_cast<TileCopy001abaf0>(FUN_001a93a0);
            break;
        }
    } else if (kind == 4) {
        switch (elementBits) {
        case 8:
            copy = reinterpret_cast<TileCopy001abaf0>(FUN_001a9730);
            break;
        case 16:
            copy = reinterpret_cast<TileCopy001abaf0>(FUN_001a98e0);
            break;
        case 32:
            copy = reinterpret_cast<TileCopy001abaf0>(FUN_001a9ad0);
            break;
        case 64:
            copy = reinterpret_cast<TileCopy001abaf0>(FUN_001a9e10);
            break;
        case 128:
            copy = reinterpret_cast<TileCopy001abaf0>(FUN_001aa350);
            break;
        }
    }
    if (copy && (reinterpret_cast<u64>(source) & 0xf) == 0 && wholeTiles &&
        front % surface->thickness == 0 && back % surface->thickness == 0) {
        const u32 thickness = surface->thickness;
        const u32 tileLeft = left / 8;
        const u32 tileTop = top / 8;
        const u32 tileFront = front / thickness;
        const u32 tileBack = back / thickness;
        const u32 tileBottom = bottom / 8;
        const u32 tileRight = right / 8;
        const u64 bits = surface->bits;
        const u64 element = FUN_001ab7e0(tileLeft * 8, tileTop * 8, tileFront * thickness,
                                         surface->bits, surface->kind, surface->unknown8);
        const u64 slice = tileFront * surface->tilesPerSlice * surface->tileBytes;
        const u64 elementOffset = element * bits;
        const u64 tile =
            (tileLeft + tileTop * (u64)surface->tilesAcross) * surface->tileBytes + slice;
        const u8 *const start = static_cast<const u8 *>(source) + ((elementOffset + tile * 8) >> 3);
        for (u32 z = 0; z < tileBack - tileFront; ++z) {
            for (u32 y = 0; y < tileBottom - tileTop; ++y) {
                const u8 *from = start + (z * surface->tilesPerSlice + y * surface->tilesAcross) *
                                             surface->tileBytes;
                u8 *to =
                    static_cast<u8 *>(destination) +
                    (y * 8 * rowPitch + z * slicePitch * surface->thickness) * surface->bits / 8;
                for (u32 x = 0; x < tileRight - tileLeft; ++x) {
                    copy(to, from, rowPitch, slicePitch);
                    from += surface->tileBytes;
                    to += 8 * surface->bits / 8;
                }
            }
        }
        return 0;
    }
    const u64 bytes = elementBytes;
    /* no first value: 0x1ac43f stores a register that was never set for it;
     * FUN_001ab020 writes it for every element (its result is not read) */
    u64 linearOffset;
    for (u32 z = 0; z < depth; ++z) {
        for (u32 y = 0; y < height; ++y) {
            for (u32 x = 0; x < width; ++x) {
                u64 offset;
                FUN_001ab6b0(surface, &offset, left + x, top + y, front + z);
                FUN_001ab020(&linearOffset, x, y, z, 0, rowPitch, slicePitch, surface->bits, 1);
                if (offset + bytes > surface->size)
                    return 0x80d30001;
                u8 *to = static_cast<u8 *>(destination) + linearOffset;
                const u8 *from = static_cast<const u8 *>(source) + offset;
                switch (bytes) {
                case 1:
                    *to = *from;
                    break;
                case 2:
                    *reinterpret_cast<u16 *>(to) = *reinterpret_cast<const u16 *>(from);
                    break;
                case 4:
                    *reinterpret_cast<u32 *>(to) = *reinterpret_cast<const u32 *>(from);
                    break;
                case 8:
                    *reinterpret_cast<u64 *>(to) = *reinterpret_cast<const u64 *>(from);
                    break;
                case 16:
                    reinterpret_cast<u64 *>(to)[0] = reinterpret_cast<const u64 *>(from)[0];
                    reinterpret_cast<u64 *>(to)[1] = reinterpret_cast<const u64 *>(from)[1];
                    break;
                }
            }
        }
    }
    return 0;
}

/* derived names: the third object's set-up, FUN_001ac870 as a tail call:
 * the shape of a complete-object constructor delegating to the base-object
 * one (NOTES, rounds 74A and 73B on 0x195fe0); written as a free function
 * on that object until the class is modelled. */
void FUN_001ac860(Object001ac870 *self, const SurfaceParams001aebe0 *params) /* derived name */
{
    FUN_001ac870(self, params);
}

/* derived names: the third object's set-up (FUN_001ab470's kin, any number
 * of fragments): 0x80d30000 without a block, or FUN_001a44e0's error; the
 * block's words, the tile mode's kind, the slices in a tile by +0x8, the
 * measure's pitch, height and +0x8; a block compressed format counted in
 * blocks as FUN_001ab470 counts them; the packed bytes with the fragments,
 * the measure's size; the tile mode's fields (FUN_001a72a0 and FUN_001a7360
 * for a block whose +0x4 is 1, else FUN_001a70c0 and FUN_001a71f0) and the
 * sizes and shifts made of them. 0x80d30001 for a pitch or height not a
 * whole number of +0x68 or +0x6c, or a count times +0x40 below 4; else 0. */
int FUN_001ac870(Object001ac870 *self, const SurfaceParams001aebe0 *params) /* derived name */
{
    if (!params)
        return 0x80d30000;
    SurfaceInfo001aebe0 info = {};
    int result = FUN_001a44e0(&info, params);
    if (result != 0)
        return result;
    self->unknown0 = params->unknown4;
    self->tileMode = params->tileMode;
    self->layout = info.unknown18;
    FUN_001a7060(&self->kind, self->tileMode);
    switch (self->layout) {
    case 4:
    case 5:
    case 6:
    case 11:
    case 12:
        self->thickness = 1;
        break;
    case 7:
    case 9:
    case 10:
    case 13:
    case 15:
        self->thickness = 4;
        break;
    case 8:
    case 14:
        self->thickness = 8;
        break;
    }
    self->width = params->width;
    self->height = params->height;
    self->depth = params->depth;
    self->bits = params->bits;
    self->pitch = info.pitch;
    self->height2c = info.height;
    self->unknown30 = info.unknown8;
    self->fragments = params->fragments;
    if (params->compressed) {
        switch (self->bits) {
        case 1: {
            if (self->kind != 0)
                return 0x80d30000;
            self->bits = 8;
            const u32 width = (self->width + 7) / 8;
            self->width = width ? width : 1;
            const u32 pitch = (self->pitch + 7) / 8;
            self->pitch = pitch ? pitch : 1;
            break;
        }
        case 4:
        case 8: {
            self->bits *= 16;
            const u32 width = (self->width + 3) / 4;
            self->width = width ? width : 1;
            const u32 height = (self->height + 3) / 4;
            self->height = height ? height : 1;
            const u32 pitch = (self->pitch + 3) / 4;
            self->pitch = pitch ? pitch : 1;
            const u32 height2c = (self->height2c + 3) / 4;
            self->height2c = height2c ? height2c : 1;
            break;
        }
        case 16:
            break;
        default:
            return 0x80d30000;
        }
    }
    self->bytes = (self->width * self->height * self->depth * self->bits * self->fragments + 7) / 8;
    self->size = info.size;
    u32 shift38, shift3c, shift44, shift40;
    if (params->unknown4 == 1) {
        FUN_001a72a0(&self->channelMode, self->tileMode);
        FUN_001a7360(self->tileMode, self->bits, self->fragments, &shift38, &shift3c, &shift44,
                     &shift40);
    } else {
        FUN_001a70c0(&self->channelMode, self->tileMode);
        FUN_001a71f0(self->tileMode, self->bits, self->fragments, &shift38, &shift3c, &shift44,
                     &shift40);
    }
    self->groupWidth = 1 << shift38;
    self->groupHeight = 1 << shift3c;
    self->groups = 2 << shift40;
    self->aspect = 1 << shift44;
    const u32 tileBytes = self->thickness * self->bits * 64 / 8; /* an 8 by 8 tile */
    u32 splitShift, tileShift;
    FUN_001a7120(&splitShift, params->tileMode);
    FUN_001a70f0(&tileShift, params->tileMode);
    u32 bytes;
    if (self->kind == 2) {
        bytes = 64 << tileShift;
    } else {
        const u32 split = tileBytes << splitShift;
        bytes = split > 256 ? split : 256;
    }
    self->splitBytes = bytes < 1024 ? bytes : 1024;
    self->interleaveBytes = 256;
    self->channels = FUN_001a6f50(self->channelMode);
    self->interleaveShift = FUN_001a6f30(self->interleaveBytes);
    self->interleaveMask = (1 << self->interleaveShift) - 1;
    self->channelShift = FUN_001a6f30(self->channels);
    self->groupShift = FUN_001a6f30(self->groups);
    self->channelMask = (self->channels - 1) << self->interleaveShift;
    self->groupOffset = params->unknown2d;
    self->channelOffset = 0;
    self->blockWidth = 8 * self->groupWidth * self->channels * self->aspect;
    self->blockHeight = 8 * self->groupHeight * self->groups / self->aspect;
    self->slice = params->slice;
    if (self->pitch % self->blockWidth != 0)
        return 0x80d30001;
    if (self->height2c % self->blockHeight != 0)
        return 0x80d30001;
    return self->groups * self->channels > 3 ? 0 : 0x80d30001;
}

/* derived names: the size in bytes of what FUN_001accb0 measures in bits:
 * refuses a null result pointer with 0x80d30000 (the code FUN_001accb0
 * gives for its own null pointer), else passes its first argument and its
 * last four on to FUN_001accb0 with a bit count of its own and stores the
 * count divided by 8; returns FUN_001accb0's result (moved here from
 * leaf_001acc50.cpp in round 1368B: FUN_001af4a0 inlines it). */
int FUN_001acc50(const Object001ac870 *object, u64 *bytes, u32 x, u32 y, u32 z,
                 u32 fragment) /* derived name */
{
    if (!bytes)
        return 0x80d30000;
    u64 bits = 0;
    int result = FUN_001accb0(object, &bits, x, y, z, fragment);
    *bytes = bits >> 3;
    return result;
}

/* The channels a slice turns by in layouts 12 to 14: one less
 * than half of them, at least 1 (made at 0x1ad0ec and at 0x1ad155). */
static u64 turn001accb0(u32 channels) /* derived name */
{
    const u64 half = channels / 2;
    return half - 1 > 1 ? half - 1 : 1;
}

/* derived names: the bit offset of an element's fragment in the second
 * object's surface (read from the bytes): the element's place in its 8 by 8
 * tile (FUN_001ab7e0) and its fragment's; a one-slice tile larger than +0x48
 * cut across slices; the block of tiles and the tile in it; a channel number
 * from bits of x and y by +0x10 and a group number from bits of x and y by
 * the count of groups, both turned by the slice for some layouts and offset
 * by +0x8c and +0x88; the byte offset's low +0x74 bits at the bottom, then
 * the channel, the group and the rest. 0x80d30000 without an output or for a
 * z given with a slice at +0x14; 0x80d30001 for a tile set smaller than
 * +0x70; else 0. */
// NONMATCHING: 1439 bytes for 1435, 456 instructions for 454, 407 of them aligned with registers masked; the
// frame is the base's (0x78). Next, in order: the output pointer is spilled at the entry in the base (0x1acce2)
// and kept in a register here over the first call; in case 10 `y >> 4` stands ahead of `x >> 3` (0x1acdc7,
// 0x1acdd8); the sum of the block's and the tile's offsets has the block's first (0x1ad1f3).
int FUN_001accb0(const Object001ac870 *self, u64 *bits, u32 x, u32 y, u32 z,
                 u32 fragment) /* derived name */
{
    if (!bits)
        return 0x80d30000;
    const u32 layout = self->layout;
    const u64 element = FUN_001ab7e0(x, y, z, self->bits, self->kind, layout);
    u32 px = x;
    u32 py = y;
    if (layout == 5 || layout == 9) { /* derived: these two layouts take x and y inside one block */
        px = x % self->blockWidth;
        py = y % self->blockHeight;
    }
    u32 channelNumber = 0;
    switch (self->channelMode) {
    case 10:
        channelNumber = (((px >> 5) ^ (px >> 4) ^ (py >> 3)) & 1) |
                        (((px >> 3) ^ (py >> 4)) & 1) << 1 | (((px >> 5) ^ (py >> 5)) & 1) << 2;
        break;
    case 12:
        channelNumber = (((px >> 3) ^ (py >> 3) ^ (px >> 4)) & 1) |
                        (((px >> 4) ^ (py >> 4)) & 1) << 1 | (((px >> 5) ^ (py >> 5)) & 1) << 2;
        break;
    case 18:
        channelNumber = (((px >> 3) ^ (py >> 3) ^ (px >> 4)) & 1) |
                        (((px >> 4) ^ (py >> 4)) & 1) << 1 | (((px >> 5) ^ (py >> 5)) & 1) << 2 |
                        (((px >> 6) ^ (py >> 5)) & 1) << 3;
        break;
    }
    const u32 tilesAcross = self->groupWidth * self->channels;
    const u32 groupHeight = self->groupHeight;
    const u32 groups = self->groups;
    const u64 channel = channelNumber;
    const u32 shiftX = FUN_001a6f30(tilesAcross);
    const u32 shiftY = FUN_001a6f30(groupHeight);
    const u32 tx = px >> shiftX;
    const u32 ty = py >> shiftY;
    u32 groupNumber = 0;
    switch (groups) {
    case 2:
        groupNumber = ((tx >> 3) ^ (ty >> 3)) & 1;
        break;
    case 4:
        groupNumber = (((tx >> 3) ^ (ty >> 4)) & 1) | (((tx >> 4) ^ (ty >> 3)) & 1) << 1;
        break;
    case 8:
        groupNumber = (((tx >> 3) ^ (ty >> 5)) & 1) |
                      (((tx >> 4) ^ (ty >> 4) ^ (ty >> 5)) & 1) << 1 |
                      (((tx >> 5) ^ (ty >> 3)) & 1) << 2;
        break;
    case 16:
        groupNumber = (((tx >> 3) ^ (ty >> 6)) & 1) |
                      (((tx >> 4) ^ (ty >> 5) ^ (ty >> 6)) & 1) << 1 |
                      (((tx >> 5) ^ (ty >> 4)) & 1) << 2 | (((tx >> 6) ^ (ty >> 3)) & 1) << 3;
        break;
    }
    const u64 group = groupNumber;

    u32 tileBytes = 8 * 8 * self->thickness * self->bits * self->fragments / 8;
    u64 elementOffset;   /* in bits */
    if (self->kind == 2) /* an element's fragments together */
        elementOffset = element * self->bits * self->fragments + fragment * self->bits;
    else
        elementOffset = fragment * (tileBytes / self->fragments) * 8 + element * self->bits;
    u64 splitSlices = 1;
    u64 splitSlice = 0;
    if (tileBytes > self->splitBytes && self->thickness == 1) {
        splitSlices = tileBytes / self->splitBytes;
        splitSlice = elementOffset / (self->splitBytes * 8);
        elementOffset %= self->splitBytes * 8;
        tileBytes = self->splitBytes;
    }
    const u32 cutBytes = tileBytes < self->splitBytes ? tileBytes : self->splitBytes;
    if (self->interleaveBytes > cutBytes * self->groupWidth * self->groupHeight)
        return 0x80d30001;
    if (self->interleaveBytes > cutBytes * self->groupWidth * self->channels * self->aspect)
        return 0x80d30001;

    const u32 blockWidth = self->blockWidth;
    const u32 blockHeight = self->blockHeight;
    const u64 blockBytes =
        (blockWidth / 8) * (blockHeight / 8) * tileBytes / (self->groups * self->channels);
    const u64 blocksAcross = self->pitch / blockWidth;
    const u64 blockY = y / blockHeight;
    const u64 blockX = x / blockWidth;
    const u64 blocksDown = self->height2c / blockHeight;
    if (z != 0 && self->slice != 0)
        return 0x80d30000;
    const u32 slice = self->slice ? self->slice : z;
    const u64 sliceRow = (splitSlices * z / self->thickness + splitSlice) * blocksDown;
    const u64 tileRow = y / 8 % self->groupHeight;
    const u64 tileColumn = x / 8 / self->channels % self->groupWidth;
    const u64 tileOffset = (tileRow * self->groupWidth + tileColumn) * tileBytes;

    const u64 groupOffset = self->groupOffset;
    const u64 channelOffset = self->channelOffset;
    u64 channelRotation = 0;
    switch (self->layout) {
    case 12:
    case 13:
    case 14:
        channelRotation = turn001accb0(self->channels) * (slice / self->thickness);
        break;
    }
    const u64 channelIndex = channel ^ ((channelRotation + channelOffset) & (self->channels - 1));
    u32 groupRotation = 0;
    switch (self->layout) {
    case 4:
    case 7:
    case 8:
        groupRotation = slice / self->thickness * (self->groups / 2 - 1);
        break;
    case 12:
    case 13:
    case 14:
        groupRotation = turn001accb0(self->channels) * (slice / self->thickness) / self->channels;
        break;
    }
    u64 splitRotation = 0;
    switch (self->layout) {
    case 4:
    case 6:
    case 11:
    case 12:
        splitRotation = (self->groups / 2 + 1) * splitSlice;
        break;
    }
    const u64 groupIndex =
        ((groupRotation + groupOffset) ^ group ^ splitRotation) & (self->groups - 1);

    const u64 blockOffset = ((sliceRow + blockY) * blocksAcross + blockX) * blockBytes;
    const u64 totalOffset = elementOffset + (blockOffset + tileOffset) * 8;
    const u64 byteOffset = totalOffset >> 3;
    u64 address = byteOffset & self->interleaveMask;
    const u64 interleave = byteOffset >> self->interleaveShift;
    address |= channelIndex << self->interleaveShift;
    address |= groupIndex << (self->interleaveShift + self->channelShift);
    address |= interleave << (self->interleaveShift + self->channelShift + self->groupShift);
    *bits = address << 3 | (totalOffset & 7);
    return 0;
}

/* derived names: the copies of FUN_001aace0 and FUN_001ab100 for the second
 * object's surface, fragment by fragment: the surface's byte offset is
 * FUN_001acc50 in line (0x1ad498 to 0x1ad4b8; its result not read), the
 * linear buffer's takes the element's fragments; FUN_001ad2b0 copies into
 * the surface, FUN_001ad690 out of it. */
int FUN_001ad2b0(const Object001ac870 *surface, void *destination, const void *source,
                 const Box001aac80 *box, u32 rowPitch, u32 slicePitch) /* derived name */
{
    if (!destination || !source || !box)
        return 0x80d30000;
    const u32 left = box->left;
    const u32 top = box->top;
    const u32 front = box->front;
    const u32 right = box->right;
    const u32 bottom = box->bottom;
    const u32 back = box->back;
    if (right < left || bottom < top || back < front)
        return 0x80d30000;
    if (right == left || bottom == top || back == front)
        return 0;
    const u32 width = right - left;
    const u32 height = bottom - top;
    const u32 depth = back - front;
    if (right > surface->width || bottom > surface->height || back > surface->depth)
        return 0x80d30000;
    if (width > rowPitch || width * height > slicePitch)
        return 0x80d30000;
    const u64 bytes = surface->bits / 8;
    u64 linear; /* no first value: FUN_001ab020 writes it for every fragment */
    for (u32 z = 0; z < depth; ++z) {
        for (u32 y = 0; y < height; ++y) {
            for (u32 x = 0; x < width; ++x) {
                for (u32 fragment = 0; fragment < surface->fragments; ++fragment) {
                    u64 offset;
                    FUN_001acc50(surface, &offset, left + x, top + y, front + z, fragment);
                    FUN_001ab020(&linear, x, y, z, fragment, rowPitch, slicePitch, surface->bits,
                                 surface->fragments);
                    if (offset + bytes > surface->size)
                        return 0x80d30001;
                    u8 *to = static_cast<u8 *>(destination) + offset;
                    const u8 *from = static_cast<const u8 *>(source) + linear;
                    switch (bytes) {
                    case 1:
                        *to = *from;
                        break;
                    case 2:
                        *reinterpret_cast<u16 *>(to) = *reinterpret_cast<const u16 *>(from);
                        break;
                    case 4:
                        *reinterpret_cast<u32 *>(to) = *reinterpret_cast<const u32 *>(from);
                        break;
                    case 8:
                        *reinterpret_cast<u64 *>(to) = *reinterpret_cast<const u64 *>(from);
                        break;
                    case 16:
                        reinterpret_cast<u64 *>(to)[0] = reinterpret_cast<const u64 *>(from)[0];
                        reinterpret_cast<u64 *>(to)[1] = reinterpret_cast<const u64 *>(from)[1];
                        break;
                    }
                }
            }
        }
    }
    return 0;
}

/* derived names: FUN_001ad2b0's twin, the copy out of the surface. */
int FUN_001ad690(const Object001ac870 *surface, void *destination, const void *source,
                 const Box001aac80 *box, u32 rowPitch, u32 slicePitch) /* derived name */
{
    if (!destination || !source || !box)
        return 0x80d30000;
    const u32 left = box->left;
    const u32 top = box->top;
    const u32 front = box->front;
    const u32 right = box->right;
    const u32 bottom = box->bottom;
    const u32 back = box->back;
    if (right < left || bottom < top || back < front)
        return 0x80d30000;
    if (right == left || bottom == top || back == front)
        return 0;
    const u32 width = right - left;
    const u32 height = bottom - top;
    const u32 depth = back - front;
    if (right > surface->width || bottom > surface->height || back > surface->depth)
        return 0x80d30000;
    if (width > rowPitch || width * height > slicePitch)
        return 0x80d30000;
    const u64 bytes = surface->bits / 8;
    u64 linear; /* no first value: FUN_001ab020 writes it for every fragment */
    for (u32 z = 0; z < depth; ++z) {
        for (u32 y = 0; y < height; ++y) {
            for (u32 x = 0; x < width; ++x) {
                for (u32 fragment = 0; fragment < surface->fragments; ++fragment) {
                    u64 offset;
                    FUN_001acc50(surface, &offset, left + x, top + y, front + z, fragment);
                    FUN_001ab020(&linear, x, y, z, fragment, rowPitch, slicePitch, surface->bits,
                                 surface->fragments);
                    if (offset + bytes > surface->size)
                        return 0x80d30001;
                    u8 *to = static_cast<u8 *>(destination) + linear;
                    const u8 *from = static_cast<const u8 *>(source) + offset;
                    switch (bytes) {
                    case 1:
                        *to = *from;
                        break;
                    case 2:
                        *reinterpret_cast<u16 *>(to) = *reinterpret_cast<const u16 *>(from);
                        break;
                    case 4:
                        *reinterpret_cast<u32 *>(to) = *reinterpret_cast<const u32 *>(from);
                        break;
                    case 8:
                        *reinterpret_cast<u64 *>(to) = *reinterpret_cast<const u64 *>(from);
                        break;
                    case 16:
                        reinterpret_cast<u64 *>(to)[0] = reinterpret_cast<const u64 *>(from)[0];
                        reinterpret_cast<u64 *>(to)[1] = reinterpret_cast<const u64 *>(from)[1];
                        break;
                    }
                }
            }
        }
    }
    return 0;
}

/* derived names: the two copies of a box between a linear buffer and a
 * surface its parameter block describes (FUN_001aed80 one way through
 * FUN_001aace0, FUN_001abaf0 and FUN_001ad2b0, FUN_001af110 the other
 * through FUN_001ab100, FUN_001ac1d0 and FUN_001ad690): 0x80d30000 for a
 * missing argument; the block measured (FUN_001a44e0), its tile mode
 * rewritten for the measured array mode (FUN_001a4350, on a copy of the
 * block), the mode's kind (FUN_001a7090, bits 2 to 5 of its format word):
 * 0 linear, one memcpy of the measured size; 1 the first object; 2 and 3
 * the second; 4 to 15 the third; another kind 0x80d30000. The objects'
 * set-ups' results are not read. */
int FUN_001aed80(void *destination, const void *source, const SurfaceParams001aebe0 *params,
                 const Box001aac80 *box, u32 rowPitch, u32 slicePitch) /* derived name */
{
    if (!destination || !source || !params || !box)
        return 0x80d30000;
    SurfaceInfo001aebe0 info = {};
    int result = FUN_001a44e0(&info, params);
    if (result != 0)
        return result;
    SurfaceParams001aebe0 block = *params;
    result = FUN_001a4350(block.unknown4, &block.tileMode, params->tileMode, info.unknown18);
    if (result != 0)
        return result;
    u32 kind;
    result = FUN_001a7090(&kind, block.tileMode);
    if (result != 0)
        return result;
    switch (kind) {
    case 0:
        memcpy(destination, source, info.size);
        return 0;
    case 1: {
        Object001aaaf0 surface;
        FUN_001aaaf0(&surface, &block);
        return FUN_001aace0(&surface, destination, source, box, rowPitch, slicePitch);
    }
    case 2:
    case 3: {
        Object001ab450 surface;
        FUN_001ab450(&surface, &block);
        return FUN_001abaf0(&surface, destination, source, box, rowPitch, slicePitch);
    }
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15: {
        Object001ac870 surface;
        FUN_001ac860(&surface, &block);
        return FUN_001ad2b0(&surface, destination, source, box, rowPitch, slicePitch);
    }
    default:
        return 0x80d30000;
    }
}

int FUN_001af110(void *destination, void *source, const SurfaceParams001aebe0 *params,
                 const Box001aac80 *box, u32 rowPitch, u32 slicePitch) /* derived name */
{
    if (!destination || !source || !params || !box)
        return 0x80d30000;
    SurfaceInfo001aebe0 info = {};
    int result = FUN_001a44e0(&info, params);
    if (result != 0)
        return result;
    SurfaceParams001aebe0 block = *params;
    result = FUN_001a4350(block.unknown4, &block.tileMode, params->tileMode, info.unknown18);
    if (result != 0)
        return result;
    u32 kind;
    result = FUN_001a7090(&kind, block.tileMode);
    if (result != 0)
        return result;
    switch (kind) {
    case 0:
        memcpy(destination, source, info.size);
        return 0;
    case 1: {
        Object001aaaf0 surface;
        FUN_001aaaf0(&surface, &block);
        return FUN_001ab100(&surface, destination, source, box, rowPitch, slicePitch);
    }
    case 2:
    case 3: {
        Object001ab450 surface;
        FUN_001ab450(&surface, &block);
        return FUN_001ac1d0(&surface, destination, source, box, rowPitch, slicePitch);
    }
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15: {
        Object001ac870 surface;
        FUN_001ac860(&surface, &block);
        return FUN_001ad690(&surface, destination, source, box, rowPitch, slicePitch);
    }
    default:
        return 0x80d30000;
    }
}

/* derived names: the byte offset of an element's fragment in a surface its
 * parameter block describes: 0x80d30000 for a missing argument or a depth
 * other than 1 without bit 5 of the flags; the block measured
 * (FUN_001a44e0), its tile mode rewritten for the measured array mode
 * (FUN_001a4350, on a copy of the block), the mode's kind (FUN_001a7090):
 * 1 the first object (FUN_001aac10), 2 and 3 the second (FUN_001ab6b0), 4
 * to 15 the third (FUN_001acc50, with the fragment); another kind
 * 0x80d30000. The objects' set-ups' results are not read. */
int FUN_001af4a0(u64 *offset, const SurfaceParams001aebe0 *params, u32 x, u32 y, u32 z,
                 u32 fragment) /* derived name */
{
    if (!offset || !params)
        return 0x80d30000;
    if (params->depth != 1 && !(params->flags & 0x20))
        return 0x80d30000;
    SurfaceInfo001aebe0 info = {};
    int result = FUN_001a44e0(&info, params);
    if (result != 0)
        return result;
    SurfaceParams001aebe0 block = *params;
    result = FUN_001a4350(params->unknown4, &block.tileMode, params->tileMode, info.unknown18);
    if (result != 0)
        return result;
    u32 kind;
    result = FUN_001a7090(&kind, block.tileMode);
    if (result != 0)
        return result;
    switch (kind) {
    case 1: {
        Object001aaaf0 surface;
        FUN_001aaaf0(&surface, &block);
        return FUN_001aac10(&surface, offset, x, y, z);
    }
    case 2:
    case 3: {
        Object001ab450 surface;
        FUN_001ab450(&surface, &block);
        return FUN_001ab6b0(&surface, offset, x, y, z);
    }
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15: {
        Object001ac870 surface;
        FUN_001ac860(&surface, &block);
        return FUN_001acc50(&surface, offset, x, y, z, fragment);
    }
    default:
        return 0x80d30000;
    }
}

/* derived names: one of the tiling kernels, FUN_001a74a0's sibling: eight
 * 8-byte rows read from `src`, `pitch` bytes apart, joined two to a register,
 * interleaved by 32-bit and then by 16-bit elements, and stored as four
 * aligned 16-byte blocks at `out`. */
void FUN_001a7410(__m128i *out, const u8 *src, u32 pitch) /* derived name */
{
    const __m128i row0 = _mm_loadl_epi64((const __m128i *)(src + 0 * pitch));
    const __m128i row1 = _mm_loadl_epi64((const __m128i *)(src + 1 * pitch));
    const __m128i row2 = _mm_loadl_epi64((const __m128i *)(src + 2 * pitch));
    const __m128i row3 = _mm_loadl_epi64((const __m128i *)(src + 3 * pitch));
    const __m128i row4 = _mm_loadl_epi64((const __m128i *)(src + 4 * pitch));
    const __m128i row5 = _mm_loadl_epi64((const __m128i *)(src + 5 * pitch));
    const __m128i row6 = _mm_loadl_epi64((const __m128i *)(src + 6 * pitch));
    const __m128i row7 = _mm_loadl_epi64((const __m128i *)(src + 7 * pitch));
    const __m128i rows01 = _mm_unpacklo_epi64(row0, row1);
    const __m128i rows23 = _mm_unpacklo_epi64(row2, row3);
    const __m128i rows45 = _mm_unpacklo_epi64(row4, row5);
    const __m128i rows67 = _mm_unpacklo_epi64(row6, row7);
    const __m128i low0 = _mm_unpacklo_epi32(rows01, rows23);
    const __m128i high0 = _mm_unpackhi_epi32(rows01, rows23);
    const __m128i low1 = _mm_unpacklo_epi32(rows45, rows67);
    const __m128i high1 = _mm_unpackhi_epi32(rows45, rows67);
    out[0] = _mm_unpacklo_epi16(low0, high0);
    out[1] = _mm_unpackhi_epi16(low0, high0);
    out[2] = _mm_unpacklo_epi16(low1, high1);
    out[3] = _mm_unpackhi_epi16(low1, high1);
}

/* derived names: one of the tiling kernels: eight 16-byte rows read from
 * `src`, `2 * pitch` bytes apart, are interleaved by 32-bit elements in pairs
 * (rows 0 and 1, 2 and 3, 4 and 5, 6 and 7) and stored as eight aligned
 * 16-byte blocks at `out`, the low halves of a group of four rows before the
 * high halves. */
void FUN_001a74a0(__m128i *out, const u8 *src, u32 pitch) /* derived name */
{
    const __m128i row0 = _mm_loadu_si128((const __m128i *)(src + 0 * pitch));
    const __m128i row1 = _mm_loadu_si128((const __m128i *)(src + 2 * pitch));
    const __m128i row2 = _mm_loadu_si128((const __m128i *)(src + 4 * pitch));
    const __m128i row3 = _mm_loadu_si128((const __m128i *)(src + 6 * pitch));
    const __m128i row4 = _mm_loadu_si128((const __m128i *)(src + 8 * pitch));
    const __m128i row5 = _mm_loadu_si128((const __m128i *)(src + 10 * pitch));
    const __m128i row6 = _mm_loadu_si128((const __m128i *)(src + 12 * pitch));
    const __m128i row7 = _mm_loadu_si128((const __m128i *)(src + 14 * pitch));
    out[0] = _mm_unpacklo_epi32(row0, row1);
    out[1] = _mm_unpacklo_epi32(row2, row3);
    out[2] = _mm_unpackhi_epi32(row0, row1);
    out[3] = _mm_unpackhi_epi32(row2, row3);
    out[4] = _mm_unpacklo_epi32(row4, row5);
    out[5] = _mm_unpacklo_epi32(row6, row7);
    out[6] = _mm_unpackhi_epi32(row4, row5);
    out[7] = _mm_unpackhi_epi32(row6, row7);
}

/* derived names: one of the tiling kernels, FUN_001a74a0's sibling for 64-bit
 * elements: eight 32-byte rows read from `src`, `4 * pitch` bytes apart, are
 * joined by halves in pairs (rows 0 and 1, 2 and 3, 4 and 5, 6 and 7), each
 * row's first 16 bytes before its second, and stored as sixteen aligned
 * 16-byte blocks at `out`. */
void FUN_001a7530(__m128i *out, const u8 *src, u32 pitch) /* derived name */
{
    const u32 stride = 4 * pitch;
    const __m128i row0a = _mm_loadu_si128((const __m128i *)(src + 0 * stride));
    const __m128i row0b = _mm_loadu_si128((const __m128i *)(src + 0 * stride + 16));
    const __m128i row1a = _mm_loadu_si128((const __m128i *)(src + 1 * stride));
    const __m128i row1b = _mm_loadu_si128((const __m128i *)(src + 1 * stride + 16));
    const __m128i row2a = _mm_loadu_si128((const __m128i *)(src + 2 * stride));
    const __m128i row2b = _mm_loadu_si128((const __m128i *)(src + 2 * stride + 16));
    const __m128i row3a = _mm_loadu_si128((const __m128i *)(src + 3 * stride));
    const __m128i row3b = _mm_loadu_si128((const __m128i *)(src + 3 * stride + 16));
    const __m128i row4a = _mm_loadu_si128((const __m128i *)(src + 4 * stride));
    const __m128i row4b = _mm_loadu_si128((const __m128i *)(src + 4 * stride + 16));
    const __m128i row5a = _mm_loadu_si128((const __m128i *)(src + 5 * stride));
    const __m128i row5b = _mm_loadu_si128((const __m128i *)(src + 5 * stride + 16));
    const __m128i row6a = _mm_loadu_si128((const __m128i *)(src + 6 * stride));
    const __m128i row6b = _mm_loadu_si128((const __m128i *)(src + 6 * stride + 16));
    const __m128i row7a = _mm_loadu_si128((const __m128i *)(src + 7 * stride));
    const __m128i row7b = _mm_loadu_si128((const __m128i *)(src + 7 * stride + 16));
    out[0] = _mm_unpacklo_epi64(row0a, row1a);
    out[1] = _mm_unpackhi_epi64(row0a, row1a);
    out[2] = _mm_unpacklo_epi64(row2a, row3a);
    out[3] = _mm_unpackhi_epi64(row2a, row3a);
    out[4] = _mm_unpacklo_epi64(row0b, row1b);
    out[5] = _mm_unpackhi_epi64(row0b, row1b);
    out[6] = _mm_unpacklo_epi64(row2b, row3b);
    out[7] = _mm_unpackhi_epi64(row2b, row3b);
    out[8] = _mm_unpacklo_epi64(row4a, row5a);
    out[9] = _mm_unpackhi_epi64(row4a, row5a);
    out[10] = _mm_unpacklo_epi64(row6a, row7a);
    out[11] = _mm_unpackhi_epi64(row6a, row7a);
    out[12] = _mm_unpacklo_epi64(row4b, row5b);
    out[13] = _mm_unpackhi_epi64(row4b, row5b);
    out[14] = _mm_unpacklo_epi64(row6b, row7b);
    out[15] = _mm_unpackhi_epi64(row6b, row7b);
}

/* derived names: one of the tiling kernels, two bands: four 64-byte rows read
 * from `src`, `8 * pitch` bytes apart, are stored as sixteen aligned 16-byte
 * blocks at `out`, the first two blocks of rows 0 and 1, then of rows 2 and
 * 3, alternating, before their last two; the next band `32 * pitch` bytes
 * further. */
void FUN_001a7670(__m128i *out, const u8 *src, u32 pitch) /* derived name */
{
    const u32 rows = 8 * pitch;
    u32 bands = 2;
    do {
        const __m128i row0block0 = _mm_loadu_si128((const __m128i *)(src));
        const __m128i row0block1 = _mm_loadu_si128((const __m128i *)(src + 16));
        const __m128i row0block2 = _mm_loadu_si128((const __m128i *)(src + 32));
        const __m128i row0block3 = _mm_loadu_si128((const __m128i *)(src + 48));
        const __m128i row1block0 = _mm_loadu_si128((const __m128i *)(src + rows));
        const __m128i row1block1 = _mm_loadu_si128((const __m128i *)(src + rows + 16));
        const __m128i row1block2 = _mm_loadu_si128((const __m128i *)(src + rows + 32));
        const __m128i row1block3 = _mm_loadu_si128((const __m128i *)(src + rows + 48));
        const __m128i row2block0 = _mm_loadu_si128((const __m128i *)(src + 2 * rows));
        const __m128i row2block1 = _mm_loadu_si128((const __m128i *)(src + 2 * rows + 16));
        const __m128i row2block2 = _mm_loadu_si128((const __m128i *)(src + 2 * rows + 32));
        const __m128i row2block3 = _mm_loadu_si128((const __m128i *)(src + 2 * rows + 48));
        const __m128i row3block0 = _mm_loadu_si128((const __m128i *)(src + 3 * rows));
        const __m128i row3block1 = _mm_loadu_si128((const __m128i *)(src + 3 * rows + 16));
        const __m128i row3block2 = _mm_loadu_si128((const __m128i *)(src + 3 * rows + 32));
        const __m128i row3block3 = _mm_loadu_si128((const __m128i *)(src + 3 * rows + 48));
        out[0] = row0block0;
        out[1] = row1block0;
        out[2] = row0block1;
        out[3] = row1block1;
        out[4] = row2block0;
        out[5] = row3block0;
        out[6] = row2block1;
        out[7] = row3block1;
        out[8] = row0block2;
        out[9] = row1block2;
        out[10] = row0block3;
        out[11] = row1block3;
        out[12] = row2block2;
        out[13] = row3block2;
        out[14] = row2block3;
        out[15] = row3block3;
        out += 16;
        src += 4 * rows;
    } while (--bands != 0);
}

/* derived names: one of the tiling kernels, the inverse of FUN_001a93a0: in
 * two halves, four rows of 128 bytes at `src`, `16 * pitch` bytes apart, read
 * into thirty-two aligned 16-byte blocks at `dst`, the block index's bits 0,
 * 2 and 4 the column (16, 32 and 64 bytes) and bits 1 and 3 the row; the
 * second half four rows further. */
void FUN_001a7840(__m128 *dst, const u8 *src, u32 pitch) /* derived name */
{
    const u32 stride = 16 * pitch;
    for (int half = 0; half < 2; ++half) {
        const u8 *const row0 = src;
        const u8 *const row1 = src + stride;
        const u8 *const row2 = src + 2 * stride;
        const u8 *const row3 = src + 3 * stride;
        dst[0] = _mm_loadu_ps((const float *)(row0));
        dst[1] = _mm_loadu_ps((const float *)(row0 + 16));
        dst[2] = _mm_loadu_ps((const float *)(row1));
        dst[3] = _mm_loadu_ps((const float *)(row1 + 16));
        dst[4] = _mm_loadu_ps((const float *)(row0 + 32));
        dst[5] = _mm_loadu_ps((const float *)(row0 + 48));
        dst[6] = _mm_loadu_ps((const float *)(row1 + 32));
        dst[7] = _mm_loadu_ps((const float *)(row1 + 48));
        dst[16] = _mm_loadu_ps((const float *)(row0 + 64));
        dst[17] = _mm_loadu_ps((const float *)(row0 + 80));
        dst[18] = _mm_loadu_ps((const float *)(row1 + 64));
        dst[19] = _mm_loadu_ps((const float *)(row1 + 80));
        dst[20] = _mm_loadu_ps((const float *)(row0 + 96));
        dst[21] = _mm_loadu_ps((const float *)(row0 + 112));
        dst[22] = _mm_loadu_ps((const float *)(row1 + 96));
        dst[23] = _mm_loadu_ps((const float *)(row1 + 112));
        dst[8] = _mm_loadu_ps((const float *)(row2));
        dst[9] = _mm_loadu_ps((const float *)(row2 + 16));
        dst[10] = _mm_loadu_ps((const float *)(row3));
        dst[11] = _mm_loadu_ps((const float *)(row3 + 16));
        dst[12] = _mm_loadu_ps((const float *)(row2 + 32));
        dst[13] = _mm_loadu_ps((const float *)(row2 + 48));
        dst[14] = _mm_loadu_ps((const float *)(row3 + 32));
        dst[15] = _mm_loadu_ps((const float *)(row3 + 48));
        dst[24] = _mm_loadu_ps((const float *)(row2 + 64));
        dst[25] = _mm_loadu_ps((const float *)(row2 + 80));
        dst[26] = _mm_loadu_ps((const float *)(row3 + 64));
        dst[27] = _mm_loadu_ps((const float *)(row3 + 80));
        dst[28] = _mm_loadu_ps((const float *)(row2 + 96));
        dst[29] = _mm_loadu_ps((const float *)(row2 + 112));
        dst[30] = _mm_loadu_ps((const float *)(row3 + 96));
        dst[31] = _mm_loadu_ps((const float *)(row3 + 112));
        dst += 32;
        src += 4 * stride;
    }
}

/* derived names: one of the tiling kernels: two bands of four 8-byte rows
 * each, the rows `pitch` bytes apart and the bands `4 * pitch`, are read at
 * four places `step` bytes apart, interleaved by 16-bit elements in pairs of
 * rows and joined by halves, and stored as eight aligned 16-byte blocks a
 * band at `out`. */
void FUN_001a7bd0(__m128i *out, const u8 *src, u32 pitch, u32 step) /* derived name */
{
    const u32 stride = 4 * pitch;
    u32 bands = 2;
    do {
        const __m128i a0 = _mm_loadl_epi64((const __m128i *)(src + 0 * step + 0 * pitch));
        const __m128i a1 = _mm_loadl_epi64((const __m128i *)(src + 0 * step + 1 * pitch));
        const __m128i a2 = _mm_loadl_epi64((const __m128i *)(src + 0 * step + 2 * pitch));
        const __m128i a3 = _mm_loadl_epi64((const __m128i *)(src + 0 * step + 3 * pitch));
        const __m128i b0 = _mm_loadl_epi64((const __m128i *)(src + 1 * step + 0 * pitch));
        const __m128i b1 = _mm_loadl_epi64((const __m128i *)(src + 1 * step + 1 * pitch));
        const __m128i b2 = _mm_loadl_epi64((const __m128i *)(src + 1 * step + 2 * pitch));
        const __m128i b3 = _mm_loadl_epi64((const __m128i *)(src + 1 * step + 3 * pitch));
        const __m128i c0 = _mm_loadl_epi64((const __m128i *)(src + 2 * step + 0 * pitch));
        const __m128i c1 = _mm_loadl_epi64((const __m128i *)(src + 2 * step + 1 * pitch));
        const __m128i c2 = _mm_loadl_epi64((const __m128i *)(src + 2 * step + 2 * pitch));
        const __m128i c3 = _mm_loadl_epi64((const __m128i *)(src + 2 * step + 3 * pitch));
        const __m128i d0 = _mm_loadl_epi64((const __m128i *)(src + 3 * step + 0 * pitch));
        const __m128i d1 = _mm_loadl_epi64((const __m128i *)(src + 3 * step + 1 * pitch));
        const __m128i d2 = _mm_loadl_epi64((const __m128i *)(src + 3 * step + 2 * pitch));
        const __m128i d3 = _mm_loadl_epi64((const __m128i *)(src + 3 * step + 3 * pitch));
        const __m128i a01 = _mm_unpacklo_epi16(a0, a1);
        const __m128i a23 = _mm_unpacklo_epi16(a2, a3);
        const __m128i b01 = _mm_unpacklo_epi16(b0, b1);
        const __m128i b23 = _mm_unpacklo_epi16(b2, b3);
        const __m128i c01 = _mm_unpacklo_epi16(c0, c1);
        const __m128i c23 = _mm_unpacklo_epi16(c2, c3);
        const __m128i d01 = _mm_unpacklo_epi16(d0, d1);
        const __m128i d23 = _mm_unpacklo_epi16(d2, d3);
        out[0] = _mm_unpacklo_epi64(a01, a23);
        out[1] = _mm_unpacklo_epi64(b01, b23);
        out[2] = _mm_unpacklo_epi64(c01, c23);
        out[3] = _mm_unpacklo_epi64(d01, d23);
        out[4] = _mm_unpackhi_epi64(a01, a23);
        out[5] = _mm_unpackhi_epi64(b01, b23);
        out[6] = _mm_unpackhi_epi64(c01, c23);
        out[7] = _mm_unpackhi_epi64(d01, d23);
        out += 8;
        src += stride;
    } while (--bands != 0);
}

/* derived names: one of the tiling kernels, two bands of two groups: four
 * 16-byte rows `2 * pitch` bytes apart are read at two places `2 * step`
 * bytes apart, interleaved by 32-bit elements in pairs of rows and stored as
 * aligned 16-byte blocks at `out`, the low halves of a group before the high
 * halves eight blocks on; the second group `4 * step` bytes on, the next band
 * `8 * pitch` bytes further. */
void FUN_001a7d50(__m128i *out, const u8 *src, u32 pitch, u32 step) /* derived name */
{
    const u32 rows = 2 * pitch;
    const u32 columns = 2 * step;
    u32 bands = 2;
    do {
        const __m128i row00 = _mm_loadu_si128((const __m128i *)(src));
        const __m128i row01 = _mm_loadu_si128((const __m128i *)(src + rows));
        const __m128i row02 = _mm_loadu_si128((const __m128i *)(src + 2 * rows));
        const __m128i row03 = _mm_loadu_si128((const __m128i *)(src + 3 * rows));
        const __m128i row04 = _mm_loadu_si128((const __m128i *)(src + columns));
        const __m128i row05 = _mm_loadu_si128((const __m128i *)(src + columns + rows));
        const __m128i row06 = _mm_loadu_si128((const __m128i *)(src + columns + 2 * rows));
        const __m128i row07 = _mm_loadu_si128((const __m128i *)(src + columns + 3 * rows));
        out[0] = _mm_unpacklo_epi32(row00, row01);
        out[1] = _mm_unpacklo_epi32(row02, row03);
        out[2] = _mm_unpacklo_epi32(row04, row05);
        out[3] = _mm_unpacklo_epi32(row06, row07);
        out[8] = _mm_unpackhi_epi32(row00, row01);
        out[9] = _mm_unpackhi_epi32(row02, row03);
        out[10] = _mm_unpackhi_epi32(row04, row05);
        out[11] = _mm_unpackhi_epi32(row06, row07);
        const __m128i row10 = _mm_loadu_si128((const __m128i *)(src + 2 * columns));
        const __m128i row11 = _mm_loadu_si128((const __m128i *)(src + 2 * columns + rows));
        const __m128i row12 = _mm_loadu_si128((const __m128i *)(src + 2 * columns + 2 * rows));
        const __m128i row13 = _mm_loadu_si128((const __m128i *)(src + 2 * columns + 3 * rows));
        const __m128i row14 = _mm_loadu_si128((const __m128i *)(src + 3 * columns));
        const __m128i row15 = _mm_loadu_si128((const __m128i *)(src + 3 * columns + rows));
        const __m128i row16 = _mm_loadu_si128((const __m128i *)(src + 3 * columns + 2 * rows));
        const __m128i row17 = _mm_loadu_si128((const __m128i *)(src + 3 * columns + 3 * rows));
        out[4] = _mm_unpacklo_epi32(row10, row11);
        out[5] = _mm_unpacklo_epi32(row12, row13);
        out[6] = _mm_unpacklo_epi32(row14, row15);
        out[7] = _mm_unpacklo_epi32(row16, row17);
        out[12] = _mm_unpackhi_epi32(row10, row11);
        out[13] = _mm_unpackhi_epi32(row12, row13);
        out[14] = _mm_unpackhi_epi32(row14, row15);
        out[15] = _mm_unpackhi_epi32(row16, row17);
        out += 16;
        src += 4 * rows;
    } while (--bands != 0);
}

/* derived names: one of the tiling kernels, two bands of four groups: in each
 * group two 32-byte rows `4 * pitch` bytes apart are read at two places `4 *
 * step` bytes apart, joined by halves in pairs of rows and stored as aligned
 * 16-byte blocks at `out`, the first 16 bytes' blocks before the second's
 * sixteen blocks on; the groups by two rows, then by two places, the next
 * band `16 * pitch` bytes further. */
void FUN_001a7fb0(__m128i *out, const u8 *src, u32 pitch, u32 step) /* derived name */
{
    const u32 stride = 16 * pitch;
    u32 bands = 2;
    do {
        const __m128i x00 = _mm_loadu_si128((const __m128i *)(src + 0 * step + 0 * pitch));
        const __m128i x10 = _mm_loadu_si128((const __m128i *)(src + 0 * step + 4 * pitch));
        const __m128i y00 = _mm_loadu_si128((const __m128i *)(src + 4 * step + 0 * pitch));
        const __m128i y10 = _mm_loadu_si128((const __m128i *)(src + 4 * step + 4 * pitch));
        const __m128i x0h0 = _mm_loadu_si128((const __m128i *)(src + 0 * step + 0 * pitch + 16));
        const __m128i x1h0 = _mm_loadu_si128((const __m128i *)(src + 0 * step + 4 * pitch + 16));
        const __m128i y0h0 = _mm_loadu_si128((const __m128i *)(src + 4 * step + 0 * pitch + 16));
        const __m128i y1h0 = _mm_loadu_si128((const __m128i *)(src + 4 * step + 4 * pitch + 16));
        out[0] = _mm_unpacklo_epi64(x00, x10);
        out[1] = _mm_unpackhi_epi64(x00, x10);
        out[2] = _mm_unpacklo_epi64(y00, y10);
        out[3] = _mm_unpackhi_epi64(y00, y10);
        out[16] = _mm_unpacklo_epi64(x0h0, x1h0);
        out[17] = _mm_unpackhi_epi64(x0h0, x1h0);
        out[18] = _mm_unpacklo_epi64(y0h0, y1h0);
        out[19] = _mm_unpackhi_epi64(y0h0, y1h0);
        const __m128i x01 = _mm_loadu_si128((const __m128i *)(src + 0 * step + 8 * pitch));
        const __m128i x11 = _mm_loadu_si128((const __m128i *)(src + 0 * step + 12 * pitch));
        const __m128i y01 = _mm_loadu_si128((const __m128i *)(src + 4 * step + 8 * pitch));
        const __m128i y11 = _mm_loadu_si128((const __m128i *)(src + 4 * step + 12 * pitch));
        const __m128i x0h1 = _mm_loadu_si128((const __m128i *)(src + 0 * step + 8 * pitch + 16));
        const __m128i x1h1 = _mm_loadu_si128((const __m128i *)(src + 0 * step + 12 * pitch + 16));
        const __m128i y0h1 = _mm_loadu_si128((const __m128i *)(src + 4 * step + 8 * pitch + 16));
        const __m128i y1h1 = _mm_loadu_si128((const __m128i *)(src + 4 * step + 12 * pitch + 16));
        out[4] = _mm_unpacklo_epi64(x01, x11);
        out[5] = _mm_unpackhi_epi64(x01, x11);
        out[6] = _mm_unpacklo_epi64(y01, y11);
        out[7] = _mm_unpackhi_epi64(y01, y11);
        out[20] = _mm_unpacklo_epi64(x0h1, x1h1);
        out[21] = _mm_unpackhi_epi64(x0h1, x1h1);
        out[22] = _mm_unpacklo_epi64(y0h1, y1h1);
        out[23] = _mm_unpackhi_epi64(y0h1, y1h1);
        const __m128i x02 = _mm_loadu_si128((const __m128i *)(src + 8 * step + 0 * pitch));
        const __m128i x12 = _mm_loadu_si128((const __m128i *)(src + 8 * step + 4 * pitch));
        const __m128i y02 = _mm_loadu_si128((const __m128i *)(src + 12 * step + 0 * pitch));
        const __m128i y12 = _mm_loadu_si128((const __m128i *)(src + 12 * step + 4 * pitch));
        const __m128i x0h2 = _mm_loadu_si128((const __m128i *)(src + 8 * step + 0 * pitch + 16));
        const __m128i x1h2 = _mm_loadu_si128((const __m128i *)(src + 8 * step + 4 * pitch + 16));
        const __m128i y0h2 = _mm_loadu_si128((const __m128i *)(src + 12 * step + 0 * pitch + 16));
        const __m128i y1h2 = _mm_loadu_si128((const __m128i *)(src + 12 * step + 4 * pitch + 16));
        out[8] = _mm_unpacklo_epi64(x02, x12);
        out[9] = _mm_unpackhi_epi64(x02, x12);
        out[10] = _mm_unpacklo_epi64(y02, y12);
        out[11] = _mm_unpackhi_epi64(y02, y12);
        out[24] = _mm_unpacklo_epi64(x0h2, x1h2);
        out[25] = _mm_unpackhi_epi64(x0h2, x1h2);
        out[26] = _mm_unpacklo_epi64(y0h2, y1h2);
        out[27] = _mm_unpackhi_epi64(y0h2, y1h2);
        const __m128i x03 = _mm_loadu_si128((const __m128i *)(src + 8 * step + 8 * pitch));
        const __m128i x13 = _mm_loadu_si128((const __m128i *)(src + 8 * step + 12 * pitch));
        const __m128i y03 = _mm_loadu_si128((const __m128i *)(src + 12 * step + 8 * pitch));
        const __m128i y13 = _mm_loadu_si128((const __m128i *)(src + 12 * step + 12 * pitch));
        const __m128i x0h3 = _mm_loadu_si128((const __m128i *)(src + 8 * step + 8 * pitch + 16));
        const __m128i x1h3 = _mm_loadu_si128((const __m128i *)(src + 8 * step + 12 * pitch + 16));
        const __m128i y0h3 = _mm_loadu_si128((const __m128i *)(src + 12 * step + 8 * pitch + 16));
        const __m128i y1h3 = _mm_loadu_si128((const __m128i *)(src + 12 * step + 12 * pitch + 16));
        out[12] = _mm_unpacklo_epi64(x03, x13);
        out[13] = _mm_unpackhi_epi64(x03, x13);
        out[14] = _mm_unpacklo_epi64(y03, y13);
        out[15] = _mm_unpackhi_epi64(y03, y13);
        out[28] = _mm_unpacklo_epi64(x0h3, x1h3);
        out[29] = _mm_unpackhi_epi64(x0h3, x1h3);
        out[30] = _mm_unpacklo_epi64(y0h3, y1h3);
        out[31] = _mm_unpackhi_epi64(y0h3, y1h3);
        out += 32;
        src += stride;
    } while (--bands != 0);
}

/* derived names: one of the tiling kernels (as FUN_001a7840's): 128 aligned
 * 16-byte blocks at `dst` read from a tiled surface at `src`, the block
 * index's bits giving the place: bit 0 eight rows (`8 * pitch`), bit 1 eight
 * columns (`8 * step`), bit 2 16 bytes, bit 3 sixteen rows, bit 4 sixteen
 * columns (the two halves of the loop), bit 5 32 bytes and bit 6 thirty-two
 * rows. */
void FUN_001a82f0(u8 *dst, const u8 *src, u32 pitch, u32 step) /* derived name */
{
    __m128 *blocks = (__m128 *)dst;
    const u8 *tiles = src;
    u32 halves = 2;
    do {
        blocks[0] = _mm_loadu_ps((const float *)(tiles + 0 * step + 0 * pitch));
        blocks[1] = _mm_loadu_ps((const float *)(tiles + 0 * step + 8 * pitch));
        blocks[2] = _mm_loadu_ps((const float *)(tiles + 8 * step + 0 * pitch));
        blocks[3] = _mm_loadu_ps((const float *)(tiles + 8 * step + 8 * pitch));
        blocks[4] = _mm_loadu_ps((const float *)(tiles + 0 * step + 0 * pitch + 16));
        blocks[5] = _mm_loadu_ps((const float *)(tiles + 0 * step + 8 * pitch + 16));
        blocks[6] = _mm_loadu_ps((const float *)(tiles + 8 * step + 0 * pitch + 16));
        blocks[7] = _mm_loadu_ps((const float *)(tiles + 8 * step + 8 * pitch + 16));
        blocks[8] = _mm_loadu_ps((const float *)(tiles + 0 * step + 16 * pitch));
        blocks[9] = _mm_loadu_ps((const float *)(tiles + 0 * step + 24 * pitch));
        blocks[10] = _mm_loadu_ps((const float *)(tiles + 8 * step + 16 * pitch));
        blocks[11] = _mm_loadu_ps((const float *)(tiles + 8 * step + 24 * pitch));
        blocks[12] = _mm_loadu_ps((const float *)(tiles + 0 * step + 16 * pitch + 16));
        blocks[13] = _mm_loadu_ps((const float *)(tiles + 0 * step + 24 * pitch + 16));
        blocks[14] = _mm_loadu_ps((const float *)(tiles + 8 * step + 16 * pitch + 16));
        blocks[15] = _mm_loadu_ps((const float *)(tiles + 8 * step + 24 * pitch + 16));
        blocks[32] = _mm_loadu_ps((const float *)(tiles + 0 * step + 0 * pitch + 32));
        blocks[33] = _mm_loadu_ps((const float *)(tiles + 0 * step + 8 * pitch + 32));
        blocks[34] = _mm_loadu_ps((const float *)(tiles + 8 * step + 0 * pitch + 32));
        blocks[35] = _mm_loadu_ps((const float *)(tiles + 8 * step + 8 * pitch + 32));
        blocks[36] = _mm_loadu_ps((const float *)(tiles + 0 * step + 0 * pitch + 48));
        blocks[37] = _mm_loadu_ps((const float *)(tiles + 0 * step + 8 * pitch + 48));
        blocks[38] = _mm_loadu_ps((const float *)(tiles + 8 * step + 0 * pitch + 48));
        blocks[39] = _mm_loadu_ps((const float *)(tiles + 8 * step + 8 * pitch + 48));
        blocks[40] = _mm_loadu_ps((const float *)(tiles + 0 * step + 16 * pitch + 32));
        blocks[41] = _mm_loadu_ps((const float *)(tiles + 0 * step + 24 * pitch + 32));
        blocks[42] = _mm_loadu_ps((const float *)(tiles + 8 * step + 16 * pitch + 32));
        blocks[43] = _mm_loadu_ps((const float *)(tiles + 8 * step + 24 * pitch + 32));
        blocks[44] = _mm_loadu_ps((const float *)(tiles + 0 * step + 16 * pitch + 48));
        blocks[45] = _mm_loadu_ps((const float *)(tiles + 0 * step + 24 * pitch + 48));
        blocks[46] = _mm_loadu_ps((const float *)(tiles + 8 * step + 16 * pitch + 48));
        blocks[47] = _mm_loadu_ps((const float *)(tiles + 8 * step + 24 * pitch + 48));
        blocks[64] = _mm_loadu_ps((const float *)(tiles + 0 * step + 32 * pitch));
        blocks[65] = _mm_loadu_ps((const float *)(tiles + 0 * step + 40 * pitch));
        blocks[66] = _mm_loadu_ps((const float *)(tiles + 8 * step + 32 * pitch));
        blocks[67] = _mm_loadu_ps((const float *)(tiles + 8 * step + 40 * pitch));
        blocks[68] = _mm_loadu_ps((const float *)(tiles + 0 * step + 32 * pitch + 16));
        blocks[69] = _mm_loadu_ps((const float *)(tiles + 0 * step + 40 * pitch + 16));
        blocks[70] = _mm_loadu_ps((const float *)(tiles + 8 * step + 32 * pitch + 16));
        blocks[71] = _mm_loadu_ps((const float *)(tiles + 8 * step + 40 * pitch + 16));
        blocks[72] = _mm_loadu_ps((const float *)(tiles + 0 * step + 48 * pitch));
        blocks[73] = _mm_loadu_ps((const float *)(tiles + 0 * step + 56 * pitch));
        blocks[74] = _mm_loadu_ps((const float *)(tiles + 8 * step + 48 * pitch));
        blocks[75] = _mm_loadu_ps((const float *)(tiles + 8 * step + 56 * pitch));
        blocks[76] = _mm_loadu_ps((const float *)(tiles + 0 * step + 48 * pitch + 16));
        blocks[77] = _mm_loadu_ps((const float *)(tiles + 0 * step + 56 * pitch + 16));
        blocks[78] = _mm_loadu_ps((const float *)(tiles + 8 * step + 48 * pitch + 16));
        blocks[79] = _mm_loadu_ps((const float *)(tiles + 8 * step + 56 * pitch + 16));
        blocks[96] = _mm_loadu_ps((const float *)(tiles + 0 * step + 32 * pitch + 32));
        blocks[97] = _mm_loadu_ps((const float *)(tiles + 0 * step + 40 * pitch + 32));
        blocks[98] = _mm_loadu_ps((const float *)(tiles + 8 * step + 32 * pitch + 32));
        blocks[99] = _mm_loadu_ps((const float *)(tiles + 8 * step + 40 * pitch + 32));
        blocks[100] = _mm_loadu_ps((const float *)(tiles + 0 * step + 32 * pitch + 48));
        blocks[101] = _mm_loadu_ps((const float *)(tiles + 0 * step + 40 * pitch + 48));
        blocks[102] = _mm_loadu_ps((const float *)(tiles + 8 * step + 32 * pitch + 48));
        blocks[103] = _mm_loadu_ps((const float *)(tiles + 8 * step + 40 * pitch + 48));
        blocks[104] = _mm_loadu_ps((const float *)(tiles + 0 * step + 48 * pitch + 32));
        blocks[105] = _mm_loadu_ps((const float *)(tiles + 0 * step + 56 * pitch + 32));
        blocks[106] = _mm_loadu_ps((const float *)(tiles + 8 * step + 48 * pitch + 32));
        blocks[107] = _mm_loadu_ps((const float *)(tiles + 8 * step + 56 * pitch + 32));
        blocks[108] = _mm_loadu_ps((const float *)(tiles + 0 * step + 48 * pitch + 48));
        blocks[109] = _mm_loadu_ps((const float *)(tiles + 0 * step + 56 * pitch + 48));
        blocks[110] = _mm_loadu_ps((const float *)(tiles + 8 * step + 48 * pitch + 48));
        blocks[111] = _mm_loadu_ps((const float *)(tiles + 8 * step + 56 * pitch + 48));
        blocks += 16;
        tiles += 16 * step;
    } while (--halves != 0);
}

/* derived names: one of the tile copy loops, a four-slice tile of 16-byte
 * elements (FUN_001abaf0 chooses it for 128 bits and the tile kind 4 at its
 * object's +0xc; FUN_001a7840 is the one-slice one): in two halves, 128
 * aligned 16-byte blocks at `dst` read from the tiled surface at `src`, the
 * block index's bits giving the place: bit 0 16 bytes, bit 1 sixteen rows
 * (`16 * pitch`), bit 2 sixteen columns (`16 * step`), bit 3 32 bytes, bit 4
 * thirty-two rows, bit 6 64 bytes and bit 7 sixty-four rows; the second half
 * 32 blocks and thirty-two columns further. */
void FUN_001a87d0(__m128 *dst, const u8 *src, u32 pitch, u32 step) /* derived name */
{
    const u32 rows = 16 * pitch;
    const u32 columns = 16 * step;
    u32 halves = 2;
    do {
        const u8 *const left = src;
        const u8 *const right = src + columns;
        dst[0] = _mm_loadu_ps((const float *)(left));
        dst[1] = _mm_loadu_ps((const float *)(left + 16));
        dst[2] = _mm_loadu_ps((const float *)(left + rows));
        dst[3] = _mm_loadu_ps((const float *)(left + rows + 16));
        dst[8] = _mm_loadu_ps((const float *)(left + 32));
        dst[9] = _mm_loadu_ps((const float *)(left + 48));
        dst[10] = _mm_loadu_ps((const float *)(left + rows + 32));
        dst[11] = _mm_loadu_ps((const float *)(left + rows + 48));
        dst[4] = _mm_loadu_ps((const float *)(right));
        dst[5] = _mm_loadu_ps((const float *)(right + 16));
        dst[6] = _mm_loadu_ps((const float *)(right + rows));
        dst[7] = _mm_loadu_ps((const float *)(right + rows + 16));
        dst[12] = _mm_loadu_ps((const float *)(right + 32));
        dst[13] = _mm_loadu_ps((const float *)(right + 48));
        dst[14] = _mm_loadu_ps((const float *)(right + rows + 32));
        dst[15] = _mm_loadu_ps((const float *)(right + rows + 48));
        dst[16] = _mm_loadu_ps((const float *)(left + 2 * rows));
        dst[17] = _mm_loadu_ps((const float *)(left + 2 * rows + 16));
        dst[18] = _mm_loadu_ps((const float *)(left + 3 * rows));
        dst[19] = _mm_loadu_ps((const float *)(left + 3 * rows + 16));
        dst[24] = _mm_loadu_ps((const float *)(left + 2 * rows + 32));
        dst[25] = _mm_loadu_ps((const float *)(left + 2 * rows + 48));
        dst[26] = _mm_loadu_ps((const float *)(left + 3 * rows + 32));
        dst[27] = _mm_loadu_ps((const float *)(left + 3 * rows + 48));
        dst[20] = _mm_loadu_ps((const float *)(right + 2 * rows));
        dst[21] = _mm_loadu_ps((const float *)(right + 2 * rows + 16));
        dst[22] = _mm_loadu_ps((const float *)(right + 3 * rows));
        dst[23] = _mm_loadu_ps((const float *)(right + 3 * rows + 16));
        dst[28] = _mm_loadu_ps((const float *)(right + 2 * rows + 32));
        dst[29] = _mm_loadu_ps((const float *)(right + 2 * rows + 48));
        dst[30] = _mm_loadu_ps((const float *)(right + 3 * rows + 32));
        dst[31] = _mm_loadu_ps((const float *)(right + 3 * rows + 48));
        dst[64] = _mm_loadu_ps((const float *)(left + 64));
        dst[65] = _mm_loadu_ps((const float *)(left + 80));
        dst[66] = _mm_loadu_ps((const float *)(left + rows + 64));
        dst[67] = _mm_loadu_ps((const float *)(left + rows + 80));
        dst[72] = _mm_loadu_ps((const float *)(left + 96));
        dst[73] = _mm_loadu_ps((const float *)(left + 112));
        dst[74] = _mm_loadu_ps((const float *)(left + rows + 96));
        dst[75] = _mm_loadu_ps((const float *)(left + rows + 112));
        dst[68] = _mm_loadu_ps((const float *)(right + 64));
        dst[69] = _mm_loadu_ps((const float *)(right + 80));
        dst[70] = _mm_loadu_ps((const float *)(right + rows + 64));
        dst[71] = _mm_loadu_ps((const float *)(right + rows + 80));
        dst[76] = _mm_loadu_ps((const float *)(right + 96));
        dst[77] = _mm_loadu_ps((const float *)(right + 112));
        dst[78] = _mm_loadu_ps((const float *)(right + rows + 96));
        dst[79] = _mm_loadu_ps((const float *)(right + rows + 112));
        dst[80] = _mm_loadu_ps((const float *)(left + 2 * rows + 64));
        dst[81] = _mm_loadu_ps((const float *)(left + 2 * rows + 80));
        dst[82] = _mm_loadu_ps((const float *)(left + 3 * rows + 64));
        dst[83] = _mm_loadu_ps((const float *)(left + 3 * rows + 80));
        dst[88] = _mm_loadu_ps((const float *)(left + 2 * rows + 96));
        dst[89] = _mm_loadu_ps((const float *)(left + 2 * rows + 112));
        dst[90] = _mm_loadu_ps((const float *)(left + 3 * rows + 96));
        dst[91] = _mm_loadu_ps((const float *)(left + 3 * rows + 112));
        dst[84] = _mm_loadu_ps((const float *)(right + 2 * rows + 64));
        dst[85] = _mm_loadu_ps((const float *)(right + 2 * rows + 80));
        dst[86] = _mm_loadu_ps((const float *)(right + 3 * rows + 64));
        dst[87] = _mm_loadu_ps((const float *)(right + 3 * rows + 80));
        dst[92] = _mm_loadu_ps((const float *)(right + 2 * rows + 96));
        dst[93] = _mm_loadu_ps((const float *)(right + 2 * rows + 112));
        dst[94] = _mm_loadu_ps((const float *)(right + 3 * rows + 96));
        dst[95] = _mm_loadu_ps((const float *)(right + 3 * rows + 112));
        dst[128] = _mm_loadu_ps((const float *)(left + 4 * rows));
        dst[129] = _mm_loadu_ps((const float *)(left + 4 * rows + 16));
        dst[130] = _mm_loadu_ps((const float *)(left + 5 * rows));
        dst[131] = _mm_loadu_ps((const float *)(left + 5 * rows + 16));
        dst[136] = _mm_loadu_ps((const float *)(left + 4 * rows + 32));
        dst[137] = _mm_loadu_ps((const float *)(left + 4 * rows + 48));
        dst[138] = _mm_loadu_ps((const float *)(left + 5 * rows + 32));
        dst[139] = _mm_loadu_ps((const float *)(left + 5 * rows + 48));
        dst[132] = _mm_loadu_ps((const float *)(right + 4 * rows));
        dst[133] = _mm_loadu_ps((const float *)(right + 4 * rows + 16));
        dst[134] = _mm_loadu_ps((const float *)(right + 5 * rows));
        dst[135] = _mm_loadu_ps((const float *)(right + 5 * rows + 16));
        dst[140] = _mm_loadu_ps((const float *)(right + 4 * rows + 32));
        dst[141] = _mm_loadu_ps((const float *)(right + 4 * rows + 48));
        dst[142] = _mm_loadu_ps((const float *)(right + 5 * rows + 32));
        dst[143] = _mm_loadu_ps((const float *)(right + 5 * rows + 48));
        dst[144] = _mm_loadu_ps((const float *)(left + 6 * rows));
        dst[145] = _mm_loadu_ps((const float *)(left + 6 * rows + 16));
        dst[146] = _mm_loadu_ps((const float *)(left + 7 * rows));
        dst[147] = _mm_loadu_ps((const float *)(left + 7 * rows + 16));
        dst[152] = _mm_loadu_ps((const float *)(left + 6 * rows + 32));
        dst[153] = _mm_loadu_ps((const float *)(left + 6 * rows + 48));
        dst[154] = _mm_loadu_ps((const float *)(left + 7 * rows + 32));
        dst[155] = _mm_loadu_ps((const float *)(left + 7 * rows + 48));
        dst[148] = _mm_loadu_ps((const float *)(right + 6 * rows));
        dst[149] = _mm_loadu_ps((const float *)(right + 6 * rows + 16));
        dst[150] = _mm_loadu_ps((const float *)(right + 7 * rows));
        dst[151] = _mm_loadu_ps((const float *)(right + 7 * rows + 16));
        dst[156] = _mm_loadu_ps((const float *)(right + 6 * rows + 32));
        dst[157] = _mm_loadu_ps((const float *)(right + 6 * rows + 48));
        dst[158] = _mm_loadu_ps((const float *)(right + 7 * rows + 32));
        dst[159] = _mm_loadu_ps((const float *)(right + 7 * rows + 48));
        dst[192] = _mm_loadu_ps((const float *)(left + 4 * rows + 64));
        dst[193] = _mm_loadu_ps((const float *)(left + 4 * rows + 80));
        dst[194] = _mm_loadu_ps((const float *)(left + 5 * rows + 64));
        dst[195] = _mm_loadu_ps((const float *)(left + 5 * rows + 80));
        dst[200] = _mm_loadu_ps((const float *)(left + 4 * rows + 96));
        dst[201] = _mm_loadu_ps((const float *)(left + 4 * rows + 112));
        dst[202] = _mm_loadu_ps((const float *)(left + 5 * rows + 96));
        dst[203] = _mm_loadu_ps((const float *)(left + 5 * rows + 112));
        dst[196] = _mm_loadu_ps((const float *)(right + 4 * rows + 64));
        dst[197] = _mm_loadu_ps((const float *)(right + 4 * rows + 80));
        dst[198] = _mm_loadu_ps((const float *)(right + 5 * rows + 64));
        dst[199] = _mm_loadu_ps((const float *)(right + 5 * rows + 80));
        dst[204] = _mm_loadu_ps((const float *)(right + 4 * rows + 96));
        dst[205] = _mm_loadu_ps((const float *)(right + 4 * rows + 112));
        dst[206] = _mm_loadu_ps((const float *)(right + 5 * rows + 96));
        dst[207] = _mm_loadu_ps((const float *)(right + 5 * rows + 112));
        dst[208] = _mm_loadu_ps((const float *)(left + 6 * rows + 64));
        dst[209] = _mm_loadu_ps((const float *)(left + 6 * rows + 80));
        dst[210] = _mm_loadu_ps((const float *)(left + 7 * rows + 64));
        dst[211] = _mm_loadu_ps((const float *)(left + 7 * rows + 80));
        dst[216] = _mm_loadu_ps((const float *)(left + 6 * rows + 96));
        dst[217] = _mm_loadu_ps((const float *)(left + 6 * rows + 112));
        dst[218] = _mm_loadu_ps((const float *)(left + 7 * rows + 96));
        dst[219] = _mm_loadu_ps((const float *)(left + 7 * rows + 112));
        dst[212] = _mm_loadu_ps((const float *)(right + 6 * rows + 64));
        dst[213] = _mm_loadu_ps((const float *)(right + 6 * rows + 80));
        dst[214] = _mm_loadu_ps((const float *)(right + 7 * rows + 64));
        dst[215] = _mm_loadu_ps((const float *)(right + 7 * rows + 80));
        dst[220] = _mm_loadu_ps((const float *)(right + 6 * rows + 96));
        dst[221] = _mm_loadu_ps((const float *)(right + 6 * rows + 112));
        dst[222] = _mm_loadu_ps((const float *)(right + 7 * rows + 96));
        dst[223] = _mm_loadu_ps((const float *)(right + 7 * rows + 112));
        dst += 32;
        src += 2 * columns;
    } while (--halves != 0);
}

/* derived names: one of the tiling kernels, the inverse of FUN_001a7410: four
 * aligned 16-byte blocks at `src` are interleaved by 16-bit elements in
 * pairs, each result's 16-bit elements regrouped (even pairs, then odd) and
 * stored as two 8-byte rows at `dst`, eight rows `pitch` bytes apart. */
void FUN_001a8f50(u8 *dst, const __m128i *src, u32 pitch) /* derived name */
{
    const __m128i order = _mm_setr_epi8(0, 1, 8, 9, 2, 3, 10, 11, 4, 5, 12, 13, 6, 7, 14, 15);
    const __m128i rows01 = _mm_shuffle_epi8(_mm_unpacklo_epi16(src[0], src[1]), order);
    const __m128i rows23 = _mm_shuffle_epi8(_mm_unpackhi_epi16(src[0], src[1]), order);
    const __m128i rows45 = _mm_shuffle_epi8(_mm_unpacklo_epi16(src[2], src[3]), order);
    const __m128i rows67 = _mm_shuffle_epi8(_mm_unpackhi_epi16(src[2], src[3]), order);
    _mm_storel_epi64((__m128i *)(dst + 0 * pitch), rows01);
    _mm_storel_epi64((__m128i *)(dst + 1 * pitch), _mm_shuffle_epi32(rows01, 0x4e));
    _mm_storel_epi64((__m128i *)(dst + 2 * pitch), rows23);
    _mm_storel_epi64((__m128i *)(dst + 3 * pitch), _mm_shuffle_epi32(rows23, 0x4e));
    _mm_storel_epi64((__m128i *)(dst + 4 * pitch), rows45);
    _mm_storel_epi64((__m128i *)(dst + 5 * pitch), _mm_shuffle_epi32(rows45, 0x4e));
    _mm_storel_epi64((__m128i *)(dst + 6 * pitch), rows67);
    _mm_storel_epi64((__m128i *)(dst + 7 * pitch), _mm_shuffle_epi32(rows67, 0x4e));
}

/* derived names: one of the tiling kernels, the inverse of FUN_001a74a0:
 * eight aligned 16-byte blocks at `src`, each with its middle 32-bit elements
 * swapped, are joined by halves in pairs (blocks 0 and 2, 1 and 3, 4 and 6, 5
 * and 7) and stored as eight 16-byte rows at `dst`, `2 * pitch` bytes apart.
 */
void FUN_001a8ff0(u8 *dst, const __m128i *src, u32 pitch) /* derived name */
{
    const u32 stride = 2 * pitch;
    const __m128i block0 = _mm_shuffle_epi32(src[0], 0xd8);
    const __m128i block1 = _mm_shuffle_epi32(src[1], 0xd8);
    const __m128i block2 = _mm_shuffle_epi32(src[2], 0xd8);
    const __m128i block3 = _mm_shuffle_epi32(src[3], 0xd8);
    const __m128i block4 = _mm_shuffle_epi32(src[4], 0xd8);
    const __m128i block5 = _mm_shuffle_epi32(src[5], 0xd8);
    const __m128i block6 = _mm_shuffle_epi32(src[6], 0xd8);
    const __m128i block7 = _mm_shuffle_epi32(src[7], 0xd8);
    _mm_storeu_si128((__m128i *)(dst + 0 * stride), _mm_unpacklo_epi64(block0, block2));
    _mm_storeu_si128((__m128i *)(dst + 1 * stride), _mm_unpackhi_epi64(block0, block2));
    _mm_storeu_si128((__m128i *)(dst + 2 * stride), _mm_unpacklo_epi64(block1, block3));
    _mm_storeu_si128((__m128i *)(dst + 3 * stride), _mm_unpackhi_epi64(block1, block3));
    _mm_storeu_si128((__m128i *)(dst + 4 * stride), _mm_unpacklo_epi64(block4, block6));
    _mm_storeu_si128((__m128i *)(dst + 5 * stride), _mm_unpackhi_epi64(block4, block6));
    _mm_storeu_si128((__m128i *)(dst + 6 * stride), _mm_unpacklo_epi64(block5, block7));
    _mm_storeu_si128((__m128i *)(dst + 7 * stride), _mm_unpackhi_epi64(block5, block7));
}

/* derived names: one of the tiling kernels, the inverse of FUN_001a7530:
 * sixteen aligned 16-byte blocks at `src` are joined by halves in pairs and
 * stored as eight 32-byte rows at `dst`, `4 * pitch` bytes apart. */
void FUN_001a9090(u8 *dst, const __m128i *src, u32 pitch) /* derived name */
{
    const u32 stride = 4 * pitch;
    const __m128i block0 = src[0];
    const __m128i block1 = src[1];
    const __m128i block2 = src[2];
    const __m128i block3 = src[3];
    const __m128i block4 = src[4];
    const __m128i block5 = src[5];
    const __m128i block6 = src[6];
    const __m128i block7 = src[7];
    const __m128i block8 = src[8];
    const __m128i block9 = src[9];
    const __m128i block10 = src[10];
    const __m128i block11 = src[11];
    const __m128i block12 = src[12];
    const __m128i block13 = src[13];
    const __m128i block14 = src[14];
    const __m128i block15 = src[15];
    _mm_storeu_si128((__m128i *)(dst + 0 * stride), _mm_unpacklo_epi64(block0, block1));
    _mm_storeu_si128((__m128i *)(dst + 0 * stride + 16), _mm_unpacklo_epi64(block4, block5));
    _mm_storeu_si128((__m128i *)(dst + 1 * stride), _mm_unpackhi_epi64(block0, block1));
    _mm_storeu_si128((__m128i *)(dst + 1 * stride + 16), _mm_unpackhi_epi64(block4, block5));
    _mm_storeu_si128((__m128i *)(dst + 2 * stride), _mm_unpacklo_epi64(block2, block3));
    _mm_storeu_si128((__m128i *)(dst + 2 * stride + 16), _mm_unpacklo_epi64(block6, block7));
    _mm_storeu_si128((__m128i *)(dst + 3 * stride), _mm_unpackhi_epi64(block2, block3));
    _mm_storeu_si128((__m128i *)(dst + 3 * stride + 16), _mm_unpackhi_epi64(block6, block7));
    _mm_storeu_si128((__m128i *)(dst + 4 * stride), _mm_unpacklo_epi64(block8, block9));
    _mm_storeu_si128((__m128i *)(dst + 4 * stride + 16), _mm_unpacklo_epi64(block12, block13));
    _mm_storeu_si128((__m128i *)(dst + 5 * stride), _mm_unpackhi_epi64(block8, block9));
    _mm_storeu_si128((__m128i *)(dst + 5 * stride + 16), _mm_unpackhi_epi64(block12, block13));
    _mm_storeu_si128((__m128i *)(dst + 6 * stride), _mm_unpacklo_epi64(block10, block11));
    _mm_storeu_si128((__m128i *)(dst + 6 * stride + 16), _mm_unpacklo_epi64(block14, block15));
    _mm_storeu_si128((__m128i *)(dst + 7 * stride), _mm_unpackhi_epi64(block10, block11));
    _mm_storeu_si128((__m128i *)(dst + 7 * stride + 16), _mm_unpackhi_epi64(block14, block15));
}

/* derived names: one of the tiling kernels, the inverse of FUN_001a7670: two
 * bands of sixteen aligned 16-byte blocks at `src` are stored as four 64-byte
 * rows at `dst`, `8 * pitch` bytes apart, the next band `32 * pitch` bytes
 * further. */
void FUN_001a91d0(u8 *dst, const __m128i *src, u32 pitch) /* derived name */
{
    const u32 rows = 8 * pitch;
    u32 bands = 2;
    do {
        const __m128i block0 = src[0];
        const __m128i block1 = src[1];
        const __m128i block2 = src[2];
        const __m128i block3 = src[3];
        const __m128i block4 = src[4];
        const __m128i block5 = src[5];
        const __m128i block6 = src[6];
        const __m128i block7 = src[7];
        const __m128i block8 = src[8];
        const __m128i block9 = src[9];
        const __m128i block10 = src[10];
        const __m128i block11 = src[11];
        const __m128i block12 = src[12];
        const __m128i block13 = src[13];
        const __m128i block14 = src[14];
        const __m128i block15 = src[15];
        _mm_storeu_si128((__m128i *)(dst), block0);
        _mm_storeu_si128((__m128i *)(dst + 16), block2);
        _mm_storeu_si128((__m128i *)(dst + 32), block8);
        _mm_storeu_si128((__m128i *)(dst + 48), block10);
        _mm_storeu_si128((__m128i *)(dst + rows), block1);
        _mm_storeu_si128((__m128i *)(dst + rows + 16), block3);
        _mm_storeu_si128((__m128i *)(dst + rows + 32), block9);
        _mm_storeu_si128((__m128i *)(dst + rows + 48), block11);
        _mm_storeu_si128((__m128i *)(dst + 2 * rows), block4);
        _mm_storeu_si128((__m128i *)(dst + 2 * rows + 16), block6);
        _mm_storeu_si128((__m128i *)(dst + 2 * rows + 32), block12);
        _mm_storeu_si128((__m128i *)(dst + 2 * rows + 48), block14);
        _mm_storeu_si128((__m128i *)(dst + 3 * rows), block5);
        _mm_storeu_si128((__m128i *)(dst + 3 * rows + 16), block7);
        _mm_storeu_si128((__m128i *)(dst + 3 * rows + 32), block13);
        _mm_storeu_si128((__m128i *)(dst + 3 * rows + 48), block15);
        src += 16;
        dst += 4 * rows;
    } while (--bands != 0);
}

/* derived names: one of the tiling kernels (as FUN_001a9730's), a plain copy
 * in two halves: each half's thirty-two aligned 16-byte blocks at `src`
 * stored as four rows of 128 bytes, `16 * pitch` bytes apart. The blocks go
 * two by two, a pair to the first row of a pair of rows and the next to the
 * second, the block index's bits 0, 2 and 4 the column (16, 32 and 64 bytes)
 * and bits 1 and 3 the row; the second half four rows further. */
void FUN_001a93a0(u8 *dst, const __m128 *src, u32 pitch) /* derived name */
{
    const u32 stride = 16 * pitch;
    for (int half = 0; half < 2; ++half) {
        u8 *const row0 = dst;
        u8 *const row1 = dst + stride;
        u8 *const row2 = dst + 2 * stride;
        u8 *const row3 = dst + 3 * stride;
        _mm_storeu_ps((float *)(row0), src[0]);
        _mm_storeu_ps((float *)(row0 + 16), src[1]);
        _mm_storeu_ps((float *)(row1), src[2]);
        _mm_storeu_ps((float *)(row1 + 16), src[3]);
        _mm_storeu_ps((float *)(row0 + 32), src[4]);
        _mm_storeu_ps((float *)(row0 + 48), src[5]);
        _mm_storeu_ps((float *)(row1 + 32), src[6]);
        _mm_storeu_ps((float *)(row1 + 48), src[7]);
        _mm_storeu_ps((float *)(row0 + 64), src[16]);
        _mm_storeu_ps((float *)(row0 + 80), src[17]);
        _mm_storeu_ps((float *)(row1 + 64), src[18]);
        _mm_storeu_ps((float *)(row1 + 80), src[19]);
        _mm_storeu_ps((float *)(row0 + 96), src[20]);
        _mm_storeu_ps((float *)(row0 + 112), src[21]);
        _mm_storeu_ps((float *)(row1 + 96), src[22]);
        _mm_storeu_ps((float *)(row1 + 112), src[23]);
        _mm_storeu_ps((float *)(row2), src[8]);
        _mm_storeu_ps((float *)(row2 + 16), src[9]);
        _mm_storeu_ps((float *)(row3), src[10]);
        _mm_storeu_ps((float *)(row3 + 16), src[11]);
        _mm_storeu_ps((float *)(row2 + 32), src[12]);
        _mm_storeu_ps((float *)(row2 + 48), src[13]);
        _mm_storeu_ps((float *)(row3 + 32), src[14]);
        _mm_storeu_ps((float *)(row3 + 48), src[15]);
        _mm_storeu_ps((float *)(row2 + 64), src[24]);
        _mm_storeu_ps((float *)(row2 + 80), src[25]);
        _mm_storeu_ps((float *)(row3 + 64), src[26]);
        _mm_storeu_ps((float *)(row3 + 80), src[27]);
        _mm_storeu_ps((float *)(row2 + 96), src[28]);
        _mm_storeu_ps((float *)(row2 + 112), src[29]);
        _mm_storeu_ps((float *)(row3 + 96), src[30]);
        _mm_storeu_ps((float *)(row3 + 112), src[31]);
        src += 32;
        dst += 4 * stride;
    }
}

/* derived names: one of the tiling kernels, two bands: eight aligned 16-byte
 * blocks at `src` have the middle two of each four 16-bit elements exchanged,
 * are interleaved by 32-bit elements in pairs (blocks 0 and 4, 1 and 5, 2 and
 * 6, 3 and 7) and stored as 8-byte rows at four places `step` bytes apart,
 * four rows `pitch` bytes apart at each; the next band `4 * pitch` bytes
 * further. */
void FUN_001a9730(u8 *dst, const __m128i *src, u32 pitch, u32 step) /* derived name */
{
    const u32 stride = 4 * pitch;
    u32 bands = 2;
    do {
        const __m128i block0 = _mm_shufflehi_epi16(_mm_shufflelo_epi16(src[0], 0xd8), 0xd8);
        const __m128i block1 = _mm_shufflehi_epi16(_mm_shufflelo_epi16(src[1], 0xd8), 0xd8);
        const __m128i block2 = _mm_shufflehi_epi16(_mm_shufflelo_epi16(src[2], 0xd8), 0xd8);
        const __m128i block3 = _mm_shufflehi_epi16(_mm_shufflelo_epi16(src[3], 0xd8), 0xd8);
        const __m128i block4 = _mm_shufflehi_epi16(_mm_shufflelo_epi16(src[4], 0xd8), 0xd8);
        const __m128i block5 = _mm_shufflehi_epi16(_mm_shufflelo_epi16(src[5], 0xd8), 0xd8);
        const __m128i block6 = _mm_shufflehi_epi16(_mm_shufflelo_epi16(src[6], 0xd8), 0xd8);
        const __m128i block7 = _mm_shufflehi_epi16(_mm_shufflelo_epi16(src[7], 0xd8), 0xd8);
        const __m128i low0 = _mm_unpacklo_epi32(block0, block4);
        const __m128i high0 = _mm_unpackhi_epi32(block0, block4);
        const __m128i low1 = _mm_unpacklo_epi32(block1, block5);
        const __m128i high1 = _mm_unpackhi_epi32(block1, block5);
        const __m128i low2 = _mm_unpacklo_epi32(block2, block6);
        const __m128i high2 = _mm_unpackhi_epi32(block2, block6);
        const __m128i low3 = _mm_unpacklo_epi32(block3, block7);
        const __m128i high3 = _mm_unpackhi_epi32(block3, block7);
        _mm_storel_epi64((__m128i *)(dst + 0 * step + 0 * pitch), low0);
        _mm_storel_epi64((__m128i *)(dst + 0 * step + 1 * pitch), _mm_shuffle_epi32(low0, 0x4e));
        _mm_storel_epi64((__m128i *)(dst + 0 * step + 2 * pitch), high0);
        _mm_storel_epi64((__m128i *)(dst + 0 * step + 3 * pitch), _mm_shuffle_epi32(high0, 0x4e));
        _mm_storel_epi64((__m128i *)(dst + 1 * step + 0 * pitch), low1);
        _mm_storel_epi64((__m128i *)(dst + 1 * step + 1 * pitch), _mm_shuffle_epi32(low1, 0x4e));
        _mm_storel_epi64((__m128i *)(dst + 1 * step + 2 * pitch), high1);
        _mm_storel_epi64((__m128i *)(dst + 1 * step + 3 * pitch), _mm_shuffle_epi32(high1, 0x4e));
        _mm_storel_epi64((__m128i *)(dst + 2 * step + 0 * pitch), low2);
        _mm_storel_epi64((__m128i *)(dst + 2 * step + 1 * pitch), _mm_shuffle_epi32(low2, 0x4e));
        _mm_storel_epi64((__m128i *)(dst + 2 * step + 2 * pitch), high2);
        _mm_storel_epi64((__m128i *)(dst + 2 * step + 3 * pitch), _mm_shuffle_epi32(high2, 0x4e));
        _mm_storel_epi64((__m128i *)(dst + 3 * step + 0 * pitch), low3);
        _mm_storel_epi64((__m128i *)(dst + 3 * step + 1 * pitch), _mm_shuffle_epi32(low3, 0x4e));
        _mm_storel_epi64((__m128i *)(dst + 3 * step + 2 * pitch), high3);
        _mm_storel_epi64((__m128i *)(dst + 3 * step + 3 * pitch), _mm_shuffle_epi32(high3, 0x4e));
        src += 8;
        dst += stride;
    } while (--bands != 0);
}

/* derived names: one of the tiling kernels, two bands: sixteen aligned
 * 16-byte blocks at `src` have their middle two 32-bit elements exchanged,
 * are joined by halves in pairs (blocks k and k + 8) and stored as 16-byte
 * rows at four places `2 * step` bytes apart, four rows `2 * pitch` bytes
 * apart at each; the next band `8 * pitch` bytes further. */
void FUN_001a98e0(u8 *dst, const __m128i *src, u32 pitch, u32 step) /* derived name */
{
    const u32 stride = 8 * pitch;
    u32 bands = 2;
    do {
        const __m128i a0 = _mm_shuffle_epi32(src[0], 0xd8);
        const __m128i a1 = _mm_shuffle_epi32(src[1], 0xd8);
        const __m128i a2 = _mm_shuffle_epi32(src[2], 0xd8);
        const __m128i a3 = _mm_shuffle_epi32(src[3], 0xd8);
        const __m128i b0 = _mm_shuffle_epi32(src[8], 0xd8);
        const __m128i b1 = _mm_shuffle_epi32(src[9], 0xd8);
        const __m128i b2 = _mm_shuffle_epi32(src[10], 0xd8);
        const __m128i b3 = _mm_shuffle_epi32(src[11], 0xd8);
        _mm_storeu_si128((__m128i *)(dst + 0 * step + 0 * pitch), _mm_unpacklo_epi64(a0, b0));
        _mm_storeu_si128((__m128i *)(dst + 0 * step + 2 * pitch), _mm_unpackhi_epi64(a0, b0));
        _mm_storeu_si128((__m128i *)(dst + 0 * step + 4 * pitch), _mm_unpacklo_epi64(a1, b1));
        _mm_storeu_si128((__m128i *)(dst + 0 * step + 6 * pitch), _mm_unpackhi_epi64(a1, b1));
        _mm_storeu_si128((__m128i *)(dst + 2 * step + 0 * pitch), _mm_unpacklo_epi64(a2, b2));
        _mm_storeu_si128((__m128i *)(dst + 2 * step + 2 * pitch), _mm_unpackhi_epi64(a2, b2));
        _mm_storeu_si128((__m128i *)(dst + 2 * step + 4 * pitch), _mm_unpacklo_epi64(a3, b3));
        _mm_storeu_si128((__m128i *)(dst + 2 * step + 6 * pitch), _mm_unpackhi_epi64(a3, b3));
        const __m128i a4 = _mm_shuffle_epi32(src[4], 0xd8);
        const __m128i a5 = _mm_shuffle_epi32(src[5], 0xd8);
        const __m128i a6 = _mm_shuffle_epi32(src[6], 0xd8);
        const __m128i a7 = _mm_shuffle_epi32(src[7], 0xd8);
        const __m128i b4 = _mm_shuffle_epi32(src[12], 0xd8);
        const __m128i b5 = _mm_shuffle_epi32(src[13], 0xd8);
        const __m128i b6 = _mm_shuffle_epi32(src[14], 0xd8);
        const __m128i b7 = _mm_shuffle_epi32(src[15], 0xd8);
        _mm_storeu_si128((__m128i *)(dst + 4 * step + 0 * pitch), _mm_unpacklo_epi64(a4, b4));
        _mm_storeu_si128((__m128i *)(dst + 4 * step + 2 * pitch), _mm_unpackhi_epi64(a4, b4));
        _mm_storeu_si128((__m128i *)(dst + 4 * step + 4 * pitch), _mm_unpacklo_epi64(a5, b5));
        _mm_storeu_si128((__m128i *)(dst + 4 * step + 6 * pitch), _mm_unpackhi_epi64(a5, b5));
        _mm_storeu_si128((__m128i *)(dst + 6 * step + 0 * pitch), _mm_unpacklo_epi64(a6, b6));
        _mm_storeu_si128((__m128i *)(dst + 6 * step + 2 * pitch), _mm_unpackhi_epi64(a6, b6));
        _mm_storeu_si128((__m128i *)(dst + 6 * step + 4 * pitch), _mm_unpacklo_epi64(a7, b7));
        _mm_storeu_si128((__m128i *)(dst + 6 * step + 6 * pitch), _mm_unpackhi_epi64(a7, b7));
        src += 16;
        dst += stride;
    } while (--bands != 0);
}

/* derived names: one of the tiling kernels (as FUN_001a9730's), two bands:
 * thirty-two aligned 16-byte blocks at `src`, taken in pairs, the pair k
 * (blocks 2k and 2k+1) and its twin sixteen blocks on interleaved by 64-bit
 * halves: the low halves stored as one 32-byte row at a place of the band,
 * the high halves `4 * pitch` bytes below it. The eight places are rows 0 and
 * 8 (`pitch` bytes apart) and columns 0, 4, 8 and 12 (`step` bytes apart),
 * the pairs in the order (0, 0), (0, 4), (8, 0), (8, 4), (0, 8), (0, 12), (8,
 * 8), (8, 12); the next band `16 * pitch` bytes further. */
void FUN_001a9ad0(u8 *dst, const __m128i *src, u32 pitch, u32 step) /* derived name */
{
    const u32 stride = 16 * pitch;
    u32 bands = 2;
    do {
        const __m128i first0 = src[0];
        const __m128i second0 = src[1];
        const __m128i first1 = src[2];
        const __m128i second1 = src[3];
        const __m128i third0 = src[16];
        const __m128i fourth0 = src[17];
        const __m128i third1 = src[18];
        const __m128i fourth1 = src[19];
        _mm_storeu_si128((__m128i *)(dst + 0 * step + 0 * pitch),
                         _mm_unpacklo_epi64(first0, second0));
        _mm_storeu_si128((__m128i *)(dst + 0 * step + 0 * pitch + 16),
                         _mm_unpacklo_epi64(third0, fourth0));
        _mm_storeu_si128((__m128i *)(dst + 0 * step + 4 * pitch),
                         _mm_unpackhi_epi64(first0, second0));
        _mm_storeu_si128((__m128i *)(dst + 0 * step + 4 * pitch + 16),
                         _mm_unpackhi_epi64(third0, fourth0));
        _mm_storeu_si128((__m128i *)(dst + 4 * step + 0 * pitch),
                         _mm_unpacklo_epi64(first1, second1));
        _mm_storeu_si128((__m128i *)(dst + 4 * step + 0 * pitch + 16),
                         _mm_unpacklo_epi64(third1, fourth1));
        _mm_storeu_si128((__m128i *)(dst + 4 * step + 4 * pitch),
                         _mm_unpackhi_epi64(first1, second1));
        _mm_storeu_si128((__m128i *)(dst + 4 * step + 4 * pitch + 16),
                         _mm_unpackhi_epi64(third1, fourth1));
        const __m128i first2 = src[4];
        const __m128i second2 = src[5];
        const __m128i first3 = src[6];
        const __m128i second3 = src[7];
        const __m128i third2 = src[20];
        const __m128i fourth2 = src[21];
        const __m128i third3 = src[22];
        const __m128i fourth3 = src[23];
        _mm_storeu_si128((__m128i *)(dst + 0 * step + 8 * pitch),
                         _mm_unpacklo_epi64(first2, second2));
        _mm_storeu_si128((__m128i *)(dst + 0 * step + 8 * pitch + 16),
                         _mm_unpacklo_epi64(third2, fourth2));
        _mm_storeu_si128((__m128i *)(dst + 0 * step + 12 * pitch),
                         _mm_unpackhi_epi64(first2, second2));
        _mm_storeu_si128((__m128i *)(dst + 0 * step + 12 * pitch + 16),
                         _mm_unpackhi_epi64(third2, fourth2));
        _mm_storeu_si128((__m128i *)(dst + 4 * step + 8 * pitch),
                         _mm_unpacklo_epi64(first3, second3));
        _mm_storeu_si128((__m128i *)(dst + 4 * step + 8 * pitch + 16),
                         _mm_unpacklo_epi64(third3, fourth3));
        _mm_storeu_si128((__m128i *)(dst + 4 * step + 12 * pitch),
                         _mm_unpackhi_epi64(first3, second3));
        _mm_storeu_si128((__m128i *)(dst + 4 * step + 12 * pitch + 16),
                         _mm_unpackhi_epi64(third3, fourth3));
        const __m128i first4 = src[8];
        const __m128i second4 = src[9];
        const __m128i first5 = src[10];
        const __m128i second5 = src[11];
        const __m128i third4 = src[24];
        const __m128i fourth4 = src[25];
        const __m128i third5 = src[26];
        const __m128i fourth5 = src[27];
        _mm_storeu_si128((__m128i *)(dst + 8 * step + 0 * pitch),
                         _mm_unpacklo_epi64(first4, second4));
        _mm_storeu_si128((__m128i *)(dst + 8 * step + 0 * pitch + 16),
                         _mm_unpacklo_epi64(third4, fourth4));
        _mm_storeu_si128((__m128i *)(dst + 8 * step + 4 * pitch),
                         _mm_unpackhi_epi64(first4, second4));
        _mm_storeu_si128((__m128i *)(dst + 8 * step + 4 * pitch + 16),
                         _mm_unpackhi_epi64(third4, fourth4));
        _mm_storeu_si128((__m128i *)(dst + 12 * step + 0 * pitch),
                         _mm_unpacklo_epi64(first5, second5));
        _mm_storeu_si128((__m128i *)(dst + 12 * step + 0 * pitch + 16),
                         _mm_unpacklo_epi64(third5, fourth5));
        _mm_storeu_si128((__m128i *)(dst + 12 * step + 4 * pitch),
                         _mm_unpackhi_epi64(first5, second5));
        _mm_storeu_si128((__m128i *)(dst + 12 * step + 4 * pitch + 16),
                         _mm_unpackhi_epi64(third5, fourth5));
        const __m128i first6 = src[12];
        const __m128i second6 = src[13];
        const __m128i first7 = src[14];
        const __m128i second7 = src[15];
        const __m128i third6 = src[28];
        const __m128i fourth6 = src[29];
        const __m128i third7 = src[30];
        const __m128i fourth7 = src[31];
        _mm_storeu_si128((__m128i *)(dst + 8 * step + 8 * pitch),
                         _mm_unpacklo_epi64(first6, second6));
        _mm_storeu_si128((__m128i *)(dst + 8 * step + 8 * pitch + 16),
                         _mm_unpacklo_epi64(third6, fourth6));
        _mm_storeu_si128((__m128i *)(dst + 8 * step + 12 * pitch),
                         _mm_unpackhi_epi64(first6, second6));
        _mm_storeu_si128((__m128i *)(dst + 8 * step + 12 * pitch + 16),
                         _mm_unpackhi_epi64(third6, fourth6));
        _mm_storeu_si128((__m128i *)(dst + 12 * step + 8 * pitch),
                         _mm_unpacklo_epi64(first7, second7));
        _mm_storeu_si128((__m128i *)(dst + 12 * step + 8 * pitch + 16),
                         _mm_unpacklo_epi64(third7, fourth7));
        _mm_storeu_si128((__m128i *)(dst + 12 * step + 12 * pitch),
                         _mm_unpackhi_epi64(first7, second7));
        _mm_storeu_si128((__m128i *)(dst + 12 * step + 12 * pitch + 16),
                         _mm_unpackhi_epi64(third7, fourth7));
        src += 32;
        dst += stride;
    } while (--bands != 0);
}

/* derived names: one of the tiling kernels, the inverse of FUN_001a82f0: 128
 * aligned 16-byte blocks at `src` written to a tiled surface at `dst`, the
 * block index's bits giving the place: bit 0 eight rows (`8 * pitch`), bit 1
 * eight columns (`8 * step`), bit 2 16 bytes, bit 3 sixteen rows, bit 4
 * sixteen columns (the two halves of the loop), bit 5 32 bytes and bit 6
 * thirty-two rows; each place's 64 bytes written in one go. */
void FUN_001a9e10(u8 *dst, const u8 *src, u32 pitch, u32 step) /* derived name */
{
    u8 *tiles = dst;
    const __m128 *blocks = (const __m128 *)src;
    u32 halves = 2;
    do {
        _mm_storeu_ps((float *)(tiles + 0 * step + 0 * pitch), blocks[0]);
        _mm_storeu_ps((float *)(tiles + 0 * step + 0 * pitch + 16), blocks[4]);
        _mm_storeu_ps((float *)(tiles + 0 * step + 0 * pitch + 32), blocks[32]);
        _mm_storeu_ps((float *)(tiles + 0 * step + 0 * pitch + 48), blocks[36]);
        _mm_storeu_ps((float *)(tiles + 0 * step + 8 * pitch), blocks[1]);
        _mm_storeu_ps((float *)(tiles + 0 * step + 8 * pitch + 16), blocks[5]);
        _mm_storeu_ps((float *)(tiles + 0 * step + 8 * pitch + 32), blocks[33]);
        _mm_storeu_ps((float *)(tiles + 0 * step + 8 * pitch + 48), blocks[37]);
        _mm_storeu_ps((float *)(tiles + 8 * step + 0 * pitch), blocks[2]);
        _mm_storeu_ps((float *)(tiles + 8 * step + 0 * pitch + 16), blocks[6]);
        _mm_storeu_ps((float *)(tiles + 8 * step + 0 * pitch + 32), blocks[34]);
        _mm_storeu_ps((float *)(tiles + 8 * step + 0 * pitch + 48), blocks[38]);
        _mm_storeu_ps((float *)(tiles + 8 * step + 8 * pitch), blocks[3]);
        _mm_storeu_ps((float *)(tiles + 8 * step + 8 * pitch + 16), blocks[7]);
        _mm_storeu_ps((float *)(tiles + 8 * step + 8 * pitch + 32), blocks[35]);
        _mm_storeu_ps((float *)(tiles + 8 * step + 8 * pitch + 48), blocks[39]);
        _mm_storeu_ps((float *)(tiles + 0 * step + 16 * pitch), blocks[8]);
        _mm_storeu_ps((float *)(tiles + 0 * step + 16 * pitch + 16), blocks[12]);
        _mm_storeu_ps((float *)(tiles + 0 * step + 16 * pitch + 32), blocks[40]);
        _mm_storeu_ps((float *)(tiles + 0 * step + 16 * pitch + 48), blocks[44]);
        _mm_storeu_ps((float *)(tiles + 0 * step + 24 * pitch), blocks[9]);
        _mm_storeu_ps((float *)(tiles + 0 * step + 24 * pitch + 16), blocks[13]);
        _mm_storeu_ps((float *)(tiles + 0 * step + 24 * pitch + 32), blocks[41]);
        _mm_storeu_ps((float *)(tiles + 0 * step + 24 * pitch + 48), blocks[45]);
        _mm_storeu_ps((float *)(tiles + 8 * step + 16 * pitch), blocks[10]);
        _mm_storeu_ps((float *)(tiles + 8 * step + 16 * pitch + 16), blocks[14]);
        _mm_storeu_ps((float *)(tiles + 8 * step + 16 * pitch + 32), blocks[42]);
        _mm_storeu_ps((float *)(tiles + 8 * step + 16 * pitch + 48), blocks[46]);
        _mm_storeu_ps((float *)(tiles + 8 * step + 24 * pitch), blocks[11]);
        _mm_storeu_ps((float *)(tiles + 8 * step + 24 * pitch + 16), blocks[15]);
        _mm_storeu_ps((float *)(tiles + 8 * step + 24 * pitch + 32), blocks[43]);
        _mm_storeu_ps((float *)(tiles + 8 * step + 24 * pitch + 48), blocks[47]);
        _mm_storeu_ps((float *)(tiles + 0 * step + 32 * pitch), blocks[64]);
        _mm_storeu_ps((float *)(tiles + 0 * step + 32 * pitch + 16), blocks[68]);
        _mm_storeu_ps((float *)(tiles + 0 * step + 32 * pitch + 32), blocks[96]);
        _mm_storeu_ps((float *)(tiles + 0 * step + 32 * pitch + 48), blocks[100]);
        _mm_storeu_ps((float *)(tiles + 0 * step + 40 * pitch), blocks[65]);
        _mm_storeu_ps((float *)(tiles + 0 * step + 40 * pitch + 16), blocks[69]);
        _mm_storeu_ps((float *)(tiles + 0 * step + 40 * pitch + 32), blocks[97]);
        _mm_storeu_ps((float *)(tiles + 0 * step + 40 * pitch + 48), blocks[101]);
        _mm_storeu_ps((float *)(tiles + 8 * step + 32 * pitch), blocks[66]);
        _mm_storeu_ps((float *)(tiles + 8 * step + 32 * pitch + 16), blocks[70]);
        _mm_storeu_ps((float *)(tiles + 8 * step + 32 * pitch + 32), blocks[98]);
        _mm_storeu_ps((float *)(tiles + 8 * step + 32 * pitch + 48), blocks[102]);
        _mm_storeu_ps((float *)(tiles + 8 * step + 40 * pitch), blocks[67]);
        _mm_storeu_ps((float *)(tiles + 8 * step + 40 * pitch + 16), blocks[71]);
        _mm_storeu_ps((float *)(tiles + 8 * step + 40 * pitch + 32), blocks[99]);
        _mm_storeu_ps((float *)(tiles + 8 * step + 40 * pitch + 48), blocks[103]);
        _mm_storeu_ps((float *)(tiles + 0 * step + 48 * pitch), blocks[72]);
        _mm_storeu_ps((float *)(tiles + 0 * step + 48 * pitch + 16), blocks[76]);
        _mm_storeu_ps((float *)(tiles + 0 * step + 48 * pitch + 32), blocks[104]);
        _mm_storeu_ps((float *)(tiles + 0 * step + 48 * pitch + 48), blocks[108]);
        _mm_storeu_ps((float *)(tiles + 0 * step + 56 * pitch), blocks[73]);
        _mm_storeu_ps((float *)(tiles + 0 * step + 56 * pitch + 16), blocks[77]);
        _mm_storeu_ps((float *)(tiles + 0 * step + 56 * pitch + 32), blocks[105]);
        _mm_storeu_ps((float *)(tiles + 0 * step + 56 * pitch + 48), blocks[109]);
        _mm_storeu_ps((float *)(tiles + 8 * step + 48 * pitch), blocks[74]);
        _mm_storeu_ps((float *)(tiles + 8 * step + 48 * pitch + 16), blocks[78]);
        _mm_storeu_ps((float *)(tiles + 8 * step + 48 * pitch + 32), blocks[106]);
        _mm_storeu_ps((float *)(tiles + 8 * step + 48 * pitch + 48), blocks[110]);
        _mm_storeu_ps((float *)(tiles + 8 * step + 56 * pitch), blocks[75]);
        _mm_storeu_ps((float *)(tiles + 8 * step + 56 * pitch + 16), blocks[79]);
        _mm_storeu_ps((float *)(tiles + 8 * step + 56 * pitch + 32), blocks[107]);
        _mm_storeu_ps((float *)(tiles + 8 * step + 56 * pitch + 48), blocks[111]);
        blocks += 16;
        tiles += 16 * step;
    } while (--halves != 0);
}

/* derived names: one of the tile copy loops, the inverse of FUN_001a87d0
 * (FUN_001a93a0 is the one-slice one): in two halves, 128 aligned 16-byte
 * blocks at `src` written to the tiled surface at `dst`, each block's place
 * as FUN_001a87d0 reads it. */
void FUN_001aa350(u8 *dst, const __m128 *src, u32 pitch, u32 step) /* derived name */
{
    const u32 rows = 16 * pitch;
    const u32 columns = 16 * step;
    u32 halves = 2;
    do {
        u8 *const left = dst;
        u8 *const right = dst + columns;
        _mm_storeu_ps((float *)(left), src[0]);
        _mm_storeu_ps((float *)(left + 16), src[1]);
        _mm_storeu_ps((float *)(left + rows), src[2]);
        _mm_storeu_ps((float *)(left + rows + 16), src[3]);
        _mm_storeu_ps((float *)(left + 32), src[8]);
        _mm_storeu_ps((float *)(left + 48), src[9]);
        _mm_storeu_ps((float *)(left + rows + 32), src[10]);
        _mm_storeu_ps((float *)(left + rows + 48), src[11]);
        _mm_storeu_ps((float *)(right), src[4]);
        _mm_storeu_ps((float *)(right + 16), src[5]);
        _mm_storeu_ps((float *)(right + rows), src[6]);
        _mm_storeu_ps((float *)(right + rows + 16), src[7]);
        _mm_storeu_ps((float *)(right + 32), src[12]);
        _mm_storeu_ps((float *)(right + 48), src[13]);
        _mm_storeu_ps((float *)(right + rows + 32), src[14]);
        _mm_storeu_ps((float *)(right + rows + 48), src[15]);
        _mm_storeu_ps((float *)(left + 2 * rows), src[16]);
        _mm_storeu_ps((float *)(left + 2 * rows + 16), src[17]);
        _mm_storeu_ps((float *)(left + 3 * rows), src[18]);
        _mm_storeu_ps((float *)(left + 3 * rows + 16), src[19]);
        _mm_storeu_ps((float *)(left + 2 * rows + 32), src[24]);
        _mm_storeu_ps((float *)(left + 2 * rows + 48), src[25]);
        _mm_storeu_ps((float *)(left + 3 * rows + 32), src[26]);
        _mm_storeu_ps((float *)(left + 3 * rows + 48), src[27]);
        _mm_storeu_ps((float *)(right + 2 * rows), src[20]);
        _mm_storeu_ps((float *)(right + 2 * rows + 16), src[21]);
        _mm_storeu_ps((float *)(right + 3 * rows), src[22]);
        _mm_storeu_ps((float *)(right + 3 * rows + 16), src[23]);
        _mm_storeu_ps((float *)(right + 2 * rows + 32), src[28]);
        _mm_storeu_ps((float *)(right + 2 * rows + 48), src[29]);
        _mm_storeu_ps((float *)(right + 3 * rows + 32), src[30]);
        _mm_storeu_ps((float *)(right + 3 * rows + 48), src[31]);
        _mm_storeu_ps((float *)(left + 64), src[64]);
        _mm_storeu_ps((float *)(left + 80), src[65]);
        _mm_storeu_ps((float *)(left + rows + 64), src[66]);
        _mm_storeu_ps((float *)(left + rows + 80), src[67]);
        _mm_storeu_ps((float *)(left + 96), src[72]);
        _mm_storeu_ps((float *)(left + 112), src[73]);
        _mm_storeu_ps((float *)(left + rows + 96), src[74]);
        _mm_storeu_ps((float *)(left + rows + 112), src[75]);
        _mm_storeu_ps((float *)(right + 64), src[68]);
        _mm_storeu_ps((float *)(right + 80), src[69]);
        _mm_storeu_ps((float *)(right + rows + 64), src[70]);
        _mm_storeu_ps((float *)(right + rows + 80), src[71]);
        _mm_storeu_ps((float *)(right + 96), src[76]);
        _mm_storeu_ps((float *)(right + 112), src[77]);
        _mm_storeu_ps((float *)(right + rows + 96), src[78]);
        _mm_storeu_ps((float *)(right + rows + 112), src[79]);
        _mm_storeu_ps((float *)(left + 2 * rows + 64), src[80]);
        _mm_storeu_ps((float *)(left + 2 * rows + 80), src[81]);
        _mm_storeu_ps((float *)(left + 3 * rows + 64), src[82]);
        _mm_storeu_ps((float *)(left + 3 * rows + 80), src[83]);
        _mm_storeu_ps((float *)(left + 2 * rows + 96), src[88]);
        _mm_storeu_ps((float *)(left + 2 * rows + 112), src[89]);
        _mm_storeu_ps((float *)(left + 3 * rows + 96), src[90]);
        _mm_storeu_ps((float *)(left + 3 * rows + 112), src[91]);
        _mm_storeu_ps((float *)(right + 2 * rows + 64), src[84]);
        _mm_storeu_ps((float *)(right + 2 * rows + 80), src[85]);
        _mm_storeu_ps((float *)(right + 3 * rows + 64), src[86]);
        _mm_storeu_ps((float *)(right + 3 * rows + 80), src[87]);
        _mm_storeu_ps((float *)(right + 2 * rows + 96), src[92]);
        _mm_storeu_ps((float *)(right + 2 * rows + 112), src[93]);
        _mm_storeu_ps((float *)(right + 3 * rows + 96), src[94]);
        _mm_storeu_ps((float *)(right + 3 * rows + 112), src[95]);
        _mm_storeu_ps((float *)(left + 4 * rows), src[128]);
        _mm_storeu_ps((float *)(left + 4 * rows + 16), src[129]);
        _mm_storeu_ps((float *)(left + 5 * rows), src[130]);
        _mm_storeu_ps((float *)(left + 5 * rows + 16), src[131]);
        _mm_storeu_ps((float *)(left + 4 * rows + 32), src[136]);
        _mm_storeu_ps((float *)(left + 4 * rows + 48), src[137]);
        _mm_storeu_ps((float *)(left + 5 * rows + 32), src[138]);
        _mm_storeu_ps((float *)(left + 5 * rows + 48), src[139]);
        _mm_storeu_ps((float *)(right + 4 * rows), src[132]);
        _mm_storeu_ps((float *)(right + 4 * rows + 16), src[133]);
        _mm_storeu_ps((float *)(right + 5 * rows), src[134]);
        _mm_storeu_ps((float *)(right + 5 * rows + 16), src[135]);
        _mm_storeu_ps((float *)(right + 4 * rows + 32), src[140]);
        _mm_storeu_ps((float *)(right + 4 * rows + 48), src[141]);
        _mm_storeu_ps((float *)(right + 5 * rows + 32), src[142]);
        _mm_storeu_ps((float *)(right + 5 * rows + 48), src[143]);
        _mm_storeu_ps((float *)(left + 6 * rows), src[144]);
        _mm_storeu_ps((float *)(left + 6 * rows + 16), src[145]);
        _mm_storeu_ps((float *)(left + 7 * rows), src[146]);
        _mm_storeu_ps((float *)(left + 7 * rows + 16), src[147]);
        _mm_storeu_ps((float *)(left + 6 * rows + 32), src[152]);
        _mm_storeu_ps((float *)(left + 6 * rows + 48), src[153]);
        _mm_storeu_ps((float *)(left + 7 * rows + 32), src[154]);
        _mm_storeu_ps((float *)(left + 7 * rows + 48), src[155]);
        _mm_storeu_ps((float *)(right + 6 * rows), src[148]);
        _mm_storeu_ps((float *)(right + 6 * rows + 16), src[149]);
        _mm_storeu_ps((float *)(right + 7 * rows), src[150]);
        _mm_storeu_ps((float *)(right + 7 * rows + 16), src[151]);
        _mm_storeu_ps((float *)(right + 6 * rows + 32), src[156]);
        _mm_storeu_ps((float *)(right + 6 * rows + 48), src[157]);
        _mm_storeu_ps((float *)(right + 7 * rows + 32), src[158]);
        _mm_storeu_ps((float *)(right + 7 * rows + 48), src[159]);
        _mm_storeu_ps((float *)(left + 4 * rows + 64), src[192]);
        _mm_storeu_ps((float *)(left + 4 * rows + 80), src[193]);
        _mm_storeu_ps((float *)(left + 5 * rows + 64), src[194]);
        _mm_storeu_ps((float *)(left + 5 * rows + 80), src[195]);
        _mm_storeu_ps((float *)(left + 4 * rows + 96), src[200]);
        _mm_storeu_ps((float *)(left + 4 * rows + 112), src[201]);
        _mm_storeu_ps((float *)(left + 5 * rows + 96), src[202]);
        _mm_storeu_ps((float *)(left + 5 * rows + 112), src[203]);
        _mm_storeu_ps((float *)(right + 4 * rows + 64), src[196]);
        _mm_storeu_ps((float *)(right + 4 * rows + 80), src[197]);
        _mm_storeu_ps((float *)(right + 5 * rows + 64), src[198]);
        _mm_storeu_ps((float *)(right + 5 * rows + 80), src[199]);
        _mm_storeu_ps((float *)(right + 4 * rows + 96), src[204]);
        _mm_storeu_ps((float *)(right + 4 * rows + 112), src[205]);
        _mm_storeu_ps((float *)(right + 5 * rows + 96), src[206]);
        _mm_storeu_ps((float *)(right + 5 * rows + 112), src[207]);
        _mm_storeu_ps((float *)(left + 6 * rows + 64), src[208]);
        _mm_storeu_ps((float *)(left + 6 * rows + 80), src[209]);
        _mm_storeu_ps((float *)(left + 7 * rows + 64), src[210]);
        _mm_storeu_ps((float *)(left + 7 * rows + 80), src[211]);
        _mm_storeu_ps((float *)(left + 6 * rows + 96), src[216]);
        _mm_storeu_ps((float *)(left + 6 * rows + 112), src[217]);
        _mm_storeu_ps((float *)(left + 7 * rows + 96), src[218]);
        _mm_storeu_ps((float *)(left + 7 * rows + 112), src[219]);
        _mm_storeu_ps((float *)(right + 6 * rows + 64), src[212]);
        _mm_storeu_ps((float *)(right + 6 * rows + 80), src[213]);
        /* block 230 here where FUN_001a87d0 reads 214 into this place (the base
         * loads +0xe60): a slip in the original, kept */
        _mm_storeu_ps((float *)(right + 7 * rows + 64), src[230]);
        _mm_storeu_ps((float *)(right + 7 * rows + 80), src[215]);
        _mm_storeu_ps((float *)(right + 6 * rows + 96), src[220]);
        _mm_storeu_ps((float *)(right + 6 * rows + 112), src[221]);
        _mm_storeu_ps((float *)(right + 7 * rows + 96), src[222]);
        _mm_storeu_ps((float *)(right + 7 * rows + 112), src[223]);
        src += 32;
        dst += 2 * columns;
    } while (--halves != 0);
}
