/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_mesh00912740.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134b370.h"
#include "tlg_hks.h"
#include "tlg_lua_bindings.h"
#include "tlg_simd.h"

extern Type00503fb0 *D_581fe00; /* derived name: the navigation mesh's type (leaf_003e7120.cpp) */
extern Type00503fb0 *D_5939080; /* derived name: the node's type (func_003f6c20.cpp) */

/* derived name: the Name its argument's string makes (interned), the
 * string read through FUN_00e81bd0 (func_008ed750.cpp, leaf_008d3430.cpp): the
 * three strings share one place in the frame (0x910e1c, 0x910f0e, 0x910ffd) */
static inline Name argumentName(lua_State *state, int argument)
{
    HashedString string(state, argument);
    return Name(string);
}

/* derived names: the script C function registered as "Navmesh_FindPath" (0x1ddbae to 0x1ddbc7),
 * its arguments called navmeshObj, fromObj and toObj there: the path on a navigation mesh from one
 * node to another, each of the three found by the name an argument's string makes: pushes a table
 * of the path's points under 1, 2, ... and returns 1; without three arguments nothing is pushed
 * and it returns 0. What the names find is not tested (0x9110ee). The C function's own name is
 * unknown. */
/* NONMATCHING: 1107 of 1094 bytes, 212 of 278 instructions aligned. Open: FUN_00c8aa70 is
 * handed the array's element itself in the base (0x91116e, 0x911175), a copy of it here: the
 * path's points are an array of Vec4 (tlg_game_object0134b370.h) and the callee takes a
 * Float4A. */
int FUN_00910de0(lua_State *state) /* derived name */
{
    const int arguments = ((char *)state->top - (char *)state->base) / sizeof(HksObject);
    if (arguments != 3)
        return 0;
    Mesh00912740 *mesh = findNamed<Mesh00912740>(argumentName(state, 1), D_581fe00);
    const Object016b85e0 *from = findNamed<Object016b85e0>(argumentName(state, 2), D_5939080);
    const Object016b85e0 *to = findNamed<Object016b85e0>(argumentName(state, 3), D_5939080);
    Object0134b370 path(from->unknown120, to->unknown120, 0);
    FUN_00912740(mesh, &path);
    const int count = path.points().size();
    FUN_00d91880(state, count, 0);
    for (int i = 0; i < count; ++i) {
        pushNumber(state, i + 1);
        const Vector4 &point = path.points().at(i);
        const Float4A place(lane(point.v, 0), lane(point.v, 1), lane(point.v, 2), lane(point.v, 3));
        FUN_00c8aa70(state, &place);
        setTable(state);
    }
    return 1;
}
