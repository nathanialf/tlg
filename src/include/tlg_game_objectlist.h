/* src/include/tlg_game_objectlist.h: the lists of objects the object at
 * +0xb0 of the one at 0x5938c40 keeps, one per class (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECTLIST_H
#define TLG_GAME_OBJECTLIST_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_base016cbbf8.h"
#include "tlg_game_creation.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: a list of objects linked through their Base016d2068 (the
 * next object, the link that points at the object; tlg_game_base016cbbf8.h),
 * the newest first; 0x38 bytes with its lock at +0x34. The holder keeps them
 * one after another (heads at +0x1b8, +0x1f0 and +0x228, locks 0x34 after
 * each: FUN_00ce2780, FUN_00ce2900, FUN_00ce2160). An object is added to
 * the first list from any thread; update() (0xce3150) then moves it to the
 * second when the list holds its last reference, or to the third and the
 * array beside it (the objects a job runs over) while another holds one. */
template <class T>
struct ObjectList00ce2900 /* derived name */
{
    /* empty: the three heads cleared with the array's block, its count and
     * its capacity (one clear of 0x28 bytes), then the owner's index and
     * three dwords of their own, the two locks each a volatile store
     * (FUN_00cd7ee0, ten lists: 0xcd7f5c to 0xcd8289; FUN_00ca74d0, two) */
    ObjectList00ce2900() : head(0), unshared(0), shared(0), updated(0) {}

    /* the object put first under the lock; the caller has given the list
     * its reference first (FUN_00a50a90: the raise at 0xa50af1 after the
     * holder's lock, then this lock; written inside this function the
     * inlined copies come out otherwise, by bytes; FUN_013b0db0 is a
     * function that raises and adds, 0x13b0dd2 then the lock at +0x34). The
     * insertion goes through the object's link (0xce2a0c to 0xce2a48: the
     * link's address formed, the old head's link set, the head read again
     * for the object's next) and the head is the object found again from
     * its link (`add rax, -0x28` at 0xce2a34, -0x38 at 0x13b0ebf): a pointer
     * cast there keeps a null test (`cmove`), the reference cast none. The
     * object is of the element's class or of one over it, each class with
     * an instance of its own: RBRelocateExt's and RBSnoopExt's lists share
     * one clear (FUN_013b2e90), and each holder has the add in line
     * (0xa07cb8, 0xcf1dd8), which one shared instance would leave a call */
    template <class U> void add(U *object)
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

    void update(); /* derived name; tlg_game_objectlist_update.h */
    void clear();  /* derived name; tlg_game_objectlist_update.h */

    /* the object put first in one of the three lists through its link, as
     * add() does under the lock */
    static void linkFirst(Object016b9108 *&first, T *object) /* derived name */
    {
        Base016d2068 &link = *object;
        if (first)
            static_cast<T *>(first)->pprev = &link.next;
        link.next = first;
        link.pprev = &first;
        first = &static_cast<T &>(link);
    }

    /* a new object put first in one of the lists: the head is the object
     * itself (0xce357d, 0xce35ac) */
    static void addFirst(Object016b9108 *&first, T *object) /* derived name */
    {
        if (first)
            static_cast<T *>(first)->pprev = &object->next;
        object->next = first;
        object->pprev = &first;
        first = object;
    }

    /* a new object that is held elsewhere */
    void addShared(T *object) /* derived name */
    {
        addFirst(shared, object);
        array.pushThroughOwner(object);
    }

    /* the object after one of a list */
    static Object016b9108 *nextOf(const Base016d2068 &link) /* derived name */
    {
        return link.next;
    }

    /* an object taken out of the list it is in: the next one's link and the
     * link that points at it joined, its own cleared (0xce3260 to 0xce328c) */
    static void unlink(Base016d2068 &link) /* derived name */
    {
        if (link.next)
            static_cast<T *>(link.next)->pprev = link.pprev;
        if (link.pprev)
            *link.pprev = link.next;
        link.next = 0;
        link.pprev = 0;
    }

    /* the list's reference to an object given up: the object taken out of
     * the list it is in, then the reference dropped, the opposite of
     * add(reference) below. The step of clear()'s three loops (0x13af973 to
     * 0x13afa04, 0x13afb46 to 0x13afbd4, 0x13afd49 to 0x13afde4, and the same
     * three of FUN_013afea0). The next object is read here as one of the
     * list's class, tested and used so, where unlink() casts it for its one
     * use: by bytes, clear()'s two copies have this reading (the loop's copy
     * of the next object at the head, `mov r13, r14` at 0x13af930) and
     * update()'s second loop the other (at the latch, `mov rbx, r12` at
     * 0xce3657; the loops at 0xce3507 and 0xce3b37). That the step is a
     * function of its own is inferred, from its six sites */
    static void release(T *object) /* derived name */
    {
        Base016d2068 &link = *object;
        T *next = static_cast<T *>(link.next);
        if (next)
            next->pprev = link.pprev;
        if (link.pprev)
            *link.pprev = link.next;
        link.next = 0;
        link.pprev = 0;
        dropReference(object);
    }

    /* the same for a reference, the list taking one of its own: the raise,
     * then add() above. The body stands with the lists' instances
     * (tlg_game_objectlist_add.h), not here: a constructor that adds its own object
     * calls it without knowing it (0xca3e70: the raise at 0xca3ed7 behind no
     * null test, and the argument, made from `this` at 0xca3ec4, read back
     * and tested at 0xca3ff9). A member of the template: FUN_013b0db0 is the
     * instance FUN_00ce2500 calls for three lists of one class, and the list
     * of another class there, its one user, has the body in line (0xce2563) */
    void add(const AtomicRef0045c470<T> &reference); /* derived name */

    Object016b9108 *head;     /* +0x0: the objects added since the last update() */
    Object016b9108 *unshared; /* +0x8: those the list holds the last reference to */
    Object016b9108 *shared;   /* +0x10: those another reference is held to */
    Array01343a80<T *> array; /* +0x18: the third list's objects */
    u32 updated;              /* +0x30: their count after the last update() */
    Lock059458a4 lock;        /* +0x34 */
};

#endif
