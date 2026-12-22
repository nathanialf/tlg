/* src/include/tlg_game_object016aea40.h: the class whose vtable is at
 * 0x16aea40 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AEA40_H
#define TLG_GAME_OBJECT016AEA40_H

#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object013d35e0.h"
#include "tlg_game_object016b85e0.h"

/* derived name: the kind of pool the class below refers to at +0x240;
 * nothing of it is traced but its base */
class Pool00822250 : public Object016a76f8 /* derived name */
{
};

/* derived names: the class whose vtable is at 0x16aea40
 * (config/vtables.derived.base.txt, stored by its creator FUN_00821ea0, where
 * its constructor is inlined, and by its complete destructor 0x822190, its row
 * named for it, D15), derived from Object016b85e0 (the creator calls that
 * class's constructor 0xc55320 first). It holds a counted reference to a pool at +0x240,
 * null from the constructor (`mov qword [r15+0x240], 0` after the vptr in
 * the creator, before the derived vptr in its derived classes' creators) and
 * released by the destructor before the base's destructor. 0x250 bytes (`mov
 * edi, 0x250` before operator new in the creator): the base's 16-byte rows
 * (`vmovaps [rbx+0x70]` in 0xc55320, its Float4A at +0x70) align the class, so a derived class's
 * first field is at +0x248, in the tail (leaf_00670840.cpp). The destructor
 * (leaf_00822190.cpp) is the key function. */
class Object016aea40 : public Object016b85e0 /* derived name */
{
  public:
    Object016aea40(const Name &name) : Object016b85e0(name) {}

    virtual ~Object016aea40();

    /* FUN_00822250 (leaf_00822250.cpp): the pool at +0x240 given up
     * (PoolRef01343090::shutdown()), then the object handed to FUN_00c57220;
     * called first by the destructor's body (0x8221a7) */
    void FUN_00822250(); /* derived name */

    /* slot 10 (FUN_00822430, leaf_00822430.cpp, a view): the int at +0x238
     * cleared; the int argument is not read */
    virtual void slot10(int flag); /* derived name */
    /* slot 11 (FUN_01354770, leaf_01354770.cpp, a view): slot 10 called with
     * 0; Object016a8910 has its own (FUN_0035b4e0). Object016c7948's slot 11
     * (FUN_00822e90) calls it on each node */
    virtual void slot11(); /* derived name */

    /* Object016c7948's slot 11 on each node: the pool's word at +0x48 reset
     * when there is a pool */
    void resetPool() /* derived name */
    {
        if (Pool00822250 *pool = pool240.get())
            pool->resetLayer();
    }

    /* the same with the pool made first when there is none (FUN_002054d0
     * with 1), then slot 11 run when bit 0 of +0x24 is set */
    void refreshPool() /* derived name */
    {
        if (!pool240.get()) {
            pool240.make(this, 1);
            if (!pool240.get())
                return;
        }
        pool240.get()->resetLayer();
        if (unknown24 & 1)
            slot11();
    }

    /* +0x238: not set by the constructor; Object016a8748's sets it
     * (0x3442a0), an edge's slot 10 sets its bit 1 (FUN_00822740) */
    int unknown238;

  protected:
    u8 unknown23c[0x4];
    PoolRef01343090<Pool00822250>
        pool240; /* +0x240: Object016a8910's slot 13 resets its word at +0x48 */
};

extern Type00503fb0 *D_581b928; /* derived name: the type of Object016aea40 */

#endif
