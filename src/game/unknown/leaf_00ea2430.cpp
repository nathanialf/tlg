/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_simd.h"
#include <smmintrin.h>

/* derived names: the function at 0x16be5c0 (+0xd0 from the vtable stored at
 * 0x16be490, slot 37): a ray query queued. When the object's record at
 * +0x268 has its world at +0x38, and neither end of the ray the argument's
 * request gives (at +0x0 and +0x10 of the request at +0x10) has a NaN or an
 * infinite coordinate, a 96-byte query is appended to the array at +0x460
 * (16-byte aligned, grown in line), made empty by its constructor, then given
 * the ray from the first end to the second with a w of zero, the world's
 * stamp (+0x568 of its record at +0x1b8), a flag set when the argument's
 * +0x24 is zero, the argument's filter (+0x20) and the address of the
 * request's +0x20 as its user value. The box query of slot 35
 * (FUN_00ea1dd0, leaf_00ea1dd0.cpp) is the same with a box. The classes are
 * not traced. */

/* the library's tables of vector constants (tlg_hk_reflect.h): row 3 of
 * the first holds 1 in its w lane; the second is 2 in each lane */
extern const Vec4 D_14b2060[58];
extern const float D_14b4380[4];

/* Three floats in memory as a vector with a zero w, x and y read as one
 * double (tlg_hk_reflect.h's loadXYZ_0). derived name. */
static inline Vec4 loadXYZ_0(const float *p)
{
    const Vec4 xyz = _mm_movelh_ps(_mm_castpd_ps(_mm_load_sd(reinterpret_cast<const double *>(p))),
                                   _mm_load_ss(p + 2));
    return _mm_blend_ps(xyz, _mm_setzero_ps(), 8);
}

/* a ray as Havok's hkcdRay keeps one (tlg_hk_reflect.h): the origin, the
 * direction with a w of 1, and the direction's reciprocal with the signs of
 * the direction's lanes in its w */
struct Ray00ea2430 { /* derived name */

    void setEndPoints(const Vec4 &start, const Vec4 &end)
    {
        Vec4 dir = _mm_blend_ps(_mm_sub_ps(end, start), D_14b2060[3], 8);
        dir = _mm_andnot_ps(_mm_cmpeq_ps(dir, _mm_setzero_ps()), dir);
        const Vec4 r = _mm_rcp_ps(dir);
        const Vec4 inv = _mm_mul_ps(r, _mm_sub_ps(_mm_load_ps(D_14b4380), _mm_mul_ps(r, dir)));
        const __m128i sign = _mm_slli_epi32(_mm_srli_epi32(_mm_castps_si128(dir), 31), 31);
        const Vec4 signedMax =
            _mm_castsi128_ps(_mm_xor_si128(sign, _mm_castps_si128(_mm_set1_ps(3.40282e+38f))));
        const Vec4 safeInv = _mm_blendv_ps(inv, signedMax, _mm_cmpeq_ps(dir, _mm_setzero_ps()));
        const int signs = (_mm_movemask_ps(_mm_cmple_ps(_mm_setzero_ps(), dir)) & 7) | 0x3f000000;
        direction = dir;
        invDirection = _mm_insert_ps(safeInv, _mm_castsi128_ps(_mm_cvtsi32_si128(signs)), 0x30);
        origin = start;
    }

    Vec4 origin;
    Vec4 direction;
    Vec4 invDirection;
};

/* derived names: a float's class from its bits (an all-ones exponent with a
 * mantissa is a NaN, without one an infinity) */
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

struct Float3_00ea2430 { /* derived name */
    float x, y, z;
};

/* the ray's two ends and what the query hands back with its result */
struct Request00ea2430 {  /* derived name */
    Float3_00ea2430 from; /* +0x0 */
    u8 unknownc[0x10 - 0xc];
    Float3_00ea2430 to; /* +0x10 */
    u8 unknown1c[0x20 - 0x1c];
    u8 result[0x10]; /* +0x20: not traced */
};

struct Argument00ea2430 { /* derived name */
    u8 unknown0[0x10];
    Request00ea2430 *request; /* +0x10 */
    u8 unknown18[0x20 - 0x18];
    u32 filter;    /* +0x20 */
    int unknown24; /* +0x24 */
};

/* the queries' common head (0x20 bytes) */
struct QueryHead00ea2430 { /* derived name */

    QueryHead00ea2430() : index(0xffff), filter(0), userValue(0)
    {
        stamp = 0;
        done = false;
    }

    u64 stamp;             /* +0x0 */
    u16 index;             /* +0x8 */
    u32 filter;            /* +0xc */
    const void *userValue; /* +0x10 */
    bool done;             /* +0x18 */
};

struct RayQuery00ea2430 : QueryHead00ea2430 { /* derived name */

    RayQuery00ea2430()
    {
        flags = 0;
    }

    Ray00ea2430 ray; /* +0x20 */
    int flags;       /* +0x50 */
};

struct Stamp00ea2430 { /* derived name */
    u8 unknown0[0x568];
    u64 stamp;
};

struct World00ea2430 { /* derived name */
    u8 unknown0[0x1b8];
    Stamp00ea2430 *unknown1b8;
};

struct Record00ea2430 { /* derived name */
    u8 unknown0[0x38];
    World00ea2430 *world;
};

struct Object00ea2430 { /* derived name */
    u8 unknown0[0x268];
    Record00ea2430 *unknown268;
    u8 unknown270[0x460 - 0x270];
    Array05943280<RayQuery00ea2430> rayQueries; /* +0x460 */
};

// NONMATCHING: the reciprocal's 2.0 vector: the base reaches D_14b4380 the GOT way (`lea rdx,
// [D_14b4380]; vmovaps xmm6, [rdx]` at 0xea26d0, the relaxed load of a declaration, as D_14b2060
// at 0xea268a), where config/modules.base.txt gives the game the whole read-only data and the
// module defines a stand-in reached PC-relative (`vmovaps xmm4, [rip]`, scheduled earlier);
// the library's code reads the vector at dozens of sites and the game only in this class's
// nine ray functions. With the vector a declaration (a probe name with no address) the
// structure is the base's (checks, append, reload by index, stores); left are registers
// (the request in rax for rcx) and the query's address held in r8 for the stamp's store
// (round 1644S, 5 compiles)
void FUN_00ea2430(Object00ea2430 *self, const Argument00ea2430 *argument) /* derived name */
{
    if (self->unknown268 == 0) {
        return;
    }
    World00ea2430 *world = self->unknown268->world;
    if (world == 0) {
        return;
    }
    const int index = self->rayQueries.size();
    new (self->rayQueries.append()) RayQuery00ea2430;
    const Request00ea2430 *request = argument->request;
    const int flags = argument->unknown24 == 0;
    RayQuery00ea2430 &query = self->rayQueries.at(index);
    const Float3_00ea2430 &from = request->from;
    if (isNan(from.x) || isNan(from.y) || isNan(from.z) || isInf(from.x) || isInf(from.y) ||
        isInf(from.z)) {
        return;
    }
    const Float3_00ea2430 &to = request->to;
    if (isNan(to.x) || isNan(to.y) || isNan(to.z) || isInf(to.x) || isInf(to.y) || isInf(to.z)) {
        return;
    }
    query.ray.setEndPoints(loadXYZ_0(&from.x), loadXYZ_0(&to.x));
    query.stamp = world->unknown1b8->stamp;
    query.flags = flags;
    query.filter = argument->filter;
    query.userValue = request->result;
}
