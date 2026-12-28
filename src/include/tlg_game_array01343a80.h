/* src/include/tlg_game_array01343a80.h: an array with its own spin lock
 * (game region; docs/TARGETS.md). derived names throughout. The block at
 * +0x0, the count at +0x8, the capacity at +0xc and the owner's index at
 * +0x10 are the growable array's (tlg_game_array.h); the word at +0x14 is
 * the creation lock's class (tlg_game_creation.h), right after the array's
 * fields, inside the array's last eight bytes: taken with the creation lock's
 * wait before an append (`xor eax, eax; lock cmpxchg [r15+0x24], r14d` at
 * 0x81a961, 0x9f5a31, 0x1331d51) and given back from 1 to 0 by
 * compare-and-swap when the holder is emptied (FUN_01343a80: three of them
 * at +0x10, +0x28 and +0x48 of the holder, 0x18 bytes each); constructed
 * free after the index's store at +0x10 (0x12adade, 0xc1acc0). */
#ifndef TLG_GAME_ARRAY01343A80_H
#define TLG_GAME_ARRAY01343A80_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_creation.h"

template <class T> class Array01343a80 : public Array05943280<T> /* derived name */
{
  public:
    /* the class's own, so an empty temporary is not zero-filled before it
     * (0x29c149 to 0x29c1b6: the block, the count and the capacity in one
     * 16-byte store, the owner's index, the lock; the same at 0xe63238) */
    Array01343a80() {}

    /* a copy: the array's fields from the other's, the lock made free,
     * then the block made and the elements copied (0x8e3910: the lock's
     * release store at +0x14 after the four fields and before the
     * allocation; the byte count and the owner worked out before the block
     * is read, as resize() does: `mov eax, [rbx+0xc]; mov edx, [rbx+0x10];
     * mov rsi, [rbx]`; the count read again after it and at each element,
     * the other's block read once: `cmp dword [rbx+8], 0; je; mov rcx,
     * [r14]`). Elements with a trivial copy go over in one memcpy of the
     * count read again, the byte count 32-bit (0x13dfd61: `mov edx,
     * [rbx+0x10]; mov rsi, [r12]; shl edx, 2`), the trait the destructor
     * tests (tlg_game_array.h). */
    Array01343a80(const Array01343a80 &other) : Array05943280<T>(other)
    {
        if (this->count) {
            const unsigned bytes = this->capacity * sizeof(T);
            Owner05943280 *first = D_5943280[this->allocator].get();
            this->data = static_cast<T *>(reallocateBlock(this->data, bytes, alignof(T), first));
            if (__has_trivial_copy(T)) {
                memcpy(this->data, other.data, this->count * unsigned(sizeof(T)));
                return;
            }
            const T *values = other.data;
            for (unsigned i = 0; i < this->count; ++i)
                new (&this->data[i]) T(values[i]);
        }
    }

    /* a copy of an array of another element, each made from the other's
     * (FUN_00c59f20: a node's children held while they are walked) */
    template <class U>
    explicit Array01343a80(const Array05943280<U> &other) : Array05943280<T>(other)
    {
        if (this->count) {
            const unsigned bytes = this->capacity * sizeof(T);
            Owner05943280 *first = D_5943280[this->allocator].get();
            this->data = static_cast<T *>(reallocateBlock(this->data, bytes, alignof(T), first));
            const U *values = other.begin();
            for (unsigned i = 0; i < this->count; ++i)
                new (&this->data[i]) T(values[i]);
        }
    }

    /* the copy with the block reallocated through the owner its header
     * names, null for a header not tagged 10 (FUN_003e4090: `movzx edx,
     * byte [rsi-0x10]; xor edi, edi; cmp edx, 0xa; jne` at 0x3e41b4, then
     * slot 5). The plain copy above is the base's at every other site that
     * instantiates it (round 1291C: the rows 0x4cdb70, 0x8e36c0, 0x8e3910,
     * 0x8edca0, 0xc59f20, 0xf52870, 0x10053b0, 0x1047b50, 0x12708d0,
     * 0x1354830 and 0x13dfcb0 differ with the owned lookup) */
    struct Owned { /* derived name */
    };

    Array01343a80(const Array01343a80 &other, Owned) : Array05943280<T>(other)
    {
        if (this->count) {
            const unsigned bytes = this->capacity * sizeof(T);
            Owner05943280 *first = D_5943280[this->allocator].get();
            this->data =
                static_cast<T *>(reallocateOwnedBlock(this->data, bytes, alignof(T), first));
            if (__has_trivial_copy(T)) {
                memcpy(this->data, other.data, this->count * unsigned(sizeof(T)));
                return;
            }
            const T *values = other.data;
            for (unsigned i = 0; i < this->count; ++i)
                new (&this->data[i]) T(values[i]);
        }
    }

    /* an empty array with room for `size` elements: the fields, the lock
     * made free, then the block made at once, the byte count and the owner
     * worked out before the block is read, as the copy does (FUN_00abb6d0's
     * local array of Names with room for two: `mov dword [rbp-0x34], 0`,
     * then `mov eax, [rbp-0x3c]; mov r13d, [rbp-0x38]; mov rsi, [rbp-0x48];
     * shl eax, 2` and the reallocation). The same 8-byte store of the count
     * and the capacity opens 0x358220, 0x358670, 0x359990, 0x359e50,
     * 0x7204d0, 0x767650, 0x79f570, 0x1080440 and 0x11965f0, not traced */
    explicit Array01343a80(unsigned size) : Array05943280<T>(size)
    {
        const unsigned bytes = this->capacity * sizeof(T);
        Owner05943280 *first = D_5943280[this->allocator].get();
        this->data = static_cast<T *>(reallocateBlock(this->data, bytes, alignof(T), first));
    }

    /* on a heap of the caller's choice (tlg_game_array.h) */
    explicit Array01343a80(const Owner05943280 *heap) : Array05943280<T>(heap) {}

    /* a capacity of `size` on a heap of the caller's choice, the lock free (0x133b1de to 0x133b1f0
     * and 0x133b209 to 0x133b23a). The block is the caller's to make: makeBlock() */
    Array01343a80(unsigned size, const Owner05943280 *heap) : Array05943280<T>(size, heap) {}

    /* derived name: the block for the capacity the array has, made through the owner its header
     * would name (0x133b241 to 0x133b2a3: the capacity, the index and the block read back). The
     * owner is looked up by ownerOfBlock() (tlg_game_block.h): the tag's test is gone where the
     * function that makes the array is the final one (FUN_00208ba0: 0x208d4a, 0x208e16, 0x209855,
     * 0x20990c, 0x2099cb) and stays where the link takes that function in line once more
     * (nearestToContact(): 0x20a877, 0x20a943, 0x20aa1b) */
    void makeBlock()
    {
        const unsigned bytes = this->capacity * sizeof(T);
        Owner05943280 *first = D_5943280[this->allocator].get();
        this->data = static_cast<T *>(reallocateThroughOwner(this->data, bytes, alignof(T), first));
    }

    /* an array that has no block yet put on the calling thread's heap
     * (Object0021e350's constructor in line: `cmp [rsp+0x574], 0; jne`, then
     * the index stored again, 0x1053af2 to 0x1053b19; the same at 0xf48a95).
     * That the heap is not a parameter here is inferred. */
    void useThreadHeap() /* derived name */
    {
        if (this->capacity == 0)
            this->allocator = currentHeapIndex();
    }

    /* the elements copied, never the lock word (FUN_00464d20, FUN_004bb5f0:
     * nothing stored at +0x14) */
    Array01343a80 &operator=(const Array01343a80 &other)
    {
        Array05943280<T>::operator=(other);
        return *this;
    }

    /* takes the element at `index` out of an array of references without
     * keeping the order, as RefArray0134f620's below, over the array's own
     * element: out of line (0x8298d0, called at 0x829794 and 0x828f2f on the
     * graphs' array, whose destructor stands in line at 0x8270a8: not the
     * typed layer's shared one) */
    void removeUnordered(unsigned index); /* derived name */

    /* the array cut to a number of elements where it holds more, its block kept (FUN_00a710f0: the
     * records 0xa723b1 to 0xa723be and 0xa725dd to 0xa725e9, the indices 0xa723c2 to 0xa723c8 and
     * 0xa725f9 to 0xa725fe, the steps 0xa7261c) */
    void cutTo(unsigned size) /* derived name */
    {
        if (this->count > size)
            this->count = size;
    }

    Lock059458a4 lock; /* +0x14 */
};

template <class T> void Array01343a80<T>::removeUnordered(unsigned index)
{
    unsigned last = this->count - 1;
    if (index < last) {
        T &element = this->data[index];
        element = this->data[last];
    }
    this->data[this->count - 1].release();
    --this->count;
}

/* derived name: an array reset to its own capacity with the same lock in
 * its tail at +0x14, a store of its own after the owner's index, never
 * merged with the zero stores after it (FUN_002e2940: `mov dword [rbx+0x7c],
 * 0` after the allocator's index at +0x78, the array at +0x68, the same at
 * +0x9c and +0x434; FUN_0033a440: `mov dword [rbx+0x5c], 0`, the array at
 * +0x48) */
template <class T, unsigned Size = 0>
struct Array002e2940 : public Array0052d740<T, Size> { /* derived name */
    Lock059458a4 lock;                                 /* +0x14 */
};

/* derived name: the typed layer over the locked array of counted
 * references. The executable holds ONE destructor for every array of
 * counted references (0x134f620: 683 references, 659 calls, 17 tail jumps,
 * 7 addresses taken) while the emptying stands at 18 addresses (0xa18dc0's
 * body) and the append at 103 (0xa18d00's body), each called only on the
 * arrays of one class (.claude/handoff/scratch-archive/e1759/breakable.md,
 * sections 2 and 3): the destructor is the shared array's, the emptying and
 * the append are members of a layer that knows the referenced class and has
 * no destructor of its own, so a holder's destructor calls the shared one.
 * clear() and push() are Array05943280's clear() and push() over the shared
 * element (tlg_game_array.h), not inline: their callers call them
 * (0xa179fb, 0xa17de2, 0xa26dbb; 0xa175e1, 0xa183e6). push() grows the
 * block through the shared array's grow() and copies into it the reference
 * it is handed, of whatever class converts to the slot's (the raise in
 * line, 0x4af640), as AtomicRef0045c470::set takes an object of a
 * class over its own (tlg_game_node.h): the node's destructor hands it
 * another array's slot itself (`mov rsi, rbx; call 0x4af640` at
 * 0xc557e3), its callers hand their own reference (0xa183df `lea rsi,
 * [rbp-0x68]`, 0xa7e385, 0xa175da `lea rsi, [rbp-0x38]`) with no converted
 * copy made. A caller's reference keeps its own class: FUN_00a174c0 reads
 * its record reference again after the call and tests it (`mov r14,
 * [rbp-0x38]; test r14, r14` at 0xa175e6), which the record read through a
 * reference to the record's class gives and one to the root class does not
 * (round 2004C). */
template <class T>
class RefArray0134f620 : public Array01343a80<Ref00503fb0<Object016b9108>> /* derived name */
{
  public:
    void clear();

    /* the shared array's clear(size) as the layer's own: held in line by
     * FUN_002ae3c0, whose array of entities is made room for ten (0x2ae92f
     * to 0x2aea55: `mov dword [r14+0x310], 0; cmp dword [r14+0x314], 0xa;
     * je` after the releases), by FUN_0022f260 for its emitters' and its
     * bullets' (0x22f5d9, 0x22f710), and through operator= by FUN_00215f30.
     * Two steps, removeAll() and then the block, whose owner is looked up by
     * ownerOfBlock() (tlg_game_block.h): FUN_00215f30 has no test of the
     * block's tag (0x216062) */
    void clear(unsigned size)
    {
        removeAll();
        if (capacity != size) {
            capacity = size;
            const unsigned bytes = size * sizeof(Ref00503fb0<Object016b9108>);
            Owner05943280 *first = D_5943280[allocator].get();
            data = static_cast<Ref00503fb0<Object016b9108> *>(
                reallocateThroughOwner(data, bytes, alignof(Ref00503fb0<Object016b9108>), first));
        }
    }

    /* the references of another array of the layer: the shared array's assignment as the layer's own,
     * the emptying the layer's clear(size), in line, then the count stored and each reference copied
     * (FUN_00215f30: the releases 0x215f90 to 0x216027, the capacity 0x216039 to 0x21609b, the copies
     * 0x2160b0 to 0x2160d8, where the shared array's clear(size) would be a call of 0x138c8d0;
     * FUN_00208a00 is another class's, out of line) */
    RefArray0134f620 &operator=(const RefArray0134f620 &other)
    {
        if (this == &other)
            return *this;
        const unsigned size = other.count;
        clear(size);
        if (size) {
            count = size;
            const Ref00503fb0<Object016b9108> *values = other.data;
            for (unsigned i = 0; i < count; ++i)
                new (&data[i]) Ref00503fb0<Object016b9108>(values[i]);
        }
        return *this;
    }

    void setSize(unsigned size); /* derived name */
    template <class U> void push(const Ref00503fb0<U> &value);
    void removeUnordered(unsigned index); /* derived name */

    /* the element at `index` taken out and the last one put in its place; 1 when one was moved. Held in
     * line with its answer by FUN_00c1be50 (0xc1bf37 to 0xc1c09a) and FUN_00849e00 (0x849f17,
     * 0x849fd7); the shared array's removeSwap() is the one called (0x1351240) */
    int takeOut(unsigned index) /* derived name */
    {
        int moved = 0;
        const unsigned last = count - 1;
        if (index < last) {
            Ref00503fb0<Object016b9108> &element = data[index];
            element = data[last];
            moved = 1;
        }
        data[count - 1].release();
        --count;
        return moved;
    }

    /* appends the reference unless the array holds one to the same object
     * (0xd6dd50 over the tasks, called four times: 0xd6ca3a, 0xd6caa1,
     * 0xd6cc0a, 0xd6cc71) */
    template <class U> void addUnique(const Ref00503fb0<U> &value); /* derived name */

    /* every reference dropped and the block given back, the array left
     * empty: the layer's own, like clear(), not the shared array's release()
     * (0x1392310, which its callers call: 0xb127e0, 0xb12fd0, 0xb1a520).
     * The node's destructor holds it in line for both of its arrays
     * (0xc55550) with no copy of it left in the executable */
    void release(); /* derived name */

    /* clear() with the block given back through the owner its header names:
     * the layer's own, one copy for each element class (FUN_01332270 holds
     * the volumes' in line, with the references of the root class) */
    void clearOwned(); /* derived name */

    /* push() with the block grown through the owner its header names: the
     * layer's own as the other appends are (three stand in line and none is
     * called: the relays' at 0xa0969e to 0xa09848 and the wind probes' at
     * 0xa0c3fe to 0xa0c5e4 in FUN_00a092d0, and FUN_00803ed0's) */
    void pushOwned(const Ref00503fb0<Object016b9108> &value); /* derived name */

    /* a reference put at `index`, the ones from there on moved up one: at
     * the end it is appended, and that by the number of references behind it
     * (0xb45669: `mov r13d, eax; sub r13d, ebx; jne`), not by comparing the
     * index as the shared array's insert() does. FUN_00b45600 holds this one
     * with pushOwned() in it, insertOwned() stands in FUN_00a092d0 with
     * push() called (0xa1003a to 0xa101d0: the difference tested there after
     * the caller has compared the index with the count, 0xa0ff05) */
    void insertAt(unsigned index, const Ref00503fb0<Object016b9108> &value) /* derived name */
    {
        const unsigned behind = count - index;
        if (!behind) {
            pushOwned(value);
            return;
        }
        const unsigned bytes = behind * unsigned(sizeof(Ref00503fb0<Object016b9108>));
        ++count;
        if (count > capacity)
            grow(count);
        memmove(&data[index] + 1, &data[index], bytes);
        new (&data[index]) Ref00503fb0<Object016b9108>(value);
    }

    /* the same with push() called and the block grown through its owner. Not
     * marked inline: its unit calls it (315 against 225) and the link takes
     * it, as insertAt() in FUN_00b45600. "AddPivot" shows it (FUN_0112ac60):
     * the caller's reference is read again behind the copy's raise on every
     * way (0x112b247, 0x112b250). Not explained: FUN_00a092d0, not written,
     * goes on with the pointer there (0xa101e7 to 0xa1020b), as in line in its
     * unit */
    void insertOwned(unsigned index, const Ref00503fb0<Object016b9108> &value) /* derived name */
    {
        const unsigned behind = count - index;
        if (!behind) {
            push(value);
            return;
        }
        const unsigned bytes = behind * unsigned(sizeof(Ref00503fb0<Object016b9108>));
        ++count;
        if (count > capacity)
            growOwned(count);
        memmove(&data[index] + 1, &data[index], bytes);
        new (&data[index]) Ref00503fb0<Object016b9108>(value);
    }

    /* the shared array's indexOf() as the layer's own: FUN_00a092d0 reads
     * the count once for the append and the search, before it knows which a
     * request asks for (0xa09690, 0xa0c3f0), so both reach it from the same
     * class */
    template <class K> int indexOf(const K &key) const /* derived name */
    {
        for (unsigned i = 0; i < count; ++i)
            if (data[i] == key)
                return i;
        return -1;
    }

    /* appends the references of another array of the layer: room made for
     * both counts first, the block reallocated through the owner its header
     * names (the node's destructor, 0xc55735: `mov rdx, [rbp-0x88]; mov
     * ecx, [rsi+0x60]; lea eax, [rcx+rdx]; shr rdx, 0x20; cmp edx, eax;
     * jae`, then `movzx edx, byte [rsi-0x10]; xor edi, edi; cmp edx, 0xa`),
     * then each slot handed to push() as it is (`mov rsi, rbx; call
     * 0x4af640`, the other's block read once and the bytes left counted
     * down) */
    void append(const RefArray0134f620 &other) /* derived name */
    {
        const unsigned size = count + other.count;
        if (capacity < size) {
            capacity = size;
            data = static_cast<Ref00503fb0<Object016b9108> *>(reallocateOwnedBlock(
                data, size * sizeof(Ref00503fb0<Object016b9108>),
                alignof(Ref00503fb0<Object016b9108>), D_5943280[allocator].get()));
        }
        for (const Ref00503fb0<Object016b9108> *value = other.begin(), *last = other.end();
             value != last; ++value)
            push(*value);
    }

    /* the referenced object at a signed index, as the class the layer
     * knows (the shared array's at() and the reference's get()) */
    T *at(int index) const
    {
        return static_cast<T *>(data[index].get());
    }

    /* the reference itself at a signed index, for another object to be put
     * in it (0x57d8f4: `movsxd rcx, r11d`, the block read once for the read
     * and the exchange at 0x57dc50) */
    Ref00503fb0<Object016b9108> &slot(int index) /* derived name */
    {
        return data[index];
    }

    const Ref00503fb0<Object016b9108> &slot(int index) const /* derived name */
    {
        return data[index];
    }
};

template <class T> void RefArray0134f620<T>::clear()
{
    for (unsigned i = 0; i < count; ++i)
        data[i].~Ref00503fb0();
    count = 0;
    if (capacity != 0) {
        capacity = 0;
        data = static_cast<Ref00503fb0<Object016b9108> *>(reallocateBlock(
            data, 0, alignof(Ref00503fb0<Object016b9108>), D_5943280[allocator].get()));
    }
}

template <class T> void RefArray0134f620<T>::clearOwned()
{
    for (unsigned i = 0; i < count; ++i)
        data[i].~Ref00503fb0();
    count = 0;
    if (capacity != 0) {
        capacity = 0;
        data = static_cast<Ref00503fb0<Object016b9108> *>(reallocateOwnedBlock(
            data, 0, alignof(Ref00503fb0<Object016b9108>), D_5943280[allocator].get()));
    }
}

template <class T> void RefArray0134f620<T>::pushOwned(const Ref00503fb0<Object016b9108> &value)
{
    unsigned index = count++;
    if (count > capacity)
        growOwned(count);
    new (&data[index]) Ref00503fb0<Object016b9108>(value);
}

template <class T> void RefArray0134f620<T>::release()
{
    for (unsigned i = 0; i < count; ++i)
        data[i].~Ref00503fb0();
    count = 0;
    releaseBlock(data);
    data = 0;
    capacity = 0;
}

/* the array emptied to a capacity of `size` exactly, then that many empty
 * references: the shared array's setSize() as the layer's own member, the
 * emptying in its body (FUN_013760c0, called by FUN_00949e10 and
 * FUN_01375860: the releases, `mov rbx, [rbp-0x30]; mov dword [r15+8], 0;
 * cmp [r15+0xc], ebx; je`, the reallocation, then `test ebx, ebx; je`,
 * `mov [r15+8], ebx` and `mov qword [rdx+rcx*8], 0` with the count read
 * again at each) */
template <class T> void RefArray0134f620<T>::setSize(unsigned size)
{
    for (unsigned i = 0; i < count; ++i)
        data[i].~Ref00503fb0();
    count = 0;
    if (capacity != size) {
        capacity = size;
        const unsigned bytes = size * sizeof(Ref00503fb0<Object016b9108>);
        Owner05943280 *first = D_5943280[allocator].get();
        data = static_cast<Ref00503fb0<Object016b9108> *>(
            reallocateBlock(data, bytes, alignof(Ref00503fb0<Object016b9108>), first));
    }
    if (size) {
        count = size;
        for (unsigned i = 0; i < count; ++i)
            new (&data[i]) Ref00503fb0<Object016b9108>;
    }
}

/* takes the element at `index` out without keeping the order: the last
 * element is assigned over it (the reference's exchange) unless it is the
 * last itself, then the last one is released and the count lowered; out of
 * line, as tlg_game_array0081aaf0.h's over the exchanged references
 * (FUN_004af2b0: `mov eax, [r14+8]; dec eax; cmp eax, esi; jbe`, the
 * exchange at 0x4af2ea, the release of the last at 0x4af384..0x4af402; its
 * callers remove a node's component: 0xc551a6, 0xc577c1) */
template <class T> void RefArray0134f620<T>::removeUnordered(unsigned index)
{
    unsigned last = count - 1;
    if (index < last) {
        Ref00503fb0<Object016b9108> &element = data[index];
        element = data[last];
    }
    data[count - 1].release();
    --count;
}

/* never in line (D106): the base has 103 instances, one per referenced
 * class, each FUN_004af640's body byte for byte, reached by 541 calls and
 * one tail jump and by nothing else; four are called from one site only
 * (0x2ef59c, 0x57d81d, 0x654f17, 0x111454e), where a local function is
 * inlined at its last call. The same body is held in line 52 times in 46
 * functions (round 1992C's census); the 11 rows among them hold
 * tlg_game_array.h's push() (FUN_0020d3d0, FUN_0138e360 and nine more) */
template <class T>
template <class U>
NOINLINE void RefArray0134f620<T>::push(const Ref00503fb0<U> &value)
{
    unsigned index = count++;
    if (count > capacity)
        grow(count);
    new (&data[index]) Ref00503fb0<Object016b9108>(value);
}

template <class T>
template <class U>
void RefArray0134f620<T>::addUnique(const Ref00503fb0<U> &value)
{
    for (unsigned i = 0; i < count; ++i)
        if (data[i].get() == value.get())
            return;
    unsigned index = count++;
    if (count > capacity)
        grow(count);
    new (&data[index]) Ref00503fb0<Object016b9108>(value);
}

#endif
