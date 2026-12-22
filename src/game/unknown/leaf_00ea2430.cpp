/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00eb2af0.h"
#include "tlg_game_object016be490.h"
#include "tlg_math.h"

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

/* derived names: the ray's two ends (their w not read) and what the query
 * hands back with its result (+0x20, not traced) */
struct RayRequest00ea2430 { /* derived name */
    Float4 from;            /* +0x0 */
    Float4 to;              /* +0x10 */
    u8 result[0x10];        /* +0x20 */
};

/* derived names: one ray asked for: the request at +0x10, the filter info
 * the query gets (+0x20), and a word whose zero sets the query's flags
 * (+0x24) */
struct RayArgument00ea2430 { /* derived name */
    u8 unknown0[0x10];
    const RayRequest00ea2430 *request; /* +0x10 */
    u8 unknown18[0x20 - 0x18];
    u32 filterInfo; /* +0x20 */
    int unknown24;  /* +0x24 */
};

/* derived names: slot 36 of Object016be490 (0x16be5c0; its first slot
 * at 0x16be4a0): one ray query queued, where FUN_00ea1330 (leaf_00ea1330.cpp)
 * queues a batch. When the object's physics record (+0x268) has its world
 * (+0x38), a query is appended, made in place with no ray; then, with no
 * NaN or infinite coordinate at either end, it is given the ray from the
 * first end to the second with a w of zero, the world's collision filter,
 * the flags (set when the word at +0x24 is zero), the filter info and the
 * address of the request's result as its user data. Class and method
 * unknown. */
// NONMATCHING: 118/188, 846 bytes for 830 (round 2212E) over the module map that gives 0x14b4380 to the
// library: every block, store and vector line is the base's; left are registers (the request in rax for rcx,
// the flags' byte in r8 for r11, 0xea2536 and 0xea2544)
void FUN_00ea2430(Object016be490 *self, const RayArgument00ea2430 *argument) /* derived name */
{
    if (self->unknown268 == 0) {
        return;
    }
    hknpWorld *world = self->unknown268->world;
    if (world == 0) {
        return;
    }
    const int index = self->array460.size();
    new (self->array460.append()) hknpRayCastQuery;
    const RayRequest00ea2430 *request = argument->request;
    const int flags = argument->unknown24 == 0;
    hknpRayCastQuery &query = self->array460.at(index);
    const Float4 &from = request->from;
    if (isNan(from.x) || isNan(from.y) || isNan(from.z) || isInf(from.x) || isInf(from.y) ||
        isInf(from.z)) {
        return;
    }
    const Float4 &to = request->to;
    if (isNan(to.x) || isNan(to.y) || isNan(to.z) || isInf(to.x) || isInf(to.y) || isInf(to.z)) {
        return;
    }
    query.ray.setEndPoints(loadXYZ_0(&from.x), loadXYZ_0(&to.x));
    query.filter = world->modifierManager->collisionFilter;
    query.flags = flags;
    query.filterData.collisionFilterInfo = argument->filterInfo;
    query.filterData.userData = reinterpret_cast<u64>(request->result);
}
