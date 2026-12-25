/* src/include/tlg_game_heaparray0029ce80.h: a locked array put on a heap of
 * the caller's choice (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_HEAPARRAY0029CE80_H
#define TLG_GAME_HEAPARRAY0029CE80_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"

/* derived names: a locked array that is put on another heap while it has no
 * block: the heap its blocks come from, the thread's own for null
 * (FUN_0029ce80, eight arrays: `cmp [r14+0x124], 0; jne; test rax, rax; je;
 * mov eax, [rax+0x18]`, stored at the array's +0x10; FUN_00207b30, three,
 * from 0x207b48). Which class of the array's line holds the member is not
 * traced. */
template <class T> struct HeapArray0029ce80 : Array01343a80<T> { /* derived name */

    HeapArray0029ce80() {}

    explicit HeapArray0029ce80(const Owner05943280 *heap) : Array01343a80<T>(heap) {}

    void setHeap(const Owner05943280 *heap) /* derived name */
    {
        if (this->capacity == 0)
            this->allocator = heap ? heap->index : currentHeapIndex();
    }

    /* derived name: addUnique() with the block grown through the owner its header names, as
     * pushOwned() grows it (0x133a210 to 0x133a2fb). The count is read again behind the search, which
     * shows in the new element's index: 0 on the way past the search (0x133a218), the count behind it
     * (0x133a241); an element that equals the value goes straight out (0x133a234) */
    void addUniqueOwned(const T &value) /* derived name */
    {
        for (unsigned i = 0; i < this->count; ++i)
            if (this->data[i] == value)
                return;
        unsigned index = this->count++;
        if (this->count > this->capacity)
            this->growOwned(this->count);
        new (&this->data[index]) T(value);
    }
};

#endif
