/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_frames013fb310.h"
#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_game_object0140dc00.h"
#include "tlg_game_object016c1640.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived names: FUN_0113d440 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 3 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15c7d72[13];
extern const char D_15ca420[7];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5ad3690(D_15cb5dd, false);
Name D_5ad3694(D_15cb5e6, false);
Name D_5ad3698(D_15ca420, false);

/* FUN_0141d000: sets the count of an array of them (tlg_game_array.h's
 * resize). Called from 3 sites in 2 functions (FUN_0110cc00, FUN_0141cc20). */
template void Array05943280<Element0141d000>::resize(unsigned);

/* FUN_0141d310 */
template void Array05943280<FrameEntry0113d440>::resize(unsigned);

/* FUN_0141d410 */
FrameSet0113d440::FrameSet0113d440()
{
    frames.resize(4);
}

/* derived name: slot 0 of Object016d5ce0, its key function: the base holds
 * one body for it and 64 other slots (FUN_013e7660, leaf_013e7660.cpp), so
 * this definition is not a row; it makes the unit emit the class's vtable,
 * which the link stage merges with the identical one of Part016d5ce0
 * (tlg_game_object0140dc00.h) */
void Object016d5ce0::FUN_013e7660(const Frame016c1128 &frame)
{
    frame60 = frame;
}

/* FUN_01431750: FUN_013ef390's body (func_0101dcc0.cpp) with this file's VECTOR_W */
Object016d5ce0::Object016d5ce0(unsigned count) : model(0), count(count)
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

/* FUN_0141cc20: five keys; the frame at +0x60 made anew, the five values
 * cleared, two records, then slot 6 (FUN_0140d390's bytes, func_010ef520.cpp,
 * with this file's part and element). Called twice by the holder's
 * constructor FUN_0110cc00 */
Object016d5d70::Object016d5d70()
    : Object016d5ce0(5), unknown9c(0), unknownc0(0), unknownc4(0), unknown108(0)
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

/* FUN_0141d0e0: the same over the other class, two frame entries, then
 * slot 10 (FUN_0140d6a0's bytes) */
Object016d5dc0::Object016d5dc0()
    : Object016d5ce0(5), unknownc0(0), unknownc4(0), unknown108(0.0f), unknown10c(0), unknown110(0)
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

/* derived name: FUN_013e5560's body (func_00fda5c0.cpp) with this file's
 * VECTOR_W: every frame set of the poser made `count` frames long */
// The base's loop is split on the frame count being 0 by the unit pipeline's
// LoopUnswitch (tools/patches/llvm-3.7.1-unswitch-01-whole-invariant-branch.patch).
void FUN_0141ce50(FramePoser013fccf0 *self, int count) /* derived name */
{
    for (unsigned i = 0; i < self->count; ++i)
        self->sets.at(i).frames.resize(count);
}

const Float4 *FUN_0134b990(void *field, const Float4A *point);            /* derived name */
void FUN_00fdae80(Float4A &rotation, int axis, float sine, float cosine); /* derived name */

/* derived name: a value clamped to [low, high] */
static inline float clamp0113f6f0(float value, float low, float high)
{
    return value < low ? low : (value < high ? value : high);
}

/* derived name: a point turned by a rotation, through FUN_0134b990 from an
 * aligned copy of the point (tlg_game_fadeslot00ff5c30.h's lookup, over a
 * rotation) */
static inline const Float4 &turned0113f6f0(Vector4 &rotation, const Float4 &position)
{
    Float4A point(position.x, position.y, position.z, position.w);
    return *FUN_0134b990(&rotation, &point);
}

/* derived name: a direction turned about the y axis to the edge of a cone:
 * the angle (degrees) whose cosine is the negated one given, against half
 * the cone's; inside the half the direction is copied, outside it is
 * rotated by the difference (its sign by the side) through FUN_0134b990.
 * In this file for its VECTOR_W (0x5ad3520). */
void FUN_0113f6f0(Float4A *out, const Float4 *in, int side, float cone,
                  float cosine) /* derived name */
{
    const float half = cone * 0.5f;
    const float angle = acosf(clamp0113f6f0(-cosine, -1.0f, 1.0f)) * 57.295776f;
    if (angle < half) {
        *reinterpret_cast<Float4 *>(out) = *in;
        return;
    }
    const float turn = (side ? angle - half : half - angle) * 0.017453292f;
    Vector4 rotation = VECTOR_W;
    FUN_00fdae80(reinterpret_cast<Float4A &>(rotation), 1, sinf(turn), cosf(turn));
    const Float4 &turned = turned0113f6f0(rotation, *in);
    out->set(turned.x, turned.y, turned.z, turned.w);
}

/* derived name: an element's members set again (tlg_game_object0140dc00.h),
 * each axis copied lane by lane from this file's VECTOR_X and VECTOR_W */
inline void Element016d5cb0::reset()
{
    unknown140 = Float4Data(reinterpret_cast<const Float4Data &>(VECTOR_X));
    unknown150 = _mm_setzero_ps();
    unknown160 = Float4Data(reinterpret_cast<const Float4Data &>(VECTOR_X));
    unknown110 = Float4Data(reinterpret_cast<const Float4Data &>(VECTOR_W));
    unknown120 = Float4Data(reinterpret_cast<const Float4Data &>(VECTOR_W));
}

/* FUN_0141ea00: the axes set again from this file's VECTOR_W and VECTOR_X,
 * the value at +0x220 cleared, then each of the 7 elements reset */
void Object016d5cb0::FUN_0141ea00()
{
    unknown1e0 = Float4Data(reinterpret_cast<const Float4Data &>(VECTOR_W));
    unknown1f0 = Float4Data(reinterpret_cast<const Float4Data &>(VECTOR_W));
    unknown200 = Float4Data(reinterpret_cast<const Float4Data &>(VECTOR_X));
    unknown210 = Float4Data(reinterpret_cast<const Float4Data &>(VECTOR_X));
    unknown220 = 0;
    for (unsigned i = 0; i < 7; ++i)
        elements[i].reset();
}

/* derived names: FUN_0110cc00, the holder's constructor (made by
 * FUN_01100360): the two bases, the tuning values, the members built in
 * member order, then the flags, the Name from a string and the pointers
 * after it (Object016c1520's constructor, func_010ef520.cpp, with this
 * class's members) */
// NONMATCHING: draft (round 986C) from FUN_01078df0's model: the twin
// tracks from +0x1540 (FUN_0141cc20 / FUN_0141d0e0, FUN_0141ce50 for three
// frames, the resizes FUN_0141d000 / FUN_0141d310), the frame sets
// (FUN_0141d410), the parts at +0xf40 and +0x1370 (FUN_01431750, seven keys),
// the command (FUN_01129d60) and the tail are the base's; the members from
// +0x1c0 to +0xf40 (five pairs of slot calls, 0x134b990 six times), the
// fields between the parts, the call 0x113e450 and the tuning values are not
// written.
Object016c1640::Object016c1640(const Name &name) : Object00c1b7f0(name), unknown194(), unknown1c0()
{
    done418 = false;
    unknown41c = -1;
    unknown420 = -1;
    active424 = 0;
    unknown428 = 0;
    name414 = Name(D_15c7d72, false);
    registry = 0;
    unknown448 = 0;
    unknown450 = 0;
}
