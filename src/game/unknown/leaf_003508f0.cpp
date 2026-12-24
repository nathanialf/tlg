/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_argumentreader00c8c290.h"
#include "tlg_game_object016a8430.h"
#include "tlg_game_object016a8830.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"
#include "tlg_lua_bindings.h"
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_game_unitdirection.h"

extern Type00503fb0 *D_57ce900; /* derived name: the condor's path's type ("CondorCmnPath") */

/* derived names: the script C function "CondorCmnPathPathWalkApproachFinish"
 * (round 1854C's reading): reads a condor (the type D_57cc6c8 points to)
 * and its path (D_57ce900) through FUN_00c8c290; without both, returns 1
 * having pushed nothing. Else pushes a table of "finish": 1 when the path
 * has two points or more, the condor stands within 1.5 of the first on the
 * ground (x and z) and its heading is within 30 degrees of the first
 * segment's direction on the ground, else 0. */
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
            const Float4A heading = unitDirection(condor->dirXZ);
            const Float4A segment =
                unitDirection(Float4A(next.x - first.x, 0.0f, next.z - first.z, 0.0f));
            const float cosine =
                heading.x * segment.x + heading.y * segment.y + heading.z * segment.z;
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
