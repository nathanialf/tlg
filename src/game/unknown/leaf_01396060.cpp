/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <smmintrin.h>

#include "tlg_game_object00774560.h"
#include "tlg_game_object016cf260.h"

/* derived name: the sine of four angles in radians, inline only here (the
 * only reader of its constants at 0x1540e40 to 0x1540f30, each read from
 * the base's bytes: two over pi, the sign bit, one half, pi over
 * two in two parts, the cosine's and the sine's coefficients, one, the
 * integers 1 and 2, the magnitude mask and infinity): the angle brought
 * into the quadrant about 0 by the nearest multiple of pi over two, the
 * cosine's polynomial for an odd quadrant and the sine's for an even one,
 * the sign flipped in the quadrants 2 and 3; a zero angle gives itself and
 * an infinite one all bits set. */
static inline Vec4 sinf4(const Vec4 &x) /* derived name */
{
    const Vec4 signMask = _mm_set1_ps(-0.0f);
    Vec4 xl = _mm_mul_ps(x, _mm_set1_ps(0.63661977236f));
    xl = _mm_add_ps(xl, _mm_or_ps(_mm_and_ps(x, signMask), _mm_set1_ps(0.5f)));
    const __m128i q = _mm_cvttps_epi32(xl);
    const Vec4 qf = _mm_round_ps(xl, _MM_FROUND_TO_ZERO);
    xl = _mm_sub_ps(_mm_sub_ps(x, _mm_mul_ps(qf, _mm_set1_ps(1.57079625129f))),
                    _mm_mul_ps(qf, _mm_set1_ps(7.5497894e-8f)));
    const Vec4 xl2 = _mm_mul_ps(xl, xl);
    const Vec4 xl3 = _mm_mul_ps(xl2, xl);
    const Vec4 ct1 =
        _mm_add_ps(_mm_mul_ps(_mm_set1_ps(-0.0013602249f), xl2), _mm_set1_ps(0.0416566950f));
    const Vec4 st1 =
        _mm_add_ps(_mm_mul_ps(_mm_set1_ps(-0.0001950727f), xl2), _mm_set1_ps(0.0083320758f));
    const Vec4 ct2 = _mm_add_ps(_mm_mul_ps(ct1, xl2), _mm_set1_ps(-0.4999990225f));
    const Vec4 st2 = _mm_add_ps(_mm_mul_ps(st1, xl2), _mm_set1_ps(-0.1666665247f));
    const Vec4 cx = _mm_add_ps(_mm_mul_ps(ct2, xl2), _mm_set1_ps(1.0f));
    const Vec4 sx = _mm_add_ps(_mm_mul_ps(st2, xl3), xl);
    Vec4 res = _mm_blendv_ps(cx, sx,
                             _mm_castsi128_ps(_mm_cmpeq_epi32(_mm_and_si128(q, _mm_set1_epi32(1)),
                                                              _mm_setzero_si128())));
    res = _mm_blendv_ps(_mm_xor_ps(res, signMask), res,
                        _mm_castsi128_ps(_mm_cmpeq_epi32(_mm_and_si128(q, _mm_set1_epi32(2)),
                                                         _mm_setzero_si128())));
    const __m128i infinite = _mm_cmpeq_epi32(
        _mm_and_si128(_mm_castps_si128(x), _mm_set1_epi32(0x7fffffff)), _mm_set1_epi32(0x7f800000));
    res = _mm_blendv_ps(res, x, _mm_cmpeq_ps(x, _mm_setzero_ps()));
    return _mm_or_ps(_mm_castsi128_ps(infinite), res);
}

/* derived name: slot 10 (FUN_01396060), its thunk in the vtable of the base
 * at +0x48 emitted with it (FUN_01395c80): for every index every entry of
 * the description names in the list its selector picks, the record's
 * previous position moved by the item's last swing and its position by the
 * new one, each times the record's time over the item's boot time (one at
 * most); the swing the sine of each lane's phase times its amplitude. The
 * first level's block of items is swung over a copy of the records read,
 * the array's levels from the last down onto the records written. */
void Object016cf260::FUN_01396060()
{
    if (!unknown58)
        return;
    Item01395e80 *items = source()->items10;
    if (!items)
        return;
    const Table0137c090 *table = description()->table;
    const Entry0137c090 *from = table->source;
    Entry0137c090 *to = table->entries;
    const unsigned count = description()->records.size();
    for (unsigned i = 0; i < count; ++i) {
        Array05943280<unsigned> &list = description()->records.at(i).lists[description()->variant];
        const unsigned end = list.size();
        const unsigned *indices = &list[0];
        for (unsigned j = 0; j < end; ++j) {
            const unsigned index = indices[j];
            Item01395e80 &item = items[index];
            Entry0137c090 &record = to[index];
            float weight = from[index].phase30 / item.bootTime;
            weight = weight < 1.0f ? weight : 1.0f;
            record.previous = from[index].previous;
            record.position = from[index].position;
            record.previous = record.previous + weight * Vector0077bac0(item.unknown0);
            const float time = from[index].phase30;
            const Vec4 swing = sinf4(_mm_setr_ps((time + item.cycle.x) * item.rate.x,
                                                 (time + item.cycle.y) * item.rate.y,
                                                 (time + item.cycle.z) * item.rate.z, 0.0f));
            item.unknown0 =
                Float4A(lane(swing, 0) * item.amplitude.x, lane(swing, 1) * item.amplitude.y,
                        lane(swing, 2) * item.amplitude.z, lane(swing, 3));
            record.position = record.position + weight * Vector0077bac0(item.unknown0);
        }
    }
    unsigned k = levels.size();
    if (k == 0)
        return;
    const unsigned stride = description()->stride;
    while (k-- != 0) {
        items += stride;
        const unsigned count = description()->records.size();
        for (unsigned i = 0; i < count; ++i) {
            Array05943280<unsigned> &list =
                description()->records.at(i).lists[description()->variant];
            const unsigned end = list.size();
            const unsigned *indices = &list[0];
            for (unsigned j = 0; j < end; ++j) {
                const unsigned index = indices[j];
                Item01395e80 &item = items[index];
                Entry0137c090 &record = to[index];
                float weight = from[index].phase30 / item.bootTime;
                weight = weight < 1.0f ? weight : 1.0f;
                record.previous = record.previous + weight * Vector0077bac0(item.unknown0);
                const float time = from[index].phase30;
                const Vec4 swing = sinf4(_mm_setr_ps((time + item.cycle.x) * item.rate.x,
                                                     (time + item.cycle.y) * item.rate.y,
                                                     (time + item.cycle.z) * item.rate.z, 0.0f));
                item.unknown0 =
                    Float4A(lane(swing, 0) * item.amplitude.x, lane(swing, 1) * item.amplitude.y,
                            lane(swing, 2) * item.amplitude.z, lane(swing, 3));
                record.position = record.position + weight * Vector0077bac0(item.unknown0);
            }
        }
    }
}
