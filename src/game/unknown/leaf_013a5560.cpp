/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <xmmintrin.h>

#include "tlg_game_block.h"
#include "tlg_game_mutex.h"
#include "tlg_game_node.h"
#include "tlg_game_task00ce9460.h"
#include "tlg_libc.h"

/* derived names: passes the pointer at +0xb0 of the object the pointer at
 * 0x5938c40 holds to FUN_00ce1bf0, a tail call; slot 5 of the vtable at
 * 0x16d0f10 (its pointer at 0x16d0f48), one of the 109 vtables whose slot 0 is
 * the destructor of Object013a6a50 (FUN_013a6a50). The object itself is not
 * read. The callee's other parameters and its return type are not traced;
 * FUN_00ce1bf0 is taken to take the one pointer. */
class Object013a6a50; /* derived name */

/* derived names: the member at +0xb0 of the object at 0x5938c40: its own
 * heap at +0x368, a recursive lock at +0x330, slot 15 run while it has
 * something at +0x268, after which the int at +0x3b4 is cleared */
class Member05938c40_b0 /* derived name */
{
  public:
    virtual void slot0();                     /* derived name; not traced */
    virtual void slot1();                     /* derived name; not traced */
    virtual void slot2();                     /* derived name; not traced */
    virtual void slot3();                     /* derived name; not traced */
    virtual void slot4();                     /* derived name; not traced */
    virtual void slot5();                     /* derived name; not traced */
    virtual void slot6();                     /* derived name; not traced */
    virtual void slot7();                     /* derived name; not traced */
    virtual void slot8();                     /* derived name; not traced */
    virtual void slot9();                     /* derived name; not traced */
    virtual void slot10();                    /* derived name; not traced */
    virtual void slot11();                    /* derived name; not traced */
    virtual void slot12(Pass00ce9460 *event); /* derived name */
    virtual void slot13();                    /* derived name; not traced */
    virtual void slot14();                    /* derived name; not traced */
    virtual void slot15();                    /* derived name; not traced */

    void passLists(Pass00ce9460 *pass);                 /* derived name */
    void passListsWithMember(const Pass00ce9460 &pass); /* derived name */

    u8 unknown8[0x18];
    void (*callback)(Pass00ce9460 *event); /* +0x20 */
    u8 unknown28[0x240];
    void *unknown268;     /* +0x268 */
    List00ce9460 list270; /* +0x270 */
    u8 unknown280[0x8];
    List00ce9460 list288; /* +0x288 */
    u8 unknown298[0x98];
    Mutex013847e0 lock; /* +0x330 */
    u8 unknown348[0x18];
    /* +0x360: volatile: taken back to 0 by compare-and-swap (0xce1674), set by other threads */
    volatile int unknown360;
    u8 unknown364[0x4];
    Owner05943280 *heap; /* +0x368 */
    u8 unknown370[0x2c];
    float unknown39c; /* +0x39c */
    u8 unknown3a0[0x14];
    int unknown3b4; /* +0x3b4 */
    int unknown3b8; /* +0x3b8 */
    int unknown3bc; /* +0x3bc */
};

/* derived name: with flush-to-zero on and the member's own heap as the
 * thread's, under its lock: when there is something at +0x268, slot 12 and
 * then the callback at +0x20 given the event, the word at +0x360 taken back
 * to 0 between them */
void FUN_00ce1560(Member05938c40_b0 *member) /* derived name */
{
    _mm_setcsr(_mm_getcsr() | _MM_FLUSH_ZERO_ON);
    ThreadHeapScope05943280 heap(member->heap);
    member->lock.lock();
    if (member->unknown268) {
        Pass00ce9460 event;
        event.magnitude = fabsf(member->unknown39c);
        event.unknown4 = member->unknown3b8;
        event.small = event.magnitude < 1e-5f;
        event.unknownc = member->unknown3bc;
        member->slot12(&event);
        int old;
        do
            old = member->unknown360;
        while (compareAndSwap(&member->unknown360, old, 0) != old);
        if (member->callback)
            member->callback(&event);
    }
    member->lock.unlock();
}

/* derived name: with flush-to-zero on and the member's own heap as the
 * thread's, under its lock: slot 15 when there is something at +0x268,
 * then +0x3b4 cleared */
void FUN_00ce1bf0(Member05938c40_b0 *member) /* derived name */
{
    _mm_setcsr(_mm_getcsr() | _MM_FLUSH_ZERO_ON);
    ThreadHeapScope05943280 heap(member->heap);
    member->lock.lock();
    if (member->unknown268) {
        member->slot15();
        member->unknown3b4 = 0;
    }
    member->lock.unlock();
}

void FUN_00ce5af0(Argument00ce9460 *argument,
                  List00ce9460 *list); /* derived name; leaf_00ce5af0.cpp */
void FUN_00ce5e60(Argument00ce9460 *argument,
                  List00ce9460 *list); /* derived name; leaf_00ce5e60.cpp */

/* derived name: both lists given slot 6 with the pass (FUN_00ce11b0 and
 * FUN_00ce1fd0 do the same: their argument rebuilt at the same slot for
 * slot 7, its address taken again) */
inline void Member05938c40_b0::passLists(Pass00ce9460 *pass)
{
    Argument00ce9460 argument;
    argument.value = pass;
    FUN_00ce5af0(&argument, &list270);
    FUN_00ce5af0(&argument, &list288);
}

/* derived name: both lists given slot 7 with the member and a copy of the
 * pass */
inline void Member05938c40_b0::passListsWithMember(const Pass00ce9460 &pass)
{
    Argument00ce9460 argument;
    argument.value = this;
    argument.pass = pass;
    FUN_00ce5e60(&argument, &list270);
    FUN_00ce5e60(&argument, &list288);
}

/* derived name: with the member's own heap as the thread's, under its lock,
 * when there is something at +0x268: the two lists at +0x270 and +0x288
 * given slot 6 with four ints (0, 0, 1, 0), then slot 7 with the member and
 * a copy of them */
// NONMATCHING: 67/87 single-unit, 388 bytes as the base: the stores' widths, the frame and the argument's
// address taken again now the base's; only the second list's address (`lea r12, [rbx + 0x288]`)
// is computed before the first call in the base, after it here (the lock then spilled before the
// first call, r13/r12 swapped). Lead: the passes as a walk of the two lists (FUN_00ce11b0 has
// the same two pairs of calls).
void FUN_00ce1fd0(Member05938c40_b0 *member) /* derived name */
{
    ThreadHeapScope05943280 heap(member->heap);
    member->lock.lock();
    if (member->unknown268) {
        Pass00ce9460 pass;
        pass.magnitude = 0;
        pass.unknown4 = 0;
        pass.small = 1;
        pass.unknownc = 0;
        member->passLists(&pass);
        member->passListsWithMember(pass);
    }
    member->lock.unlock();
}

struct Object05938c40 { /* derived name */
    u8 unknown0[0xb0];
    Member05938c40_b0 *unknownb0;
};

extern Object05938c40 *D_5938c40;

void FUN_013a5560(Object013a6a50 *) /* derived name */
{
    FUN_00ce1bf0(D_5938c40->unknownb0);
}
