/* src/include/tlg_game_object016aeab0.h: the class whose vtable is at
 * 0x16aeab0 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AEAB0_H
#define TLG_GAME_OBJECT016AEAB0_H

#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object013d35e0.h"
#include "tlg_game_object016aea40.h"
#include "tlg_game_object016b85e0.h"

/* derived name: the kind of pool the class below refers to at +0x250;
 * nothing of it is traced but its base */
class Pool00822600 : public Object016a76f8 /* derived name */
{
};

/* derived names: the class whose vtable is at 0x16aeab0
 * (config/vtables.derived.base.txt, stored by its creator FUN_00822000, where
 * its constructor is inlined, and by its complete destructor 0x822440, its row
 * named for it, D15), derived from Object016b85e0 (the creator calls that
 * class's constructor 0xc55320 first). It holds three counted references, at
 * +0x238, +0x240 and +0x250 (the last a pool's), released by the destructor in the other order
 * before the base's destructor, and an int at +0x248, 3 from the constructor:
 * the creator clears 0x238 to 0x258 in one store (`vmovups [r15+0x238],
 * ymm0`), then stores the 3. 0x260 bytes (`mov edi, 0x260` before operator
 * new in the creator): a derived class's first field is at +0x25c. The destructor is not written, so nothing here emits
 * the vtable. */
class Object016aeab0 : public Object016b85e0 /* derived name */
{
  public:
    /* every field cleared, then the int's 3 in the body: the base's
     * one store clears +0x248 with the others before the 3 */
    Object016aeab0(const Name &name) : Object016b85e0(name), attr(0), unknown24c(0)
    {
        attr = 3;
    }

    /* the derived classes' constructor: the same, then the int at +0x258
     * after the 3 (0x670560's Object016ac108 and 0x344670's Object016a87b8:
     * `mov dword [r15+0x248], 3; mov dword [r15+0x258], -1` before their
     * vptr; their destructors tail-call 0x822440, so no class lies between) */
    Object016aeab0(const Name &name, int value) : Object016b85e0(name), attr(0), unknown24c(0)
    {
        attr = 3;
        unknown258 = value;
    }

    virtual ~Object016aeab0();

    /* FUN_00822600 (leaf_00822250.cpp): the pool at +0x250 given up
     * (PoolRef01343090::shutdown()), then the object handed to FUN_00c57220;
     * called first by the destructor's body (0x822457) and by
     * Object016c7948's slot 15 on the edge it takes out (0x823bb0) */
    void FUN_00822600(); /* derived name */

    /* slot 10 (FUN_00822740, leaf_00822740.cpp): the two objects marked
     * (bit 1 of their +0x238) when the record the game keeps at
     * 0x57c9390's +0x68 has a current object and the int at +0x24c is set
     * or either object has its name; the int argument is not read */
    virtual void slot10(int flag); /* derived name */
    virtual void slot11();         /* derived name; FUN_01354770, not traced */
    virtual void slot12();         /* derived name; FUN_001af750 (an empty body), not traced */

    /* Object016c7948's slot 11 on each edge, as Object016aea40's: the
     * pool's word at +0x48 reset when there is a pool */
    void resetPool() /* derived name */
    {
        if (Pool00822600 *pool = pool250.get())
            pool->resetLayer();
    }

    /* the same with the pool made first when there is none (FUN_002054d0
     * with 0), then slot 11 run when bit 0 of +0x24 is set */
    void refreshPool() /* derived name */
    {
        if (!pool250.get()) {
            pool250.make(this, 0);
            if (!pool250.get())
                return;
        }
        pool250.get()->resetLayer();
        if (unknown24 & 1)
            slot11();
    }

    /* the edge's index in its graph's PathEdge (0x134d14e: stored before the
     * index is put in the lists of its two nodes) */
    void setIndex(int index) /* derived name */
    {
        unknown258 = index;
    }

    /* the two nodes the edge joins (FUN_0034c810 reads them in line) */
    Object016aea40 *first() const /* derived name */
    {
        return held238.get();
    }

    Object016aea40 *second() const /* derived name */
    {
        return held240.get();
    }

    /* the way from the first node to the second, of unit length, zero where
     * a node is missing (leaf_00822740.cpp). A function of another unit to
     * FUN_006709d0, which the link holds in line there twice: the first
     * node's y and z are read again (0x670aa6, 0x670ab6) after its position
     * was copied whole (0x670a61), where one unit reads them once */
    Float4A direction() const; /* derived name */

    /* the two objects put in (Object016c7948's slot 13, 0x823766 to
     * 0x8238cf: each by compare-and-swap) */
    void join(Object016aea40 *from, Object016aea40 *to) /* derived name */
    {
        held238.set(from);
        held240.set(to);
    }

    /* bit 0 of "attr", set by the constructor: FUN_003512a0 passes over an
     * edge without it */
    bool isOpen() const /* derived name */
    {
        return (attr & 1) != 0;
    }

  protected:
    /* the two ends, registered "PathNode"; the derived classes'
     * destructors take the two objects' children out
     * (FUN_00510e10) */
    Ref00503fb0<Object016aea40> held238; /* +0x238 */
    Ref00503fb0<Object016aea40> held240; /* +0x240 */

  private:
    int attr;       /* +0x248: registered; 3 from the constructor */
    int unknown24c; /* +0x24c: 0 from the constructor; slot 12 (0x822740) tests it */
    PoolRef01343090<Pool00822600> pool250; /* +0x250 */

  protected:
    /* +0x258: set only by the derived classes' constructors and by setIndex(); Object016ab0c8's
     * type registration names it "Hash" */
    int unknown258;
};

extern Type00503fb0 *D_581b930; /* derived name: the type of Object016aeab0 */

#endif
