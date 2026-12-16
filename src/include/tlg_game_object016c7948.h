/* src/include/tlg_game_object016c7948.h: the class whose vtable is at 0x16c7948
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C7948_H
#define TLG_GAME_OBJECT016C7948_H

#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016aea40.h"
#include "tlg_game_object016aeab0.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_type.h"

/* derived names: the class whose vtable is at 0x16c7948
 * (config/vtables.derived.base.txt), derived from Object016b85e0: the
 * constructors of the classes derived from it (FUN_00344a60, FUN_0035b770,
 * FUN_00510130, FUN_00510fa0, FUN_006743e0) call that class's constructor
 * 0xc55320 and store this vtable next, its own constructor inlined; its
 * complete destructor 0x8227e0 (its row named for it, D15) stores it, releases
 * the members at +0x258 to +0x290 and tail-calls the base's destructor
 * 0xc55550. Its data ends at +0x298, where Object016a89f8 keeps a Name
 * (leaf_0134de30.cpp); the base's 16-byte rows (`vmovaps [rbx+0x70]` in
 * 0xc55320) align the class. The fields at +0x250 to +0x288 are named by
 * the type's registration (the records before 0x826adf: "flags",
 * "PathNode", "PathEdge", "folder"). */
class Object016c7948 : public Object016b85e0 /* derived name */
{
  public:
    /* inlined into each derived constructor: the three types (the object's
     * own, read back from +0x18, and the node's and the edge's), the members,
     * then the slot at +0x290 filled (the 16-byte clear of +0x288 to +0x297
     * comes first) */
    Object016c7948(const Name &name)
        : Object016b85e0(name), graphType(type), nodeType(D_581b928), edgeType(D_581b930), flags(0),
          unknown28c(0)
    {
        FUN_002054d0(&held290, this, 0);
    }

    virtual ~Object016c7948();

    /* slot 10: the three types stored again (FUN_00344f60 in the class at
     * 0x16a8830); no body here (the slot is null in 0x16c7948), an empty one
     * (0x1af750) in the classes at 0x16c7608 and 0x16cb520 */
    virtual void setTypes() = 0; /* derived name */
    virtual void slot11();       /* derived name; FUN_00822e90 (leaf_008227e0.cpp) */
    virtual void slot12();       /* derived name; FUN_0134d6e0 (leaf_0134d6e0.cpp, a view) */
    virtual void slot13();       /* derived name; FUN_00823580, not traced */
    virtual void slot14();       /* derived name; FUN_008239d0, not traced */
    /* slot 15 (leaf_00823bb0.cpp): the edge at the index handed to
     * FUN_00822600, then taken out of PathEdge (slot 16, FUN_00823c90, runs
     * it on the edge it finds by name) */
    virtual void removeEdge(int index); /* derived name */

    /* the edge at an index of PathEdge (FUN_0034c810, in line) */
    Object016aeab0 *edge(int index) const /* derived name */
    {
        return PathEdge.at(index).get();
    }

  protected:
    /* +0x238, +0x240, +0x248: the types of the graph, its nodes and its
     * edges; each derived constructor stores its own three after this
     * constructor's */
    const Type00503fb0 *graphType; /* derived name */
    const Type00503fb0 *nodeType;  /* derived name */
    const Type00503fb0 *edgeType;  /* derived name */
    int flags;                     /* +0x250 */

  protected:
    /* +0x258 and +0x270: arrays of counted references to the graph's nodes
     * and edges (the classes of nodeType and edgeType); +0x288 a name, +0x290 a counted reference, released by the
     * destructor (leaf_008227e0.cpp, the class's key function, so that unit
     * emits the vtable) */
    Array01343a80<Ref00503fb0<Object016aea40>> PathNode;
    Array01343a80<Ref00503fb0<Object016aeab0>> PathEdge;

  protected:
    Name folder; /* +0x288 */

  private:
    int unknown28c; /* +0x28c: zero in the constructor */
    /* +0x290: the "DebugGeometry" FUN_002054d0 makes for the graph and
     * exchanges into it by compare-and-swap */
    AtomicRef0045c470<Object016b9108> held290;
};

#endif
