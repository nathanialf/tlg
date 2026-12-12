/* src/include/tlg_game_chunkstack.h: the script VM's stacks kept in chunks
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_CHUNKSTACK_H
#define TLG_GAME_CHUNKSTACK_H

#include "tlg_game_object013c8500.h"
#include "tlg_libc.h"
#include "tlg_types.h"

void *FUN_013bd790(lua_State *s, size_t size, int kind); /* derived name */

/* derived names: a stack of elements in chunks of N, the first chunk inside
 * the stack and the others from its heap (tag 0x21), linked after it: each
 * chunk's elements, then their start, the next chunk and the one before
 * (the expressions' stack of tlg_game_compiler00da5b20.h is one, written
 * out there). The constructors (FUN_00db4100: the first chunk's start at
 * itself, the first and current chunk and the next free element at it, a
 * capacity of N) are the one below, written in FUN_00db4100's unit. The destructor runs the elements'
 * destructors from the first chunk's start up to the next free element
 * (none when the stack is empty: `cmp [top], 0`), for elements that have
 * one (the stacks of plain entries and items keep no walk, the records'
 * stack of 0xda4250 an empty one), then gives the chunks after the first
 * back, the first chunk's next tested before the walk of them (0xda4250,
 * 0xdb4280) */
template <class T, int N, int Kept = 2> struct ChunkStack {
    struct Chunk {
        u8 elements[N * sizeof(T)];
        T *start;
        Chunk *next;
        Chunk *prev;

        Chunk() : start(reinterpret_cast<T *>(elements)), next(0), prev(0) {}
    };

    lua_State *heap; /* +0x0 */
    Chunk chunk0;    /* +0x8 */
    Chunk *first;
    Chunk *current;
    T *top;
    T *free;
    u32 count;
    u32 capacity;

    /* derived name: an empty stack over a heap: every field cleared in
     * order, then the first chunk made the one in use (FUN_00db4100 is an
     * instance kept out of line) */
    explicit ChunkStack(lua_State *heap)
        : heap(heap), first(0), current(0), top(0), free(0), count(0), capacity(0)
    {
        first = &chunk0;
        current = &chunk0;
        free = chunk0.start;
        capacity = N;
    }

    /* derived name: pushes an element, the next free one moving to the next
     * chunk (allocated and linked after the one in use when there is none)
     * when the chunk is full; returns the element pushed (the script
     * compiler's pushes, tlg_game_scriptcode.h) */
    T *push()
    {
        T *element = free;
        top = element;
        free = element + 1;
        Chunk *chunk = current;
        if (free >= chunk->start + N) {
            if (chunk->next) {
                current = chunk->next;
            } else {
                Chunk *added = static_cast<Chunk *>(FUN_013bd790(heap, sizeof(Chunk), 0x21));
                Chunk *last = current;
                added->start = reinterpret_cast<T *>(added->elements);
                added->next = 0;
                added->prev = last;
                last->next = added;
                current = added;
                capacity += N;
            }
            free = current->start;
        }
        ++count;
        return element;
    }

    /* derived name: pushes a copy of a value: the value copied into the
     * next free element before it is pushed */
    void push(const T &value)
    {
        *free = value;
        push();
    }

    /* derived name: pops the element on top (its destructor not run: the
     * caller takes it first): the top and the next free element step back
     * inside the chunk in use; when the top is the chunk's first element it
     * moves to the last of the chunk before; when the next free element is
     * the chunk's first (the top the last of the chunk before), the chunk
     * before becomes the one in use, Kept chunks after it are kept and the
     * one after those given back (FUN_013bde50, FUN_013bdca0, FUN_013bdae0,
     * FUN_013bdfe0) */
    void pop()
    {
        Chunk *chunk = current;
        T *element = top;
        if (element > chunk->start && element < chunk->start + N) {
            top = element - 1;
            --free;
        } else {
            Chunk *prev = chunk->prev;
            if (element == chunk->start) {
                top = prev ? prev->start + (N - 1) : 0;
                --free;
            } else if (prev && prev->start + (N - 1) == element) {
                top = element - 1;
                free = prev->start + (N - 1);
                Chunk *spare = chunk;
                u32 i = 0;
                do
                    spare = spare->next;
                while (++i < Kept && spare);
                if (spare) {
                    spare->prev->next = 0;
                    externalFree(heap, spare, sizeof(Chunk), 0x21);
                    capacity -= N;
                }
                current = current->prev;
            }
        }
        --count;
    }

    /* derived name: runs the destructor of the element on top, then pops it
     * (FUN_013be2e0, the recorder's logs) */
    void destroyTop()
    {
        top->~T();
        pop();
    }

    /* derived name: empties the stack: the first two chunks kept (the
     * second made the last), the others given back, the first chunk made
     * the one in use (FUN_00dad6a0, the slots of a function) */
    void clear()
    {
        u32 kept = 0;
        u32 i = 0;
        for (Chunk *chunk = first, *next; chunk; chunk = next, ++i) {
            next = chunk->next;
            if (i == 1) {
                chunk->next = 0;
                kept = 2;
            } else if (i >= 2)
                externalFree(heap, chunk, sizeof(Chunk), 0x21);
            else
                ++kept;
        }
        count = 0;
        current = &chunk0;
        free = chunk0.start;
        top = 0;
        capacity = kept * N;
    }

    /* derived name: the element at an index, found in the chunk in use when
     * the index falls in the chunk the count falls in, else by walking from
     * the first chunk */
    T &at(u32 index)
    {
        u32 chunkIndex = index / N;
        u32 slot = index % N;
        if (count / N == chunkIndex)
            return current->start[slot];
        Chunk *chunk = first;
        for (u32 i = 0; i < chunkIndex; ++i)
            chunk = chunk->next;
        return chunk->start[slot];
    }

    /* derived name: the elements copied out in order, a chunk at a time,
     * to a block with room for all of them (FUN_00da47f0: the function's
     * code, lines, constants, closed functions and local variables into
     * what it leaves: `mov edx, 0x400; call memcpy` for each whole chunk of
     * 256 instructions, then the rest of the last one) */
    void copyTo(void *destination) const
    {
        T *elements = static_cast<T *>(destination);
        const Chunk *chunk = first;
        const u32 size = count;
        u32 copied = 0;
        while (size - copied > N) {
            memcpy(elements + copied, chunk->start, N * sizeof(T));
            chunk = chunk->next;
            copied += N;
        }
        memcpy(elements + copied, chunk->start, (size - copied) * sizeof(T));
    }

    inline ~ChunkStack();
};

/* derived name: declared inline in the class and defined here, as the
 * destructor every owner inlines (FUN_013be1a0, the pending records' two
 * stacks) */
template <class T, int N, int Kept> ChunkStack<T, N, Kept>::~ChunkStack()
{
    if (!__has_trivial_destructor(T) && top) {
        Chunk *chunk = first;
        T *element = chunk->start;
        while (element) {
            element->~T();
            if (element == chunk->start + (N - 1)) {
                chunk = chunk->next;
                element = chunk ? chunk->start : 0;
            } else
                ++element;
            if (element == free) {
                element = 0;
                chunk = 0;
            }
        }
    }
    if (Chunk *chunk = first->next) {
        do {
            Chunk *next = chunk->next;
            externalFree(heap, chunk, sizeof(Chunk), 0x21);
            chunk = next;
        } while (chunk);
    }
}

#endif
