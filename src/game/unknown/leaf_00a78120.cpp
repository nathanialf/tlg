/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_curve00517a50.h"
#include "tlg_game_float4a_sums.h"
#include "tlg_game_object00774560.h"
#include "tlg_game_object0134a810.h"
#include "tlg_game_object016b2930.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"
#include "tlg_lua_bindings.h"

/* the two keys of the result */
extern const char D_15a58ea[4];
extern const char D_15a58ee[7];

/* derived names: a script C function of Ai2Ext (its name not traced): for
 * an Ai2Ext (first argument) with a navigation mesh, the mesh is asked along
 * the segment between the second and the third arguments (a kind-2
 * request); a table is pushed with "hit" (0 only when nothing was found and
 * both +0x70 and +0x90 are set) and "hitPos" (the point at the answer's time
 * along the segment, zero when nothing was found); while debugDisp's bit 1
 * is set the segment's end, the answer and the point are kept for the
 * display. Returns 1, or 0 without an Ai2Ext or a mesh. */
int FUN_00a78120(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_5829020))
        return 0;
    Object016b2930 *ai = static_cast<Object016b2930 *>(object);
    if (!ai->navmesh.get())
        return 0;
    Float4A from;
    Float4A to;
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c8edb0(&second, &from);
    ArgumentReader00c8c290 third(state, 2);
    FUN_00c8edb0(&third, &to);
    FUN_00d91880(state, 0, 0);
    Object016c7368 request(from, to);
    FUN_00912740(ai->navmesh.get(), &request);
    FUN_013aacc0(state, D_15a58ea, 3);
    pushNumber(state,
               request.found || request.unknown70 == 0 || request.unknown90 == 0 ? 1.0f : 0.0f);
    setTable(state);
    /* the statement stands here and not in a helper: the start is first in the sums (0xa78404,
     * 0xa7841f) */
    const Float4A position =
        request.found ? from + request.hitTime * (to - from) : Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    FUN_013aacc0(state, D_15a58ee, 6);
    FUN_00c8aa70(state, &position);
    setTable(state);
    if (ai->debugDisp & 2) {
        DebugSegment00a78120 segment;
        segment.found = request.found;
        segment.end = to;
        segment.position = position;
        ai->debugSegments.pushOwned(segment);
    }
    return 1;
}
