/* src/include/tlg_game_block.h: a block of the game's heaps and its release.
 * derived names throughout. A block carries a 16-byte header before it: a
 * tag byte, then at +0x2 the index of its owner in the table at 0x5943280. A
 * block tagged 10 whose owner is set goes back through slot 6 of the owner
 * with 1; any other goes to free. The release has a copy of its own in the
 * executable, FUN_00ebf3f0 (leaf_00ebf3f0.cpp), which the destructors that
 * own a block call (below), as do the arrays of elements with no
 * destructor; the arrays of elements with one hold the body in line
 * (tlg_game_array.h). */
#ifndef TLG_GAME_BLOCK_H
#define TLG_GAME_BLOCK_H

#include <stdlib.h>

#include "tlg_types.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

struct BlockHeader05943280 { /* derived name */
    u8 tag;
    u8 unknown1;
    u16 owner;
    u32 size;  /* +0x4: the block's size rounded to its alignment (FUN_00ca2540) */
    u32 total; /* +0x8: that size and the header's 16 bytes (FUN_00ca2540) */
    u8 unknownc[0x4];
};

/* derived names: the counted base of the heaps the table at 0x5943280
 * holds, whose vtable is at 0x16c8170 (four slots: the destructors
 * FUN_00c9cf90 and FUN_00c9cfb0, leaf_00c9cf90.cpp, the counted release
 * 0x69a0 and 0x13e90, which returns its argument). Its constructor
 * FUN_00c9cd10 (not written; its row named after it, D15) clears the count,
 * keeps a copy of the name (0x14b1768, freed by the destructor), sets the
 * index to -1 and +0x20 to 1, then looks for a free entry of the table
 * (0x400 entries) under the lock at 0x5945290. The deleting destructors free the
 * object through free. */
class Object00c9cf90 : public Counted00c14bc0 /* derived name */
{
  public:
    explicit Object00c9cf90(const char *name);
    virtual ~Object00c9cf90();
    virtual void slot3(); /* derived name; 0x13e90, not traced */

    /* made with malloc (0xa8ba71: `call malloc` for the 0x48 bytes of the
     * heap at 0x16b8bb0) and freed with free */
    static void *operator new(size_t size)
    {
        return malloc(size);
    }

    static void operator delete(void *p)
    {
        free(p);
    }

  protected:
    char *name10; /* +0x10: the copy of the name, freed by the destructor */

  public:
    unsigned index; /* +0x18: the owner's index in the table (0x12adad8: what a new array keeps) */

  protected:
    int unknown1c; /* +0x1c: 1 from the constructor of the heap at 0x16b8bb0; not traced */
    int unknown20; /* +0x20: 1 from the constructor; not traced */
};

/* derived names: a heap of the table: what the classes over the base
 * above add, the allocation slots (the base's vtable stops at slot 3) */
class Owner05943280 : public Object00c9cf90 /* derived name */
{
  public:
    explicit Owner05943280(const char *name) : Object00c9cf90(name) {}

    virtual void *slot4(unsigned size, unsigned alignment,
                        int flags); /* derived name: an allocation */
    virtual void *slot5(void *block, unsigned size, unsigned alignment,
                        int flags); /* derived name: a reallocation of a block it gave */
    virtual void slot6(void *block, int value); /* derived name; not traced */
};

enum { HEAP_TABLE_SIZE = 0x400 }; /* derived name */

/* the heaps, each held by a counted reference (func_00ca2280.cpp: the
 * array's destructor FUN_00ca23f0 drops them, the last first; a heap puts
 * itself in by exchange, 0xc9cd10) */
extern Ref00503fb0<Owner05943280> D_5943280[HEAP_TABLE_SIZE];

/* derived name: the heap at an index of the table, defined with the table
 * (func_00ca2280.cpp): an array's growth takes its first block from the one
 * its index names (tlg_game_array.h's grow()). Each unit calls it and the
 * link inlines it, as currentHeapIndex() below */
Owner05943280 *heapAt(unsigned index);

/* derived name: the heap a block's header names, null for a header not
 * tagged 10, defined with the table too. Each unit calls it and the link
 * inlines it: the null arm is gone where the function that grows is the
 * final one (FUN_00ce3150, 0xce33c1; FUN_00ce3790) and stays where the link
 * inlines that function once more (the same update() in FUN_013a3900,
 * 0x13a3b5d and five more). Inferred from that pair: the base holds no copy
 * of it, as of heapAt() */
Owner05943280 *ownerOfBlock(const void *block);

extern __thread Owner05943280 *D_16dc090; /* derived name: the calling thread's heap */

/* derived name: the index of the calling thread's heap in the table, 0 when
 * the thread has none: what a new array keeps as its owner. Defined out of
 * line (leaf_0139e0d0.cpp, with the thread's heap): each unit calls it and
 * the link inlines it, so the branch on the heap is not in a unit's blocks
 * when its vectoriser groups the stores (round 728E: Object016cdce0's
 * constructor 0x9b6090 and Object016c03f8's 0xfe1e30 split their floats
 * where SLP's chunks of 16 stores fall with the arrays' stores in one
 * block) */
unsigned currentHeapIndex();

/* derived names: the calling thread's heap (the table's first when the
 * thread has none yet, kept from then on) replaced by another for a scope,
 * put back when the scope ends (FUN_00301db0 and FUN_003fcfb0: the new heap
 * is read before the thread's, as the constructor's argument). The thread's
 * heap is made sure of in a local before the member takes it (FUN_00c24d20:
 * the new heap stays a pointer, so its test at 0xc24df1 is predicted as one
 * and the arm that uses it comes first) */
class ThreadHeapScope05943280
{
  public:
    explicit ThreadHeapScope05943280(Owner05943280 *heap)
    {
        Owner05943280 *previous = D_16dc090; /* derived name */
        if (!previous) {
            previous = D_5943280[0].get();
            D_16dc090 = previous;
        }
        saved = previous;
        D_16dc090 = heap;
    }

    /* by the heap's index in the table: read when the thread's is saved
     * (0xc3299f, FUN_00c32940), as the makers of the counted objects read the
     * third (leaf_00218e80.cpp and 245 other files) */
    explicit ThreadHeapScope05943280(unsigned index)
    {
        Owner05943280 *previous = D_16dc090; /* derived name */
        if (!previous) {
            previous = D_5943280[0].get();
            D_16dc090 = previous;
        }
        saved = previous;
        D_16dc090 = D_5943280[index].get();
    }

    ~ThreadHeapScope05943280()
    {
        D_16dc090 = saved;
    }

  private:
    Owner05943280 *saved;
};

/* derived name: size bytes at the given alignment from the calling thread's
 * heap (the table's first when the thread has none yet, kept from then on),
 * through its slot 4 with 1; malloc when there is no heap; null for a size
 * of 0 (FUN_001afa60's body, inlined in 0xe5d2e0) */
inline void *allocateBlock(unsigned size, unsigned alignment)
{
    if (!size)
        return 0;
    Owner05943280 *heap = D_16dc090;
    if (!heap) {
        heap = D_5943280[0].get();
        D_16dc090 = heap;
        if (!heap)
            return malloc(size);
    }
    return heap->slot4(size, alignment, 1);
}

/* derived name: the same as a function of its own (leaf_0139e0d0.cpp, with
 * currentHeapIndex): a unit calls it and the link inlines it, so where the
 * caller has just set the thread's heap the null arm stores that heap again
 * (`mov [rax], r12; call malloc` at 0xc24e23; the same at the twelve base
 * sites that take a block inside a scope) */
void *allocateHeapBlock(unsigned size, unsigned alignment);

inline void releaseBlock(void *block) /* derived name */
{
    if (!block)
        return;
    const BlockHeader05943280 *header = static_cast<BlockHeader05943280 *>(block) - 1;
    if (header->tag == 10) {
        Owner05943280 *owner = D_5943280[header->owner].get();
        if (owner) {
            owner->slot6(block, 1);
            return;
        }
    }
    free(block);
}

/* derived name: a block grown or first allocated: an existing block goes
 * back to its own owner (slot 5); with none, the owner the caller looked up
 * gives a new one (slot 4). The caller indexes the table: at each growth site
 * the table's address is formed once above the block's null test and the
 * holder's index is read there (FUN_001b59d0: `lea rcx, [D_5943280]` at
 * 0x1b5a04, `mov edx, [rbx+0x10]` at 0x1b5a24 above `test rsi, rsi`), and
 * the entry itself is loaded only in the arm that allocates (`mov rdi,
 * [rcx+rdx*8]` at 0x1b5a4f); the other arm indexes the same table by the
 * header's owner (0x1b5a2c). The missing block is tested for first, as the
 * releases do: FUN_00fa67e0, whose planes array is made with room for eight,
 * calls slot 4 through r8 (0xfa68bc) and slot 5 through rbx (0xfa68a3). */
inline void *reallocateBlock(void *block, unsigned size, unsigned alignment,
                             Owner05943280 *first) /* derived name */
{
    if (!block)
        return first->slot4(size, alignment, 1);
    const BlockHeader05943280 *header = static_cast<BlockHeader05943280 *>(block) - 1;
    return D_5943280[header->owner].get()->slot5(block, size, alignment, 1);
}

/* derived name: the same where the block's owner is looked up with a
 * null default: an owner only for a header tagged 10, else null (0xce237d:
 * `movzx edx, byte [rsi-0x10]; xor edi, edi; cmp edx, 0xa; jne; movzx edx,
 * word [rsi-0xe]; mov rdi, [rcx+rdx*8]`, then slot 5 of what was found;
 * 312E counted 39 such sites). PROVISIONAL: a second spelling of the one
 * lookup the base has (`tag == 10 ? D_5943280[owner] : 0`, whose null arm
 * the compiler folds at 1,955 sites and keeps at 1,215: rounds 315E and
 * 321E); what splits the two is open (round 324E). Kept only so that
 * FUN_00ce22e0's row holds; to be removed when the split is explained, and
 * no other function uses it. The first block is tested for first: at every
 * owned site whose byte size is not a power of two (0x8758dd, 0x13af306,
 * 0xc67cda, 0x8e853e) the base calls slot 4 through r8 (`mov r8, [rdi];
 * call [r8+0x20]`) with rax free, and slot 5 through rax; written with
 * the found block first the build calls slot 4 through rax (round 1285C:
 * FUN_008757a0 and FUN_013af280 equal, every other function of the 26
 * users' units unchanged). */
inline void *reallocateOwnedBlock(void *block, unsigned size, unsigned alignment,
                                  Owner05943280 *first) /* derived name */
{
    if (!block)
        return first->slot4(size, alignment, 1);
    const BlockHeader05943280 *header = static_cast<BlockHeader05943280 *>(block) - 1;
    Owner05943280 *owner = 0;
    if (header->tag == 10)
        owner = D_5943280[header->owner].get();
    return owner->slot5(block, size, alignment, 1);
}

/* derived name: the same with the owner looked up by ownerOfBlock() */
inline void *reallocateThroughOwner(void *block, unsigned size, unsigned alignment,
                                    Owner05943280 *first) /* derived name */
{
    if (!block)
        return first->slot4(size, alignment, 1);
    return ownerOfBlock(block)->slot5(block, size, alignment, 1);
}

/* derived name: the release as a function of its own, the copy the
 * executable keeps at 0xebf3f0 (leaf_00ebf3f0.cpp; its address is stored at
 * 0x57ad998, and no call of it is left: the link inlines it at every site).
 * The body is releaseBlock's. Every release of a block outside the arrays
 * goes through it (round 474E, each form measured over the whole module):
 * the release is then a call at the unit stage, so
 * - a complete destructor that releases two blocks costs two calls and
 *   its deleting destructor holds it, as the base's do (0x6e14f0, 0x7b1fd0,
 *   0xa01cd0, 0xa7ba90, 0x13546c0, 0x1369d50, the six from 0x139f070 to
 *   0x13a02f0: 149 to 175 bytes each, where the inline body left a 28-byte
 *   call of the complete destructor; 0xd655d0, 0x13500e0, 0x13b2d70,
 *   0x13b93a0);
 * - a field read before the release is read again after it (the buffer's
 *   flags, `mov eax, [r14+0x34]; test al, 1` and the reload after the
 *   release: 0xbe6290, 0xd650e0, 0xe97590, 0x13b2c80, 0x13b92b0), and the
 *   release's own null test stays where the caller already proved the
 *   block (0x1350030's chain).
 * The release of an array of elements with a destructor (tlg_game_array.h)
 * is the inline body: the same call there loses 275 rows (round 485C); an
 * array of elements with none calls this. The deleting destructor of
 * a class with nine such members still calls its complete one (0x33cb30,
 * 28 bytes in the base). */
void FUN_00ebf3f0(void *block);

/* derived name: a member that owns a block and releases it when its holder
 * is destroyed, after the members declared below it (FUN_013e4b40 releases
 * its block at +0x18 after the destructor of its member at +0x30) */
class OwnedBlock05943280
{
  public:
    ~OwnedBlock05943280()
    {
        FUN_00ebf3f0(block);
    }

    /* the block, for a holder's reader (the save record's buffer at +0x40:
     * `mov rdi, [rbx+0x40]; add rdi, 0x52000` at 0x1b3039) */
    void *get() const /* derived name */
    {
        return block;
    }

    /* the block taken over (the save record's constructor, inlined in
     * FUN_00a1cfe0: the new block stored to +0x40 at 0xa1d17a, before the
     * next allocation) */
    void set(void *newBlock) /* derived name */
    {
        block = newBlock;
    }

  private:
    void *block;
};

#endif
