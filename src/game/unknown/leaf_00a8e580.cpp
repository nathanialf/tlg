/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b2930.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_scopedlock059458a4.h"

/* derived names: what a behaviour node is run with, marked "XCIA" in its
 * first four bytes (0xa8e6cf). +0x8, the step and the table are left to the
 * class over it (0xa8e70e to 0xa8e72f) */
class BhvContext00a8e580 /* derived name */
{
  public:
    BhvContext00a8e580(Owner05943280 *heap, Object016b9108 *instanceSet)
        : mark(0x41494358), unknown4(0), unknown10(0), heap(heap), unknown28(0),
          instanceSet(instanceSet), unknown38(0), unknown40(0), unknown48(0), unknownd8(0)
    {
    }

    int mark;            /* +0x0 */
    int unknown4;        /* +0x4: 0 from the constructor */
    int unknown8;        /* +0x8 */
    float step;          /* +0xc */
    void *unknown10;     /* +0x10: null from the constructor */
    Owner05943280 *heap; /* +0x18 */
    u8 unknown20[0x8];
    void *unknown28;             /* +0x28: null from the constructor */
    Object016b9108 *instanceSet; /* +0x30: "BhvNodeInstanceSet" */
    int unknown38;               /* +0x38: 0 from the constructor */
    void *unknown40;             /* +0x40: null from the constructor */
    void *unknown48;             /* +0x48: null from the constructor */
    Table00c1c0e0 *table;        /* +0x50 */
    u8 unknown58[0x80];
    int unknownd8; /* +0xd8: 0 from the constructor */
    u8 unknowndc[0x14];
};

/* derived names: the same with the objects it is run for: 0x120 bytes made
 * on the component's own heap for one run (0xa8e68f) */
class OwnedBhvContext00a8e580 : public BhvContext00a8e580 /* derived name */
{
  public:
    OwnedBhvContext00a8e580(Owner05943280 *heap, Object016b9108 *instanceSet, Table00c1c0e0 *table,
                            float step)
        : BhvContext00a8e580(heap, instanceSet)
    {
        unknown8 = 0;
        this->table = table;
        for (int i = 0; i < 5; ++i)
            owners[i] = 0;
        this->step = step;
    }

    /* from the heap (0xa8e68f to 0xa8e6a8) and back to it (0xa8e753 to
     * 0xa8e788) */
    static void *operator new(size_t size, Owner05943280 *heap)
    {
        return heap->slot4(size, 32, 1);
    }

    static void operator delete(void *block)
    {
        releaseBlock(block);
    }

    void *owners[5]; /* +0xf0: the node, then the component that runs the behaviour */
    u8 unknown118[0x8];
};

/* derived names: a behaviour node ("BhvNode"): its slot 5 runs it */
class BhvNode00a8e580 : public Object016b9108 /* derived name */
{
  public:
    virtual void slot5(BhvContext00a8e580 *context); /* derived name */
};

/* slot 21 of the vtable at 0x16b2930: unless the object is suspended, the
 * behaviour node at +0x150 run for the step, under the object's lock */
void Object016b2930::slot21(float step)
{
    ScopedLock059458a4 held(lock444);
    if (suspend || !bhvNode150.get())
        return;
    OwnedBhvContext00a8e580 *context = new (heap.get())
        OwnedBhvContext00a8e580(heap.get(), bhvNodeInstanceSet.get(), table158, step);
    context->owners[0] = node;
    context->owners[1] = this;
    static_cast<BhvNode00a8e580 *>(bhvNode150.get())->slot5(context);
    delete context;
}
