/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_mesh00912740.h"
#include "tlg_game_object016b2930.h"
#include "tlg_hks_string.h"
#include "tlg_lua_bindings.h"

/* the keys of the table (lengths from the calls: 5, 3 and 6) */
extern const char D_15a77e4[6]; /* derived name */
extern const char D_14b26b3[4]; /* derived name */
extern const char D_15a58e3[7]; /* derived name */

/* derived names: a script C function: its first argument an Ai2Ext (the
 * type D_5829020 points to) with a navigation mesh, then a point and three
 * numbers: a radius, a depth and a height. The mesh is searched within the
 * radius of the point (every area's cost 1, the query's +0x30 set), else
 * within -depth of the point raised by the height; the point found, raised
 * by the height, or the point itself when neither found one, goes in a table
 * with 1 or 0 and the search's int at +0x54 (FUN_003e4c10's searches with
 * the second's result kept). Returns 1, or 0 without the object or its
 * mesh. The point is copied out of the reader's slot (the base keeps its
 * lanes in r15/r14 across both searches, 0xa77d40). */
// NONMATCHING: 159/265 single unit, 1498 bytes for 1510 (round 1864E, 4 compiles). Every block is the
// base's to the else arm. Left: the base loads the height once at the top of the else arm (0xa77e97),
// spills it (0xa77ee8, rbp-0x3fc) and reuses that value after the second search (0xa77fae); here the
// height is reloaded from the reader's slot after the call (its address escaped to FUN_00c8d380), and
// the register assignment of the found flag / the int follows. Lead: an SSA copy of the height in the
// else arm's source (the arm written as an inlined function taking the height by value?), not found.
// Round 1866E: the point and the three floats read through header inlines returning the value: 45/265,
// 1503 bytes; the frame is 0x358 for the base's 0x3d8 (the inlined readers' slots shared), so the base's
// readers are the function's own locals.
int FUN_00a77b30(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOfInLine(D_5829020))
        return 0;
    Mesh00912740 *mesh = static_cast<Object016b2930 *>(object)->navmesh.get();
    if (!mesh)
        return 0;
    Float4A read;
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c8edb0(&second, &read);
    float radius = 0.0f;
    ArgumentReader00c8c290 third(state, 2);
    FUN_00c8d380(&third, &radius);
    float depth = 0.0f;
    ArgumentReader00c8c290 fourth(state, 3);
    FUN_00c8d380(&fourth, &depth);
    float up = 0.0f;
    ArgumentReader00c8c290 fifth(state, 4);
    FUN_00c8d380(&fifth, &up);
    const Float4A point(read);

    int found;
    Float4A at;
    int value;
    Filter00b36600 filter;
    Object016c7458 query(point, radius, &filter);
    query.unknown30 = 1;
    FUN_00912740(mesh, &query);
    if (query.unknown38) {
        found = 1;
        at = Float4A(query.unknown40.x, up + query.unknown40.y, query.unknown40.z,
                     query.unknown40.w);
        value = query.unknown54;
    } else {
        Filter00b36600 deeper;
        Object016c7458 below(Float4A(point.x, up + point.y, point.z, point.w), -depth, &deeper);
        FUN_00912740(mesh, &below);
        value = below.unknown54;
        if (below.unknown38) {
            found = 1;
            at = Float4A(below.unknown40.x, up + below.unknown40.y, below.unknown40.z,
                         below.unknown40.w);
        } else {
            found = 0;
            at = point;
        }
    }

    FUN_00d91880(state, 0, 0);
    FUN_013aacc0(state, D_15a77e4, sizeof D_15a77e4 - 1);
    pushNumber(state, found);
    setTable(state);
    FUN_013aacc0(state, D_14b26b3, sizeof D_14b26b3 - 1);
    FUN_00c8aa70(state, &at);
    setTable(state);
    FUN_013aacc0(state, D_15a58e3, sizeof D_15a58e3 - 1);
    pushNumber(state, value);
    setTable(state);
    return 1;
}
