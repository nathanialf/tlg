/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_game_block.h"
#include "tlg_game_buffer00d650e0.h"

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

/* derived name: the block resized to `size` bytes: a new one taken with the
 * table's first heap as the thread's for the allocation (from the member at
 * +0x48 of 0x5938c40 when bit 1 of the flags is set), the old contents
 * copied, the rest cleared, and the old block released */
// NONMATCHING: 112/116 in a mini with leaf_00ebf3f0.cpp (the release inlined) and leaf_0139e0d0.cpp,
// 404 vs 400 bytes: on the malloc path the thread's heap is set to the known-null heap as a constant
// (`mov qword [rax], 0`), where the base stores the register holding the table's first entry
// (`mov [rax], rbx`, 0xc24f25): the null not propagated into that store in the base
void FUN_00c24e60(Buffer00d650e0 *buffer, unsigned size)
{
    char *old = static_cast<char *>(buffer->block);
    const unsigned oldSize = buffer->count;
    char *data = old;
    if (size) {
        ThreadHeapScope05943280 scope(D_5943280[0]);
        if (buffer->flags & 2)
            buffer->block = D_5938c40->unknown48->slot11(size, 0x10);
        else
            buffer->block = allocateBlock(size, 0x10);
        if (buffer->block) {
            buffer->count = size;
            data = static_cast<char *>(buffer->block);
        } else {
            data = 0;
        }
    }
    if (old) {
        memcpy(data, old, oldSize < size ? oldSize : size);
        if (oldSize < size)
            memset(static_cast<char *>(buffer->block) + oldSize, 0, size - oldSize);
        FUN_00ebf3f0(old);
    }
}
