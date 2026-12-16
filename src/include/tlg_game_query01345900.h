/* src/include/tlg_game_query01345900.h: a query of the world built on the
 * stack, and the batch of them the world's worker runs (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_QUERY01345900_H
#define TLG_GAME_QUERY01345900_H

#include "tlg_types.h"
#include "tlg_game_part0134af20.h"
#include "tlg_game_state0134b090.h"
#include "tlg_game_readlock.h"

/* derived names: an object built in place by its 79 callers (on their
 * frames: 0x216380, 0x308c4b): two ints at +0x0 and +0x4 (a batch's sets
 * them, FUN_00f51450: `mov [rbp-0xec], eax; mov [rbp-0xf0], eax`) and the
 * member at +0x10 (tlg_game_part0134af20.h). 0xc0 bytes (the frame's
 * canary right after it). Not traced further. */
class Object01345900 /* derived name */
{
  public:
    Object01345900(); /* FUN_01345900 */

    int unknown0; /* +0x0 */
    int unknown4; /* +0x4 */
    u8 unknown8[0x8];
    Member013455b0 member10; /* +0x10 */
};

/* derived names: the object at +0xb0 of the one the pointer at 0x5938c40
 * holds, seen from a batch of queries: a query is answered by slot 16
 * under the reader count at +0x360 (FUN_01331c10 takes it, an atomic
 * decrement through the same address gives it back). The rest is not
 * traced. */
class Scene05938c40 /* derived name */
{
  public:
    virtual void slot0();                      /* not traced */
    virtual void slot1();                      /* not traced */
    virtual void slot2();                      /* not traced */
    virtual void slot3();                      /* not traced */
    virtual void slot4();                      /* not traced */
    virtual void slot5();                      /* not traced */
    virtual void slot6();                      /* not traced */
    virtual void slot7();                      /* not traced */
    virtual void slot8();                      /* not traced */
    virtual void slot9();                      /* not traced */
    virtual void slot10();                     /* not traced */
    virtual void slot11();                     /* not traced */
    virtual void slot12();                     /* not traced */
    virtual void slot13();                     /* not traced */
    virtual void slot14();                     /* not traced */
    virtual void slot15();                     /* not traced */
    virtual void query(Object01345900 *query); /* slot 16; its result not traced */
    /* slot 17 (`call [rax+0x88]`, FUN_00502860): a query of the kind the
     * state's int names */
    virtual void query(State0134b090 *state); /* derived name */

    /* derived names: a reader's place in the count at +0x360 taken and given
     * back. Defined out of line in leaf_01345900.cpp: the base holds no body
     * of either (the link drops unreferenced functions, NOTES round 318B),
     * and FUN_00f51450's loop forms the count's address after every address
     * of its frame (`lea r12, [rax + 0x360]` last in the preheader, 0xf514c9):
     * an address the link's own loop pass hoisted, made by inlining there */
    void lockRead();   /* derived name */
    void unlockRead(); /* derived name */

    u8 unknown8[0x358];
    ReadLock01331c10 readers; /* +0x360 */
};

struct Object05938c40 { /* derived name: the object, seen from here */
    u8 unknown0[0xb0];
    Scene05938c40 *scene; /* +0xb0 */
};

extern Object05938c40 *D_5938c40;

/* derived names: a batch of queries handed to the world's worker (a
 * callback whose address the requester stores at 0x58235b0 beside the
 * batch, or called directly): the array and its count, and two ints set
 * in every query (+0x10 at the query's +0x0, +0xc at its +0x4) */
struct View010ef7f0 {     /* derived name */
    Member013455b0 *data; /* +0x0 */
    unsigned count;       /* +0x8 */
    int unknownc;         /* +0xc */
    int unknown10;        /* +0x10 */
};

#endif
