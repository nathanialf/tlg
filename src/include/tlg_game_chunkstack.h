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

    /* derived name: a place in a walk of the stack from its first element
     * up: the element, untyped as the stacks of every element type share
     * it, and its chunk; both null past the last element. The step hands
     * back the element it moves to, which the walk compares with the next
     * free one: the base keeps that value beside the place's own through
     * the join (three zeros on the null chunk's edge, 0xdac1be, 0xdac71b;
     * `mov rax, r14` 0xdac713) */
    struct Iterator {
        ChunkStack *stack;
        void *element;
        Chunk *chunk;

        explicit Iterator(ChunkStack *stack) : stack(stack), element(0), chunk(0)
        {
            if (stack->top) {
                chunk = stack->first;
                element = chunk->start;
            }
        }

        T *get() const
        {
            return static_cast<T *>(element);
        }

        /* derived name: steps to the next element, the next chunk's first
         * after a chunk's last; null after the last chunk */
        T *next()
        {
            T *e = get();
            if (e == chunk->start + (N - 1)) {
                chunk = chunk->next;
                if (!chunk) {
                    element = 0;
                    return 0;
                }
                e = chunk->start;
                element = e;
                return e;
            }
            ++e;
            element = e;
            return e;
        }

        /* derived name: the walk's end: the stack's next free element */
        T *end() const
        {
            return stack->free;
        }

        void clear()
        {
            element = 0;
            chunk = 0;
        }
    };

    /* derived name: a walk that counts the elements it has moved over: a step
     * that finds none leaves the count (0xda4e55 and 0xda4ea3 in FUN_00da47f0,
     * 0xdb490f and 0xdb4963, 0xdb4a09 and 0xdb49e3 in FUN_00db47a0). A place
     * of its own, the chunk ahead of the element: FUN_00db47a0 clears the
     * two the other way round from the walks by Iterator (0xdb48d7) */
    struct CountingIterator {
        ChunkStack *stack;
        Chunk *chunk;
        void *element;
        u32 index;

        explicit CountingIterator(ChunkStack *stack) : stack(stack), chunk(0), element(0), index(0)
        {
            if (stack->top) {
                chunk = stack->first;
                element = chunk->start;
            }
        }

        T *get() const
        {
            return static_cast<T *>(element);
        }

        /* derived name: Iterator's step, the count left as it is */
        T *step()
        {
            T *e = get();
            if (e == chunk->start + (N - 1)) {
                chunk = chunk->next;
                if (!chunk) {
                    element = 0;
                    return 0;
                }
                e = chunk->start;
                element = e;
                return e;
            }
            ++e;
            element = e;
            return e;
        }

        T *next()
        {
            T *e = step();
            if (chunk)
                ++index;
            return e;
        }

        /* derived name: the walk's end: the stack's next free element */
        T *end() const
        {
            return stack->free;
        }

        void clear()
        {
            element = 0;
            chunk = 0;
        }
    };

    /* derived name: a place in a walk of the stack from its top down: the
     * element and its chunk; the next free element, tested once (0xda6c49,
     * 0xdaca49, 0xdb1e0d), stepped back; null for an empty stack */
    struct BackIterator {
        void *element;
        Chunk *chunk;

        explicit BackIterator(ChunkStack *stack) : element(0), chunk(0)
        {
            if (stack->top) {
                chunk = stack->current;
                element = stack->free;
                if (element)
                    *this = previous(*this);
            }
        }

        T *get() const
        {
            return static_cast<T *>(element);
        }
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

    Iterator begin()
    {
        return Iterator(this);
    }

    /* derived name: the place of the element on top: the next free one's,
     * stepped back; null for an empty stack */
    BackIterator last()
    {
        return BackIterator(this);
    }

    /* derived name: the place of the element before one, the last of the
     * chunk before from a chunk's first; null before the first chunk.
     * Taken and handed back by value: no address of the place leaves the
     * walk (the calls behind it are jumps: 0xdacadc, 0xda6e9e). Defined in
     * leaf_00daf320.cpp: the link inlines it (the walks at 0xda6c90,
     * 0xdaca80 and 0xdb1e40) */
    static BackIterator previous(BackIterator it);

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
     * next free element before it is pushed; returns its index (the count
     * read before its increment, 0xda9287: a constant's index, Lua's addk) */
    u32 push(const T &value)
    {
        *free = value;
        push();
        return count - 1;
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
     * the first chunk. Defined in tlg_game_scriptcode.h for the script
     * compiler; the recorder's unit knows its declaration alone and the link
     * inlines it there (0xdb4b2b to 0xdb4b5d, 0xdb54c3: the log below is
     * tested against null nowhere) */
    T &at(u32 index);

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
    if (!__has_trivial_destructor(T)) {
        Iterator it = begin();
        while (it.get()) {
            it.get()->~T();
            if (it.next() == it.end())
                it.clear();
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
