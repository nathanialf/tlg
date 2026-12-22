/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_argumentreader00c8c290.h"
#include "tlg_game_object016a8430.h"
#include "tlg_game_object016a8830.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"
#include "tlg_lua_bindings.h"
#include "tlg_libc.h"
#include "tlg_math.h"

extern Type00503fb0 *D_57ce900; /* derived name: the condor's path's type ("CondorCmnPath") */

static const float EPSILON = 1e-5f; /* derived name */

/* derived names: the script C function "CondorCmnPathPathWalkApproachFinish"
 * (round 1854C's reading): reads a condor (the type D_57cc6c8 points to)
 * and its path (D_57ce900) through FUN_00c8c290; without both, returns 1
 * having pushed nothing. Else pushes a table of "finish": 1 when the path
 * has two points or more, the condor stands within 1.5 of the first on the
 * ground (x and z) and its heading is within 30 degrees of the first
 * segment's direction on the ground, else 0. */
// NONMATCHING: 163/166 in a mini with func_00503fb0.cpp (731 bytes for 731; four compiles). Left:
// the cosine's two products and their sum take their operands the other way round (base 0x350afd:
// `vmulss xmm0, xmm0, xmm2` the segment's x times the heading's, then `vaddss xmm0, xmm0, xmm1`
// with the x term first; here the heading's first and the z term first). Writing each component
// scaled put the two scales where the base has them (the dot times the heading's scale, then
// the segment's, 0x350b19); the dot written heading first or segment first gives the same.
int FUN_003508f0(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    Object016b9108 *other = 0;
    ArgumentReader00c8c290 reader(state);
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c8c290(&reader, &object);
    FUN_00c8c290(&second, &other);
    if (!object || !object->isKindOf(D_57cc6c8) || !other || !other->isKindOf(D_57ce900))
        return 1;
    Object016a8430 *condor = static_cast<Object016a8430 *>(object);
    Object016a8830 *path = static_cast<Object016a8830 *>(other);
    float finish = 0.0f;
    if (path->points.size() >= 2) {
        const Float4A &first = path->points[0];
        const Float4A &next = path->points[1];
        const float px = first.x - condor->pos.x;
        const float pz = first.z - condor->pos.z;
        if (sqrtf(px * px + pz * pz) <= 1.5f) {
            const Float4A &dir = condor->dirXZ;
            const float dirSquared = dir.x * dir.x + dir.y * dir.y + dir.z * dir.z;
            float dirScale = 0.0f;
            if (dirSquared - EPSILON * EPSILON > 0.0f)
                dirScale = 1.0f / sqrtf(dirSquared);
            const float sx = next.x - first.x;
            const float sz = next.z - first.z;
            const float segmentSquared = sx * sx + sz * sz;
            float segmentScale = 0.0f;
            if (segmentSquared - EPSILON * EPSILON > 0.0f)
                segmentScale = 1.0f / sqrtf(segmentSquared);
            const float cosine =
                sx * segmentScale * (dir.x * dirScale) + sz * segmentScale * (dir.z * dirScale);
            const float angle =
                acosf(cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f)) * 57.295776f;
            finish = angle <= 30.0f ? 1.0f : 0.0f;
        }
    }
    FUN_00d91880(state, 0, 0);
    pushString(state, "finish");
    pushNumber(state, finish);
    setTable(state);
    return 1;
}
