/* src/include/tlg_game_object016c7948.h: the class whose vtable is at 0x16c7948
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C7948_H
#define TLG_GAME_OBJECT016C7948_H

#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object013d35e0.h"
#include "tlg_game_object016aea40.h"
#include "tlg_game_object016aeab0.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_type.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_string01331840.h"

/* derived name: the kind of pool the graph below refers to at +0x290;
 * nothing of it is traced but its base */
class Pool00822b10 : public Object016a76f8 /* derived name */
{
};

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
        pool290.make(this, 0);
    }

    virtual ~Object016c7948();

    /* slot 8 (FUN_00822af0, leaf_00822af0.cpp, in this vtable and in seven
     * derived ones): the graph put in the manager's array */
    virtual void slot8(); /* derived name */
    /* slot 10: the three types stored again (FUN_00344f60 in the class at
     * 0x16a8830); no body here (the slot is null in 0x16c7948), an empty one
     * (0x1af750) in the classes at 0x16c7608 and 0x16cb520 */
    virtual void setTypes() = 0; /* derived name */
    /* slot 11 (FUN_00822e90, leaf_008227e0.cpp): the pools' words reset; the
     * elapsed time is not read here (FUN_006749c0, the slot of 0x16ac180,
     * counts its timer down by it and keeps it in xmm0 to this call) */
    virtual void slot11(float elapsed); /* derived name */
    virtual void slot12();              /* derived name; FUN_0134d6e0 (leaf_0134d6e0.cpp, a view) */
    /* slot 13 (FUN_00823580): a new edge of edgeType between two nodes, put
     * under the graph's parent and in PathEdge, named as a new node is; the
     * edge's name, an empty text for two nodes of different parents */
    virtual const char *slot13(Object016aea40 *from, Object016aea40 *to); /* derived name */
    /* slot 14 (FUN_008239d0): an edge put in, named after the graph and the
     * count of its edges; the edge's name */
    virtual const char *slot14(Object016aeab0 *edge); /* derived name */
    /* slot 15 (leaf_00823bb0.cpp): the edge at the index handed to
     * FUN_00822600, then taken out of PathEdge */
    virtual void removeEdge(int index); /* derived name */
    /* slot 16 (FUN_00823c90): the first edge of a name taken out (slot 15);
     * 1 when there was one, else 0 */
    virtual int removeEdgeNamed(const char *string); /* derived name */

    /* a new node of nodeType put under the graph's parent and in PathNode at
     * a point, named after the graph with the first number, counted down from
     * the nodes there are, that names no object (leaf_008230d0.cpp); the
     * node's name */
    const char *FUN_008230d0(const Float4A *point); /* derived name */

    /* a node put in, named after the graph and the count of its nodes, as
     * slot 14 puts an edge in; the node's name (in line at its one use,
     * 0x828bdd in FUN_008271e0) */
    const char *addNode(Object016aea40 *node); /* derived name */

    /* 0x822b10 (FUN_00826c90 and FUN_008271e0 call it): the pool given up,
     * both arrays emptied, the graph handed to FUN_00c57220
     * (leaf_00822b10.cpp) */
    void FUN_00822b10(); /* derived name */

    /* 0x8233b0 (leaf_008233b0.cpp): the node whose name is the string's
     * taken out, every edge that ends at it removed first (slot 15), the
     * last first; whether there was one */
    int FUN_008233b0(const char *string); /* derived name */

    /* how many nodes the graph has (0x823123: read through the graph, the
     * array's address formed for the append only, 0x8232aa) */
    unsigned nodeCount() const /* derived name */
    {
        return PathNode.size();
    }

    /* how many edges the graph has, as nodeCount() (0x8235ed, 0x8238e3) */
    unsigned edgeCount() const /* derived name */
    {
        return PathEdge.size();
    }

    /* the node at an index of PathNode (0x34e8a3 and 0x34e94a in
     * FUN_0034e690, in line; FUN_0034e3d0 reads the same array at 0x34e514) */
    Object016aea40 *node(int index) const /* derived name */
    {
        return PathNode.at(index).get();
    }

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
    Type00503fb0 *nodeType;        /* derived name */
    Type00503fb0 *edgeType;        /* derived name */

  public:
    /* +0x250: registered, bit 0 "Disable" (the record before 0x826adf); an
     * edge's slot 11 reads it (0x6709b5) */
    int flags;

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
    PoolRef01343090<Pool00822b10> pool290;
};

inline const char *Object016c7948::addNode(Object016aea40 *node)
{
    String01331840 text("%s_Node_%d", name.string(), nodeCount());
    FUN_00cbc2d0(D_5945a38, node, Name(text));
    FUN_00c55dd0(node, parent, 0);
    PathNode.push(Ref00503fb0<Object016aea40>(node));
    return node->name.string();
}

#endif
