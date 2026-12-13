/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_format012fd300.h"
#include "tlg_game_object00d6eeb0.h"
#include "tlg_libc.h"

void FUN_00d6e9b0(Object00d6eeb0 *self); /* derived name */

/* the components of each of the 100 formats; not typed (D18) */
extern const unsigned D_151ec30[100];

/* the bytes of a 4 by 4 block of each of the 30 formats from 70, 0 for
 * the nine from 85, which are not block formats (generated, D18). Defined
 * here: the base's test of a format is the compiler's fold of `block != 0`
 * over its known contents (`cmp rdx, 9` on the index, 0xd6fa8e) */
static const unsigned D_151edc0[30] = {
#include "gen/D_151edc0.inc"
};

/* derived name: the bits of an element of each of the 61 kinds of a data
 * format (-1 for the kinds with none defined), FUN_012fd300's table
 * (tlg_game_gnm.h); generated, D18. Defined in the unit of the lowest
 * function that reads it (FUN_00d6fa40's widths, through FUN_012fd390
 * inlined) */
extern const unsigned D_15253d0[61];
const unsigned D_15253d0[61] = {
#include "gen/D_15253d0.inc"
};

/* the 100 format words of the formats, built by the static initializer
 * 0x131e4d0 (tlg_game_object016d7fa8.h) */
extern Format012fd300 D_5adab00[100];

/* derived name: the image made one level of the given size and format:
 * what it held let go (FUN_00d6e9b0) first; a block format's level is
 * counted in 4 by 4 blocks, any other's in pixels of the format word's
 * width; the level's bytes are copied from the pixels given or cleared,
 * or with bit 4 of the flags not made at all. The two last arguments set
 * bits 3 and 4 of the flags at +0x70. Returns 1. No caller and no table
 * names it. */
// NONMATCHING: 29/125, 428/434 bytes in a mini with leaf_012fd390.cpp, leaf_012fd300.cpp (the widths
// inlined): the block test and every store are the base's; the size from the width in bytes and the pitch
// from the width in bits over 8 give the base's arms (the size in the arm, the pitch after); left: the
// width's test: kind > 60 with both zeros set before the test here, the base tests kind >= 61 into its own
// else block (`cmp ecx, 0x3d; jae`, 0xd6fac0); then the registers of width and height (r12/r15 against
// r13/r12) and the components' (r8d against eax)
int FUN_00d6fa40(Object00d6eeb0 *self, int flags, unsigned width, unsigned height, int format,
                 const void *pixels, int unknown7, int unknown8) /* derived name */
{
    FUN_00d6e9b0(self);
    const unsigned components = format >= 0 && format < 100 ? D_151ec30[format] : 0;
    unsigned size;
    unsigned pitch;
    if (format >= 70 && format < 100 && D_151edc0[format - 70]) {
        const unsigned block = D_151edc0[format - 70];
        pitch = (width + 3) / 4 * block;
        size = (height + 3) / 4 * ((width + 3) / 4) * block;
    } else {
        size = height * width * FUN_012fd390(&D_5adab00[static_cast<u32>(format)]);
        pitch = FUN_012fd300(&D_5adab00[static_cast<u32>(format)]) / 8 * width;
    }
    self->unknown48 = flags;
    self->unknown4c = 1;
    self->format = format;
    self->bytesPerPixel = components;
    self->levelCount = 1;
    self->unknown60 = 1;
    self->size = size;
    Level00d6eeb0 *level = new Level00d6eeb0[1];
    if (flags & 0x10) {
        level->data = 0;
        level->depth = 0;
    } else {
        level->data = new u8[size];
        if (pixels)
            memcpy(level->data, pixels, size);
        else
            memset(level->data, 0, size);
        level->depth = 1;
    }
    level->size = size;
    level->pitch = pitch;
    level->width = width;
    level->height = height;
    self->levels = level;
    self->flag1 = 1;
    self->flag2 = 1;
    self->flag3 = unknown7;
    self->flag4 = unknown8;
    return 1;
}

/* derived name: the bytes of a 4 by 4 block of a block format, 0 for any
 * other */
static inline unsigned blockBytes(int format)
{
    return format >= 70 && format < 100 ? D_151edc0[format - 70] : 0;
}

/* derived name: the image made an array of `count` images of one level of
 * the given size and format, their pixels in one block copied from those
 * given, the first image's level owning it: what it held let go
 * (FUN_00d6e9b0) first; a level of a block format is counted in 4 by 4
 * blocks, any other's in pixels of the format word's width. Returns 1. */
// NONMATCHING: 69/219, 768/758 bytes in a mini with leaf_012fd390.cpp, leaf_012fd300.cpp: the block test,
// the stores, both loops' bodies (the format word's kind read at each level once D_5adab00 has its 100
// words: an array of no size let the loop's stores be proved apart from it) are the base's; left: the
// width's test, kind > 60 with both zeros set before it here, kind >= 61 into its own else block in the
// base (`cmp esi, 0x3d; jae`, 0xd6fe05); then the registers before the loops
int FUN_00d6fc00(Object00d6eeb0 *self, int flags, unsigned width, unsigned height, unsigned count,
                 int format, const void *pixels) /* derived name */
{
    FUN_00d6e9b0(self);
    const unsigned components = format >= 0 && format < 100 ? D_151ec30[format] : 0;
    const bool block = blockBytes(format) != 0;
    self->unknown48 = flags;
    self->unknown4c = 2;
    self->format = format;
    self->bytesPerPixel = components;
    self->levelCount = 1;
    self->unknown60 = count;
    self->levels = new Level00d6eeb0[count];
    unsigned size;
    if (block)
        size = (height + 3) / 4 * ((width + 3) / 4) * blockBytes(format);
    else
        size = height * width * FUN_012fd390(&D_5adab00[static_cast<u32>(format)]);
    const unsigned total = size * count;
    u8 *data = new u8[total];
    memcpy(data, pixels, total);
    self->size = total;
    for (unsigned i = 0; i < count; ++i) {
        unsigned levelSize;
        unsigned pitch;
        if (block) {
            levelSize = (height + 3) / 4 * ((width + 3) / 4) * blockBytes(format);
            pitch = (width + 3) / 4 * blockBytes(format);
        } else {
            levelSize = height * width * FUN_012fd390(&D_5adab00[static_cast<u32>(format)]);
            pitch = FUN_012fd300(&D_5adab00[static_cast<u32>(format)]) / 8 * width;
        }
        Level00d6eeb0 &level = self->levels[self->levelCount * i];
        level.size = levelSize;
        level.pitch = pitch;
        level.width = width;
        level.height = height;
        level.data = data + levelSize * i;
        level.depth = i == 0;
    }
    self->flag1 = 1;
    self->flag2 = 1;
    return 1;
}
