/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_object0134b370.h"

/* derived names: the navigation mesh FUN_00912740 searches (leaf_00441580.cpp
 * names it with the other query class) */
struct Mesh00912740; /* derived name */

void FUN_00912740(Mesh00912740 *mesh, Object0134b370 *query); /* derived name */

/* derived names: the object at +0x128 of the holder, a point at +0x30 */
struct Target0031d620 { /* derived name */
    u8 unknown0[0x30];
    Float4A point30; /* +0x30 */
};

/* derived names: the holder of the type D_5829020 points to
 * (tlg_game_command003e4440.h's Holder003e4440) as FUN_0031d620 reads it:
 * its point at +0x50, the mesh at +0x118, the target at +0x128, the block
 * at +0x320 the query keeps, and its guide path at +0x688 */
class Walker0031d620 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x2c];
    Float4A point50; /* +0x50 */
    u8 unknown60[0xb8];
    Mesh00912740 *mesh; /* +0x118 */
    u8 unknown120[0x8];
    Target0031d620 *target; /* +0x128 */
    u8 unknown130[0x1f0];
    u8 unknown320[0x368];     /* +0x320 */
    Array01343a80<Vec4> path; /* +0x688 */
};

/* derived names: the script C function "Ai2MakeGuidePath" (FUN_002212a0's
 * registration): reads its first argument as an object of the type
 * D_5829020 points to; without one returns 0. Else a query from the
 * holder's point to its target's is handed to the mesh, and the points it
 * found, when there are any, become the holder's guide path: the query's
 * two ends alone when its ints at +0xf0 and +0xf4 are equal, else every
 * point. Returns 1. */
// NONMATCHING: in a probe with leaf_0134b370.cpp, leaf_00ebf3f0.cpp and
// func_00503fb0.cpp (the query's destructor and its block release held in
// line, as the base does) 879 bytes for 893, every block the base's in its
// order; left: the base keeps the first point's address in r15 (`lea r15,
// [rbp-0x140]` before the growth, five registers saved, frame 0x158) where
// this build forms it at the copy (four saved, frame 0x160). 4 compiles.
int FUN_0031d620(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_5829020))
        return 0;
    Walker0031d620 *walker = static_cast<Walker0031d620 *>(object);
    Object0134b370 query(walker->point50, walker->target->point30, 0);
    query.setPointer(walker->unknown320);
    FUN_00912740(walker->mesh, &query);
    if (query.points().size()) {
        if (query.unknownF0Value() == query.unknownF4Value()) {
            walker->path.removeAll();
            walker->path.push(query.first());
            walker->path.push(query.second());
        } else {
            walker->path = query.points();
        }
    }
    return 1;
}
