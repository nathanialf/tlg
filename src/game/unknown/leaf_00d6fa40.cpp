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

/* the format words of the formats, built by the static initializer
 * 0x131e4d0 (tlg_game_object016d7fa8.h) */
extern Format012fd300 D_5adab00[];

/* derived name: the image made one level of the given size and format:
 * what it held let go (FUN_00d6e9b0) first; a block format's level is
 * counted in 4 by 4 blocks, any other's in pixels of the format word's
 * width; the level's bytes are copied from the pixels given or cleared,
 * or with bit 4 of the flags not made at all. The two last arguments set
 * bits 3 and 4 of the flags at +0x70. Returns 1. No caller and no table
 * names it. */
// NONMATCHING: in a mini with leaf_012fd390.cpp (its width inlined) the block test and every store are the
// base's; left: (1) the width's two arms: the base computes the level's size in the arm that reads the width
// table (0xd6fad5) and 0 in the other, then the pitch, width times the merged width, after them (0xd6fafa);
// one local width puts both products after the join, two calls of FUN_012fd390 put both in the arms
// (jump threading through the second's test), pitch first reverses the arms; (2) the registers of width
// and height (r12/r15 against r13/r12) and the components' (r8d against eax)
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
        const unsigned bytes = FUN_012fd390(&D_5adab00[static_cast<u32>(format)]);
        size = height * width * bytes;
        pitch = bytes * width;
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
    self->flags = (self->flags & 0xe1) | (unknown8 & 1) << 4 | (unknown7 & 1) << 3 | 6;
    return 1;
}
