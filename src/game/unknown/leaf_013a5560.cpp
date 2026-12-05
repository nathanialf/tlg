/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <xmmintrin.h>

#include "tlg_game_block.h"
#include "tlg_game_mutex.h"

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
    virtual void slot0();  /* derived name; not traced */
    virtual void slot1();  /* derived name; not traced */
    virtual void slot2();  /* derived name; not traced */
    virtual void slot3();  /* derived name; not traced */
    virtual void slot4();  /* derived name; not traced */
    virtual void slot5();  /* derived name; not traced */
    virtual void slot6();  /* derived name; not traced */
    virtual void slot7();  /* derived name; not traced */
    virtual void slot8();  /* derived name; not traced */
    virtual void slot9();  /* derived name; not traced */
    virtual void slot10(); /* derived name; not traced */
    virtual void slot11(); /* derived name; not traced */
    virtual void slot12(); /* derived name; not traced */
    virtual void slot13(); /* derived name; not traced */
    virtual void slot14(); /* derived name; not traced */
    virtual void slot15(); /* derived name; not traced */

    u8 unknown8[0x260];
    void *unknown268; /* +0x268 */
    u8 unknown270[0xc0];
    Mutex013847e0 lock; /* +0x330 */
    u8 unknown348[0x20];
    Owner05943280 *heap; /* +0x368 */
    u8 unknown370[0x44];
    int unknown3b4; /* +0x3b4 */
};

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

struct Object05938c40 { /* derived name */
    u8 unknown0[0xb0];
    Member05938c40_b0 *unknownb0;
};

extern Object05938c40 *D_5938c40;

void FUN_013a5560(Object013a6a50 *) /* derived name */
{
    FUN_00ce1bf0(D_5938c40->unknownb0);
}
