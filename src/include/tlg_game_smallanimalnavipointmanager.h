/* src/include/tlg_game_smallanimalnavipointmanager.h: the class
 * SmallAnimalNaviPointManager, whose vtable is at 0x16aad50 (game region;
 * docs/TARGETS.md). Every name here is derived but the class's and the
 * registration's field names. */
#ifndef TLG_GAME_SMALLANIMALNAVIPOINTMANAGER_H
#define TLG_GAME_SMALLANIMALNAVIPOINTMANAGER_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_counted007262a0.h"
#include "tlg_game_creation.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object013d35e0.h"
#include "tlg_game_object016aaa40.h"
#include "tlg_game_object016aac80.h"
#include "tlg_game_object016c81c0.h"
#include "tlg_game_object016cae70.h"

class Object016aa4d0; /* tlg_game_object016aa4d0.h */

/* derived names: the kind of pool the class below refers to, and the class of
 * the objects its array at +0xb0 holds: nothing of them is traced but their
 * bases. The destructor tears that array down in line, an instantiation of
 * its own (0x507cb3 to 0x507db2), beside the calls of the shared 0x134f620 */
class Pool016aad50 : public Object016a76f8 /* derived name */
{
};

class Item016aad50_b0 : public Object016b9108 /* derived name */
{
};

/* the class whose vtable is at 0x16aad50
 * (config/vtables.derived.base.txt, stored by FUN_005073e0 FUN_005077d0), 0x190 bytes
 * (`mov edi, 0x190` before operator new in its creator FUN_00507280),
 * derived from Object016c81c0 (its constructor 0x5073e0 first calls 0xd68470
 * with the colour 0xffffffff, group 0 and id 0). The fields named are the
 * type registration's (the field records before the FUN_00cbb0e0 call that
 * registers FUN_00507280: kind 0x0c at +0x98, kind 4 at +0xcc, kind 0 at
 * +0x184). The destructor (0x5077d0) gives the pool
 * at +0x188 up, clears each navigation point under their lock, then releases the arrays at
 * +0x98, +0x118, +0x138 and +0x150 with 0x134f620, the references of the
 * one at +0xb0 in line, frees the blocks of +0xd8, +0xf8 and +0x168 with no
 * pass over them, and drops the references at +0x110 and +0x188. It is the
 * object at +0xc8 of the game's record (the pointer at 0x57c9390): its
 * smallAnimalDebugDisp at +0x184 is read there by Object016aaa40's
 * constructor (0x500940), and the array at +0x138, under the lock at +0x130
 * (`lock cmpxchg dword [r15+0x130]`, 0x508301), takes the counted
 * references FUN_005082d0 appends (FUN_004d1bc0, FUN_004f4b80,
 * FUN_013325c0). The registration (FUN_001bd010, 0x1c8bc5) names the class:
 * 0x190 bytes, parent Task (Object016c81c0). The task at 0x16c6148 steps the
 * animals and empties the volumes (FUN_01332270, leaf_01332270.cpp). */
class SmallAnimalNaviPointManager : public Object016c81c0
{
  public:
    SmallAnimalNaviPointManager(const Name &name); /* 0x5073e0, its row named after it (D15) */
    virtual ~SmallAnimalNaviPointManager();

    /* a navigation point appended to the points under the array's lock
     * (0x506cee to 0x506e84 in FUN_00506cb0, its one caller, which holds it
     * in line) */
    void addPoint(Object016aac80 *point) /* derived name */
    {
        SmallAnimalNaviPoint.lock.lock();
        SmallAnimalNaviPoint.push(Ref00503fb0<Object016aac80>(point));
        SmallAnimalNaviPoint.lock.unlock();
    }

    /* a navigation point taken out of the points under the array's lock, the
     * last one put in its place (leaf_00507f80.cpp; Object016aac80's slot 9
     * and its destructor) */
    void FUN_00507f80(Object016aac80 *point); /* derived name */
    /* an animal taken out of the animals under the array's lock, the ones
     * after it moved down (leaf_00507e10.cpp; Object016aaa40's slot 8 and
     * its destructor) */
    void FUN_00507e10(Object016aaa40 *animal); /* derived name */

    /* the pool given up, then every navigation point's reference emptied
     * under the array's lock, the count left (0x5077fc to 0x507aab in the
     * destructor, its one caller; leaf_005077d0.cpp) */
    void shutdown(); /* derived name */

    /* +0x98: the references to the navigation points (Object016aac80's slot
     * 8 appends one, 0x506e00) */
    RefArray0134f620<Object016aac80> SmallAnimalNaviPoint;
    Array01343a80<Ref00503fb0<Item016aad50_b0>> refsb0; /* +0xb0 */
    int unknownc8;                                      /* +0xc8: 0 from the constructor */
    float condorInterrestRange;                         /* +0xcc: 4 from the constructor */
    int unknownd0;                                      /* +0xd0: 0 from the constructor */
    u8 unknownd4[0x4];
    /* +0xd8: the small animals (Object016aaa40's slot 7, FUN_00501450,
     * appends the object under the array's lock, 0x5015cd) */
    Array01343a80<Object016aaa40 *> animalsd8;
    int unknownf0; /* +0xf0: 0 from the constructor */
    u8 unknownf4[0x4];
    /* +0xf8: the objects of Object016aa4d0's class, each taken out by its
     * slot 8 (FUN_004d1480) */
    Array01343a80<Object016aa4d0 *> objectsf8;
    /* +0x110: made by the constructor, set by compare-and-swap (`lock
     * cmpxchg [r14]` with r14 at +0x110) */
    AtomicRef0045c470<Object016cae70> unknown110;
    RefArray0134f620<Object016b9108> refs118; /* +0x118: its elements' class not traced */
    Lock059458a4 lock130;                     /* +0x130: free from the constructor */
    u8 unknown134[0x4];
    RefArray0134f620<Counted00c14bc0> held138;    /* +0x138: FUN_005082d0 appends one */
    RefArray0134f620<Counted007262a0> volumes150; /* +0x150: FUN_00858110 appends one */
    Array01343a80<u32> array168;           /* +0x168: the element's type not traced (32-bit here) */
    int unknown180;                        /* +0x180: 0 from the constructor */
    int smallAnimalDebugDisp;              /* +0x184: 0 from the constructor */
    PoolRef01343090<Pool016aad50> pool188; /* +0x188 */
};

#endif
