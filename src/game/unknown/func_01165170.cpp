/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_frames013fb310.h"
#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_game_object0143e060.h"
#include "tlg_game_object016c1740.h"

/* derived names: FUN_01165170 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];
extern const char D_15c7f85[19];

Name D_5ad46e0(D_15cb5dd, false);
Name D_5ad46e4(D_15cb5e6, false);

/* FUN_0143db70: sets the count of an array of them (tlg_game_array.h's
 * resize). Called from 3 sites in 2 functions (FUN_0114db30, FUN_0143d790). */
template void Array05943280<Element0143db70>::resize(unsigned);

/* FUN_0143de80 */
template void Array05943280<FrameEntry01165170>::resize(unsigned);

/* FUN_0143df80 */
FrameSet01165170::FrameSet01165170()
{
    frames.resize(4);
}

/* derived name: slot 0 of Object016d5fb0, its key function: the base holds
 * one body for it and 64 other slots (FUN_013e7660, leaf_013e7660.cpp), so
 * this definition is not a row; it makes the unit emit the class's vtable,
 * which the link stage merges with the identical one of Part016d5fb0
 * (tlg_game_object0143e060.h) */
void Object016d5fb0::FUN_013e7660(const Frame016c1128 &frame)
{
    frame60 = frame;
}

/* FUN_01442270: FUN_013ef390's body (func_0101dcc0.cpp) with this file's VECTOR_W */
Object016d5fb0::Object016d5fb0(unsigned count) : model(0), count(count)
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

/* derived name: FUN_013e5560's body (func_00fda5c0.cpp) with this file's
 * VECTOR_W: every frame set of the poser made `count` frames long */
// The base's loop is split on the frame count being 0 by the unit pipeline's
// LoopUnswitch (tools/patches/llvm-3.7.1-unswitch-01-whole-invariant-branch.patch).
void FUN_0143d9c0(FramePoser013fccf0 *self, int count) /* derived name */
{
    for (unsigned i = 0; i < self->count; ++i)
        self->sets.at(i).frames.resize(count);
}

/* FUN_0143d790: five keys; the frame at +0x60 made anew, the five values
 * cleared, two records, then slot 6 (FUN_01467570's body over this file's
 * classes). Called by the holder's constructor FUN_0114db30 below, with the
 * records' resize FUN_0143db70 */
Object016d6010::Object016d6010()
    : Object016d5fb0(5), unknown9c(0), unknownc0(0), unknownc4(0), unknown108(0)
{
    reinterpret_cast<FrameValue013fac20 &>(frame60) = FrameValue013fac20();
    valuesf0.resize(5);
    for (int i = 0; i < 5; ++i)
        valuesf0[i] = 0;
    unknowne8 = 1;
    unknowne0 = 2;
    recordsc8.resize(2);
    unknown110[0] = 0.98f;
    unknown110[1] = 0.992f;
    unknown110[2] = 0.25f;
    unknown110[3] = 0.35f;
    slot6();
}

/* FUN_0143dc50: the same over the other class, two frame entries, then
 * slot 10 (FUN_01467a30's body) */
Object016d6060::Object016d6060()
    : Object016d5fb0(5), unknownc0(0), unknownc4(0), unknown108(0.0f), unknown10c(0), unknown110(0)
{
    reinterpret_cast<FrameValue013fac20 &>(frame60) = FrameValue013fac20();
    valuesf0.resize(5);
    for (int i = 0; i < 5; ++i)
        valuesf0[i] = 0;
    unknowne8 = 1;
    unknowne0 = 2;
    entries.resize(2);
    unknown114 = 0.25f;
    unknown118 = 0.35f;
    slot10();
}

/* derived names: FUN_0114db30, the holder's constructor (made by
 * FUN_0114d9d0): the two bases, the tuning values, the members built in
 * member order, then the flags, the Name from a string and the pointers
 * after it (Object016c1a48's constructor, func_011c9570.cpp, with this
 * class's members) */
// NONMATCHING: draft (round 978C) from FUN_011bd1d0's model; the members'
// order and calls are the base's but for the springs' resize (FUN_01442a60,
// leaf_01442a60.cpp's Record01442a60 in the base, Spring01078df0 here), the
// stores of the Whole's members not compared.
Object016c1740::Object016c1740(const Name &name)
    : Object00c1b7f0(name), unknown194(), unknown1c0(), unknown1d4{5.45f, 4.0f, 5.2f, 3.4f}
{
    unknown1e8 = false;
    unknown1ec = -1;
    unknown1f0 = -1;
    active1f4 = 0;
    unknown1f8 = 0;
    name1e4 = Name(D_15c7f85, false);
    registry = 0;
    unknown218 = 0;
    unknown220 = 0;
}
