/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_curve00517a50.h"
#include "tlg_game_float4a_sums.h"
#include "tlg_game_object00774560.h"
#include "tlg_game_object0134a810.h"
#include "tlg_game_object016b2930.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"
#include "tlg_lua_bindings.h"

/* the four keys of the result */
extern const char D_15a58ea[4];
extern const char D_15a595a[8];
extern const char D_15a58ee[7];
extern const char D_1568556[10];

/* derived names: a script C function (its name not traced): for an Ai2Ext
 * (first argument), its navigation mesh (+0x118) is asked along the segment
 * between the second and the third arguments (a kind-2 request, 0.2 at
 * +0x54); a table is pushed with "hit" (0 only when nothing was found and
 * both +0x70 and +0x90 are set), "hitTime", "hitPos" (the point at that time
 * along the segment, the start when nothing was found) and "hitNormal".
 * Returns 1, or 0 without an Ai2Ext. */
int FUN_003e5440(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_5829020))
        return 0;
    Object016b2930 *ai = static_cast<Object016b2930 *>(object);
    Float4A from(0.0f, 0.0f, 0.0f, 0.0f);
    Float4A to(0.0f, 0.0f, 0.0f, 0.0f);
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c8edb0(&second, &from);
    ArgumentReader00c8c290 third(state, 2);
    FUN_00c8edb0(&third, &to);
    Object016c7368 request(from, to);
    request.unknown54 = 0.2f;
    FUN_00912740(ai->navmesh.get(), &request);
    FUN_00d91880(state, 0, 0);
    FUN_013aacc0(state, D_15a58ea, 3);
    pushNumber(state,
               request.found || request.unknown70 == 0 || request.unknown90 == 0 ? 1.0f : 0.0f);
    setTable(state);
    FUN_013aacc0(state, D_15a595a, 7);
    pushNumber(state, request.hitTime);
    setTable(state);
    /* the statement stands here and not in a helper: the start is first in the three sums (0x3e5783,
     * 0x3e578b, 0x3e578f) */
    const Float4A position = request.found ? from + request.hitTime * (to - from) : from;
    FUN_013aacc0(state, D_15a58ee, 6);
    FUN_00c8aa70(state, &position);
    setTable(state);
    FUN_013aacc0(state, D_1568556, 9);
    FUN_00c8aa70(state, &request.hitNormal);
    setTable(state);
    return 1;
}
