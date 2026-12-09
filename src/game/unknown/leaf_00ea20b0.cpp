/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_rigidbodyext.h"
#include "tlg_simd.h"
#include <smmintrin.h>

/* derived names: the function at 0x16be5b0 (+0xc0 from the vtable stored at
 * 0x16be490, slot 36): a box query of one body queued. When the argument's
 * name (+0x38) names a "RigidBodyExt" this thread may use, with a body at
 * +0x48, the object's record at +0x268 has its world at +0x38, and neither
 * corner of the box the argument gives (at +0x10 and +0x20) has a NaN or an
 * infinite coordinate, an 80-byte query is appended to the array at +0x490
 * (16-byte aligned, grown in line), made empty by its constructor, then
 * given the corners with a w of zero, the world's stamp (+0x568 of its
 * record at +0x1b8), the argument's filter (+0x34) and user value (+0x40),
 * and the body's id. The box query of slot 35 (FUN_00ea1dd0,
 * leaf_00ea1dd0.cpp) is the same over the whole world. The classes are not
 * traced. */

/* the type of "RigidBodyExt" (tlg_game_rigidbodyext.h) */
extern const Type00503fb0 *D_5946a58; /* derived name */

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

/* the library's table of vector constants (tlg_hk_reflect.h): row 33 the
 * largest float in each lane */
extern const Vec4 D_14b2060[58];

/* Three floats in memory as a vector with a zero w, x and y read as one
 * double (tlg_hk_reflect.h's loadXYZ_0). derived name. */
static inline Vec4 loadXYZ_0(const float *p)
{
    const Vec4 xyz = _mm_movelh_ps(_mm_castpd_ps(_mm_load_sd(reinterpret_cast<const double *>(p))),
                                   _mm_load_ss(p + 2));
    return _mm_blend_ps(xyz, _mm_setzero_ps(), 8);
}

struct PhysicsBody00ea20b0 { /* derived name */
    u8 unknown0[0x34];
    int id; /* +0x34 */
};

/* a box as two corners, empty when the minimum is the largest value and
 * the maximum its negation (hkAabb's setEmpty) */
struct Box00ea20b0 { /* derived name */

    void setEmpty()
    {
        Vec4 largest = D_14b2060[33];
        min = largest;
        max = _mm_xor_ps(largest, _mm_set1_ps(-0.0f));
    }

    Vec4 min;
    Vec4 max;
};

struct Float3_00ea20b0 { /* derived name */
    float x, y, z;
};

struct Argument00ea20b0 { /* derived name */
    u8 unknown0[0x10];
    Float3_00ea20b0 min; /* +0x10 */
    u8 unknown1c[0x20 - 0x1c];
    Float3_00ea20b0 max; /* +0x20 */
    u8 unknown2c[0x34 - 0x2c];
    u32 filter;    /* +0x34 */
    Name name;     /* +0x38 */
    u64 userValue; /* +0x40 */
};

/* the queries' common head (0x20 bytes) */
struct QueryHead00ea20b0 { /* derived name */

    QueryHead00ea20b0() : index(0xffff), filter(0), userValue(0)
    {
        stamp = 0;
        done = false;
    }

    u64 stamp;     /* +0x0 */
    u16 index;     /* +0x8 */
    u32 filter;    /* +0xc */
    u64 userValue; /* +0x10 */
    bool done;     /* +0x18 */
};

struct BodyBoxQuery00ea20b0 : QueryHead00ea20b0 { /* derived name */

    BodyBoxQuery00ea20b0()
    {
        box.setEmpty();
    }

    Box00ea20b0 box; /* +0x20 */
    int bodyId;      /* +0x40 */
};

struct Stamp00ea20b0 { /* derived name */
    u8 unknown0[0x568];
    u64 stamp;
};

struct World00ea20b0 { /* derived name */
    u8 unknown0[0x1b8];
    Stamp00ea20b0 *unknown1b8;
};

struct Record00ea20b0 { /* derived name */
    u8 unknown0[0x38];
    World00ea20b0 *world;
};

struct Object00ea20b0 { /* derived name */
    u8 unknown0[0x268];
    Record00ea20b0 *unknown268;
    u8 unknown270[0x490 - 0x270];
    Array05943280<BodyBoxQuery00ea20b0> bodyBoxQueries; /* +0x490 */
};

void FUN_00ea20b0(Object00ea20b0 *self, const Argument00ea20b0 *argument) /* derived name */
{
    RigidBodyExt *rigidBody = findNamed<RigidBodyExt>(argument->name, D_5946a58);
    if (rigidBody == 0) {
        return;
    }
    PhysicsBody00ea20b0 *body = rigidBody->body;
    if (body == 0) {
        return;
    }
    if (self->unknown268 == 0) {
        return;
    }
    World00ea20b0 *world = self->unknown268->world;
    if (world == 0) {
        return;
    }
    const Float3_00ea20b0 &min = argument->min;
    if (isNan(min.x) || isNan(min.y) || isNan(min.z) || isInf(min.x) || isInf(min.y) ||
        isInf(min.z)) {
        return;
    }
    const Float3_00ea20b0 &max = argument->max;
    if (isNan(max.x) || isNan(max.y) || isNan(max.z) || isInf(max.x) || isInf(max.y) ||
        isInf(max.z)) {
        return;
    }
    BodyBoxQuery00ea20b0 *query = new (self->bodyBoxQueries.appendOwned()) BodyBoxQuery00ea20b0;
    query->box.min = loadXYZ_0(&argument->min.x);
    query->box.max = loadXYZ_0(&argument->max.x);
    query->stamp = world->unknown1b8->stamp;
    query->filter = argument->filter;
    query->userValue = argument->userValue;
    query->bodyId = body->id;
}
