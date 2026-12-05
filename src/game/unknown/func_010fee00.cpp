/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_frames013fb310.h"
#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_game_object0140dc00.h"

/* derived names: FUN_010fee00 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5ad2ae0(D_15cb5dd, false);
Name D_5ad2ae4(D_15cb5e6, false);

/* derived names: 0x70 bytes, 16-byte aligned: three pairs of a vector set to
 * zero and one set to this unit's VECTOR_W, then a pointer cleared, by the
 * default constructor (Element0140d5c0 of func_010ef520.cpp, over this
 * unit's VECTOR_W); not traced further. */
struct Element01415ee0 { /* derived name */

    Element01415ee0()
        : unknown0(_mm_setzero_ps()), unknown10(VECTOR_W.v), unknown20(_mm_setzero_ps()),
          unknown30(VECTOR_W.v), unknown40(_mm_setzero_ps()), unknown50(VECTOR_W.v), unknown60(0)
    {
    }

    Vec4 unknown0;   /* +0x0 */
    Vec4 unknown10;  /* +0x10 */
    Vec4 unknown20;  /* +0x20 */
    Vec4 unknown30;  /* +0x30 */
    Vec4 unknown40;  /* +0x40 */
    Vec4 unknown50;  /* +0x50 */
    void *unknown60; /* +0x60 */
};

/* FUN_01415ee0: sets the count of an array of them (tlg_game_array.h's
 * resize). Called from 3 sites in 2 functions (FUN_010f2e40, FUN_01415cb0). */
template void Array05943280<Element01415ee0>::resize(unsigned);

/* derived name: this file's frame entry (tlg_game_frames013fb310.h): one
 * element type per file, as the base holds one resize of them per file */
struct FrameEntry010fee00 : FrameEntry013fb310 { /* derived name */
};

/* FUN_014161f0 */
template void Array05943280<FrameEntry010fee00>::resize(unsigned);

/* derived name: this file's frame set (tlg_game_frames013fb310.h) */
struct FrameSet010fee00 : FrameSet013fa8d0 { /* derived name */
    FrameSet010fee00();
};

/* FUN_014162f0 */
FrameSet010fee00::FrameSet010fee00()
{
    frames.resize(4);
}

/* derived name: FUN_010fefc0 makes every frame set of a poser (tlg_game_frames013fb310.h)
 * 4 frames long, the array's resize in line with this file's VECTOR_W (its
 * callers FUN_010f2e40 and FUN_010f45a0 are not written) */
void FUN_010fefc0(FramePoser013fccf0 *self) /* derived name */
{
    for (unsigned i = 0; i < self->count; ++i)
        self->sets.at(i).frames.resize(4);
}

/* derived name: slot 0 of Object016d5bc8, its key function: the base holds
 * one body for it and 64 other slots (FUN_013e7660, leaf_013e7660.cpp), so
 * this definition is not a row; it makes the unit emit the class's vtable,
 * which the link stage merges with the identical one of Part016d5bc8
 * (tlg_game_object0140dc00.h) */
void Object016d5bc8::FUN_013e7660(const Frame016c1128 &frame)
{
    frame60 = frame;
}

/* FUN_014195f0: FUN_013ef390's body (func_0101dcc0.cpp) with this file's VECTOR_W */
Object016d5bc8::Object016d5bc8(unsigned count) : model(0), count(count)
{
    values10.resize(count);
    sets28.resize(count);
    frames40.resize(count);
    values80.resize(count);
    for (u8 key = 0; key < count; ++key) {
        values10[key] = 0;
        values80[key] = 0;
        frames40[key].unknown0 = _mm_setzero_ps();
        frames40[key].resetSecond();
    }
}
