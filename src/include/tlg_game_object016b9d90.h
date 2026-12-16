/* src/include/tlg_game_object016b9d90.h: the class whose vtable is at
 * 0x16b9d90 (config/vtables.base.txt, stored by its factory 0xcffd90, which
 * allocates 0x1c0 bytes and builds the object on 0xd69070), derived from
 * Object016c8208 (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_OBJECT016B9D90_H
#define TLG_GAME_OBJECT016B9D90_H

#include "tlg_game_object016c8208.h"
#include "tlg_sce_kernel.h"

/* FreeBSD's pthread.h: a thread whose resources go back when it ends,
 * with no join (FUN_00d004f0 passes 1) */
#define PTHREAD_CREATE_DETACHED 1

extern "C" {
/* the size of the guard below a thread's stack (NID El+cQ20DynU, verified
 * by tools/nid_names.py) */
int scePthreadAttrSetguardsize(pthread_attr_t *attr, unsigned long guardSize);
}

class Object016b9d90 : public Object016c8208 /* derived name */
{
  public:
    /* inlined in the creator FUN_00cffd90 (PS4TaskManager, 0x1c0 bytes): the base's
     * constructor out of line (0xd69070), then the vptr (0xcffeaa) */
    Object016b9d90() {}

    /* slot 8 (0xd6b0a0, leaf_00d6b0a0.cpp): the threads made are waited
     * for and let go, then the queues, the entries and the values emptied
     * and the pointer at 0x5989c08 cleared */
    virtual void slot8(); /* derived name */
    /* slot 13 (0xd004f0) */
    virtual pthread_t createThread(unsigned stackSize, void (*function)(void *argument),
                                   void *argument, int priority,
                                   const char *name); /* derived name */
    /* slot 18 (0xd003b0) */
    virtual int startWorker(Worker00d003b0 *worker); /* derived name */
    /* slot 0 (0xd00380, leaf_00d00380.cpp): an empty body, the base's
     * destructor 0xd693d0 a tail call; slot 1 (0xd00390) is the deleting
     * one */
    virtual ~Object016b9d90();
};

#endif
