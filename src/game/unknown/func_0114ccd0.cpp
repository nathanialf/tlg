/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_object01439e30.h"
#include "tlg_game_object016c16c0.h"
#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"
#include "tlg_game_matrix010c25d0.h"
#include "tlg_game_object00774560.h"
#include "tlg_game_limb01459630.h"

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
 * constructor's form, tlg_game_object0143e060.h);
 * the frame is made twice through the same constructor (the part's member
 * initializer and here), so its two members are written at the same two
 * addresses, held from before the frames' loop (0x1439a01) to 0x1439c12 */
Object016d5eb8::Object016d5eb8()
    : Object016d5e90(5), unknown9c(0), unknowna0(0), unknowna4(0), unknowna8(0), unknownac(0),
      unknownb0(VECTOR_W.v), unknownc0(0), unknownc4(0), unknown108()
{
    frame60 =
        Frame016c1128(Float4A(0.0f, 0.0f, 0.0f, 0.0f), reinterpret_cast<const Float4A &>(VECTOR_W));
    arrayf0.resize(5);
    for (int i = 0; i < 5; ++i)
        arrayf0[i] = 0.0f;
    unknowne8 = 1;
    unknowne0 = 2;
    unknowne4 = 0;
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
// NONMATCHING: 1698 bytes for 2631, one cause: Track016d5eb8's constructor stays a call where the base has it in
// line for both elements of the array (0x11432ff, 0x1143472); every instruction outside it is the base's (round 2186B, a mini
// with the companions). The inliner's prices (Inliner.cpp, shouldInline): the track's constructor 125 with
// setFrames a call, setFrames 235; keeping setFrames a call until the track is in the holder needs a sum of 363.
// With the loop over the sets written out in the constructor it is 175 against resize's 170 (needs under 170).
// NONMATCHING: 1698 bytes for 2631 in the same mini: the two tracks' constructor (Track016d5eb8's, in line twice
// in the base) stays two calls: its cost with the frames' resize(3) in it is over the inliner's threshold. With
// the constructor forced in line by a throwaway form (two instantiations of the track, one call each: the last
// call's bonus; the destructor's row refutes that form: it destroys an array) the function is 395/400, 2631 bytes,
// every register the base's; left there: the first track's two floats at +0x880 are one 8-byte store before the
// second FUN_014397e0 call where the base has two (0x1143455). Lead: the inliner's deferral (Inliner.cpp,
// shouldInline: resize(3) kept a call in the track's constructor until that constructor is in the holder).
// Round 2180D: the deferral needs that constructor to cost less than resize(3) does (170); it costs 170 here,
// and 175 with the clear of +0xe4 the base has (0x114343c) and this text lacks. Refuted: the frame count set by
// an external function as the sibling tracks' (2004 bytes, a function of 425 the base does not have).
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

/* derived names: FUN_01459630's body (func_011af640.cpp) over this file's
 * class and record */
void Object016d5eb8::FUN_0143a060(int side)
{
    for (unsigned i = 0; i < count; ++i) {
        FrameSet00fda5c0 &set = sets28.at(i);
        takeRestPose(model, set.frames.at(side), values10.at(i));
    }
    for (int k = 0; k < 5; ++k)
        arrayf0.at(k) = length(sets28.at(k).frames.at(side).unknown0);
    unknown108[0] = arrayf0.at(1) + arrayf0.at(2);
    unknown108[1] = arrayf0.at(3) + arrayf0.at(4);
    frames40.at(0) = sets28.at(0).frames.at(side);
    Float4A offset;
    for (int i = 1; i < 5; ++i) {
        Frame016c1128 &frame = frames40.at(i);
        const Frame016c1128 parent(frames40.at(i - 1));
        const Frame016c1128 &local = sets28.at(i).frames.at(side);
        Frame016c1128 placed(static_cast<const Float4Data &>(parent.unknown0),
                             static_cast<const Float4Data &>(parent.unknown10.xyzw));
        offset = static_cast<const Float4Data &>(local.unknown0);
        FUN_0134b990(&placed.unknown10.xyzw, &offset);
        const float px = parent.unknown0.x;
        const float py = parent.unknown0.y;
        const float pz = parent.unknown0.z;
        const float x = px + offset.x;
        const float y = py + offset.y;
        const float z = pz + offset.z;
        placed.unknown0.x = x;
        placed.unknown0.y = y;
        placed.unknown0.z = z;
        FUN_00616e70(&placed.unknown10.xyzw, &local.unknown10.xyzw);
        frame = Frame016c1128(static_cast<const Float4Data &>(placed.unknown0),
                              static_cast<const Float4Data &>(placed.unknown10.xyzw));
    }
    elementsc8.at(unknowne4).frame0.unknown0 = frames40.at(0).unknown0;
    float *rotation0 = &elementsc8.at(unknowne4).frame0.unknown10.xyzw.x;
    const float x0 = frames40.at(0).unknown0.x;
    const float y0 = frames40.at(0).unknown0.y;
    const float z0 = frames40.at(0).unknown0.z;
    Vector4Loop aimed0;
    Float4A to0;
    _mm_store_ps(&to0.x, frames40.at(2).unknown0.vector());
    Float4A up0;
    _mm_store_ps(&up0.x, frames40.at(1).unknown0.vector());
    const AxisValue01353470 axis0 = axisY(frames40.at(0).unknown10.xyzw);
    FUN_0114ce90(&aimed0, &to0, &up0, x0, y0, z0, axis0.x, axis0.y, axis0.z);
    _mm_store_ps(rotation0, _mm_load_ps(aimed0.v));
    elementsc8.at(unknowne4).frame20.unknown0 = frames40.at(2).unknown0;
    float *rotation1 = &elementsc8.at(unknowne4).frame20.unknown10.xyzw.x;
    const float x1 = frames40.at(2).unknown0.x;
    const float y1 = frames40.at(2).unknown0.y;
    const float z1 = frames40.at(2).unknown0.z;
    Vector4Loop aimed1;
    Float4A to1;
    _mm_store_ps(&to1.x, frames40.at(4).unknown0.vector());
    Float4A up1;
    _mm_store_ps(&up1.x, frames40.at(3).unknown0.vector());
    const AxisValue01353470 axis1 = axisY(frames40.at(2).unknown10.xyzw);
    FUN_0114ce90(&aimed1, &to1, &up1, x1, y1, z1, axis1.x, axis1.y, axis1.z);
    _mm_store_ps(rotation1, _mm_load_ps(aimed1.v));
    Float4A &turned = elementsc8.at(unknowne4).frame20.unknown10.xyzw;
    const Float4A aim(turned);
    turned.set(aim.w, aim.z, -aim.y, -aim.x);
    elementsc8.at(unknowne4).frame40 = frames40.at(4);
    Element01439d50 &entry = elementsc8.at(unknowne4);
    entry.lengths[0] = distance(entry.frame20.unknown0, entry.frame0.unknown0);
    entry.lengths[1] = distance(entry.frame40.unknown0, entry.frame20.unknown0);
}
