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
 * read through the address chosen; the four last answers are made before the
 * masked vector is (0x13e4d31, ahead of its lanes' loads at 0x13e4dc3).
 * `out` is promised not to alias: its x and y are stored (0x13e4e02) ahead
 * of the last lane's load (0x13e4e0b), which the scheduler moves only across
 * a store to an object it can tell apart. FUN_00fbecb0 calls it (three calls
 * per joint). */
void FUN_013e4c20(Float4A *__restrict out, const Float4A *in) /* derived name */
{
    const float lengthSquared = in->x * in->x + in->y * in->y + in->z * in->z;
    const Vector4 lengths(lengthSquared, lengthSquared, lengthSquared, lengthSquared);
    const Vec4 one = VECTOR_ONE.v;
    bool tiny[4];
    for (int k = 0; k < 4; ++k)
        tiny[k] = lane(lengths.v, k) <= 1.5e-15f;
    const float *ones = &VECTOR_ONE.floats().x;
    const float *spread = &lengths.floats().x;
    const float scaleX = 1.0f / sqrtf(std::max(0.0f, (tiny[0] ? ones : spread)[0]));
    const float scaleY = 1.0f / sqrtf(std::max(0.0f, (tiny[1] ? ones : spread)[1]));
    const float scaleZ = 1.0f / sqrtf(std::max(0.0f, (tiny[2] ? ones : spread)[2]));
    const Float4A unit(in->x * scaleX, in->y * scaleY, in->z * scaleZ, 0.0f);
    const Vec4 squares = _mm_max_ps(_mm_sub_ps(one, lengths.v), _mm_setzero_ps());
    const Float4A root(sqrtf(component<0>(squares)), sqrtf(component<1>(squares)),
                       sqrtf(component<2>(squares)), sqrtf(component<3>(squares)));
    bool reached[4];
    for (int k = 0; k < 4; ++k)
        reached[k] = lengthSquared >= lane(one, k);
    const Float4A picked = select(*in, root, VECTOR_MASK_W);
    const float rx = (reached[0] ? unit : picked).x;
    const float ry = (reached[1] ? unit : picked).y;
    const float rz = (reached[2] ? unit : picked).z;
    const float rw = (reached[3] ? unit : picked).w;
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
 * through the address chosen, before the products of y's and z's they are
 * multiplied by are made (0xfc6fb2 to 0xfc6ff5). FUN_00fbecb0 calls it. */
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
    const Float4A sineX(sine[0], sine[0], sine[0], sine[0]);
    const Float4A cosineX(cosine[0], cosine[0], cosine[0], cosine[0]);
    const Float4A first = select(sineX, cosineX, VECTOR_MASK_XY);
    const float sineY = sine[1];
    const float cosineY = cosine[1];
    const float sineZ = sine[2];
    const float cosineZ = cosine[2];
    const Vec4 a = _mm_setr_ps(sineY * sineZ, sineY * cosineZ, sineY * cosineZ, sineY * sineZ) *
                   _mm_setr_ps(first.x, first.y, first.z, first.w);
    const Float4A second = select(cosineX, sineX, VECTOR_MASK_XY);
    const Vec4 b =
        _mm_setr_ps(cosineY * cosineZ, cosineY * sineZ, cosineY * sineZ, cosineY * cosineZ) *
        _mm_setr_ps(second.x, second.y, second.z, second.w);
    const Vec4 r = _mm_addsub_ps(b, a);
    out->x = lane(r, 0);
    out->y = lane(r, 1);
    out->z = lane(r, 2);
    out->w = lane(r, 3);
}
