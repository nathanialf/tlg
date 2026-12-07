/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include <emmintrin.h>

#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_format_table.h"
#include "tlg_sce_object001a44b0.h"
#include "tlg_sce_surface.h"

bool FUN_001a6f10(unsigned value); /* derived name: a power of two (leaf_001a6f10.cpp) */

/* derived names: the tile copy loops FUN_001abaf0 and FUN_001ac1d0 choose
 * (src/sce/unknown/leaf_001a7410.cpp to leaf_001aa350.cpp, one each) */
void FUN_001a7410(__m128i *out, const u8 *src, u32 pitch);           /* derived name */
void FUN_001a74a0(__m128i *out, const u8 *src, u32 pitch);           /* derived name */
void FUN_001a7530(__m128i *out, const u8 *src, u32 pitch);           /* derived name */
void FUN_001a7670(__m128i *out, const u8 *src, u32 pitch);           /* derived name */
void FUN_001a7840(__m128 *dst, const u8 *src, u32 pitch);            /* derived name */
void FUN_001a7bd0(__m128i *out, const u8 *src, u32 pitch, u32 step); /* derived name */
void FUN_001a7d50(__m128i *out, const u8 *src, u32 pitch, u32 step); /* derived name */
void FUN_001a7fb0(__m128i *out, const u8 *src, u32 pitch, u32 step); /* derived name */
void FUN_001a82f0(__m128 *dst, const u8 *src, u32 pitch, u32 step);  /* derived name */
void FUN_001a87d0(__m128 *dst, const u8 *src, u32 pitch, u32 step);  /* derived name */
void FUN_001a8f50(u8 *dst, const __m128i *src, u32 pitch);           /* derived name */
void FUN_001a8ff0(u8 *dst, const __m128i *src, u32 pitch);           /* derived name */
void FUN_001a9090(u8 *dst, const __m128i *src, u32 pitch);           /* derived name */
void FUN_001a91d0(u8 *dst, const __m128i *src, u32 pitch);           /* derived name */
void FUN_001a93a0(u8 *dst, const __m128 *src, u32 pitch);            /* derived name */
void FUN_001a9730(u8 *dst, const __m128i *src, u32 pitch, u32 step); /* derived name */
void FUN_001a98e0(u8 *dst, const __m128i *src, u32 pitch, u32 step); /* derived name */
void FUN_001a9ad0(u8 *dst, const __m128i *src, u32 pitch, u32 step); /* derived name */
void FUN_001a9e10(u8 *dst, const __m128 *src, u32 pitch, u32 step);  /* derived name */
void FUN_001aa350(u8 *dst, const __m128 *src, u32 pitch, u32 step);  /* derived name */

/* derived name: one tile's copy, called with the row and slice pitches (the
 * one-slice loops take only the first) */
typedef void (*TileCopy001abaf0)(void *dst, const void *src, u32 rowPitch, u32 slicePitch);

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
 * without an output, as the format table's readers in leaf_001a72a0.cpp do. */
// NONMATCHING: 12/18, 58 bytes both: the z term's two-address choice differed: the base zero-extends z into a
// free register and ties it (`mov edi, r8d; imul rdi, rax`, then `add rdx, rdi`), this build ties the slice
// (`mov ecx, r8d; imul rax, rcx`). Round 1372B: the slice written inline (its height read after the y term)
// gave the base's folded `imul eax, [rdi + 0x1c]` and order; the y term first gave the base's `add rdx, rcx`.
// Round 1565S (1 compile): the slice written first in the z product (`(u64)(row * height) * z`) ties z as the
// base does (`imul rcx, rax`, 12/18); left: z's widening `mov` comes after the y and x terms' add here (into the
// freed rcx), before it in the base (into edi), and the last add then accumulates into rcx, not rdx.
// Round 1567B: the z term written first in the outer sum reads the height before the products (60 bytes,
// 4/19): reverted.
int FUN_001aac10(const Object001aaaf0 *self, u64 *out, u32 x, u32 y, u32 z) /* derived name */
{
    if (!out) {
        return 0x80d30000;
    }
    u32 bits = self->bits;
    u32 row = self->pitch * bits;
    *out = ((u64)y * row + (u64)(x * bits) + (u64)(row * self->height1c) * z) >> 3;
    return 0;
}

/* derived names: the bit offset of fragment `fragment` of the element at (x, y, z) of a
 * linear surface with `pitch` elements a row and `slicePitch` a slice, each fragment
 * `bitsPerFragment` bits, `fragments` of them (a power of two, at most 8), in bytes;
 * 0x80d30000 without an output or with a bad fragment count. */
// NONMATCHING: FUN_001ab020 (moved here from leaf_001ab020.cpp in round 1372B: FUN_001aace0, FUN_001ab100,
// FUN_001ad2b0 and FUN_001ad690 inline it): register assignment: the base keeps the fragment (r8d) in r15 and reads the fragment count from its stack slot again after the call (`mov edx, [rbp+0x20]`, an 8-byte frame); here the count stays in r14 across the call and r8 is spilled (a 0x18-byte frame); the arithmetic is the base's
int FUN_001ab020(u64 *out, u32 x, u32 y, u32 z, u32 fragment, u32 pitch, u32 slicePitch,
                 u32 bitsPerFragment, u32 fragments) /* derived name */
{
    int result = 0x80d30000;
    if (out && FUN_001a6f10(fragments) && fragments <= 8) {
        u32 element = y * pitch + x + z * slicePitch;
        *out =
            ((u64)(fragment * bitsPerFragment) + (u64)fragments * bitsPerFragment * element) >> 3;
        result = 0;
    }
    return result;
}

/* derived names: copies the box of the first object's surface from a
 * linear buffer of the given row and slice pitches (FUN_001aace0) or back
 * (FUN_001ab100), element by element (1, 2, 4, 8 or 16 bytes; another size
 * copies nothing): 0x80d30000 for a missing argument, an end below its
 * start or past the surface, a row past the row pitch or a slice past the
 * slice pitch; 0 for an empty box; 0x80d30001 for an element past the
 * surface's size. */
// NONMATCHING: 8/198, 769 of 818 bytes (3 compiles): the base places every 0x80d30000 return out of line (`jb`
// to its own block, the order box, destination, source, back, right, bottom) where this build falls into it, and
// computes the element index in 32 bits with 64-bit row and slice counters (here the u64 counters give a 64-bit
// index masked to 32); the source offset is a branch around its store in the base, a cmov here. Next: the index
// as its own u32 counter beside u64 loop counters; the checks' block order. Round 1368B: the three terms cast to
// u32 gave 746 bytes (away from the base; reverted). The base's index is one u32 recurrence (+1 per element, +the
// row pitch per row, +the slice pitch per slice): a counter of its own, incremented, is the next lead.
// Round 1372B: the linear offset is FUN_001ab020 inlined (x, y and z passed as u32): the index is now the base's
// u32 recurrence and the source offset the base's conditional store after FUN_001a6f10(1). Left, in order: the
// range checks' error edges (the base jumps out with `jb`; each error block holds only `mov eax, 0x80d30000;
// jmp` to the exit, and the base places them after the extent check's error, not at the end, so this is the
// edge's weight against its continuation, not the checks' nesting: InstCombine turns `>=` into `<` with the
// successors swapped either way); the zero checks (the base compares right with left and fuses only the height's
// and depth's subtractions, the width's sub coming after the extent checks; here the width's is fused); the
// spills (the base keeps the element bytes in rbx and spills destination and source).
int FUN_001aace0(const Object001aaaf0 *surface, void *destination, const void *source,
                 const Box001aac80 *box, u32 rowPitch, u32 slicePitch) /* derived name */
{
    if (!destination || !source || !box)
        return 0x80d30000;
    const u32 left = box->left;
    const u32 right = box->right;
    if (right < left)
        return 0x80d30000;
    const u32 top = box->top;
    const u32 bottom = box->bottom;
    if (bottom < top)
        return 0x80d30000;
    const u32 front = box->front;
    const u32 back = box->back;
    if (back < front)
        return 0x80d30000;
    const u32 width = right - left;
    const u32 height = bottom - top;
    const u32 depth = back - front;
    if (width == 0 || height == 0 || depth == 0)
        return 0;
    if (right > surface->width || bottom > surface->height || back > surface->depth)
        return 0x80d30000;
    if (width > rowPitch || width * height > slicePitch)
        return 0x80d30000;
    const u64 bytes = surface->bits / 8;
    u64 sourceOffset = 0;
    for (u64 z = 0; z < depth; ++z) {
        for (u64 y = 0; y < height; ++y) {
            for (u64 x = 0; x < width; ++x) {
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

// NONMATCHING: FUN_001aace0's twin (the copy out of the surface), the same residual
int FUN_001ab100(const Object001aaaf0 *surface, void *destination, const void *source,
                 const Box001aac80 *box, u32 rowPitch, u32 slicePitch) /* derived name */
{
    if (!destination || !source || !box)
        return 0x80d30000;
    const u32 left = box->left;
    const u32 right = box->right;
    if (right < left)
        return 0x80d30000;
    const u32 top = box->top;
    const u32 bottom = box->bottom;
    if (bottom < top)
        return 0x80d30000;
    const u32 front = box->front;
    const u32 back = box->back;
    if (back < front)
        return 0x80d30000;
    const u32 width = right - left;
    const u32 height = bottom - top;
    const u32 depth = back - front;
    if (width == 0 || height == 0 || depth == 0)
        return 0;
    if (right > surface->width || bottom > surface->height || back > surface->depth)
        return 0x80d30000;
    if (width > rowPitch || width * height > slicePitch)
        return 0x80d30000;
    const u64 bytes = surface->bits / 8;
    u64 sourceOffset = 0;
    for (u64 z = 0; z < depth; ++z) {
        for (u64 y = 0; y < height; ++y) {
            for (u64 x = 0; x < width; ++x) {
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

/* derived names: measures a parameter block into the second object (one
 * fragment only; 0x80d30000 otherwise, or FUN_001a44e0's error): the
 * block's words, the measure's pitch, height and +0x8 and +0x18, the tile
 * mode's kind; a block compressed format counted in blocks (1 bit a block of
 * 8 across of 8 bits, linear only; 4 and 8 bits a block of 4 by 4; 16 bits
 * one element; another 0x80d30000); then the packed bytes, the thickness (4
 * for an array mode of 3), an 8 by 8 tile's bytes, the tiles across and per
 * slice. 0x80d30001 for a pitch or height not a whole number of tiles, a
 * +0x24 not a multiple of the thickness or a slice not a whole number of
 * 256-byte blocks; else 0. */
// NONMATCHING: 151/154, 560 bytes both (3 compiles): two commuted operands: the base's `or edx(pitch), ecx(height)`
// and `test r8d(+0x24), edx(thickness - 1)`, this build's the other way round (the source order of either does not
// move them: Reassociate orders the operands by rank, the program order of the loads and phis they come from;
// the height written before the pitch in the `or` gave the base's order there but a new register assignment).
// Next: the order in which the tail reads the pitch and the height (the phis GVN makes after the switch), and
// +0x24 read later than the array mode. Measured (round 1372B): the thickness as a local (the select) in both
// checks gives the base's `test r8d, edx` (Reassociate ranks the select below +0x24's reload) but moves the last
// product's thickness to the innermost multiply (`imul pitch, thickness` first; the base's is height times pitch,
// which needs the thickness reloaded there) and reassigns the registers; reverted.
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
    if ((self->pitch | self->height20) & 7)
        return 0x80d30001;
    if (self->unknown24 & (self->thickness - 1))
        return 0x80d30001;
    if (self->pitch * self->height20 * self->thickness * self->bits / 8 % 256 != 0)
        return 0x80d30001;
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

/* derived names: FUN_001aac10's kin for the second object's surface: stores
 * the byte offset of the element at (x, y, z): the element's index inside
 * its 8 by 8 tile (FUN_001ab7e0) times the bits per element, plus the tile's
 * own offset (the tiles across, the tile's bytes, z over the thickness
 * times the tiles of a slice), the sum in bits shifted down by 3; returns 0,
 * or 0x80d30000 without an output. */
// NONMATCHING: FUN_001ab6b0 (moved here from leaf_001ab6b0.cpp in round 1368B, where FUN_001af4a0 inlines it):
// 150 of 148 bytes: the base multiplies the element by the spilled bits right after the division's setup and
// adds the slice into the tile product (`add rdi, rdx; lea rax, [rsi + rdi*8]`), this build multiplies last
// and adds the other way round. Round 1372B: the element times the bits computed with the call gives the base's
// early `imul rsi, [rbp - 0x30]` place but keeps the bits in r14 and spills `out` (152 bytes, away); the tile
// computed before the slice: worse. Next: what makes `out` the register the call keeps (its spill weight).
int FUN_001ab6b0(const Object001ab450 *self, u64 *out, u32 x, u32 y, u32 z) /* derived name */
{
    if (!out)
        return 0x80d30000;
    const u64 bits = self->bits;
    const u32 element = FUN_001ab7e0(x, y, z, self->bits, self->kind, self->unknown8);
    const u32 slice = z / self->thickness * self->tilesPerSlice * self->tileBytes;
    const u64 tile = ((x >> 3) + (y >> 3) * (u64)self->tilesAcross) * self->tileBytes + slice;
    *out = (element * bits + tile * 8) >> 3;
    return 0;
}

/* derived names: the copies of FUN_001aace0 and FUN_001ab100 for the first
 * of the other two objects; the surface is the second argument in both,
 * the linear buffer the third (FUN_001abaf0 copies into the surface,
 * FUN_001ac1d0 out of it, into the third argument). A box of whole 8 by 8
 * tiles and whole slices of tiles, on a surface 16-byte aligned, of 8 to
 * 128-bit elements and the tile kind 1 or 4, is copied a tile at a time by
 * the tile copy for its element size; any other element by element. */
// NONMATCHING: 1684 bytes for 1660 (4 compiles for the pair): the head is FUN_001aace0's residual (the base jumps
// out to a block per 0x80d30000, keeps the result in r12 and spills both buffers; it tests right == left and fuses
// only the height's and depth's subtractions); the base tests the tile kind 4 before 1 (this build makes the two
// tests one switch, 1 first); in the tile path the base keeps the y and x loop guards inside the z loop (this build
// unswitches the y guard; round 1460S: kind 1's arm written first gives the same 1-then-4 order, so
// neither arm's block is the one after the switch). The element path is the base's but for registers: FUN_001ab7e0 moved into this file
// (the base keeps the bits across its call), y and z u32 and x u32 widened. Next: what keeps the kind tests apart.
int FUN_001abaf0(const Object001ab450 *surface, void *destination, const void *source,
                 const Box001aac80 *box, u32 rowPitch, u32 slicePitch) /* derived name */
{
    if (!destination || !source || !box)
        return 0x80d30000;
    const u32 left = box->left;
    const u32 right = box->right;
    if (right < left)
        return 0x80d30000;
    const u32 top = box->top;
    const u32 bottom = box->bottom;
    if (bottom < top)
        return 0x80d30000;
    const u32 front = box->front;
    const u32 back = box->back;
    if (back < front)
        return 0x80d30000;
    const u32 width = right - left;
    const u32 height = bottom - top;
    const u32 depth = back - front;
    if (width == 0 || height == 0 || depth == 0)
        return 0;
    if (right > surface->width || bottom > surface->height || back > surface->depth)
        return 0x80d30000;
    if (width > rowPitch || width * height > slicePitch)
        return 0x80d30000;
    TileCopy001abaf0 copy = 0;
    if (surface->kind == 4) {
        switch (surface->bits) {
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
    } else if (surface->kind == 1) {
        switch (surface->bits) {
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
    }
    if (copy && (reinterpret_cast<u64>(destination) & 0xf) == 0 &&
        ((left | top | right | bottom) & 7) == 0 && front % surface->thickness == 0 &&
        back % surface->thickness == 0) {
        const u32 thickness = surface->thickness;
        const u32 tileLeft = left / 8;
        const u32 tileTop = top / 8;
        const u32 tileFront = front / thickness;
        const u32 tileRight = right / 8;
        const u32 tileBottom = bottom / 8;
        const u32 tileBack = back / thickness;
        const u64 bits = surface->bits;
        const u32 element = FUN_001ab7e0(tileLeft * 8, tileTop * 8, tileFront * thickness,
                                         surface->bits, surface->kind, surface->unknown8);
        const u32 slice = tileFront * surface->tilesPerSlice * surface->tileBytes;
        const u64 tile =
            (tileLeft + tileTop * (u64)surface->tilesAcross) * surface->tileBytes + slice;
        u8 *const start = static_cast<u8 *>(destination) + ((element * bits + tile * 8) >> 3);
        for (u32 z = 0; z < tileBack - tileFront; ++z) {
            for (u32 y = 0; y < tileBottom - tileTop; ++y) {
                u8 *to = start + (z * surface->tilesPerSlice + y * surface->tilesAcross) *
                                     surface->tileBytes;
                const u8 *from =
                    static_cast<const u8 *>(source) +
                    (y * 8 * rowPitch + z * slicePitch * surface->thickness) * surface->bits / 8;
                for (u32 x = 0; x < tileRight - tileLeft; ++x) {
                    copy(to, from, rowPitch, slicePitch);
                    to += surface->tileBytes;
                    from += 8 * surface->bits / 8;
                }
            }
        }
        return 0;
    }
    const u64 bytes = surface->bits / 8;
    u64 sourceOffset = 0;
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

// NONMATCHING: FUN_001abaf0's twin (the copy out of the surface), 1676 bytes for 1660, the same residual; the base
// also writes the copy through its third argument here (the slow path's store and the tile copy's first argument)
int FUN_001ac1d0(const Object001ab450 *surface, void *destination, void *source,
                 const Box001aac80 *box, u32 rowPitch, u32 slicePitch) /* derived name */
{
    if (!destination || !source || !box)
        return 0x80d30000;
    const u32 left = box->left;
    const u32 right = box->right;
    if (right < left)
        return 0x80d30000;
    const u32 top = box->top;
    const u32 bottom = box->bottom;
    if (bottom < top)
        return 0x80d30000;
    const u32 front = box->front;
    const u32 back = box->back;
    if (back < front)
        return 0x80d30000;
    const u32 width = right - left;
    const u32 height = bottom - top;
    const u32 depth = back - front;
    if (width == 0 || height == 0 || depth == 0)
        return 0;
    if (right > surface->width || bottom > surface->height || back > surface->depth)
        return 0x80d30000;
    if (width > rowPitch || width * height > slicePitch)
        return 0x80d30000;
    /* the copy goes into the third argument, the surface being the second */
    u8 *const linear = static_cast<u8 *>(source);
    TileCopy001abaf0 copy = 0;
    if (surface->kind == 4) {
        switch (surface->bits) {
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
    } else if (surface->kind == 1) {
        switch (surface->bits) {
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
    }
    if (copy && (reinterpret_cast<u64>(destination) & 0xf) == 0 &&
        ((left | top | right | bottom) & 7) == 0 && front % surface->thickness == 0 &&
        back % surface->thickness == 0) {
        const u32 thickness = surface->thickness;
        const u32 tileLeft = left / 8;
        const u32 tileTop = top / 8;
        const u32 tileFront = front / thickness;
        const u32 tileRight = right / 8;
        const u32 tileBottom = bottom / 8;
        const u32 tileBack = back / thickness;
        const u64 bits = surface->bits;
        const u32 element = FUN_001ab7e0(tileLeft * 8, tileTop * 8, tileFront * thickness,
                                         surface->bits, surface->kind, surface->unknown8);
        const u32 slice = tileFront * surface->tilesPerSlice * surface->tileBytes;
        const u64 tile =
            (tileLeft + tileTop * (u64)surface->tilesAcross) * surface->tileBytes + slice;
        const u8 *const start =
            static_cast<const u8 *>(destination) + ((element * bits + tile * 8) >> 3);
        for (u32 z = 0; z < tileBack - tileFront; ++z) {
            for (u32 y = 0; y < tileBottom - tileTop; ++y) {
                u8 *to = linear + (y * 8 * rowPitch + z * slicePitch * surface->thickness) *
                                      surface->bits / 8;
                const u8 *from = start + (z * surface->tilesPerSlice + y * surface->tilesAcross) *
                                             surface->tileBytes;
                for (u32 x = 0; x < tileRight - tileLeft; ++x) {
                    copy(to, from, rowPitch, slicePitch);
                    to += 8 * surface->bits / 8;
                    from += surface->tileBytes;
                }
            }
        }
        return 0;
    }
    const u64 bytes = surface->bits / 8;
    u64 sourceOffset = 0;
    for (u32 z = 0; z < depth; ++z) {
        for (u32 y = 0; y < height; ++y) {
            for (u32 x = 0; x < width; ++x) {
                u64 offset;
                FUN_001ab6b0(surface, &offset, left + x, top + y, front + z);
                FUN_001ab020(&sourceOffset, x, y, z, 0, rowPitch, slicePitch, surface->bits, 1);
                if (offset + bytes > surface->size)
                    return 0x80d30001;
                u8 *to = linear + sourceOffset;
                const u8 *from = static_cast<const u8 *>(destination) + offset;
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

/* derived names: the copies of FUN_001aace0 and FUN_001ab100 for the second
 * object's surface, fragment by fragment: the surface's bit offset from
 * FUN_001accb0 (its result not read), the linear buffer's with the
 * element's fragments; FUN_001ad2b0 copies into the surface, FUN_001ad690
 * out of it. */
// NONMATCHING: 8/228, 897 of 890 bytes (3 compiles): FUN_001aace0's residual: the base jumps (`jb`) to each
// 0x80d30000 block out of line and computes each extent's subtraction in its own zero test (`sub; je`), where
// this build falls into the error blocks and fuses the height and depth subtractions with their checks (`sub; jae`).
// All six fields read first and the checks as one negated `&&` gave the base's `jb` sense (but not its loads);
// next: the checks' shape that keeps the reads per check and the branch sense (a box test helper inlined).
int FUN_001ad2b0(const Object001ac870 *surface, void *destination, const void *source,
                 const Box001aac80 *box, u32 rowPitch, u32 slicePitch) /* derived name */
{
    if (!destination || !source || !box)
        return 0x80d30000;
    const u32 left = box->left;
    const u32 right = box->right;
    if (right < left)
        return 0x80d30000;
    const u32 top = box->top;
    const u32 bottom = box->bottom;
    if (bottom < top)
        return 0x80d30000;
    const u32 front = box->front;
    const u32 back = box->back;
    if (back < front)
        return 0x80d30000;
    const u32 width = right - left;
    const u32 height = bottom - top;
    const u32 depth = back - front;
    if (width == 0 || height == 0 || depth == 0)
        return 0;
    if (right > surface->width || bottom > surface->height || back > surface->depth)
        return 0x80d30000;
    if (width > rowPitch || width * height > slicePitch)
        return 0x80d30000;
    const u64 bytes = surface->bits / 8;
    u64 linear;
    for (u32 z = 0; z < depth; ++z) {
        for (u32 y = 0; y < height; ++y) {
            for (u32 x = 0; x < width; ++x) {
                for (u32 fragment = 0; fragment < surface->fragments; ++fragment) {
                    u64 bits = 0;
                    FUN_001accb0(surface, &bits, left + x, top + y, front + z, fragment);
                    const u64 offset = bits / 8;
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

// NONMATCHING: FUN_001ad2b0's twin (the copy the other way), the same residual
int FUN_001ad690(const Object001ac870 *surface, void *destination, const void *source,
                 const Box001aac80 *box, u32 rowPitch, u32 slicePitch) /* derived name */
{
    if (!destination || !source || !box)
        return 0x80d30000;
    const u32 left = box->left;
    const u32 right = box->right;
    if (right < left)
        return 0x80d30000;
    const u32 top = box->top;
    const u32 bottom = box->bottom;
    if (bottom < top)
        return 0x80d30000;
    const u32 front = box->front;
    const u32 back = box->back;
    if (back < front)
        return 0x80d30000;
    const u32 width = right - left;
    const u32 height = bottom - top;
    const u32 depth = back - front;
    if (width == 0 || height == 0 || depth == 0)
        return 0;
    if (right > surface->width || bottom > surface->height || back > surface->depth)
        return 0x80d30000;
    if (width > rowPitch || width * height > slicePitch)
        return 0x80d30000;
    const u64 bytes = surface->bits / 8;
    u64 linear;
    for (u32 z = 0; z < depth; ++z) {
        for (u32 y = 0; y < height; ++y) {
            for (u32 x = 0; x < width; ++x) {
                for (u32 fragment = 0; fragment < surface->fragments; ++fragment) {
                    u64 bits = 0;
                    FUN_001accb0(surface, &bits, left + x, top + y, front + z, fragment);
                    const u64 offset = bits / 8;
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
// NONMATCHING: 116/163, 656 bytes both (2 compiles): every block but the two inlined drafts' is the base's: case 1
// is FUN_001aac10 (the base multiplies z by the slice first and keeps row times height in that order, the sums
// two-address the other way), case 2 is FUN_001ab6b0 (its own residual: the element times the bits multiplied
// first, the slice added into the tile product). This matches when those two do. Round 1372B, FUN_001aac10's
// slice written inline: 117/163 here; the inlined copy in the base computes the slice and z times it right after
// the row (the standalone base computes them after y times the row), so both copies' orders come from one source.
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
