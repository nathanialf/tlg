/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_mesh00912740.h"
#include "tlg_hks_string.h"
#include "tlg_lua_bindings.h"

extern const Type00503fb0 *D_581fe00; /* derived name: the navigation mesh's type */

/* the keys of the table (lengths from the calls: 3 and 5) */
extern const char D_14b26b3[4]; /* derived name */
extern const char D_15a77e4[6]; /* derived name */

/* derived names: a script C function: its first argument a navigation mesh
 * (the type D_581fe00 points to), then a point and two numbers: a radius and
 * a depth. The mesh is searched within the radius of the point (every area's
 * cost 1, the query's +0x30 set), else within -depth of it; the point found,
 * or the point itself when neither found one, goes in a table with 1 or 0
 * (FUN_00a77b30's searches over the mesh itself, without its height and the
 * search's int). Returns 1, or 0 without the mesh. */
// NONMATCHING: 180/213, 1,217 of 1,208 bytes (r930): the mesh stays in r14, where the base spills it
// (0x3e6104) and keeps the second half of the point in r14 (0x3e61e4); the same instructions otherwise.
int FUN_003e6030(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOfInLine(D_581fe00))
        return 0;
    Mesh00912740 *mesh = static_cast<Mesh00912740 *>(object);
    Float4A read;
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c8edb0(&second, &read);
    float radius = 0.0f;
    float depth = 0.0f;
    ArgumentReader00c8c290 third(state, 2);
    FUN_00c8d380(&third, &radius);
    ArgumentReader00c8c290 fourth(state, 3);
    FUN_00c8d380(&fourth, &depth);
    const Float4A point(read);

    int found;
    Float4A at;
    Filter00b36600 filter;
    Object016c7458 query(point, radius, &filter);
    query.unknown30 = 1;
    FUN_00912740(mesh, &query);
    if (query.unknown38) {
        found = 1;
        at = query.unknown40;
    } else {
        Filter00b36600 deeper;
        Object016c7458 below(point, -depth, &deeper);
        FUN_00912740(mesh, &below);
        if (below.unknown38) {
            found = 1;
            at = below.unknown40;
        } else {
            found = 0;
            at = point;
        }
    }

    FUN_00d91880(state, 0, 0);
    FUN_013aacc0(state, D_14b26b3, sizeof D_14b26b3 - 1);
    FUN_00c8aa70(state, &at);
    setTable(state);
    FUN_013aacc0(state, D_15a77e4, sizeof D_15a77e4 - 1);
    pushNumber(state, found);
    setTable(state);
    return 1;
}
