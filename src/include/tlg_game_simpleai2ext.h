/* src/include/tlg_game_simpleai2ext.h: the class whose vtable is at
 * 0x16a9990, a base of other game classes (game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_SIMPLEAI2EXT_H
#define TLG_GAME_SIMPLEAI2EXT_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object01343880.h"
#include "tlg_game_object013d35e0.h"
#include "tlg_math.h"

struct World057c9390; /* derived name (tlg_game_object016c7d08.h) */
class Model0148a5e0;  /* derived name (tlg_game_joints0148a5e0.h) */

/* derived names: the object put in the list the world keeps under the lock
 * at its +0x44, a reference taken first (0x228490: `lock inc` of the
 * object's count, then the list's lock); called by the constructor
 * (0x42c9f7) and by the creator that inlines it. Not written. */
void FUN_00228490(World057c9390 *world, Object016b9108 *object); /* derived name */

/* derived names: a class between Object01343880 and SimpleAi2Ext: its
 * constructor clears its two pointers before SimpleAi2Ext's vptr is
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
class SimpleAi2Ext : public Pair0042c8c0
{
  public:
    SimpleAi2Ext(const Name &name); /* FUN_0042c8c0 */
    virtual ~SimpleAi2Ext();

    /* the node's model (+0xc0), as the script functions read it
     * (FUN_00338b10) */
    Model0148a5e0 *model() const /* derived name */
    {
        return referencec0.get();
    }

    /* the kind of character, as the script functions read it (0x236d54: the
     * condor's is 2; 0x236e34: 8) */
    int kind() const /* derived name */
    {
        return charaType;
    }

    /* slot 8 (FUN_0042d380, leaf_0042d380.cpp): the two counted
     * references at +0xb8 and +0xc0 emptied */
    virtual void slot8(); /* derived name */

    /* slot 9 (FUN_0042d4e0, leaf_0042d4e0.cpp): the four vectors set
     * again and the command arrays emptied; the constructor tail-calls it */
    virtual void reset(); /* derived name */

    /* Slots 7 and 10 to 18 (the vtable at 0x16a99a0 holds 19 slots; the
     * classes over it begin their own at 19). A slot's signature is read
     * from the overrides that use their arguments (round 1645B): slots 10
     * to 13 and 18 take a float in xmm0 (stored before any call by
     * FUN_00471930, FUN_002dc4d0, FUN_00402fe0, FUN_00403530 and
     * FUN_003df6b0), slot 14 takes one from its caller (below), the others
     * nothing; none returns a value (the empty bodies are a bare `ret`).
     * Slot 7 overrides Object01343880's and so carries its name; its body
     * here is FUN_0042d100 (629 bytes, not written), so no call is written
     * by that name (the identifier resolves to 0x1af750). Slots 16 and 17
     * are named after their bodies here, which have no row yet, so a direct
     * call resolves to them. */
    virtual void FUN_001af750();     /* slot 7 */
    virtual void slot10(float step); /* derived name; FUN_0042d600 */
    virtual void slot11(float step); /* derived name; FUN_0042d630 */
    virtual void slot12(float step); /* derived name; FUN_0042d640 */
    /* slot 13: the overrides of Ai2Ext's classes run the script function
     * "Ai2.CallPhysicsBgTick" (FUN_00403530), whose name it keeps */
    virtual void callPhysicsBgTick(float step); /* FUN_0042d650 */
    /* slot 14: FUN_00228980 gives it the time (0x228a09) */
    virtual void slot14(float step); /* derived name; 0x1af750 */
    virtual void slot15();           /* derived name; 0x1af750 */
    /* slot 16: the suspended control commands handed to the node's
     * component, then the requested commands made the accepted ones */
    virtual void FUN_0042d660();
    /* slot 17: the position and heading taken from the node */
    virtual void FUN_0042da30();
    virtual void slot18(float step); /* derived name; FUN_0042dbe0 */

  protected:
    int charaType; /* +0x48: "charaType" */
    u8 unknown4c[0x4];

  public:
    /* the four vectors are read by the script functions (FUN_003508f0) */
    Float4A pos; /* +0x50: "pos" (aligned: FUN_00a8e280 copies it with vmovaps) */
    Float4A
        lastPos; /* +0x60: "lastPos" (aligned: slot 17 copies pos into it with vmovaps, 0x42da4a) */
    Float4A dirXZ;     /* +0x70: "dirXZ" */
    Float4A lastDirXZ; /* +0x80: "lastDirXZ" (aligned: vmovaps at 0x42da54) */

  protected:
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
     * destructor. +0xc0 is the node's model (Ai2Ext's slot 17 finds two
     * joints of it by name: the hash table at +0x260 when +0x478 is set,
     * else the joints at +0x238, FUN_00a8e7c0) */
    AtomicRef0045c470<Object016b9108> referenceb8;
    AtomicRef0045c470<Model0148a5e0> referencec0;
    void *blockc8;                      /* +0xc8: a block the destructor gives back */
    void *blockd0;                      /* +0xd0: a block the destructor gives back */
    Array01343a80<Name> reqCtrlCmds;    /* +0xd8: "reqCtrlCmds" */
    Array01343a80<Name> acceptCtrlCmds; /* +0xf0: "acceptCtrlCmds" */
  public:
    /* +0x108: the pool reference the destructor closes when held and
     * empties either way (PoolRef01343090::closeAndClear(), 0x42cc07); the
     * constructor leaves it null */
    PoolRef01343090<Pool016a9990> pool108;
};

#endif
