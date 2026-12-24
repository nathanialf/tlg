/* src/include/tlg_game_object016b56c0.h: the navigation mesh checker, the
 * class whose vtable is at 0x16b56c0 (game region; docs/TARGETS.md). The
 * checker's own fields carry their registered names; the other names are
 * derived. */
#ifndef TLG_GAME_OBJECT016B56C0_H
#define TLG_GAME_OBJECT016B56C0_H

#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_mesh00912740.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object013d35e0.h"
#include "tlg_game_object016b85e0.h"

struct lua_State;

/* derived name: the "DebugGeometry" the checker's update draws into
 * (FUN_002054d0 makes it, 0xb36784); nothing of it is traced but its base */
class Pool016b56c0 : public Object016a76f8 /* derived name */
{
};

/* derived names: the class whose vtable is at 0x16b56c0
 * (config/vtables.derived.base.txt; its constructor FUN_00b36290 stores it),
 * derived from Object016b85e0, the object behind the script function
 * "NavmeshCheckerUpdate" (FUN_00b36600). Its complete destructor FUN_00b36db0
 * hands each node its references at +0x240 and +0x248 hold to FUN_00c57220
 * and empties the reference, closes the pool the reference at +0x268 holds
 * and empties that one either way (the null test jumps to the exchange),
 * then the members go last first (the three references, the Name at +0x238)
 * and the base's destructor 0xc55550 runs as a tail call; FUN_00b371f0, slot
 * 1, is the deleting one (leaf_00b36db0.cpp). The type is registered as
 * "NavmeshChecker" (0x90cd1e), and the fields from +0x238 to +0x23c and from
 * +0x250 on but the pool are named as registered there. */
class Object016b56c0 : public Object016b85e0 /* derived name */
{
  public:
    explicit Object016b56c0(const Name &name);
    virtual ~Object016b56c0();

    /* derived names, these three: the update's work (leaf_00b36600.cpp), one
     * called by the other, each in line in its one caller, so none has an
     * address. Shown by the script function FUN_00b36600: the frame, where a
     * function's slots stand ahead of its caller's (the point found and the
     * two texts of queryPoint(), then the start and the goal of query(),
     * then the "S" and "G" texts of update(), the script's name last, -0x260
     * to -0x2c8); and the zero of the query's +0x30 dropped with a read of
     * the checker behind it (0xb36b18, 0xb36b36), which needs the checker to
     * be a parameter: no local can be what a parameter points to. Inferred:
     * that they are members, and which statements ahead of a call belong to
     * the caller */
    void update();
    void query(Mesh00912740 *mesh);
    void queryPoint(Mesh00912740 *mesh, const Float4Data &point);

    /* +0x238: the name of the navigation mesh the update queries (looked up
     * with the type D_581fe00 points to, 0xb3670a) */
    Name navmeshName;
    /* +0x23c: which query the update makes, 0 to 7 (the jump table at
     * 0x1558f6c); cleared with the name (0xb362e3) */
    int queryType;
    AtomicRef0045c470<Object016b85e0> start; /* +0x240: the "S" node */
    AtomicRef0045c470<Object016b85e0> goal;  /* +0x248: the "G" node */
    int areaId;                              /* +0x250: an area index, 0 to 63 (0xb36c97) */
    float areaCost;                          /* +0x254: 20.0f from the constructor */
    /* yfit and raycastVBack are registered with one type, neither the floats'
     * nor areaId's (the records at 0x90c66e and 0x90c96a) */
    int yfit;                 /* +0x258 */
    float raycastVUpperLimit; /* +0x25c: 3.0f from the constructor */
    int raycastVBack;         /* +0x260 */
    u8 unknown264[0x4];
    AtomicRef0045c470<Pool016b56c0> pool; /* +0x268 */
    /* +0x270: two extents, (0.3, 5, 0.3, 1) each, set after the nodes are
     * handed on (0xb3658a, one 32-byte constant), read whole by the update
     * (`vmovaps xmm0, [rsi+0x270]` at 0xb36c15) */
    Float4A inFromExtents;
    Float4A inToExtents; /* +0x280 */
};

/* 0x290 bytes (the factory FUN_00b36130's allocation) */
static_assert(sizeof(Object016b56c0) == 0x290, "Object016b56c0");

/* derived name: the script C function "NavmeshCheckerUpdate" (lea at
 * 0xb365c1 in the constructor), leaf_00b36600.cpp */
int FUN_00b36600(lua_State *state);

#endif
