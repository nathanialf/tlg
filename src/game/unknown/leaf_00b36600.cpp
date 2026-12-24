/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_debugtext.h"
#include "tlg_game_mesh00912740.h"
#include "tlg_game_object0134a810.h"
#include "tlg_game_object0134b370.h"
#include "tlg_game_object016b56c0.h"

extern Type00503fb0 *D_5832e28; /* derived name: the checker's type */
extern Type00503fb0 *D_581fe00; /* derived name: the navigation mesh's type (leaf_003e7120.cpp) */

/* derived names: the query of kind 13, the vtable at 0x16cee80 (named by
 * neither vtable file: its two slots are the shared empty destructor 0x1af750
 * and the shared deleting one 0x21a00; FUN_00b36600 stores it at 0xb368bf):
 * the geometry to draw into, a point and a mode, 0 to 3 */
class Object016cee80 : public Request00912740 /* derived name */
{
  public:
    Object016cee80(Pool016b56c0 *pool, const Float4 &point)
        : Request00912740(13), pool(pool), point(point), mode(0)
    {
    }

    virtual ~Object016cee80() {}

    Pool016b56c0 *pool; /* +0x10 */
    u8 unknown18[0x8];
    Float4 point; /* +0x20 */
    int mode;     /* +0x30 */
};

/* derived names: the script C function "NavmeshCheckerUpdate" (registered
 * by the checker's constructor, leaf_00b36db0.cpp): the checker the first
 * argument names (a name read through FUN_00c91140, the object of the
 * checker's type it names, when this thread may use it) gets its debug
 * geometry made when it has none, the "S" and "G" texts drawn at its two
 * nodes, and, with the navigation mesh its name at +0x238 names, the query
 * its mode chooses handed to the mesh (FUN_00912740): 0 a point near the
 * start ("failed to query" drawn at the checker when there is none), 1 the
 * line from the start to the goal, 2 the points within the radius, 3 a path
 * with the area costs, 4 to 7 the mesh drawn into the geometry. Returns 1. */
// NONMATCHING: the queries' points are plain data moved whole, as the base's (0xb3695c, 0xb369ed,
// 0xb36a8c, 0xb36bd2). Left: the two texts' points, which the base also moves whole into the
// aligned temporary at -0x150 (0xb367d0, 0xb36828) where Float4's constructor goes lane by lane;
// the hit's, the same (0xb36993); the checker's own +0x120 passed to "failed to query" without a
// copy; the arrays' release (FUN_00ebf3f0) in line; +0x70 of the first query read after the hit's
// text (0xb369d2: `mov eax, [rbp-0xe0]; test eax, eax`, its result unused)
int FUN_00b36600(lua_State *state) /* derived name */
{
    Name name;
    ArgumentReader00c8c290 reader(state);
    FUN_00c91140(&reader, &name);
    if (Object016b56c0 *checker = findNamed<Object016b56c0>(name, D_5832e28)) {
        Mesh00912740 *navmesh =
            static_cast<Mesh00912740 *>(findNamed<Object016b9108>(checker->navmesh, D_581fe00));
        if (!checker->pool.get()) {
            FUN_002054d0(reinterpret_cast<AtomicRef0045c470<Object016b9108> *>(&checker->pool),
                         checker, 0);
            checker->pool.get()->flags &= ~2;
        }
        checker->pool.get()->resetLayer();
        if (checker->pool.get() && checker->start.get()) {
            const Float4A &at = checker->start.get()->unknown120;
            FUN_00205720(Float4(at.x, at.y, at.z, at.w), TextStyle00205810(0x70ff0000, 1.0f), 0,
                         "S");
        }
        if (checker->pool.get() && checker->goal.get()) {
            const Float4A &at = checker->goal.get()->unknown120;
            FUN_00205720(Float4(at.x, at.y, at.z, at.w), TextStyle00205810(0x70ff0000, 1.0f), 0,
                         "G");
        }
        switch (checker->mode) {
        case 0:
            if (navmesh) {
                const Float4Data start = checker->start.get()->unknown120;
                Object0134a810 query(start, checker->extents[0], 0);
                query.unknown38 = 1;
                FUN_00912740(navmesh, &query);
                if (!query.unknown44Value()) {
                    const Float4A &at = checker->unknown120;
                    FUN_00205720(Float4(at.x, at.y, at.z, at.w),
                                 TextStyle00205810(0xaaffffff, 1.0f), 0, "failed to query");
                } else {
                    FUN_00205720(Float4(query.hit), TextStyle00205810(0xaaffffff, 1.0f), 0, "");
                }
            }
            break;
        case 1: {
            const Float4Data start = checker->start.get()->unknown120;
            const Float4Data goal = checker->goal.get()->unknown120;
            Object016c7368 query(start, goal);
            FUN_00912740(navmesh, &query);
            break;
        }
        case 2:
            if (navmesh) {
                const Float4Data start = checker->start.get()->unknown120;
                Filter00b36600 filter;
                Object016c7458 query(Float4A(start), checker->radius, &filter);
                query.unknown30 = checker->unknown260;
                FUN_00912740(navmesh, &query);
            }
            break;
        case 3:
            if (navmesh) {
                const Float4Data start = checker->start.get()->unknown120;
                const Float4Data goal = checker->goal.get()->unknown120;
                Object0134b370 query(start, goal, 0);
                Filter00b36600 filter;
                query.unknown50 = checker->extents[0];
                query.unknown60 = checker->extents[1];
                query.setPointer(&filter);
                const int area = checker->area;
                filter.costs[area & 63] = checker->areaCost;
                if (area)
                    query.unknown38 |= u64(1) << (area & 63);
                query.unknown40 = checker->unknown258;
                FUN_00912740(navmesh, &query);
            }
            break;
        case 4:
        case 5:
        case 6:
        case 7:
            if (navmesh && checker->pool.get()) {
                const Float4A &at = checker->start.get()->unknown120;
                Object016cee80 query(checker->pool.get(), Float4(at.x, at.y, at.z, at.w));
                switch (checker->mode) {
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
                FUN_00912740(navmesh, &query);
            }
            break;
        }
    }
    return 1;
}
