/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016be3a8.h"
#include "tlg_game_object01388080.h"
#include "tlg_libc.h"
#include "tlg_types.h"

void FUN_00d6e9b0(Object00d6eeb0 *self); /* derived name */

/* the first word of each level cleared, last first (the level count at
 * +0x58 times the count at +0x60); the class's layout is
 * tlg_game_object016be3a8.h's (round 1210B: the levels and their counts are
 * Object00d6eeb0's own fields); the base inlines ~Object00d6eeb0 after the
 * layers' array (leaf_00d6eeb0.cpp, in the same module) */
Object016be3a8::~Object016be3a8()
{
    Level00d6eeb0 *all = levels;
    for (int i = unknown60 * levelCount - 1; i >= 0; --i)
        all[i].data = 0;
}

/* slot 7: when the object is marked, the mark cleared, the object at +0x38
 * handed back, and the levels made again: the first layer's level count,
 * size, format and bytes per pixel, the levels of each layer that has all of
 * them copied one layer after another, up to the first that differs; the
 * count of layers copied at +0x60 */
// NONMATCHING: 84/123, 433 bytes both (round 2176E, 5 compiles in all): the unsigned counter through at(int)
// keeps the copy count 32-bit as the base (`movsxd rax, r14d`, `cmp r14d, r12d`) and the copy's size, an
// unsigned of its own, is the base's `shl eax, 5` (0xe982c0). Left: registers (the layer count and the level
// count swap r12/r13) and the second select's two addresses; the base reads the first layer's pixels
// (+0x68, 0xe98229) before its level count (+0x58, 0xe98234), so the sizes may come before the count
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
    const unsigned bytes = count * sizeof(Level00d6eeb0);
    unsigned copied;
    for (copied = 0; copied < layers.size(); ++copied) {
        const Object00d6eeb0 *layer = layers.at(copied).get();
        if (layer->pixelWidth() != firstWidth || layer->pixelHeight() != firstHeight ||
            layer->levelCount != count || layer->format != firstFormat ||
            layer->bytesPerPixel != firstBytesPerPixel)
            break;
        memcpy(&made[copied * count], layer->levels, bytes);
    }
    format = firstFormat;
    bytesPerPixel = first->bytesPerPixel;
    levelCount = count;
    unknown60 = copied;
}
