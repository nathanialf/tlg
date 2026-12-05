/* src/include/tlg_game_object016c8208.h: the class whose vtable is at
 * 0x16c8208 (config/vtables.derived.base.txt, stored by its constructor
 * 0xd69070 and its destructor 0xd693d0; slots 13 and 18 are pure) and whose
 * slot 15 the vtable at 0x16b9d90 (config/vtables.base.txt, stored by
 * 0xcffd90) keeps (game region; docs/TARGETS.md). Every name here is
 * derived. Slots 0 to 4 are Object016b9108's (0xcb66f0 at 2, 0x1af750 at 3
 * and 4). */
#ifndef TLG_GAME_OBJECT016C8208_H
#define TLG_GAME_OBJECT016C8208_H

#include "tlg_game_object016b9108.h"
#include "tlg_sce_kernel.h"

/* derived names: what a batch waits on: done when its state at +0x78 is 0,
 * or 1 for the kind 3 at +0x80 */
struct Job00d6bce0 { /* derived name */
    u8 unknown0[0x78];
    int state; /* +0x78 */
    u8 unknown7c[0x4];
    int kind; /* +0x80 */

    bool finished() const /* derived name */
    {
        return kind == 3 ? state == 1 : state == 0;
    }
};

/* derived names: a batch of jobs, linked through +0x90 */
struct Batch00d6bce0 { /* derived name */
    u8 unknown0[0x40];
    Job00d6bce0 **jobs; /* +0x40 */
    u32 count;          /* +0x48 */
    u8 unknown4c[0x44];
    Batch00d6bce0 *next; /* +0x90 */

    bool finished() const /* derived name */
    {
        for (u32 i = 0; i < count; ++i) {
            if (!jobs[i]->finished())
                return false;
        }
        return true;
    }
};

/* derived names: a singly linked list of batches with its last */
struct BatchList00d6bce0 { /* derived name */
    Batch00d6bce0 *first;
    Batch00d6bce0 *last;

    /* takes `batch` out, `previous` the batch before it or null */
    void remove(Batch00d6bce0 *previous, Batch00d6bce0 *batch) /* derived name */
    {
        if (previous)
            previous->next = batch->next;
        else
            first = batch->next;
        if (last == batch)
            last = previous;
        batch->next = 0;
    }

    void append(Batch00d6bce0 *batch) /* derived name */
    {
        if (last)
            last->next = batch;
        else
            first = batch;
        last = batch;
        batch->next = 0;
    }
};

class Object016c8208 : public Object016b9108 /* derived name */
{
  public:
    virtual ~Object016c8208(); /* 0xd693d0 */
    virtual void slot5();      /* derived name; not traced */
    virtual void slot6();      /* derived name; 0xd6a950 */
    virtual void slot7();      /* derived name; not traced */
    virtual void slot8();      /* derived name; not traced */
    virtual void slot9();      /* derived name; 0x13b3a90 */
    virtual void slot10();     /* derived name; 0xd6a930 */
    virtual void slot11();     /* derived name; not traced */
    virtual void slot12();     /* derived name; 0x13b3aa0 */
    virtual void slot13() = 0; /* derived name */
    virtual void slot14();     /* derived name; not traced */
    /* slot 15 (0xd6bce0): moves every finished batch from the pending list
     * to the finished one; then waits on the semaphore at +0x1b0 when none
     * is finished and the flag at +0x110 is set, else yields */
    virtual void collectFinished(); /* derived name */
    virtual void slot16();          /* derived name; not traced */
    virtual void slot17();          /* derived name; not traced */
    virtual void slot18() = 0;      /* derived name */

  private:
    u8 unknown24[0x34];
    BatchList00d6bce0 pending;  /* +0x58 */
    BatchList00d6bce0 finished; /* +0x68 */
    u8 unknown78[0x98];
    int waits; /* +0x110 */
    u8 unknown114[0x9c];
    SceKernelSema sema; /* +0x1b0 */
};

#endif
