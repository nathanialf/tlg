/* src/include/tlg_game_object016a8830.h: the class whose vtable is at 0x16a8830
 * and the class between it and Object016c7948 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A8830_H
#define TLG_GAME_OBJECT016A8830_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_object016c7948.h"
#include "tlg_math.h"

extern Type00503fb0 *D_57ce8f0; /* derived name: the node's type (FUN_00344f60) */
extern Type00503fb0 *D_57ce8f8; /* derived name: the edge's type (FUN_00344f60) */

/* derived names: the class whose vtable is at 0x16c7608
 * (config/vtables.derived.base.txt), derived from Object016c7948: its
 * constructor, inlined into FUN_00344a60, stores the vtable after 0x16c7948,
 * sets the int at +0x298 to 1 and empties the two arrays of references
 * (each element released, the count cleared, the block made empty when it
 * has a capacity: 0x344b70 to 0x344dea, through the owner its header names:
 * `movzx ecx, byte [rsi-0x10]; cmp ecx, 0xa` at 0x344c6c), then its node's and edge's
 * types stored (read after the arrays are emptied and stored before the
 * derived class's vtable, 0x344ded to 0x344e14). Its destructor is empty: folded at
 * 0x511160 (leaf_00511160.cpp) in its vtable and inlined into the derived
 * class's (FUN_0134d520 ends `jmp 0x8227e0`). Slot 10 is the empty
 * 0x1af750. The class at 0x16cb520 (tlg_game_object016cb520.h) is the same. */
class Object016c7608 : public Object016c7948 /* derived name */
{
  public:
    Object016c7608(const Name &name) : Object016c7948(name), unknown298(1)
    {
        PathNode.removeAll();
        PathNode.shrinkOwned();
        PathEdge.removeAll();
        PathEdge.shrinkOwned();
        nodeType = D_57ce8f0;
        edgeType = D_57ce8f8;
    }

    virtual ~Object016c7608() {}

    virtual void setTypes() {}

    /* slot 11: Object016c7948's, then the nodes' lists of their edges made
     * again when the int at +0x298 or bit 4 of the flags at +0x20 is set, and
     * both cleared (FUN_0134d0a0) */
    virtual void slot11(float elapsed); /* derived name */
    /* slots 13 to 16: Object016c7948's, then the lists made again
     * (FUN_0134d700, FUN_0134d730, FUN_0134d760, FUN_0134d780) */
    virtual const char *slot13(Object016aea40 *from, Object016aea40 *to); /* derived name */
    virtual const char *slot14(Object016aeab0 *edge);                     /* derived name */
    virtual void removeEdge(int index);                                   /* derived name */
    virtual int removeEdgeNamed(const char *string);                      /* derived name */

    /* each edge given its index in PathEdge, and every node the list of the
     * indices of its edges (leaf_0134d0e0.cpp) */
    void FUN_0134d0e0(); /* derived name */

  protected:
    int unknown298; /* +0x298 */
};

/* derived names: the class whose vtable is at 0x16a8830
 * (config/vtables.derived.base.txt, stored last by its constructor
 * FUN_00344a60, its row named for it, D15), derived from Object016c7608.
 * 0x2f0 bytes (`mov edi, 0x2f0` before operator new in its creator
 * FUN_00344900). The fields are typed from the constructor's stores and the
 * destructor FUN_0134d520 (the two names at +0x2b8 and +0x2d0 released, the
 * array at +0x2d8 let go) and are not traced further. */
class Object016a8830 : public Object016c7608 /* derived name */
{
  public:
    Object016a8830(const Name &name); /* FUN_00344a60 */
    virtual ~Object016a8830();        /* FUN_0134d520, FUN_0134d600 the deleting one */

    virtual void setTypes(); /* slot 10: FUN_00344f60 (not written as a member) */

  private:
    /* the fields' names and offsets are the type's registration's
     * ("CondorCmnPath", 0x2f0 bytes, FUN_00344f90 at 0x347901); +0x29c and
     * +0x2a0 are not registered */
    int unknown29c;             /* +0x29c */
    int unknown2a0;             /* +0x2a0 */
    int isFocus;                /* +0x2a4 */
    int pathWalk;               /* +0x2a8 */
    int pathWalkRequest;        /* +0x2ac */
    int pathWalkBhvPathReady;   /* +0x2b0 */
    int pathWalkIndex;          /* +0x2b4 */
    Name pathWalkType;          /* +0x2b8 */
    int pathWalkStartIndex;     /* +0x2bc */
    int pathWalkGoalIndex;      /* +0x2c0 */
    int pathWalkIsLoop;         /* +0x2c4 */
    int pathWalkIsGoal;         /* +0x2c8 */
    int pathWalkIsNeckSupport;  /* +0x2cc */
    Name pathWalkPivotSetName;  /* +0x2d0 */
    float pathWalkLookAtLength; /* +0x2d4 */

  public:
    /* +0x2d8: the path's points, let go without an element's destructor;
     * FUN_003508f0 reads the first two (x at +0, z at +8, stride 0x10) */
    Array01343a80<Float4A> points; /* derived name */
};

#endif
