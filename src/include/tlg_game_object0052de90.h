/* src/include/tlg_game_object0052de90.h: the task of the jobs FUN_0133de30
 * makes and what their function FUN_0052d3e0 works on (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT0052DE90_H
#define TLG_GAME_OBJECT0052DE90_H

#include "tlg_game_job00d680b0.h"
#include "tlg_types.h"

/* derived names: an entry of the list: slot 16 called with a float when the
 * int at +0x30 is set */
class Entry0052d3e0 /* derived name */
{
  public:
    virtual void slot0();             /* derived name; not traced */
    virtual void slot1();             /* derived name; not traced */
    virtual void slot2();             /* derived name; not traced */
    virtual void slot3();             /* derived name; not traced */
    virtual void slot4();             /* derived name; not traced */
    virtual void slot5();             /* derived name; not traced */
    virtual void slot6();             /* derived name; not traced */
    virtual void slot7();             /* derived name; not traced */
    virtual void slot8();             /* derived name; not traced */
    virtual void slot9();             /* derived name; not traced */
    virtual void slot10();            /* derived name; not traced */
    virtual void slot11();            /* derived name; not traced */
    virtual void slot12();            /* derived name; not traced */
    virtual void slot13();            /* derived name; not traced */
    virtual void slot14();            /* derived name; not traced */
    virtual void slot15();            /* derived name; not traced */
    virtual void slot16(float value); /* derived name */

    u8 unknown8[0x28];
    int unknown30; /* +0x30 */
};

/* derived names: the entries (+0xb8 of the list FUN_0133de30 reads) and
 * their count */
struct List0052d3e0 {        /* derived name */
    Entry0052d3e0 **entries; /* +0x0 */
    u32 count;               /* +0x8 */
};

/* derived names: the task as its function reads it */
struct Work0052d3e0 { /* derived name */
    u8 unknown0[0x10];
    List0052d3e0 *list; /* +0x10 */
    int *remaining;     /* +0x18 */
    int *finished;      /* +0x20 */
    int *started;       /* +0x28 */
};

void FUN_0052d3e0(Work0052d3e0 *work); /* derived name */

/* derived names: the task (vtable 0x16ab2e8, stored by FUN_0133de30: its
 * own destructors, the complete one empty, FUN_0052de90, and the deleting
 * one FUN_0052dea0): the list, the count of entries left to take, and the
 * counts of the workers finished and started */
class Object0052de90 : public JobTask00d680b0 /* derived name */
{
  public:
    /* volatile: the creator's finished count, which it reads while the jobs raise it */
    Object0052de90(List0052d3e0 *list, int *remaining, volatile int *finished, int *started)
        : list(list), remaining(remaining), finished(finished), started(started)
    {
    }

    virtual ~Object0052de90();

    List0052d3e0 *list;     /* +0x10 */
    int *remaining;         /* +0x18 */
    volatile int *finished; /* +0x20: volatile, the creator's waited-on count */
    int *started;           /* +0x28 */
};

#endif
