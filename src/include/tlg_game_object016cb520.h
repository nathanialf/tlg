/* src/include/tlg_game_object016cb520.h: the class whose vtable is at 0x16cb520
 * and the class at 0x16ac180 derived from it (game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_OBJECT016CB520_H
#define TLG_GAME_OBJECT016CB520_H

#include "tlg_math.h"
#include "tlg_game_name.h"
#include "tlg_game_object016c7948.h"

extern Type00503fb0 *D_5812c70; /* derived name: the node's type */
extern Type00503fb0 *D_5812c78; /* derived name: the edge's type */

/* derived names: the class whose vtable is at 0x16cb520
 * (config/vtables.derived.base.txt), derived from Object016c7948, the
 * class at 0x16c7608 over again (tlg_game_object016a8830.h) with its own
 * node's and edge's types (0x67476d to 0x674798): its constructor, inlined
 * into FUN_006743e0, stores the vtable after 0x16c7948, sets +0x298 to 1,
 * empties the two arrays of references and stores the two types. Its
 * destructor is the empty one folded at 0x511160 (leaf_00511160.cpp),
 * inlined into the derived class's; slot 10 is the empty 0x1af750. */
class Object016cb520 : public Object016c7948 /* derived name */
{
  public:
    Object016cb520(const Name &name) : Object016c7948(name), unknown298(1)
    {
        PathNode.removeAll();
        PathNode.shrinkOwned();
        PathEdge.removeAll();
        PathEdge.shrinkOwned();
        nodeType = D_5812c70;
        edgeType = D_5812c78;
    }

    virtual ~Object016cb520() {}

    virtual void setTypes() {}

    /* slot 11: Object016c7948's, then the nodes' lists of their edges made
     * again when the int at +0x298 or bit 4 of the flags at +0x20 is set, and
     * both cleared (FUN_01360370) */
    virtual void slot11(float elapsed); /* derived name */
    /* slots 13 to 16: Object016c7948's, then the lists made again
     * (FUN_013603b0, FUN_013603e0, FUN_01360410, FUN_01360430) */
    virtual const char *slot13(Object016aea40 *from, Object016aea40 *to); /* derived name */
    virtual const char *slot14(Object016aeab0 *edge);                     /* derived name */
    virtual void removeEdge(int index);                                   /* derived name */
    virtual int removeEdgeNamed(const char *string);                      /* derived name */

    /* the edges' indices, as Object016c7608's: the executable holds one body
     * for the two classes, as it does for their destructors */
    void FUN_0134d0e0(); /* derived name */

  protected:
    int unknown298; /* +0x298 */
};

/* derived names: the class whose vtable is at 0x16ac180
 * (config/vtables.derived.base.txt, stored last by its constructor
 * FUN_006743e0, its row named for the class it derives from, D15), derived
 * from Object016cb520; 0x300 bytes (`mov edi, 0x300` before operator new in
 * its creator FUN_006706e0). Its complete destructor FUN_00674890 releases
 * the four Names (+0x2a0 to +0x2ac) in reverse order, then tail-calls the
 * base's destructor 0x8227e0; FUN_006749a0, slot 1, is the deleting one.
 * The other members are not traced. */
class Object016ac180 : public Object016cb520 /* derived name */
{
  public:
    Object016ac180(const Name &name); /* FUN_006743e0 */
    virtual ~Object016ac180();        /* FUN_00674890 */

  private:
    int unknown29c;  /* +0x29c */
    Name name2a0;    /* +0x2a0 */
    Name name2a4;    /* +0x2a4 */
    Name name2a8;    /* +0x2a8 */
    Name name2ac;    /* +0x2ac */
    Float4 range2b0; /* +0x2b0: (0.5, 2, 4, 0) from the constructor */
    int unknown2c0;  /* +0x2c0 */
    u8 unknown2c4[0x4];
    int unknown2c8; /* +0x2c8 */
    u8 unknown2cc[0x34];
};

#endif
