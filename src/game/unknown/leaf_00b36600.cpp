/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_debugtext.h"
#include "tlg_game_object0134a810.h"
#include "tlg_game_object0134b370.h"
#include "tlg_game_object016b56c0.h"

extern Type00503fb0 *D_5832e28; /* derived name: the checker's type */
extern Type00503fb0 *D_581fe00; /* derived name: the navigation mesh's type (leaf_003e7120.cpp) */

/* derived name: the queries below are handed over by address, each its own
 * class over the kind at +0x8 (leaf_011b66e0.cpp) */
void FUN_00912740(Object016b9108 *navmesh, void *request); /* derived name */

/* derived names: the costs of the 64 areas of a navigation mesh, 1 each,
 * and a mask of the first 16 (one 16-byte store of (0xffff, 0) at 0xb36a9e,
 * the costs eight 32-byte stores of 1.0f) */
struct Filter00b36600 { /* derived name */

    Filter00b36600() : mask(0xffff), unknown108(0)
    {
        for (int i = 0; i < 64; ++i)
            costs[i] = 1.0f;
    }

    float costs[64]; /* +0x0 */
    u64 mask;        /* +0x100 */
    u64 unknown108;  /* +0x108 */
};

/* derived names: the query of kind 3, the vtable at 0x16c7458
 * (config/vtables.derived.base.txt), whose two slots are the shared empty
 * destructor and the shared deleting one: a point, a radius and the area
 * costs, the rest zero (0xb36ae0 to 0xb36b3d) */
class Object016c7458 : public Base0134a810 /* derived name */
{
  public:
    Object016c7458(const Float4A &point, float radius, const Filter00b36600 *filter)
        : Base0134a810(3), point(point), radius(radius), filter(filter), unknown30(0), unknown34(0),
          unknown38(0), unknown40(0.0f, 0.0f, 0.0f, 0.0f), unknown50(0)
    {
    }

    virtual ~Object016c7458() {}

    Float4A point;                /* +0x10 */
    float radius;                 /* +0x20 */
    const Filter00b36600 *filter; /* +0x28 */
    int unknown30;                /* +0x30 */
    int unknown34;                /* +0x34 */
    int unknown38;                /* +0x38 */
    Float4A unknown40;            /* +0x40 */
    void *unknown50;              /* +0x50 */
};

/* derived names: the query of kind 13, the vtable at 0x16cee80 (named by
 * neither vtable file: its two slots are the shared empty destructor 0x1af750
 * and the shared deleting one 0x21a00; FUN_00b36600 stores it at 0xb368bf):
 * the geometry to draw into, a point and a mode, 0 to 3 */
class Object016cee80 : public Base0134a810 /* derived name */
{
  public:
    Object016cee80(Pool016b56c0 *pool, const Float4 &point)
        : Base0134a810(13), pool(pool), point(point), mode(0)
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
// NONMATCHING: in a mini with func_00503fb0.cpp, leaf_0134a810.cpp and leaf_0134b370.cpp
// 2172 bytes for 1958, the switch and its five queries in the base's order and frame
// places; the base moves every point whole (the nodes' +0x120 read `vmovups` into an
// aligned temporary, as an unaligned trivially copied 16 bytes would be) where the Float4
// and Float4A copies here go lane by lane, passes the checker's own +0x120 to "failed to
// query" without a copy, has the arrays' release (FUN_00ebf3f0) in line and reads +0x70 of
// the kind-1 query after the hit's text (`mov eax, [rbp-0xe0]; test eax, eax` at 0xb369d2,
// its result unused). Round 1524D, 2 compiles
int FUN_00b36600(lua_State *state) /* derived name */
{
    Name name;
    ArgumentReader00c8c290 reader(state);
    FUN_00c91140(&reader, &name);
    if (Object016b56c0 *checker = findNamed<Object016b56c0>(name, D_5832e28)) {
        Object016b9108 *navmesh = findNamed<Object016b9108>(checker->navmesh, D_581fe00);
        if (!checker->pool.get()) {
            FUN_002054d0(reinterpret_cast<AtomicRef0045c470<Object016b9108> *>(&checker->pool),
                         checker, 0);
            checker->pool.get()->unknown100 &= ~2;
        }
        checker->pool.get()->resetUnknown48();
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
                const Float4A start = checker->start.get()->unknown120;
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
            Object016c7368 query(checker->start.get()->unknown120, checker->goal.get()->unknown120);
            FUN_00912740(navmesh, &query);
            break;
        }
        case 2:
            if (navmesh) {
                Filter00b36600 filter;
                Object016c7458 query(checker->start.get()->unknown120, checker->radius, &filter);
                query.unknown30 = checker->unknown260;
                FUN_00912740(navmesh, &query);
            }
            break;
        case 3:
            if (navmesh) {
                const Float4A start = checker->start.get()->unknown120;
                const Float4A goal = checker->goal.get()->unknown120;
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
