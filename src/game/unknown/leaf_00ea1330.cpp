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

/* derived names: a ray request, 0xb0 bytes (the loop's `add r13, 0xb0` at
 * 0xea1780): the ray's two ends at +0x0 and +0x10 (their w not read); what
 * follows is not traced */
struct RayRequest00ea1330 { /* derived name */
    Float4 from;            /* +0x0 */
    Float4 to;              /* +0x10 */
    u8 unknown20[0xb0 - 0x20];
};

/* derived names: the requests a ray cast is queued for: the requests at
 * +0x10 and their count at +0x18, the filter info each query gets (+0x24),
 * and a word whose zero sets the queries' flags (+0x28) */
struct RayRequests00ea1330 { /* derived name */
    u8 unknown0[0x10];
    RayRequest00ea1330 *requests; /* +0x10 */
    unsigned count;               /* +0x18 */
    u8 unknown1c[0x24 - 0x1c];
    u32 filterInfo; /* +0x24 */
    int unknown28;  /* +0x28 */
};

/* derived names: the object's ray queries queued for a batch of requests:
 * when its physics record (+0x268) has its world (+0x38) and there is a
 * request, room is made for all of them at once, then for each request
 * whose ends have no NaN or infinite coordinate a query is appended, made
 * in place with no ray, then given the ray from the first end to the second
 * with a w of zero, the world's collision filter, the flags (set when the
 * word at +0x28 is zero), the filter info and the request's address as its
 * user data. The single query of FUN_00ea2430 (leaf_00ea2430.cpp) is the
 * same for one request. Class and method unknown. */
// NONMATCHING: 18/249 single-unit, 1118 bytes for 1134 (round 1816D, 1 compile): every block and
// store is the base's in its order (the reserve, the checks, the append's growth, the query's six
// stores then the ray, filter, flags, info and user data). Left: (1) the base forms the array's
// address once (`lea r9, [r12+0x418]` at 0xea137e, spilled around the calls) and stores and reloads
// the block through it (0xea1411, 0xea1627, 0xea1679, 0xea16cd), where the build addresses it off
// the object; the registers after follow (the 0x1fffffff cap then made in place, 0xea15d1);
// (2) the reciprocal's 2.0 vector reached the GOT way in the loop (`lea rdx, [D_14b4380]` at
// 0xea1680), leaf_00ea2430.cpp's residual (the module's stand-in is reached PC-relative and hoisted).
void FUN_00ea1330(Object016be490 *self, const RayRequests00ea1330 *argument) /* derived name */
{
    if (self->unknown268 == 0) {
        return;
    }
    hknpWorld *world = self->unknown268->world;
    if (world == 0) {
        return;
    }
    unsigned count = argument->count;
    if (count == 0) {
        return;
    }
    const int flags = argument->unknown28 == 0;
    self->array418.reserve(self->array418.size() + count);
    for (const RayRequest00ea1330 *request = argument->requests; count != 0; --count, ++request) {
        const Float4 &from = request->from;
        if (isNan(from.x) || isNan(from.y) || isNan(from.z) || isInf(from.x) || isInf(from.y) ||
            isInf(from.z)) {
            continue;
        }
        const Float4 &to = request->to;
        if (isNan(to.x) || isNan(to.y) || isNan(to.z) || isInf(to.x) || isInf(to.y) ||
            isInf(to.z)) {
            continue;
        }
        const int index = self->array418.size();
        new (self->array418.append()) hknpRayCastQuery;
        hknpRayCastQuery &query = self->array418.at(index);
        query.ray.setEndPoints(loadXYZ_0(&from.x), loadXYZ_0(&to.x));
        query.filter = world->modifierManager->collisionFilter;
        query.flags = flags;
        query.filterData.collisionFilterInfo = argument->filterInfo;
        query.filterData.userData = reinterpret_cast<u64>(request);
    }
}
