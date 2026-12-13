/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_object00d6eeb0.h"

void FUN_00d6e9b0(Object00d6eeb0 *self); /* derived name */

/* derived name: the image made one level of 8 by 8 pixels of one colour,
 * for the two 32-bit formats (0x57 and 0x1f) only (0 for any other, 1
 * when made): what it held let go (FUN_00d6e9b0) first; called by
 * FUN_00c32940 */
int FUN_00d6f8a0(Object00d6eeb0 *self, u32 colour, int format)
{
    if (format != 0x57 && format != 0x1f)
        return 0;
    FUN_00d6e9b0(self);
    self->unknown4c = 1;
    self->format = format;
    self->bytesPerPixel = 4;
    self->levelCount = 1;
    self->size = 8 * 8 * 4;
    self->unknown60 = 1;
    self->levels = new Level00d6eeb0[self->levelCount];
    unsigned width = 8;
    unsigned height = 8;
    for (unsigned i = 0; i < self->levelCount; ++i) {
        Level00d6eeb0 &level = self->levels[i];
        level.width = width;
        level.height = height;
        level.pitch = width * 4;
        level.size = level.pitch * height;
        level.data = new u8[level.size];
        level.depth = 1;
        u32 *pixels = reinterpret_cast<u32 *>(level.data);
        const unsigned count = level.size / 4;
        for (unsigned j = 0; j < count; ++j)
            pixels[j] = colour;
        width >>= 1;
        if (!width)
            width = 1;
        height >>= 1;
        if (!height)
            height = 1;
    }
    self->flag1 = 1;
    self->flag2 = 1;
    return 1;
}
