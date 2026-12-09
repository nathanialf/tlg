/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_math.h"
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_game_object016c0180.h"

/* derived names: FUN_00fc6c80 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];
extern const char D_15c59f5[23];

Name D_5acf290(D_15cb5dd, false);
Name D_5acf294(D_15cb5e6, false);

Object016c0180::Object016c0180(const Name &name) : Object00c1b7f0(name), unknown194()
{
    unknown1c4 = false;
    unknown1c8 = -1;
    unknown1cc = -1;
    active1d0 = 0;
    unknown1d4 = 0;
    name1c0 = Name(D_15c59f5, false);
    registry = 0;
    unknown1f0 = 0;
    unknown1f8 = 0;
}

/* derived names: an entry of the array FUN_00fc7060 fills, 0x50 bytes: three
 * rotations from +0x10 and a vector at +0x40; its first 16 bytes are not
 * traced */
struct Entry00fc7060 { /* derived name */
    u8 unknown0[0x10];
    Float4A unknown10; /* +0x10 */
    Float4A unknown20; /* +0x20 */
    Float4A unknown30; /* +0x30 */
    Vec4 unknown40;    /* +0x40 */
};

/* derived name: the array made 21 entries, each with its three rotations
 * (0, 0, 0, 1) and its vector this file's VECTOR_W; the block is reallocated
 * to exactly 21 when the capacity differs. Its callers are FUN_00fbecb0's
 * two calls. */
void FUN_00fc7060(Array05943280<Entry00fc7060> *entries) /* derived name */
{
    entries->resize(21);
    for (unsigned i = 0; i < entries->size(); ++i) {
        Entry00fc7060 &entry = (*entries)[i];
        entry.unknown10 = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
        entry.unknown20 = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
        entry.unknown30 = Float4A(0.0f, 0.0f, 0.0f, 1.0f);
        entry.unknown40 = VECTOR_W.v;
    }
}

#include <algorithm>

/* derived name: a rotation from its x, y and z over this file's constants:
 * where their squared length reaches VECTOR_ONE's lane, the three made unit
 * length with a zero w (each divided by the root of the squared length's
 * lane, or of VECTOR_ONE's when the squared length is not above 1.5e-15);
 * else x, y and z as they are and sqrt(1 - squared length) in the lane
 * VECTOR_MASK_W marks. Every pick is an lvalue of one vector or the other,
 * read through the address chosen. FUN_00fbecb0 calls it (three calls per
 * joint). */
// NONMATCHING: 521 bytes for 523 (round 1689E, four compiles and two diagnostics). The base's in
// kind: the frame's four vectors in order (lengths, unit, root, picked), VECTOR_ONE read once as a
// vector before everything, lane 0's divisor a select of values behind a branch and lanes 1 and 2
// through one `cmovbe` of the two vectors' addresses, the vector root, the four picks by
// VECTOR_MASK_W (`cmove` to the argument), the four last picks (`cmovae` then `or` 4, 8, 12: both
// vectors 16-aligned) with every load before the stores. Left: (1) the mask's lanes: the base reads
// VECTOR_MASK_W as two 8-byte integers (`mov rax, [mask + 8]`, `mov rdx, [mask]`, then `test edx,
// edx` and `shr rdx, 32`), which is a 16-byte object with integer lanes copied by value (its
// argument's two eightbytes); here the vector is loaded and its halves extracted (`vmovq`,
// `vpextrq`), and the four address picks come after the root where the base has them before it.
// Measured with a diagnostic (a union of the vector and four u32 passed by value to an inline
// select: the base's two loads, the tests and the picks' place; e1689/func_00fc6c80.cpp.
// v3_union_diagnostic): it needs Vector4's integer lanes, a change of tlg_game_vector.h; (2) lanes
// 1 and 2 of the unit: the base has all three Newton steps in the machine combiner's reassociated
// order (`r * a`, `r * (r a)`, `+ -3`, `-0.5 * t`, `r * t`), here only lane 0 (X86InstrInfo.cpp
// getMachineCombinerPatterns; the second reassociation lengthens the lane by one multiply, so the
// base's lanes 1 and 2 have slack on the block's critical path that they do not have here);
// (3) the registers after both.
void FUN_013e4c20(Float4A *out, const Float4A *in) /* derived name */
{
    const float x = in->x;
    const float y = in->y;
    const float z = in->z;
    const float lengthSquared = x * x + y * y + z * z;
    const Vec4 one = VECTOR_ONE.v;
    const Vector4 lengths(lengthSquared, lengthSquared, lengthSquared, lengthSquared);
    const Vec4 &divisor = lengthSquared <= 1.5e-15f ? VECTOR_ONE.v : lengths.v;
    const Float4A unit(x / sqrtf(std::max(0.0f, lengthSquared <= 1.5e-15f ? lane(VECTOR_ONE.v, 0)
                                                                          : lane(lengths.v, 0))),
                       y / sqrtf(std::max(0.0f, lane(divisor, 1))),
                       z / sqrtf(std::max(0.0f, lane(divisor, 2))), 0.0f);
    const Vec4 squares = _mm_max_ps(_mm_sub_ps(one, lengths.v), _mm_setzero_ps());
    const Float4A root(sqrtf(component<0>(squares)), sqrtf(component<1>(squares)),
                       sqrtf(component<2>(squares)), sqrtf(component<3>(squares)));
    const __m128i mask = _mm_castps_si128(VECTOR_MASK_W.v);
    const u64 low = _mm_cvtsi128_si64(mask);
    const u64 high = _mm_cvtsi128_si64(_mm_unpackhi_epi64(mask, mask));
    const Float4A picked((u32(low) == 0 ? *in : root).x, (low >> 32 == 0 ? *in : root).y,
                         (u32(high) == 0 ? *in : root).z, (high >> 32 == 0 ? *in : root).w);
    const float rx = (lengthSquared >= component<0>(one) ? unit : picked).x;
    const float ry = (lengthSquared >= component<1>(one) ? unit : picked).y;
    const float rz = (lengthSquared >= component<2>(one) ? unit : picked).z;
    const float rw = (lengthSquared >= component<3>(one) ? unit : picked).w;
    out->x = rx;
    out->y = ry;
    out->z = rz;
    out->w = rw;
}

/* derived name: a rotation from three angles in degrees (x, then y, then z
 * about the fixed axes), over this file's constants: the sine and the cosine
 * of half of each of the four lanes (the fourth lane's are computed and not
 * used), x's two held in every lane of a vector each and taken lane by lane
 * by VECTOR_MASK_XY (cosine, cosine, sine, sine and the reverse), read
 * through the address chosen. FUN_00fbecb0 calls it. */
// NONMATCHING: 539 bytes for 534 (round 1689E, five compiles). The base's in kind and order: the
// four halves, the eight calls, x's sine and cosine spilled as vectors and held in every lane, the
// eight picks (`cmove` of the two vectors' addresses, `or` 4, 8, 12), each term's two pair products
// followed by its four lanes (`vinsertps` from the picked addresses), the two vector products and
// the `vaddsubps`. Left: (1) the mask's lanes, as FUN_013e4c20 above: the base reads
// VECTOR_MASK_XY as two 8-byte integers (`mov r8, [mask]`, `mov rdx, [mask + 8]`), here the
// vector's halves are extracted (5 bytes more): Vector4's integer lanes passed by value
// (tlg_game_vector.h); (2) the operands of two pair products (the base multiplies z's by y's in
// all four; here cosine y comes first in the two that hold it, whichever way they are written)
// and of the first vector product; (3) the spill slots (the base puts y's sine in x's half's slot
// at -0x50 and z's sine at -0x54; here the first form of the sums had them, e1689/
// func_00fc6c80.cpp.fc6e40_v2, and the terms' order moved them).
void FUN_00fc6e40(Float4A *out, const Float4A *degrees) /* derived name */
{
    Vec4 half;
    for (int i = 0; i < 4; ++i)
        lane(half, i) = (&degrees->x)[i] * 0.0087266462f;
    float sine[4];
    float cosine[4];
    for (int i = 0; i < 4; ++i) {
        sine[i] = sinf(lane(half, i));
        cosine[i] = cosf(lane(half, i));
    }
    const Vector4 sineX(sine[0], sine[0], sine[0], sine[0]);
    const Vector4 cosineX(cosine[0], cosine[0], cosine[0], cosine[0]);
    const __m128i mask = _mm_castps_si128(VECTOR_MASK_XY.v);
    const u64 low = _mm_cvtsi128_si64(mask);
    const u64 high = _mm_cvtsi128_si64(_mm_unpackhi_epi64(mask, mask));
    const float sineSine = sine[1] * sine[2];
    const float cosineSine = sine[1] * cosine[2];
    const float ax = sineSine * lane(u32(low) == 0 ? sineX.v : cosineX.v, 0);
    const float ay = cosineSine * lane(low >> 32 == 0 ? sineX.v : cosineX.v, 1);
    const float az = cosineSine * lane(u32(high) == 0 ? sineX.v : cosineX.v, 2);
    const float aw = sineSine * lane(high >> 32 == 0 ? sineX.v : cosineX.v, 3);
    const float cosineCosine = cosine[1] * cosine[2];
    const float sineCosine = cosine[1] * sine[2];
    const float bx = cosineCosine * lane(u32(low) == 0 ? cosineX.v : sineX.v, 0);
    const float by = sineCosine * lane(low >> 32 == 0 ? cosineX.v : sineX.v, 1);
    const float bz = sineCosine * lane(u32(high) == 0 ? cosineX.v : sineX.v, 2);
    const float bw = cosineCosine * lane(high >> 32 == 0 ? cosineX.v : sineX.v, 3);
    out->x = bx - ax;
    out->y = by + ay;
    out->z = bz - az;
    out->w = bw + aw;
}
