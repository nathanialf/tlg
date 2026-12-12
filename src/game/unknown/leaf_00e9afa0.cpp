/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_hit00ea2e80.h"
#include "tlg_game_object00eb2af0.h"
#include "tlg_game_object016be490.h"
#include "tlg_math.h"
#include <float.h>
#include <smmintrin.h>

/* derived names: a float's class from its bits (an all-ones exponent with a
 * mantissa is a NaN, without one an infinity), as leaf_00ea20b0.cpp's */
static inline u32 floatBits(float value)
{
    union {
        float f;
        u32 u;
    } bits;

    bits.f = value;
    return bits.u;
}

static inline bool isNan(float value)
{
    const u32 bits = floatBits(value);
    return (bits & 0x7f800000) == 0x7f800000 && (bits & 0x7fffff) != 0;
}

static inline bool isInf(float value)
{
    return (floatBits(value) & 0x7fffffff) == 0x7f800000;
}

/* derived names: a ray cast asked for at once: the filter info (none, no
 * cast), a word whose zero sets the query's flags, the ray's two ends at
 * +0x10 and +0x20 (their w not read) and what is kept of the closest hit at
 * +0x30 */
struct RayCast00e9afa0 { /* derived name */
    u32 filterInfo;      /* +0x0 */
    int unknown4;        /* +0x4 */
    u8 unknown8[0x8];
    Float4 from;        /* +0x10 */
    Float4 to;          /* +0x20 */
    Object00ea2e80 hit; /* +0x30 */
};

/* derived names: slot 16 of Object016be490 (vtable 0x16be490): a ray cast
 * made at once, where FUN_00ea1330 and FUN_00ea2430 queue theirs. The hit
 * cleared first; then, with a filter info, the object's physics record
 * (+0x268) and its world (+0x38), and no NaN or infinite coordinate at
 * either end, the world's closest hit along the ray from the first end to
 * the second (FUN_00035d40) is kept by FUN_00ea2e80 with the world's
 * bodies. Class and method unknown. */
// NONMATCHING: single-unit 129/233, 1153 bytes for 1156 (round 1818D, 6 compiles): every block and
// store is the base's in its order (the hit's clear, the checks, the query made empty then given the
// ray, the zero-length guard, the collector, the cast, the hit kept). Left: (1) the reciprocal's 2.0
// vector reached the GOT way (`lea rdx, [D_14b4380]; vmovaps xmm6, [rdx]` at 0xe9b22d, 0xe9b240),
// leaf_00ea2430.cpp's residual: the build reads it PC-relative into xmm4 and the vector registers of
// the reciprocal follow; (2) the release's thread test reads the TLS block by __tls_get_addr in the
// single unit where the base has `mov rax, fs:[0]` (0xe9b016). The guard's lane written as the
// vector subscript was a load, insert and store (1165 bytes; cookbook 50)
void FUN_00e9afa0(Object016be490 *self, RayCast00e9afa0 *argument) /* derived name */
{
    argument->hit.clear();
    if (argument->filterInfo == 0) {
        return;
    }
    if (self->unknown268 == 0) {
        return;
    }
    hknpWorld *world = self->unknown268->world;
    if (world == 0) {
        return;
    }
    const Float4 &from = argument->from;
    if (isNan(from.x) || isNan(from.y) || isNan(from.z) || isInf(from.x) || isInf(from.y) ||
        isInf(from.z)) {
        return;
    }
    const Float4 &to = argument->to;
    if (isNan(to.x) || isNan(to.y) || isNan(to.z) || isInf(to.x) || isInf(to.y) || isInf(to.z)) {
        return;
    }
    hknpRayCastQuery query;
    query.ray.setEndPoints(loadXYZ_0(&from.x), loadXYZ_0(&to.x));
    query.filter = world->modifierManager->collisionFilter;
    query.flags = argument->unknown4 == 0;
    query.filterData.collisionFilterInfo = argument->filterInfo;
    /* a ray of no length is given a direction of FLT_EPSILON along x
     * (0xe9b2c6 to 0xe9b302: the xyz lanes all equal to zero) */
    const __m128i xyz = _mm_set_epi32(0, -1, -1, -1);
    const __m128i isZero = _mm_castps_si128(_mm_cmpeq_ps(query.ray.direction, _mm_setzero_ps()));
    if (_mm_testc_si128(_mm_and_si128(isZero, xyz), xyz)) {
        lane(query.ray.direction, 0) = FLT_EPSILON;
    }
    hknpClosestHitCollector collector;
    world->FUN_00035d40(&query, &collector);
    if (collector.hasHit) {
        FUN_00ea2e80(&argument->hit, world->bodyManager.bodies.data, &collector);
    }
}
