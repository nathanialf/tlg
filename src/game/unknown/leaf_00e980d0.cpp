/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016be3a8.h"
#include "tlg_game_object01388080.h"
#include "tlg_libc.h"
#include "tlg_types.h"

void FUN_00d6e9b0(Object00d6eeb0 *self); /* derived name */

/* the first word of each level cleared, last first (the level count at
 * +0x58 times the count at +0x60); the class's layout is
 * tlg_game_object016be3a8.h's (round 1210B: the levels and their counts are
 * Object00d6eeb0's own fields) */
Object016be3a8::~Object016be3a8()
{
    Level00d6eeb0 *all = levels;
    for (int i = unknown60 * levelCount - 1; i >= 0; --i)
        all[i].data = 0;
}

/* derived name: the 4 by 4 level the images share before they have their own
 * (leaf_00dfa570.cpp's object, defined there) */
extern Level00d6eeb0 D_57ac878;

/* slot 7: when the object is marked, the mark cleared, the object at +0x38
 * handed back, and the levels made again: the first layer's level count,
 * size, format and bytes per pixel, the levels of each layer that has all of
 * them copied one layer after another, up to the first that differs; the
 * count of layers copied at +0x60 */
// NONMATCHING: 433 bytes against 433 (4 compiles): the unsigned counter through at(int) keeps the
// copy count 32-bit as the base (`movsxd rax, r14d`, `cmp r14d, r12d`); left: the layer count and the
// level count swap r12/r13, the pixel size selects take their two leas in the other order, and the
// base forms the copy's byte count in 32 bits (`mov eax, r13d; shl eax, 5`) where the build has
// `count * sizeof(Level00d6eeb0)` in 64
void Object016be3a8::FUN_00e981c0()
{
    if (!(Object016b9108::flags & 1))
        return;
    Object016b9108::flags &= ~1;
    if (unknown38 && D_5938c40->unknown48)
        FUN_0139d9f0(D_5938c40->unknown48, unknown38);
    unknown38 = 0;
    if (!layers.size())
        return;
    const Object00d6eeb0 *first = layers[0].get();
    const unsigned count = first->levelCount;
    const unsigned total = count * layers.size();
    const unsigned firstWidth = first->pixelWidth();
    const unsigned firstHeight = first->pixelHeight();
    const unsigned firstBytesPerPixel = first->bytesPerPixel;
    const int firstFormat = first->format;
    if (levels != &D_57ac878 && levels)
        delete[] levels;
    Level00d6eeb0 *const made = new Level00d6eeb0[total];
    levels = made;
    unsigned copied;
    for (copied = 0; copied < layers.size(); ++copied) {
        const Object00d6eeb0 *layer = layers.at(copied).get();
        if (layer->pixelWidth() != firstWidth || layer->pixelHeight() != firstHeight ||
            layer->levelCount != count || layer->format != firstFormat ||
            layer->bytesPerPixel != firstBytesPerPixel)
            break;
        memcpy(&made[copied * count], layer->levels, count * sizeof(Level00d6eeb0));
    }
    format = firstFormat;
    bytesPerPixel = first->bytesPerPixel;
    levelCount = count;
    unknown60 = copied;
}
