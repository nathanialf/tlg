/* src/include/tlg_game_node00822b10.h: a node with two arrays of counted
 * references and a pool, which FUN_00822b10 empties (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_NODE00822B10_H
#define TLG_GAME_NODE00822B10_H

#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object013d35e0.h"
#include "tlg_game_object016b85e0.h"

void FUN_00c57220(Object016b85e0 *node); /* derived name */

/* derived name: the kind of pool the node below refers to; nothing of it
 * is traced but its base */
class Pool00822b10 : public Object016a76f8 /* derived name */
{
};

/* derived names: a node (FUN_00c57220 takes it last) with two arrays of
 * counted references at +0x258 and +0x270 and a reference to a pool at
 * +0x290; called by FUN_00826c90 and FUN_008271e0. The rest is not
 * traced. */
class Node00822b10 : public Object016b85e0 /* derived name */
{
  public:
    /* slots 10 to 14, the class's own, not traced */
    virtual void slot10(); /* derived name */
    virtual void slot11(); /* derived name */
    virtual void slot12(); /* derived name */
    virtual void slot13(); /* derived name */
    virtual void slot14(); /* derived name */
    /* slot 15: the edge at an index of the array at +0x270 taken out
     * (FUN_008233b0 calls it for each edge of a vertex it removes) */
    virtual void removeEdge(int index); /* derived name */

    u8 unknown238[0x20];
    Array05943280<Ref00503fb0<Object016b9108>> references258; /* +0x258 */
    Array05943280<Ref00503fb0<Object016b9108>> references270; /* +0x270 */
    u8 unknown288[0x8];
    PoolRef01343090<Pool00822b10> pool290; /* +0x290 */
};

/* derived name: the pool given up, both arrays emptied, the node handed to
 * FUN_00c57220 (leaf_00822b10.cpp) */
void FUN_00822b10(Node00822b10 *node); /* derived name */

#endif
