/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_hit00ea2e80.h"
#include "tlg_game_object00eb2af0.h"
#include "tlg_game_object016be490.h"
#include "tlg_math.h"

/* derived names: a float's class from its bits, as leaf_00ea1330.cpp tests
 * its requests' points */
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

/* derived names: a request for the resources of the bodies in a box: the
 * box's corners, the filter information (none for no query) and the
 * resources found, an array with its lock (the lock's word at +0x3c taken
 * around each append, 0xe9bd20 to 0xe9be7b) */
struct BoxRequest00e9b9e0 {                            /* derived name */
    Float4 min;                                        /* +0x0 */
    Float4 max;                                        /* +0x10 */
    u32 filterInfo;                                    /* +0x20 */
    u32 unknown24;                                     /* +0x24: not traced */
    Array01343a80<const Resource00ea30f0 *> resources; /* +0x28 */
};

/* derived names: the resources of the bodies of the object's world in the
 * request's box: the request's array emptied, then, for a request with
 * filter information, a world and a box of finite corners, the world's
 * bodies in the box queried (FUN_00035fe0) and the resource of each body's
 * user data appended under the array's lock */
void FUN_00e9b9e0(Object016be490 *self, BoxRequest00e9b9e0 *request) /* derived name */
{
    request->resources.clear();
    if (request->filterInfo == 0 || self->unknown268 == 0) {
        return;
    }
    hknpWorld *world = self->unknown268->world;
    if (world == 0) {
        return;
    }
    const Float4 &min = request->min;
    if (isNan(min.x) || isNan(min.y) || isNan(min.z) || isInf(min.x) || isInf(min.y) ||
        isInf(min.z)) {
        return;
    }
    const Float4 &max = request->max;
    if (isNan(max.x) || isNan(max.y) || isNan(max.z) || isInf(max.x) || isInf(max.y) ||
        isInf(max.z)) {
        return;
    }
    hknpAabbQuery query;
    query.aabb.min = loadXYZ_0(&min.x);
    query.aabb.max = loadXYZ_0(&max.x);
    query.filter = world->modifierManager->collisionFilter;
    query.filterData.collisionFilterInfo = request->filterInfo;
    hkArray<int> bodyIds;
    world->FUN_00035fe0(query, bodyIds);
    const unsigned count = bodyIds.getSize();
    for (unsigned i = 0; i < count; ++i) {
        const Holder00ea30f0 *holder = reinterpret_cast<const Holder00ea30f0 *>(
            world->bodyManager.bodies[bodyIds[i]].userData);
        if (holder && holder->resource) {
            request->resources.lock.lock();
            request->resources.push(holder->resource);
            request->resources.lock.unlock();
        }
    }
}
