/* src/include/tlg_game_object016b56c0.h: the navigation mesh checker, the
 * class whose vtable is at 0x16b56c0 (game region; docs/TARGETS.md). Every
 * name here is derived. */
#ifndef TLG_GAME_OBJECT016B56C0_H
#define TLG_GAME_OBJECT016B56C0_H

#include "tlg_types.h"
#include "tlg_math.h"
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
 * 1, is the deleting one (leaf_00b36db0.cpp). The fields are named from the
 * update's reads. */
class Object016b56c0 : public Object016b85e0 /* derived name */
{
  public:
    explicit Object016b56c0(const Name &name);
    virtual ~Object016b56c0();

    /* +0x238: the name of the navigation mesh the update queries (looked up
     * with the type D_581fe00 points to, 0xb3670a) */
    Name navmesh;
    /* +0x23c: which query the update makes, 0 to 7 (the jump table at
     * 0x1558f6c); cleared with the name (0xb362e3) */
    int mode;
    AtomicRef0045c470<Object016b85e0> start; /* +0x240: the "S" node */
    AtomicRef0045c470<Object016b85e0> goal;  /* +0x248: the "G" node */
    int area;                                /* +0x250: an area index, 0 to 63 (0xb36c97) */
    float areaCost;                          /* +0x254: 20.0f from the constructor */
    int unknown258;                          /* +0x258 */
    float radius;                            /* +0x25c: 3.0f from the constructor */
    int unknown260;                          /* +0x260 */
    u8 unknown264[0x4];
    AtomicRef0045c470<Pool016b56c0> pool; /* +0x268 */
    /* +0x270: two extents, (0.3, 5, 0.3, 1) each, set after the nodes are
     * handed on (0xb3658a, one 32-byte constant), read whole by the update
     * (`vmovaps xmm0, [rsi+0x270]` at 0xb36c15) */
    Float4A extents[2];
};

/* 0x290 bytes (the factory FUN_00b36130's allocation) */
static_assert(sizeof(Object016b56c0) == 0x290, "Object016b56c0");

/* derived name: the script C function "NavmeshCheckerUpdate" (lea at
 * 0xb365c1 in the constructor), leaf_00b36600.cpp */
int FUN_00b36600(lua_State *state);

#endif
