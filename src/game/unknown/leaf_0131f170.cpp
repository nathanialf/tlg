/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include <functional>
#include "tlg_libc.h"

/* derived names: two functions of one shape, 0x131f170 and 0x1326a40: room
 * for one more element is made in the array of 8-byte elements an object
 * holds at +0x8 (first, last and end of storage at +0x8, +0x10 and +0x18).
 * Nothing is done while last is short of the end; otherwise the capacity
 * grows by half (to one more element at least), the elements are moved to a
 * new block from operator new and the old block is freed. The form is the
 * C++ library vector's reserve for one more element (its grow by half, its
 * allocator's test of the count and of a null block before
 * std::_Xbad_alloc), written out here because the tree has no <vector>. The
 * two classes and their elements' types (pointers, by the moved bytes'
 * count) are not traced. */
template <class T> struct Vector0131f170 { /* derived name */
    T *first;                              /* +0x0 */
    T *last;                               /* +0x8 */
    T *end;                                /* +0x10 */

    size_t size() const
    {
        return last - first;
    }

    size_t capacity() const
    {
        return end - first;
    }

    static size_t maxSize() /* derived name */
    {
        return size_t(-1) / sizeof(T);
    }

    size_t growTo(size_t count) const /* derived name */
    {
        size_t capacity = this->capacity();
        capacity = maxSize() - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
        if (capacity < count)
            capacity = count;
        return capacity;
    }

    static T *allocate(size_t count) /* derived name */
    {
        void *block = 0;
        if (count == 0)
            ;
        else if (maxSize() < count || (block = operator new(count * sizeof(T))) == 0)
            std::_Xbad_alloc();
        return static_cast<T *>(block);
    }

    void reallocate(size_t count) /* derived name */
    {
        T *block = allocate(count);
        memmove(block, first, (last - first) * sizeof(T));
        size_t size = this->size();
        if (first)
            operator delete(first);
        end = block + count;
        last = block + size;
        first = block;
    }

    void reserveMore(size_t count) /* derived name */
    {
        if (size_t(end - last) < count)
            reallocate(growTo(size() + count));
    }
};

struct Item0131f170; /* derived name */
struct Item01326a40; /* derived name */

struct Object0131f170 { /* derived name */
    void *unknown0;
    Vector0131f170<Item0131f170 *> items; /* +0x8, derived name */
};

struct Object01326a40 { /* derived name */
    void *unknown0;
    Vector0131f170<Item01326a40 *> items; /* +0x8, derived name */
};

// NONMATCHING: 211 bytes against 206, the instructions the base's but for the null block of the
// path with no allocation: the base makes one zero (`xor r15d, r15d`) that is both the grown
// capacity's zero (`cmovb rbx, r15`) and the block of that path, which jumps straight to the move;
// here that path goes through a block of its own (`xor r12d, r12d`, the other path's `jmp` over
// it), the capacity's zero apart (`cmovae r13, rdx`). Measured in the IR (round 941C): first is
// read as an i64 before the allocation (its one use the capacity's subtraction) and as a pointer
// after it, so GVN's load PRE clones the address cast into the allocating path, its scalar PRE
// splits the other edge for the cast (.pre3) and instcombine sinks the inttoptr there; the block
// then holds the null. The base's source reads first with one type on both paths (lead: what
// uses first before and after the allocation; last, an i64 on both, makes no such block).
void FUN_0131f170(Object0131f170 *self) /* derived name */
{
    self->items.reserveMore(1);
}

// NONMATCHING: FUN_0131f170's residual (the null block's path)
void FUN_01326a40(Object01326a40 *self) /* derived name */
{
    self->items.reserveMore(1);
}
