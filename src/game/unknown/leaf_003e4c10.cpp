/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_mesh00912740.h"

/* derived names: the point raised by `up`, moved to what the navigation
 * mesh finds near it: the point of a search within `radius` with every
 * area's cost 1 (the query's +0x30 set), else of a second within `-depth`;
 * each found point raised by `up` again. Unchanged when neither finds one.
 * Called by FUN_003af570 and FUN_00a78c70. */
// NONMATCHING: 104/127 at the base's 737 bytes (round 1603S, single-unit mini; 4 compiles): only the
// entry block's order of the result's four stores. The base puts them among the query's (x after the
// query's x, y and z after its radius, w after its zeros); written after the query is built they come
// last before the call, written before it (or between the filter and the query) they come first. The
// two queries in one scope give the base's frame (two slots each, 0x308); in a block of its own the
// first query's slots are shared with the second's (0x198). Round 1609S (1 compile): the result
// assigned before the query's +0x30 flag gives 105/127, the flag last as the base has it; the four
// result stores still sit together after the query's zeros (the base spreads them among the query's).
void FUN_003e4c10(Float4 *result, Mesh00912740 *mesh, const Float4 &point, float radius,
                  float depth, float up) /* derived name */
{
    Float4 at(point.x, point.y + up, point.z, point.w);
    Filter00b36600 filter;
    Object016c7458 query(at, radius, &filter);
    *result = at;
    query.unknown30 = 1;
    FUN_00912740(mesh, &query);
    if (query.unknown38) {
        *result =
            Float4(query.unknown40.x, query.unknown40.y + up, query.unknown40.z, query.unknown40.w);
        return;
    }
    Filter00b36600 deeper;
    Object016c7458 below(at, -depth, &deeper);
    FUN_00912740(mesh, &below);
    if (below.unknown38)
        at =
            Float4(below.unknown40.x, below.unknown40.y + up, below.unknown40.z, below.unknown40.w);
    *result = at;
}
