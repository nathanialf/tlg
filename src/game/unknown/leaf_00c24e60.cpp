/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_game_block.h"

/* derived names: the member at +0x48 of the object at 0x5938c40; its slot
 * 11 gives a block of a size at an alignment (its class not traced) */
class Member05938c40_48 /* derived name */
{
  public:
    virtual void slot0();                                    /* derived name; not traced */
    virtual void slot1();                                    /* derived name; not traced */
    virtual void slot2();                                    /* derived name; not traced */
    virtual void slot3();                                    /* derived name; not traced */
    virtual void slot4();                                    /* derived name; not traced */
    virtual void slot5();                                    /* derived name; not traced */
    virtual void slot6();                                    /* derived name; not traced */
    virtual void slot7();                                    /* derived name; not traced */
    virtual void slot8();                                    /* derived name; not traced */
    virtual void slot9();                                    /* derived name; not traced */
    virtual void slot10();                                   /* derived name; not traced */
    virtual void *slot11(unsigned size, unsigned alignment); /* derived name: an allocation */
};

struct Object05938c40 { /* derived name */
    u8 unknown0[0x48];
    Member05938c40_48 *unknown48; /* +0x48 */
};

extern Object05938c40 *D_5938c40;

/* derived names: a block of bytes, its size at +0x8 (FUN_00d66530's records
 * keep one at +0x50) */
struct Block00c24e60 { /* derived name */

    /* a new block of `count` bytes in place of the pointer, kept with its
     * size when it was given; null when it was not */
    char *allocate(unsigned count) /* derived name */
    {
        if (flags & 2)
            data = static_cast<char *>(D_5938c40->unknown48->slot11(count, 0x10));
        else
            data = static_cast<char *>(allocateBlock(count, 0x10));
        if (!data)
            return 0;
        size = count;
        return data;
    }

    char *data;     /* +0x0 */
    unsigned size;  /* +0x8 */
    unsigned flags; /* +0xc: bit 1, the block comes from the member at +0x48 of 0x5938c40 */
};

/* derived name: the block resized to `size` bytes: a new one taken with the
 * table's first heap as the thread's for the allocation (from the member at
 * +0x48 of 0x5938c40 when bit 1 of the flags is set), the old contents
 * copied, the rest cleared, and the old block released */
// NONMATCHING: 112/116 in a mini with leaf_00ebf3f0.cpp (the release inlined) and leaf_0139e0d0.cpp,
// 404 vs 400 bytes: on the malloc path the thread's heap is set to the known-null heap as a constant
// (`mov qword [rax], 0`), where the base stores the register holding the table's first entry
// (`mov [rax], rbx`, 0xc24f25): the null not propagated into that store in the base
void FUN_00c24e60(Block00c24e60 *block, unsigned size)
{
    char *old = block->data;
    const unsigned oldSize = block->size;
    char *data = old;
    if (size) {
        ThreadHeapScope05943280 scope(D_5943280[0]);
        data = block->allocate(size);
    }
    if (old) {
        memcpy(data, old, oldSize < size ? oldSize : size);
        if (oldSize < size)
            memset(block->data + oldSize, 0, size - oldSize);
        FUN_00ebf3f0(old);
    }
}
