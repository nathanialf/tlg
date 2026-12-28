/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_debugtext.h"
#include "tlg_game_mesh00912740.h"
#include "tlg_game_object0134a810.h"
#include "tlg_game_object0134b370.h"
#include "tlg_game_object016b56c0.h"

extern Type00503fb0 *D_5832e28; /* derived name: the checker's type */
extern Type00503fb0 *D_581fe00; /* derived name: the navigation mesh's type (leaf_003e7120.cpp) */

/* derived names: the query of kind 13, the vtable at 0x16cee80
 * (config/vtables.derived.base.txt), whose two slots are the shared empty
 * destructor and the shared deleting one (FUN_00b36600 stores it, 0xb368bf):
 * the geometry to draw into, a point and a mode, 0 to 3 */
class Object016cee80 : public Request00912740 /* derived name */
{
  public:
    Object016cee80(Pool016b56c0 *pool, const Float4Data &point)
        : Request00912740(13), pool(pool), point(point), mode(0)
    {
    }

    virtual ~Object016cee80() {}

    Pool016b56c0 *pool; /* +0x10 */
    u8 unknown18[0x8];
    Float4 point; /* +0x20 */
    int mode;     /* +0x30 */
};

/* the point of the mesh nearest to a point (query type 0): drawn, or "failed to query" drawn at the
 * checker when there is none */
void Object016b56c0::queryPoint(Mesh00912740 *mesh, const Float4Data &point)
{
    Object0134a810 query(point, inFromExtents, 0);
    query.unknown38 = 1;
    FUN_00912740(mesh, &query);
    if (query.unknown44Value()) {
        Float4 at;
        at = query.hit.floats().unaligned();
        FUN_00205720(at, TextStyle00205810(0xaaffffff, 1.0f), 0, "");
        /* the polygon found, copied for a drawing that is empty in this build, as
         * "Ai2DrawPolygon"'s command copies its own (FUN_003e3e60): the base keeps the count's
         * read and its test (0xb369d2, 0xb369d8). Inferred: the copy, its size (the command's);
         * what drew it is not known */
        Float4A polygon[32];
        for (unsigned i = 0; i < query.points().size(); ++i)
            polygon[i] = query.points().begin()[i];
    } else {
        FUN_00205720(unknown120.unaligned(), TextStyle00205810(0xaaffffff, 1.0f), 0,
                     "failed to query");
    }
}

/* the query the type chooses, handed to the mesh */
void Object016b56c0::query(Mesh00912740 *mesh)
{
    const int type = queryType; /* read once for both switches (0xb3686d) */
    switch (type) {
    case 0:
        if (mesh) {
            const Float4Data from = start.get()->unknown120;
            queryPoint(mesh, from);
        }
        break;
    case 1: {
        const Float4Data from = start.get()->unknown120;
        const Float4Data to = goal.get()->unknown120;
        Object016c7368 query(from, to);
        FUN_00912740(mesh, &query);
        break;
    }
    case 2:
        if (mesh) {
            const Float4Data from = start.get()->unknown120;
            Filter00b36600 filter;
            Object016c7458 query(Float4A(from), raycastVUpperLimit, &filter);
            query.unknown30 = raycastVBack;
            FUN_00912740(mesh, &query);
        }
        break;
    case 3:
        if (mesh) {
            const Float4Data from = start.get()->unknown120;
            const Float4Data to = goal.get()->unknown120;
            Object0134b370 query(from, to, 0);
            query.unknown50 = inFromExtents;
            query.unknown60 = inToExtents;
            Filter00b36600 filter;
            /* the area's cost set, then the filter handed over: its address is kept in rdi
             * (0xb36c0e, 0xb36c8e), past the registers of the area, its index and its cost */
            const int area = areaId;
            filter.costs[area & 63] = areaCost;
            query.setPointer(&filter);
            if (area)
                query.unknown38 |= u64(1) << (area & 63);
            query.unknown40 = yfit;
            FUN_00912740(mesh, &query);
        }
        break;
    case 4:
    case 5:
    case 6:
    case 7:
        if (mesh && pool.get()) {
            Object016cee80 query(pool.get(), start.get()->unknown120);
            switch (type) {
            case 4:
                query.mode = 0;
                break;
            case 5:
                query.mode = 1;
                break;
            case 6:
                query.mode = 2;
                break;
            case 7:
                query.mode = 3;
                break;
            }
            FUN_00912740(mesh, &query);
        }
        break;
    }
}

/* the checker's debug geometry made when it has none, the "S" and "G" texts at its two nodes, then
 * the query */
void Object016b56c0::update()
{
    Mesh00912740 *navmesh =
        static_cast<Mesh00912740 *>(findNamed<Object016b9108>(navmeshName, D_581fe00));
    if (!pool.get()) {
        FUN_002054d0(reinterpret_cast<AtomicRef0045c470<Object016b9108> *>(&pool), this, 0);
        pool.get()->flags &= ~2;
    }
    pool.get()->resetLayer();
    if (pool.get() && start.get()) {
        Float4 at;
        at = start.get()->unknown120.unaligned();
        FUN_00205720(at, TextStyle00205810(0x70ff0000, 1.0f), 0, "S");
    }
    if (pool.get() && goal.get()) {
        Float4 at;
        at = goal.get()->unknown120.unaligned();
        FUN_00205720(at, TextStyle00205810(0x70ff0000, 1.0f), 0, "G");
    }
    query(navmesh);
}

/* derived names: the script C function "NavmeshCheckerUpdate" (registered
 * by the checker's constructor, leaf_00b36db0.cpp): the checker the first
 * argument names (a name read through FUN_00c91140, the object of the
 * checker's type it names, when this thread may use it) is updated: its debug
 * geometry made when it has none, the "S" and "G" texts drawn at its two
 * nodes, and, with the navigation mesh its name at +0x238 names, the query
 * its type chooses handed to the mesh (FUN_00912740): 0 a point near the
 * start, 1 the line from the start to the goal, 2 the points within the
 * radius, 3 a path with the area costs, 4 to 7 the mesh drawn into the
 * geometry. Returns 1. */
int FUN_00b36600(lua_State *state) /* derived name */
{
    Name name;
    ArgumentReader00c8c290 reader(state);
    FUN_00c91140(&reader, &name);
    if (Object016b56c0 *checker = findNamed<Object016b56c0>(name, D_5832e28))
        checker->update();
    return 1;
}
