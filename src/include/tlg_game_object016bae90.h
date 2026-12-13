/* src/include/tlg_game_object016bae90.h: the class whose vtable is at 0x016bae90 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016BAE90_H
#define TLG_GAME_OBJECT016BAE90_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object01367090.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016b9108.h"

/* derived names: the objects the arrays at +0x250 and +0x298 hold
 * (counted, derived from the root class, two kinds); not traced. Each
 * array's destructor over its kind is this unit's alone and has one caller,
 * so the link inlines both in the destructor below, as the base shows (no
 * call to 0x134f620 for them) */
class Element250016bae90 : public Object016b9108
{
};

class Element298016bae90 : public Object016b9108
{
};

/* derived name: an element of the array at +0x8338, 24 bytes (`lea rax,
 * [rax+rax*2]; lea rdi, [rcx+rax*8]`): a pair of references first, whose
 * destructor FUN_01367090 is called on each; the rest is not traced */
struct Element8338016bae90 {
    Object01367090 pair; /* +0x0 */
    u8 unknown10[0x8];
};

/* derived name: a table of 4096 counted references used as a ring queue:
 * the read index at +0x8000 and the write index at +0x8004, both taken
 * modulo 4096 (`and eax, 0xfff` at 0xd8d39a), under the lock at +0x8008
 * (FUN_00d8c910's drain takes each reference out and drops it, then sets
 * both indices to zero). Made empty: the references null, the indices
 * zero, the lock free, then the whole table cleared again (0xd8b13c to
 * 0xd8b169: a memset of 0x8000 bytes on each side of the three stores).
 * Its destructor releases each reference first to last before the
 * references themselves are torn down, last first */
struct RefTable016bae90 {
    RefTable016bae90() : readIndex(0), writeIndex(0)
    {
        memset(references, 0, sizeof(references));
    }

    ~RefTable016bae90()
    {
        for (unsigned long i = 0; i < 0x1000; ++i)
            references[i].release();
    }

    Ref00503fb0<Object016b9108> references[0x1000];
    /* volatile: the queue's indices, shared between the threads that put
     * references in and take them out; the drain reads the read index again
     * at 0xd8d390 after its test at 0xd8d36e with nothing stored between */
    volatile unsigned readIndex;  /* +0x8000 */
    volatile unsigned writeIndex; /* +0x8004 */
    Lock059458a4 lock;            /* +0x8008 */
};

/* derived names: the class whose vtable is at 0x16bae90
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00d8af80
 * and its destructor FUN_00d8b1e0), derived from Object016b85e0 (its
 * destructor 0xc55550): the base's slots and fields are not traced, so the
 * bytes below the first member here are the base's or this class's. Its
 * own fields are traced where the destructor tears them down: arrays of
 * counted references at +0x250 to +0x2b0 and +0x308, references at +0x2c8
 * to +0x300, a table of references at +0x328 and an array of pairs at
 * +0x8338. */
class Object016bae90 : public Object016b85e0 /* derived name */
{
  public:
    /* FUN_00d8af80: its creator FUN_00d8ae20 calls it (0x8360 bytes) */
    Object016bae90(const Name &name);
    virtual ~Object016bae90();

  private:
    int unknown238; /* +0x238 */
    int unknown23c; /* +0x23c */
    int unknown240; /* +0x240 */
    u8 unknown244[0x4];
    void *unknown248; /* +0x248: a pointer (a quadword zero) */
    Array01343a80<Ref00503fb0<Element250016bae90>> array250; /* +0x250 */
    Array01343a80<Ref00503fb0<Object016b9108>> array268;     /* +0x268 */
    Array01343a80<Ref00503fb0<Object016b9108>> array280;     /* +0x280 */
    Array01343a80<Ref00503fb0<Element298016bae90>> array298; /* +0x298 */
    Array01343a80<Ref00503fb0<Object016b9108>> array2b0;     /* +0x2b0 */
    Ref00503fb0<Object016b9108> held2c8;                     /* +0x2c8 */
    Ref00503fb0<Object016b9108> held2d0;                     /* +0x2d0 */
    Ref00503fb0<Object016b9108> held2d8;                     /* +0x2d8 */
    Ref00503fb0<Object016b9108> held2e0;                     /* +0x2e0 */
    Ref00503fb0<Object016b9108> held2e8;                     /* +0x2e8 */
    Ref00503fb0<Object016b9108> held2f0;                     /* +0x2f0 */
    Ref00503fb0<Object016b9108> held2f8;                     /* +0x2f8 */
    Ref00503fb0<Object016b9108> held300;                     /* +0x300 */
    Array01343a80<Ref00503fb0<Object016b9108>> array308;     /* +0x308 */
    u8 unknown320[0x8];
    RefTable016bae90 table328;                    /* +0x328 */
    Array01343a80<Element8338016bae90> array8338; /* +0x8338 */
    int unknown8350;                              /* +0x8350 */
    u8 unknown8354[0xc];
};

/* the registrations name the class of 0x8360 bytes whose type the
 * registration FUN_00e10cd0 stores here (`mov [0x598a9f0], rax` at
 * 0xe47519) World; its creator FUN_00d8ae20 leaves it for the root's
 * constructor, FUN_00cefda0 tests a node against it */
extern Type00503fb0 *D_598a9f0;

#endif
