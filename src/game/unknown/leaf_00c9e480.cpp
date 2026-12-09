/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_state00c9e680.h"

/* derived names: the object at 0x5938c40 as the heap reads it: slot 14
 * gives a block of `size` bytes (`call [rax+0x70]`, the size still in
 * esi), the block slot 15 takes back (leaf_00c9e2b0.cpp) */
class Game00c9e480 /* derived name */
{
  public:
    virtual void slot0();                /* derived name; not traced */
    virtual void slot1();                /* derived name; not traced */
    virtual void slot2();                /* derived name; not traced */
    virtual void slot3();                /* derived name; not traced */
    virtual void slot4();                /* derived name; not traced */
    virtual void slot5();                /* derived name; not traced */
    virtual void slot6();                /* derived name; not traced */
    virtual void slot7();                /* derived name; not traced */
    virtual void slot8();                /* derived name; not traced */
    virtual void slot9();                /* derived name; not traced */
    virtual void slot10();               /* derived name; not traced */
    virtual void slot11();               /* derived name; not traced */
    virtual void slot12();               /* derived name; not traced */
    virtual void slot13();               /* derived name; not traced */
    virtual void *slot14(unsigned size); /* derived name */
};

extern Game00c9e480 *D_5938c40;

/* derived name: the heap set up over a block of `size` bytes it takes from
 * the object at 0x5938c40 (+0x30 set: the destructor gives it back there);
 * 0 when no block was given (FUN_00c50890's caller tests it) */
// NONMATCHING: 112/115, 497 bytes both: FUN_00c9e680's residual (the attribute's address made again
// before its destroy and the mutex's result in r12d in the base; here the result is spilled)
// Round 1657E (machine dumps, no source compile): a spill-weight question, not a source one.
// Greedy splits the attribute's address (a frame `lea`, rematerialisable) into the lea and a
// COPY-defined remainder held in r12. 3.7.1's isRematerializable (CalcSpillWeights.cpp:75-93)
// looks only at the defining instruction, so the remainder (defined by the split's COPY) is not
// halved, outweighs the mutex's result, and the result is spilled. 4.0.0's version of the same
// function traces the copies a split introduced ("Trace copies introduced by live range
// splitting", CalcSpillWeights.cpp:94-116), the remainder weighs half, the result evicts it and
// its last use is made again: the same link bitcode under 4.0.0's code generator gives the
// base's three instructions here (`lea rdi, [rbp-0x38]; mov r12d, eax; test r12d, r12d`).
// Held: a region-wide compiler question (that change carried back to the 3.7.1 line).
int FUN_00c9e480(Object016b8bb0 *heap, unsigned size)
{
    void *block = D_5938c40->slot14(size);
    if (!block)
        return 0;
    heap->block28 = block;
    heap->fromGame30 = 1;
    setUp(heap, (char *)block, size);
    return 1;
}
