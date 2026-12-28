/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_format012fd300.h"
#include "tlg_game_object00d6eeb0.h"
#include "tlg_game_object013bb780.h"
#include "tlg_game_object016d7fa8.h"
#include "tlg_libc.h"

void FUN_00d6e9b0(Object00d6eeb0 *self); /* derived name */

/* the components of each of the 100 formats; not typed (D18) */
static const unsigned D_151ec30[100] = {
#include "gen/D_151ec30.inc"
};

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
 * function that reads it (FUN_00d6fa40's widths, through FUN_012fd300
 * inlined) */
extern const unsigned D_15253d0[61];
const unsigned D_15253d0[61] = {
#include "gen/D_15253d0.inc"
};

/* derived name: the bytes of a 4 by 4 block of a block format, 0 for any
 * other */
static inline unsigned blockBytes(int format)
{
    return format >= 70 && format < 100 ? D_151edc0[format - 70] : 0;
}

/* derived name: whether a format's levels are counted in 4 by 4 blocks */
static inline bool isBlockFormat(int format)
{
    return blockBytes(format) != 0;
}

/* derived name: the image made one level of the given size and format:
 * what it held let go (FUN_00d6e9b0) first; a block format's level is
 * counted in 4 by 4 blocks, any other's in pixels of the format word's
 * width; the level's bytes are copied from the pixels given or cleared,
 * or with bit 4 of the flags not made at all. The two last arguments set
 * bits 3 and 4 of the flags at +0x70. Returns 1. No caller and no table
 * names it. */
int FUN_00d6fa40(Object00d6eeb0 *self, int flags, unsigned width, unsigned height, int format,
                 const void *pixels, int unknown7, int unknown8) /* derived name */
{
    FUN_00d6e9b0(self);
    const unsigned components = format >= 0 && format < 100 ? D_151ec30[format] : 0;
    unsigned size;
    unsigned pitch;
    if (isBlockFormat(format)) {
        const unsigned blocks = (width + 3) / 4 * ((height + 3) / 4);
        pitch = (width + 3) / 4 * blockBytes(format);
        size = blocks * blockBytes(format);
    } else {
        const Format012fd300 word = surfaceFormatWord(format);
        size = FUN_012fd300(&word) / 8 * width * height;
        pitch = FUN_012fd300(&word) / 8 * width;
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
        u8 *data = new u8[size];
        if (pixels)
            memcpy(data, pixels, size);
        else
            memset(data, 0, size);
        level->data = data;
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

/* derived name: the image made an array of `count` images of one level of
 * the given size and format, their pixels in one block copied from those
 * given, the first image's level owning it: what it held let go
 * (FUN_00d6e9b0) first; a level of a block format is counted in 4 by 4
 * blocks, any other's in pixels of the format word's width. Returns 1. */
int FUN_00d6fc00(Object00d6eeb0 *self, int flags, unsigned width, unsigned height, unsigned count,
                 int format, const void *pixels) /* derived name */
{
    FUN_00d6e9b0(self);
    const unsigned components = format >= 0 && format < 100 ? D_151ec30[format] : 0;
    const bool block = isBlockFormat(format);
    self->unknown48 = flags;
    self->unknown4c = 2;
    self->format = format;
    self->bytesPerPixel = components;
    self->levelCount = 1;
    self->unknown60 = count;
    self->levels = new Level00d6eeb0[count];
    unsigned size;
    if (block) {
        size = (width + 3) / 4 * ((height + 3) / 4) * blockBytes(format);
    } else {
        const Format012fd300 word = surfaceFormatWord(format);
        size = FUN_012fd300(&word) / 8 * width * height;
    }
    const unsigned total = size * count;
    u8 *data = new u8[total];
    memcpy(data, pixels, total);
    self->size = total;
    for (unsigned i = 0; i < count; ++i) {
        unsigned levelSize;
        if (block) {
            levelSize = (height + 3) / 4 * ((width + 3) / 4) * blockBytes(format);
        } else {
            const Format012fd300 word = surfaceFormatWord(format);
            levelSize = FUN_012fd300(&word) / 8 * width * height;
        }
        unsigned pitch;
        if (block) {
            pitch = (width + 3) / 4 * blockBytes(format);
        } else {
            const Format012fd300 word = surfaceFormatWord(format);
            pitch = FUN_012fd300(&word) / 8 * width;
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

/* derived name: the image made one level over the pixels given, which are
 * not copied: what it held let go (FUN_00d6e9b0) first; a block format's
 * pitch counts 4 by 4 blocks, any other's pixels of the format word's
 * width; the image is then appended to the array at 0x5989e88 under the
 * array's lock (FUN_00d6e030 copies that array's objects out). The width is
 * signed here (`sar ecx, 0x1f; shr ecx, 0x1e`, 0xd6ffa9). Called by
 * FUN_008f1140 (0x8f15cb) and FUN_00cb35c0 (0xcb3abe). */
void FUN_00d6ff00(Object00d6eeb0 *self, int width, int height, int format,
                  u8 *pixels) /* derived name */
{
    FUN_00d6e9b0(self);
    int pitch;
    if (blockBytes(format)) {
        pitch = (width + 3) / 4 * blockBytes(format);
    } else {
        const Format012fd300 word = surfaceFormatWord(format);
        pitch = FUN_012fd300(&word) / 8 * width;
    }
    self->unknown4c = 1;
    self->format = format;
    self->bytesPerPixel = format >= 0 && format < 100 ? D_151ec30[format] : 0;
    self->levelCount = 1;
    self->unknown60 = 1;
    self->size = pitch * height;
    self->levels = new Level00d6eeb0[1];
    Level00d6eeb0 &level = self->levels[0];
    level.setSize(width, height);
    level.pitch = pitch;
    level.size = pitch * height;
    level.data = pixels;
    level.depth = 0;
    self->flag0 = 1;
    self->flag1 = 1;
    D_5989e88.lock.lock();
    D_5989e88.push(Ref00503fb0<Object016b9108>(self));
    D_5989e88.lock.unlock();
}
