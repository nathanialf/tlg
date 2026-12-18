/* src/include/tlg_game_task00ce9460.h: the work FUN_00ce5af0, FUN_00ce16f0
 * and FUN_00ce5e60 split across jobs when their list holds more than 19
 * objects (FUN_00d680b0's job, its task at +0x30 of the job with the vtable
 * 0x16b9698): a range of the list, each object's virtual handed the caller's
 * argument, and the count of finished parts raised at the end. Every name
 * here is derived. */
#ifndef TLG_GAME_TASK00CE9460_H
#define TLG_GAME_TASK00CE9460_H

#include "tlg_game_job00d680b0.h"
#include "tlg_types.h"
#include <xmmintrin.h>

/* derived names: an object of the list: slots 6 to 8 are the three
 * passes; their parameters not traced past the pointer each takes */
class Element00ce9460 /* derived name */
{
  public:
    virtual void slot0();             /* derived name; not traced */
    virtual void slot1();             /* derived name; not traced */
    virtual void slot2();             /* derived name; not traced */
    virtual void slot3();             /* derived name; not traced */
    virtual void slot4();             /* derived name; not traced */
    virtual void slot5();             /* derived name; not traced */
    virtual void slot6(void *value);  /* derived name; FUN_00ce9460's pass */
    virtual void slot7(void *member); /* derived name; FUN_00ce94d0's pass */
    virtual void slot8(void *member); /* derived name; FUN_00ce61d0's pass */

    u8 unknown8[0xe];
    u8 flags16; /* +0x16: bit 1 set, FUN_00ce93e0 hands the object to FUN_00cdcdd0 */
    u8 unknown17[0x20 - 0x17];
    unsigned flags20; /* +0x20: FUN_00ce4c90 hands on an object with bit 0 or 1 set */
};

/* derived names: the list's array: its block first, then its count; an
 * element read at a signed index (`movsxd` at each use under the unsigned
 * counter). Of objects of the class T: the passes' objects (Element00ce9460)
 * for FUN_00ce5af0, FUN_00ce5e60 and FUN_00ce3e20, the motors
 * (Target00ea8480, the queue's +0x1d0) for FUN_00ce4970 */
template <class T> struct List00ce9460 { /* derived name */

    T *at(int index) const
    {
        return elements[index];
    }

    T **elements;   /* +0x0 */
    unsigned count; /* +0x8 */
};

/* derived names: what a pass is handed: the event FUN_00ce1560 and
 * FUN_00ce11b0 build from +0x39c, +0x3b8 and +0x3bc of the member (the
 * absolute value of the float, the two ints, and whether the value is
 * below 1e-5) and hand slot 12 and the callback at +0x20; FUN_00ce1fd0
 * makes one of 0, 0, 1 and 0 field by field (one 4-byte, one 8-byte and
 * one 4-byte store) */
struct Pass00ce9460 { /* derived name */
    float magnitude;  /* +0x0 */
    int unknown4;     /* +0x4 */
    int small;        /* +0x8 */
    int unknownc;     /* +0xc */
};

/* derived names: the caller's argument: a pointer at +0, which slot 6 is
 * handed, and the four ints at +0x8 whose address slots 7 and 8 are handed
 * (FUN_00ce1fd0 points +0 at its own four ints for slot 6, then puts the
 * member there and a copy of them at +0x8 for slot 7) */
struct Argument00ce9460 { /* derived name */
    void *value;          /* +0x0 */
    Pass00ce9460 pass;    /* +0x8 */
};

/* derived names: the task at +0x30 of the job, as its function sees it;
 * the creators' classes below fill it (their stores from +0x30: the vptr, a
 * zero, then the argument, the list, the range and the count of finished
 * parts, a local of the creator's) */
template <class T> class Task00ce9460 : public JobTask00d680b0 /* derived name */
{
  public:
    Argument00ce9460 *argument;  /* +0x10 */
    List00ce9460<T> *list;       /* +0x18 */
    unsigned begin;              /* +0x20 */
    unsigned end;                /* +0x24 */
    volatile unsigned *finished; /* +0x28: the creator's count, raised by each part's thread */
};

/* derived names: the task FUN_00ce5af0 makes for FUN_00ce9460 (vtable
 * 0x16b9688: its destructors 0xce9590 and 0xce95a0) */
class Object00ce9590 : public Task00ce9460<Element00ce9460> /* derived name */
{
  public:
    Object00ce9590(
        Argument00ce9460 *argument, List00ce9460<Element00ce9460> *list, unsigned begin,
        unsigned end,
        // volatile: the creator's count, raised by the parts' threads while the creator reads it before each compare (0xce5e23, 0xce5e38)
        volatile unsigned *finished)
    {
        this->argument = argument;
        this->list = list;
        this->begin = begin;
        this->end = end;
        this->finished = finished;
    }

    virtual ~Object00ce9590();
};

/* derived names: the task FUN_00ce5e60 makes for FUN_00ce94d0 (vtable
 * 0x16b9668: its destructors 0xce9570 and 0xce9580) */
class Object00ce9570 : public Task00ce9460<Element00ce9460> /* derived name */
{
  public:
    Object00ce9570(
        Argument00ce9460 *argument, List00ce9460<Element00ce9460> *list, unsigned begin,
        unsigned end,
        // volatile: the creator's count, raised by the parts' threads while the creator reads it before each compare (0xce5e23, 0xce5e38)
        volatile unsigned *finished)
    {
        this->argument = argument;
        this->list = list;
        this->begin = begin;
        this->end = end;
        this->finished = finished;
    }

    virtual ~Object00ce9570();
};

/* derived names: the task FUN_00ce3e20 makes for FUN_00ce93e0 (vtable
 * 0x16b96a8: its destructors 0xce9670 and 0xce9680) */
class Object00ce9670 : public Task00ce9460<Element00ce9460> /* derived name */
{
  public:
    Object00ce9670(
        Argument00ce9460 *argument, List00ce9460<Element00ce9460> *list, unsigned begin,
        unsigned end,
        // volatile: the creator's count, raised by the parts' threads while the creator reads it before each compare (0xce5e23, 0xce5e38)
        volatile unsigned *finished)
    {
        this->argument = argument;
        this->list = list;
        this->begin = begin;
        this->end = end;
        this->finished = finished;
    }

    virtual ~Object00ce9670();
};

#endif
