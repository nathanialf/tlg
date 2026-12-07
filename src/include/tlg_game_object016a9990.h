/* src/include/tlg_game_object016a9990.h: the class whose vtable is at
 * 0x16a9990, a base of other game classes (game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A9990_H
#define TLG_GAME_OBJECT016A9990_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object01343880.h"
#include "tlg_game_object013d35e0.h"
#include "tlg_math.h"

struct World057c9390; /* derived name (tlg_game_object016c7d08.h) */

/* derived names: the object put in the list the world keeps under the lock
 * at its +0x44, a reference taken first (0x228490: `lock inc` of the
 * object's count, then the list's lock); called by the constructor
 * (0x42c9f7) and by the creator that inlines it. Not written. */
void FUN_00228490(World057c9390 *world, Object016b9108 *object); /* derived name */

/* derived names: a class between Object01343880 and Object016a9990: its
 * constructor clears its two pointers before Object016a9990's vptr is
 * stored (0x42c8f5, cookbook 43, 2181); no vtable of its own is known (its
 * vptr store is dead where it is built); not traced */
class Pair0042c8c0 : public Object01343880 /* derived name */
{
  public:
    Pair0042c8c0(const Name &name) : Object01343880(name), unknown38(0), unknown40(0) {}

  protected:
    void *unknown38; /* +0x38: null from the constructor; not traced */
    void *unknown40; /* +0x40: null from the constructor; not traced */
};

/* derived names: the kind of pool the class below refers to; nothing of it
 * is traced but its base */
class Pool016a9990 : public Object016a76f8 /* derived name */
{
};

/* derived names: the class whose vtable is at 0x16a9990
 * (config/vtables.derived.base.txt, stored by its creator FUN_0042c640,
 * which inlines the constructor, by the constructor FUN_0042c8c0 and by
 * the destructor FUN_0042ca10, leaf_0042ca10.cpp), derived from
 * Object01343880 (slots 5 and 6 are its, +0x28 and +0x30 cleared before the
 * vptr's store) through Pair0042c8c0 over Object016b9108 (the root's two
 * names released last by the destructor). 0x110 bytes (`mov edi, 0x110` in
 * FUN_0042c640). The field names are the type registration's (the records
 * before FUN_0042c640's registration call); the fields from +0xa0 are typed
 * from the constructor and the destructor (two references emptied, two
 * blocks released, the pool closed and let go, then the members from the
 * last). The classes over it (Object016a8178, Object016aad98, Object016aaa40,
 * Object016b2930) begin at +0x110, call the constructor
 * (leaf_0042c8c0.cpp) first and tail-call its destructor from theirs. Slot 7
 * is its own body (FUN_0042d100), not declared here; slot 8 is. */
class Object016a9990 : public Pair0042c8c0 /* derived name */
{
  public:
    Object016a9990(const Name &name); /* FUN_0042c8c0 */
    virtual ~Object016a9990();

    /* slot 8 (FUN_0042d380, leaf_0042d380.cpp): the two counted
     * references at +0xb8 and +0xc0 emptied */
    virtual void slot8(); /* derived name */

    /* slot 9 (FUN_0042d4e0, matched on its view): the four vectors set
     * again and the command arrays emptied; the constructor tail-calls it */
    virtual void reset(); /* derived name */

  protected:
    int charaType; /* +0x48: "charaType" */
    u8 unknown4c[0x4];
    Float4A pos;      /* +0x50: "pos" (aligned: FUN_00a8e280 copies it with vmovaps) */
    Float4 lastPos;   /* +0x60: "lastPos" */
    Float4A dirXZ;    /* +0x70: "dirXZ" */
    Float4 lastDirXZ; /* +0x80: "lastDirXZ" */
    /* +0x90: "suspend": 1 skips the script call of slot 19; slot 11 of
     * 0x16a9ba8 needs it clear */
    int suspend;
    int unknown94; /* +0x94: 0 from the constructor; not traced */
    int unknown98; /* +0x98: 0 from the constructor; not traced */
    u8 unknown9c[0x4];
    /* +0xa0: "suspendControlCommands", the lock word at +0xb4 made free
     * after the owner's index (0x42c95e) */
    Array01343a80<Name> suspendControlCommands;
    /* +0xb8, +0xc0: counted references, emptied by exchange by the
     * destructor */
    AtomicRef0045c470<Object016b9108> referenceb8;
    AtomicRef0045c470<Object016b9108> referencec0;
    void *blockc8;                      /* +0xc8: a block the destructor gives back */
    void *blockd0;                      /* +0xd0: a block the destructor gives back */
    Array01343a80<Name> reqCtrlCmds;    /* +0xd8: "reqCtrlCmds" */
    Array01343a80<Name> acceptCtrlCmds; /* +0xf0: "acceptCtrlCmds" */
    /* +0x108: the pool reference the destructor closes when held and
     * empties either way (PoolRef01343090::closeAndClear(), 0x42cc07); the
     * constructor leaves it null */
    PoolRef01343090<Pool016a9990> pool108;
};

#endif
