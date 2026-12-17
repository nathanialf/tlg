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
    Vector4Loop unknown10; /* +0x10 */
    Vector4Loop unknown20; /* +0x20 */
    Vector4Loop unknown30; /* +0x30 */
    Vector4Loop unknown40; /* +0x40 */
};

/* derived name: the entry's vector (+0x40) set to its third rotation turned
 * toward the first by the weight's magnitude when the weight is negative,
 * else toward the second by the weight (FUN_00fc5d70 calls it for each
 * entry with a weight clamped to -1..1) */
// NONMATCHING: 978 bytes against 1010, 105/214 (rounds 1944C to 1950C): the sign mask is now the
// base's (one `vmovaps xmm8` at 0x13e4e58 for the flip and -weight); left is the unit-stage inline
// decision: slerp<Vector4Loop> over heap operands costs 575 against the threshold 568 at both
// sites, so it is inlined only at the link and both arms take arm 2's lerp order and fold
// (0x13e5024, 0x13e5102); a unit where each arm is its own instance inlines both (round 1946C probe)
void FUN_013e4e30(Entry00fc7060 *entry, float weight) /* derived name */
{
    if (weight < 0.0f)
        entry->unknown40 = slerp(entry->unknown30, entry->unknown10, -weight);
    else
        entry->unknown40 = slerp(entry->unknown30, entry->unknown20, weight);
}

/* derived name: the array made 21 entries, each with its three rotations
 * (0, 0, 0, 1) and its vector this file's VECTOR_W; the block is reallocated
 * to exactly 21 when the capacity differs. Its callers are FUN_00fbecb0's
 * two calls. */
void FUN_00fc7060(Array05943280<Entry00fc7060> *entries) /* derived name */
{
    entries->resize(21);
    for (unsigned i = 0; i < entries->size(); ++i) {
        Entry00fc7060 &entry = (*entries)[i];
        entry.unknown10 = Vector4Loop(0.0f, 0.0f, 0.0f, 1.0f);
        entry.unknown20 = Vector4Loop(0.0f, 0.0f, 0.0f, 1.0f);
        entry.unknown30 = Vector4Loop(0.0f, 0.0f, 0.0f, 1.0f);
        _mm_store_ps(entry.unknown40.v, VECTOR_W.v);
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
// NONMATCHING: 517 bytes for 523 (rounds 1689E, 1808S, 1810S). The base's in kind: the frame's
// four vectors in order (lengths, unit, root, picked), VECTOR_ONE read once as a vector before
// everything, lane 0's divisor a select of values behind a branch and lanes 1 and 2 through one
// `cmovbe` of the two vectors' addresses, the vector root, VECTOR_MASK_W read as two 8-byte
// integers and the four picks by it (`cmove` to the argument, four 32-bit loads, then four stores:
// the select over Float4A of tlg_game_vector.h), the four last picks (`cmovae` then `or` 4, 8, 12)
// with every load before the stores. Left: (1) lanes 1 and 2 of the unit: the base has all three
// Newton steps in the machine combiner's reassociated order (`r * a`, `r * (r a)`, `+ -3`, `-0.5 *
// t`, `r * t`), here only lane 0 (X86InstrInfo.cpp getMachineCombinerPatterns; the reassociation is
// taken where the root has slack on the block's critical path, which the base's lanes 1 and 2 have
// and these do not); (2) the base keeps two more registers (r14, rbx: the four mask picks' addresses
// made before the root and loaded after it) and the registers after both.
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
    const Float4A picked = select(*in, root, VECTOR_MASK_W);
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
// NONMATCHING: 97/130, the base's 534 bytes (rounds 1689E, 1806S, 1808S). The base's in kind and
// order: the four halves, the eight calls, x's sine and cosine spilled as vectors and held in every
// lane, VECTOR_MASK_XY read as two 8-byte integers (the mask by value), the eight picks (`cmove` of
// the two vectors' addresses, `or` 4, 8, 12), every scalar pair product (z's by y's), the two vector
// products and the `vaddsubps`. Left: (1) the vector products' operands: the base multiplies the
// pairs by the picks (`vmulps xmm0, xmm0, xmm1`), here the picks by the pairs, and the IR has it so
// before Reassociate whichever way the source writes the product (round 1808S: `_mm_mul_ps(select,
// pairs)` gives the same object); (2) the spill slots (the base puts y's sine at -0x50 and z's at
// -0x54 and the two broadcast vectors at -0x70 and -0x80); (3) the picks' registers after both.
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
    const float sineY = sine[1];
    const float cosineY = cosine[1];
    const float sineZ = sine[2];
    const float cosineZ = cosine[2];
    const Vec4 a =
        _mm_mul_ps(_mm_setr_ps(sineY * sineZ, sineY * cosineZ, sineY * cosineZ, sineY * sineZ),
                   select(sineX.v, cosineX.v, VECTOR_MASK_XY));
    const Vec4 b = _mm_mul_ps(
        _mm_setr_ps(cosineY * cosineZ, cosineY * sineZ, cosineY * sineZ, cosineY * cosineZ),
        select(cosineX.v, sineX.v, VECTOR_MASK_XY));
    const Vec4 r = _mm_addsub_ps(b, a);
    out->x = lane(r, 0);
    out->y = lane(r, 1);
    out->z = lane(r, 2);
    out->w = lane(r, 3);
}
