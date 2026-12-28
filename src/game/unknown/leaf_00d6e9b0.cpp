/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_block.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object013bb780.h"
#include "tlg_types.h"

/* derived name: an image emptied (the registered Texture; its destructor and the makers run it
 * first). Marked by its first flag it is taken out of the array at 0x5989e88, by bit 5 of +0x48 out
 * of the one at 0x5989ea0, each under the array's lock (0xd6e9e6, 0xd6eb98); unless it still shares
 * the default level and has no data, the renderer's texture made from it is handed to the holder at
 * +0x48 of 0x5938c40; the texture is forgotten, its own levels are given back, the pixels first
 * where a level has a depth, and the file's block, and the fields cleared */
// NONMATCHING: 1280 bytes for 1280, 323 of 325 instructions in place (round 2934F, a mini). Left: one
// product, the layer's first level: the base begins with the layer's index (0xd6eda0) and multiplies by
// the level count (0xd6eda3), the build the other way round, whichever is written first
void FUN_00d6e9b0(Object00d6eeb0 *self)
{
    if (self->flag0) {
        D_5989e88.lock.lock();
        const int index = D_5989e88.indexOf(Ref00503fb0<Object016b9108>(self));
        if (index >= 0)
            D_5989e88.removeUnordered(index);
        D_5989e88.lock.unlock();
    }
    if (self->unknown48 & 0x20) {
        D_5989ea0.lock.lock();
        const int index = D_5989ea0.indexOf(Ref00503fb0<Object016b9108>(self));
        if (index >= 0)
            D_5989ea0.removeUnordered(index);
        D_5989ea0.lock.unlock();
    }
    if (self->levels != &D_57ac878 || self->data) {
        if (self->texture() && D_5938c40->unknown48)
            FUN_0139d9f0(D_5938c40->unknown48, self->texture());
    }
    self->setObject(0);
    if (self->levels != &D_57ac878) {
        for (unsigned i = 0; i < unsigned(self->unknown60); ++i) {
            Level00d6eeb0 *layer = &self->levels[i * self->levelCount];
            for (unsigned j = 0; j < self->levelCount; ++j) {
                if (layer[j].data && layer[j].depth)
                    delete[] layer[j].data;
            }
        }
        delete[] self->levels;
    }
    self->levels = 0;
    self->data = 0;
    self->unknown4c = 0;
    self->format = 0;
    self->bytesPerPixel = 0;
    self->levelCount = 0;
    releaseBlock(const_cast<char *>(self->fileData));
    self->fileData = 0;
    self->fileSize = 0;
    self->width = 0;
    self->height = 0;
    self->flag0 = 0;
    self->flag1 = 0;
    self->flag2 = 0;
}
