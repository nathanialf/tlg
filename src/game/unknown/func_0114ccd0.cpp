/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_object01439e30.h"
#include "tlg_game_object016c16c0.h"
#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"
#include "tlg_game_matrix010c25d0.h"
#include "tlg_game_object00774560.h"

/* derived names: FUN_0114ccd0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5ad40c0(D_15cb5dd, false);
Name D_5ad40c4(D_15cb5e6, false);

/* FUN_01439d50: sets the count of an array of them (tlg_game_array.h's
 * resize). Called from 3 sites in 2 functions (FUN_01142c80, FUN_014397e0). */
template void Array05943280<Element01439d50>::resize(unsigned);

/* FUN_014397e0: five keys, the frame at +0x60 made anew, the five values
 * cleared, two elements, four floats at +0x110, then slot 6 (Object016d6468's
 * constructor's form, tlg_game_object0143e060.h) */
// NONMATCHING: 1378 bytes for 1379, 126/293, in a mini with leaf_00c1b7f0.cpp, leaf_0139e0d0.cpp, leaf_013e71b0.cpp
// and func_011af640.cpp (a second caller of the frame sets' resize FUN_013e71b0; without one the link inlines it:
// 1685 bytes): the base forms both addresses of frame60's vectors before the frames' loop (0x1439a00: `lea rax,
// [rbx+0x70]; lea r13, [rbx+0x60]`, the second kept at [rbp-0x48]) and stores through them at 0x1439c05, this
// build only +0x70's. The assignment below goes through a cast between two models: not a row in this form.
// Round 1816F: since Frame016c1128's +0x10 is Float4A (its constructor's store through &unknown10.x) 122/293
// at 1370 bytes: +0x70's address is no longer kept either. frame60.reset() and frame60 = Frame016c1128() in place
// of the cast: 1305 bytes, 4/293 (the frame's member-constructor stores and the stack copy go): taken back.
Object016d5eb8::Object016d5eb8()
    : Object016d5e90(5), unknown9c(0), unknowna0(0), unknowna4(0), unknowna8(0), unknownac(0),
      unknownb0(VECTOR_W.v), unknownc0(0), unknownc4(0), unknown108(0)
{
    reinterpret_cast<FrameValue013fac20 &>(frame60) = FrameValue013fac20();
    arrayf0.resize(5);
    for (int i = 0; i < 5; ++i)
        arrayf0[i] = 0;
    unknowne8 = 1;
    unknowne0 = 2;
    elementsc8.resize(2);
    unknown110 = Float4(0.98f, 0.992f, 0.25f, 0.35f);
    slot6();
}

/* derived name: the name the object is made under (22 characters) */
extern const char D_15c7e88[23];

/* FUN_01142c80: the complete constructor (called by the creator
 * FUN_01142b20): Object00c1b7f0's and the part's constructors inlined, the
 * vptr, the fields after the part, the member at +0x240 and the two tracks
 * (FUN_014397e0 each, then the track's own fields); then the name set and
 * the pointers after it cleared (Object016c31a0's form, func_012a9c00.cpp) */
// NONMATCHING: 1698 bytes for 2631 in the same mini: the two tracks' constructor (Track016d5eb8's, in line twice
// in the base) stays two calls: its cost with the frames' resize(3) in it is over the inliner's threshold. With
// the constructor forced in line by a throwaway form (two instantiations of the track, one call each: the last
// call's bonus; the destructor's row refutes that form: it destroys an array) the function is 395/400, 2631 bytes,
// every register the base's; left there: the first track's two floats at +0x880 are one 8-byte store before the
// second FUN_014397e0 call where the base has two (0x1143455). Lead: the inliner's deferral (Inliner.cpp,
// shouldInline: resize(3) kept a call in the track's constructor until that constructor is in the holder).
// Round 1902C (Float4A's subscript constructor): single-unit 1584 bytes, 2/400 (1532 before it; the mini not
// re-measured).
Object016c16c0::Object016c16c0(const Name &name)
    : Object00c1b7f0(name), unknown194(), unknown1c0(), unknown1cc(45.0f), unknown1d0(90.0f),
      unknown1d4(1.15f), unknown1d8(1.35f), unknown1dc(0.4f), unknown1e0(0.5f), unknown1e4(0.25f),
      unknown1e8(10.0f), unknown1ec(20.0f)
{
    unknown1f4 = false;
    unknown1f8 = -1;
    unknown1fc = -1;
    active200 = 0;
    unknown204 = 0;
    name1f0 = Name(D_15c7e88, false);
    registry = 0;
    unknown220 = 0;
    unknown228 = 0;
}

/* derived name: FUN_011b0780 (func_011af640.cpp) with this file's VECTOR_W */
void FUN_0114ce90(Vector4Loop *out, const Float4A *target, const Float4A *vector, float x, float y,
                  float z, float axisX, float axisY, float axisZ) /* derived name */
{
    const Float4A to = relativeTo(*target, x, y, z);
    Float4A up = relativeTo(*vector, x, y, z);
    const float dot = to.x * up.x + to.y * up.y + to.z * up.z;
    const float lengths =
        sqrtf(lengthSquared(to.x, to.y, to.z)) * sqrtf(lengthSquared(up.x, up.y, up.z));
    float angle = 0.0f;
    if (lengths >= 1e-10f) {
        const float cosine = dot / lengths;
        angle = acosf(cosine < -1.0f ? -1.0f : cosine > 1.0f ? 1.0f : cosine) * 57.295776f;
    }
    if (angle < 5.0f) {
        const float toUp = ((angle > 2.0f ? angle : 2.0f) - 2.0f) / 3.0f;
        const float toAxis = 1.0f - toUp;
        const Vector0077bac0 turned =
            toUp * Vector0077bac0(up) + toAxis * Vector0077bac0(axisX, axisY, axisZ);
        up.set(turned.x, turned.y, turned.z, vector->w);
        makeUnit(up);
    }
    _mm_store_ps(out->v, VECTOR_W.v);
    Matrix010c25d0 matrix;
    if (FUN_00f52470(&matrix, &up, 0.0f, 0.0f, 0.0f, to.x, to.y, to.z, 1)) {
        matrix.getRotation(*out);
    } else {
        const Float4A w(VECTOR_W);
        out->set(w.x, w.y, w.z, w.w);
    }
}

/* slot 5, FUN_0143ca50: FUN_01401a00's body (func_0108cf60.cpp) with this file's VECTOR_W */
Frame016c1128 Object016d5eb8::slot5(float t, const Frame016c1128 &from, const Frame016c1128 &to,
                                    const Float4A &pivot)
{
    const Frame016c1128 a(from);
    const Frame016c1128 b(to);
    const float s = 1.0f - t;
    const float weight = s * unknown110.z;
    const float rest = 1.0f - weight; /* derived name */
    const float turnWeight = s * unknown110.w;
    Frame016c1128 result(Float4A(0.0f, 0.0f, 0.0f, 0.0f),
                         reinterpret_cast<const Float4A &>(VECTOR_W));
    Float4 toward(relativeTo(b.unknown0, pivot.x, pivot.y, pivot.z));
    const float toLength = sqrtf(toward.x * toward.x + toward.y * toward.y + toward.z * toward.z);
    if (toLength > 1e-10f) {
        const float scale = 1.0f / toLength;
        const float x = scale * toward.x, y = scale * toward.y, z = scale * toward.z;
        toward.x = x;
        toward.y = y;
        toward.z = z;
    }
    Float4 away(a.unknown0.x - pivot.x, a.unknown0.y - pivot.y, a.unknown0.z - pivot.z,
                a.unknown0.w);
    const float fromLength = sqrtf(away.x * away.x + away.y * away.y + away.z * away.z);
    if (fromLength > 1e-10f) {
        const float scale = 1.0f / fromLength;
        const float x = scale * away.x, y = scale * away.y, z = scale * away.z;
        away.x = x;
        away.y = y;
        away.z = z;
    }
    const float length = fromLength * weight + toLength * rest;
    Float4A turn;
    FUN_01401f60(&turn, &toward, away);
    Float4A scaled;
    FUN_013f33a0(&scaled, &turn, weight);
    turn = scaled;
    result.unknown0 =
        turned(turn, Float4(toward.x * length, toward.y * length, toward.z * length, toward.w));
    const float x = result.unknown0.x + pivot.x, y = result.unknown0.y + pivot.y,
                z = result.unknown0.z + pivot.z;
    result.unknown0.x = x;
    result.unknown0.y = y;
    result.unknown0.z = z;
    result.unknown10.xyzw = slerp(a.unknown10.xyzw, b.unknown10.xyzw, 1.0f - turnWeight);
    return result;
}
