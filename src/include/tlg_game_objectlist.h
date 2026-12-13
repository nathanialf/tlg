/* src/include/tlg_game_objectlist.h: the lists of objects the object at
 * +0xb0 of the one at 0x5938c40 keeps, one per class (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECTLIST_H
#define TLG_GAME_OBJECTLIST_H

#include "tlg_types.h"
#include "tlg_game_base016cbbf8.h"
#include "tlg_game_creation.h"
#include "tlg_game_object016b9108.h"

/* derived names: a list of objects linked through their Base016d2068 (the
 * next object, the link that points at the object; tlg_game_base016cbbf8.h),
 * the newest first; 0x38 bytes with its lock at +0x34. The holder keeps them
 * one after another (heads at +0x1b8, +0x1f0 and +0x228, locks 0x34 after
 * each: FUN_00ce2780, FUN_00ce2900, FUN_00ce2160). The fields between the
 * head and the lock are not traced. */
template <class T>
struct ObjectList00ce2900 /* derived name */
{
    /* the object put first under the lock; the caller has given the list
     * its reference first (FUN_00a50a90: the raise at 0xa50af1 after the
     * holder's lock, then this lock; written inside this function the
     * inlined copies come out otherwise, by bytes; FUN_013b0db0 is a
     * function that raises and adds, 0x13b0dd2 then the lock at +0x34). The
     * insertion goes through the object's link (0xce2a0c to 0xce2a48: the
     * link's address formed, the old head's link set, the head read again
     * for the object's next) and the head is the object found again from
     * its link (`add rax, -0x28` at 0xce2a34, -0x38 at 0x13b0ebf): a pointer
     * cast there keeps a null test (`cmove`), the reference cast none */
    void add(T *object)
    {
        lock.lock();
        Base016d2068 &link = *object;
        if (head)
            static_cast<T *>(head)->pprev = &link.next;
        link.next = head;
        link.pprev = &head;
        head = &static_cast<T &>(link);
        lock.unlock();
    }

    Object016b9108 *head; /* +0x0 */
    u8 unknown8[0x2c];
    Lock059458a4 lock; /* +0x34 */
};

#endif
