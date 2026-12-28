/* src/include/tlg_game_array.h: the game's growable array. derived names
 * throughout. The block at +0x0 comes from the heaps of tlg_game_block.h;
 * the count at +0x8, the capacity at +0xc, and at +0x10 the index in
 * D_5943280 of the owner that gives a first block. An append that passes the
 * capacity grows it by half the count plus one, at most 4 MiB of elements a
 * step and 0x1fffffff elements in all (the 64-byte arrays step by 0x10000,
 * the 8-byte ones by 0x80000: 0x342e4c and 0x1b59fb), the block reallocated
 * by its own owner or first allocated by the array's. 103 appends of
 * counted references are this body (FUN_001b59d0 and its copies).
 * The block's release by site: an array of elements with no destructor
 * gives its block back through the release's own copy, FUN_00ebf3f0
 * (tlg_game_block.h; the destructor below). Its two exceptions found by
 * round 492C were the holders, not the arrays: Object016cd3c0 (+0xc0) and
 * Object016d2558 (+0x48) cost 300 and 280 at the unit stage with the call,
 * between the limits of 225 and 325, and the base's `jmp D2` rules the
 * hint out: each declares its destructor in its body (round 497C). The
 * base's base-object destructors (0x1382f90, 0x13ba2b0) hold exactly the
 * members the classes model.
 */
#ifndef TLG_GAME_ARRAY_H
#define TLG_GAME_ARRAY_H

#include <new>

#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_game_block.h"

template <class T> class Array05943280 /* derived name */
{
  public:
    /* an empty array whose first block will come from the calling thread's
     * heap, or from the table's first owner on a thread that has none
     * (0x12adab9 to 0x12adadb and 0xc1ac94 to 0xc1acbd: the block, the count
     * and the capacity cleared in one 16-byte store, `mov rcx, [D_16dc090];
     * xor eax, eax; test rcx, rcx; je; mov eax, [rcx+0x18]`, the index
     * stored at +0x10) */
    Array05943280() : data(0), count(0), capacity(0), allocator(currentHeapIndex()) {}

    /* an array on a heap of the caller's choice, the thread's own for null: the index is chosen
     * once and stored once, behind the three zeros (0x1339f81 to 0x1339fc9, 0x133a6f9 to
     * 0x133a741, 0x133a753 to 0x133a78d). No copy of it out of line was found */
    explicit Array05943280(const Owner05943280 *heap)
        : data(0), count(0), capacity(0), allocator(heap ? heap->index : currentHeapIndex())
    {
    }

    /* the same with a capacity from the start: the size stored with the zeros, ahead of the choice of
     * the heap (0x133b1e5, 0x133b217). The caller makes the block */
    Array05943280(unsigned size, const Owner05943280 *heap)
        : data(0), count(0), capacity(size), allocator(heap ? heap->index : currentHeapIndex())
    {
    }

    /* the elements destroyed first to last, the array and the count read
     * again at each one, then the block released (0x1373420, an array of
     * Names at +0x28 of its holder: `mov r12, [r14+0x28]; mov ebx, ebx;
     * mov ecx, [r12+rbx*4]` ... `inc ebx; cmp ebx, eax; jb`, then the
     * release of the block at +0x28). An array of elements with no
     * destructor gives its block back through the release's own copy,
     * FUN_00ebf3f0 (tlg_game_block.h), the trait the game's ChunkStack
     * tests too (tlg_game_chunkstack.h): at the unit stage that is a call,
     * so its holders' complete destructors stay cheap enough for their
     * deleting destructors to hold them (0x2a9970, 0x2a9fc0, 0x472110,
     * 0xbf0290, 0x13e40a0, 0x13ef0d0: arrays of 32-bit values and of
     * vectors); the link inlines the copy. Measured over the whole module
     * (round 485C): this form changes those six deleting destructors and no
     * matched row, where the call for the arrays of elements with a
     * destructor loses 275 matched rows: those hold the release in line. */
    ~Array05943280()
    {
        if (__has_trivial_destructor(T)) {
            FUN_00ebf3f0(data);
            return;
        }
        for (unsigned i = 0; i < count; ++i)
            data[i].~T();
        releaseBlock(data);
    }

    /* appends a copy of the value, growing the block first when it is full */
    void push(const T &value);

    /* appends a copy of the value, the block grown through the owner its
     * header names when it is full (FUN_008ed120: push() with the growth's
     * reallocation looking the owner up with a null default). The new element
     * is the result (FUN_00370c20 returns its name: the data read again behind
     * the copy and the index sign-extended as at() takes it, `movsxd rax, r12d;
     * lea r12, [rax+rax*2]; shl r12, 3; add r12, [r14]` at 0x370de3) */
    T &pushOwned(const T &value) /* derived name */
    {
        unsigned index = count++;
        if (count > capacity)
            growOwned(count);
        new (&data[index]) T(value);
        return at(index);
    }

    /* the same append, the owner looked up by the heap table's own function
     * (ownerOfBlock): the lists' update() (tlg_game_objectlist_update.h) */
    void pushThroughOwner(const T &value) /* derived name */
    {
        unsigned index = count++;
        if (count > capacity)
            growThroughOwner(count);
        new (&data[index]) T(value);
    }

    /* puts a copy of the value before the first element: an empty array
     * appends it, else the count is raised, the block grown when it is full
     * and the elements moved up one (FUN_006e0240, over floats: the bytes
     * moved worked out from the old count before it is raised, `lea r15d,
     * [rax*4]; inc eax`, the value read after the move and assigned, read
     * before the block: `mov eax, [r14]; mov rcx, [rbx]`) */
    void pushFront(const T &value) /* derived name */
    {
        if (count == 0) {
            push(value);
            return;
        }
        const unsigned size = count * unsigned(sizeof(T));
        ++count;
        if (count > capacity)
            grow(count);
        memmove(&data[1], &data[0], size);
        data[0] = value;
    }

    /* the same with the first slot, raw after the move, copy-constructed
     * (FUN_002db5f0, 0x2db5f0: the record's copy constructor's lane-by-lane
     * form after the memmove, where pushFront's assignment of a trivially
     * assigned record is one memcpy; the scalar users, FUN_006e0240 and
     * FUN_00c14a80, read the value in pushFront's order) */
    void pushFrontConstructed(const T &value) /* derived name */
    {
        if (count == 0) {
            push(value);
            return;
        }
        const unsigned size = count * unsigned(sizeof(T));
        ++count;
        if (count > capacity)
            grow(count);
        memmove(&data[1], &data[0], size);
        new (&data[0]) T(value);
    }

    /* the count raised and the block grown when it is full, the new last
     * slot returned unconstructed for the caller's placement new (0x8e848a
     * to 0x8e8578: `lea eax, [rbx+1]; mov [r12+0xa0], eax; cmp eax,
     * [r12+0xa4]; jbe`, the growth, then the element's constructor in the
     * slot with no temporary). The functions that add a reference their
     * list does not hold make it so, in line in their unit where push() is a
     * call: from the object's pointer in FUN_007267f0, FUN_00b00e00,
     * FUN_00204450 and FUN_00911230 (the element's raise and the release of
     * the reference compared share the count's address, `lea rbx, [r15+8]`
     * at 0x7269c8 and 0x726996, `lea rbx, [r14+8]` at 0x204623 and
     * 0x20462c), a copy in FUN_00537910 (0x537a7f and 0x537a8c form it
     * twice), FUN_00cf0e60 (0xcf10ae and 0xcf10b2), FUN_00537730,
     * FUN_00236a70 and FUN_00d68b80. A Name the list does not hold is made
     * the same way (FUN_00599be0, 0x599d90; FUN_013493e0, 0x1349738) */
    T *append() /* derived name */
    {
        unsigned index = count++;
        if (count > capacity)
            grow(count);
        return &data[index];
    }

    /* append() with the block grown through the owner its header names
     * (FUN_00c67c10: `movzx edx, byte [rsi-0x10]; xor edi, edi; ... cmp
     * edx, 0xa; jne` at 0xc67c7f, then the owner's slot 5) */
    T *appendOwned() /* derived name */
    {
        unsigned index = count++;
        if (count > capacity)
            growOwned(count);
        return &data[index];
    }

    /* makes the count `size`, more than it is: the capacity made the size
     * exactly where it is smaller and the block reallocated, then the new
     * elements made in turn, the block read again at each one (FUN_00c69e10:
     * `mov [r12+0x68], ebx; cmp ebx, [r12+0x6c]; jbe; mov [r12+0x6c], ebx`,
     * the reallocation, then `mov rdx, [r12+0x60]; ... mov qword [rdx+rcx*8],
     * 0` counted up from the old count) */
    void extend(unsigned size) /* derived name */
    {
        unsigned index = count;
        count = size;
        if (count > capacity) {
            capacity = size;
            data = static_cast<T *>(
                reallocateBlock(data, size * sizeof(T), alignof(T), D_5943280[allocator].get()));
        }
        for (; index < size; ++index)
            new (&data[index]) T;
    }

    /* extend() with the block reallocated through the owner its header
     * names (FUN_00c74fd0: `movzx ecx, byte [rsi-0x10]; mov edi, 0; cmp ecx,
     * 0xa; jne` at 0xc76a10, then the owner's slot 5) */
    void extendOwned(unsigned size) /* derived name */
    {
        unsigned index = count;
        count = size;
        if (count > capacity) {
            capacity = size;
            data = static_cast<T *>(reallocateOwnedBlock(data, size * sizeof(T), alignof(T),
                                                         D_5943280[allocator].get()));
        }
        for (; index < size; ++index)
            new (&data[index]) T;
    }

    /* appends a copy of the value, growing the block first when it is full,
     * and returns the new element's index (FUN_013dfb60: the old count kept
     * in r15d across the growth and the element's out-of-line copy
     * constructor, then returned) */
    unsigned add(const T &value); /* derived name */

    /* appends a default element, growing the block first when it is full,
     * and returns its index (FUN_00ea4bf0: the old count kept in r14d, the
     * element's constructor's stores in the new slot, `mov eax, r14d`) */
    unsigned add() /* derived name */
    {
        unsigned index = count++;
        if (count > capacity)
            grow(count);
        new (&data[index]) T;
        return index;
    }

    /* appends `number` default elements, growing the block once when it is
     * too small (FUN_00220c10, over 0x70-byte elements: the old count kept
     * in ebx, `lea eax, [rbx+r15]` stored as the count, the growth, then
     * the constructors' loop counted down, the block read again at each
     * element) */
    void addDefault(unsigned number) /* derived name */
    {
        unsigned index = count;
        count += number;
        if (count > capacity)
            grow(count);
        for (; number; --number)
            new (&data[index++]) T;
    }

    /* appends copies of another array's elements: room made for both
     * counts first, then each element appended in turn, the other's count
     * read again and its block once (FUN_0136ae70 over ints and
     * FUN_01350e40 over vectors: `mov ecx, [r14+8]; mov eax, [r15+8]; add
     * eax, ecx; cmp [r15+0xc], eax; jae`, the reallocation, then `mov rbx,
     * [r14]` and the bytes left counted down, the append inlined). Over
     * Names and counted references the append stays a call (FUN_0134cea0
     * calling FUN_01344a20, FUN_013a6db0 calling FUN_0138e360): with
     * the growth's call (grow()) the append costs 225 and more at stage 1,
     * the threshold; over Names it is also declared for every unit but its
     * own (the end of this file). */
    void append(const Array05943280 &other); /* derived name */

    /* appends a reference to the value's object unless an element holds it;
     * the block grows through the owner its header names (FUN_00ce22e0: the
     * elements compared first, `cmp [rax+rcx*8], r15; je`, then the count
     * raised and the growth's reallocation with the owner looked up with a
     * null default). The element's reference is made from the object's
     * pointer: its raise at 0xce23ed and the value's release at 0xce23f0
     * share the count's address, `lea rbx, [r15+8]` at 0xce23b5 and
     * 0xce23e7 */
    void pushUnique(T value) /* derived name */
    {
        if (contains(value))
            return;
        unsigned index = count++;
        if (count > capacity)
            growOwned(count);
        new (&data[index]) T(value.get());
    }

    /* appends a copy of the value unless an element equals it, growing the
     * block first when it is full (FUN_002db990, FUN_005a42c0 and three more
     * over counted references: the elements compared first, `cmp [rcx+rsi*8],
     * rdx; je` with the value read once, then the count raised, the growth
     * and the value read again for the copy). The new slot is the count read
     * after the search, the append's body written out here: the read is the
     * loop's own test of the count, which the rotated loop carries out as
     * one value from its guard and one from its latch, and the guard's,
     * known to be 0, becomes 0 (`xor r15d, r15d` before the search, `mov
     * r15d, eax` after it). Through a call of push() the append over
     * references is not inlined in the unit and the count is read once
     * (`test rbx, rbx`). */
    void addUnique(const T &value) /* derived name */
    {
        for (unsigned i = 0; i < count; ++i)
            if (data[i] == value)
                return;
        unsigned index = count++;
        if (count > capacity)
            grow(count);
        /* a trivially copied element (a pointer, an int) is assigned, the
         * value read before the slot is addressed (FUN_00228880 and
         * FUN_00c149a0: `mov rcx, [r14]; mov edx, r15d; mov [rax+rdx*8],
         * rcx`, the value in the first register); one with a copy
         * constructor is constructed in place (FUN_002db990) */
        if (__has_trivial_copy(T))
            data[index] = value;
        else
            new (&data[index]) T(value);
    }

    /* a copy of the value put at `index`, the elements from there on moved
     * up one; at the count it is appended (add, out of line), and an index
     * below zero puts nothing. The index is compared with the count first
     * (FUN_013ab5f0: `cmp r13d, r15d; jne`, then `test r15d, r15d; js`),
     * the byte count worked out after the sign test (`mov ecx, r13d; inc
     * r13d; sub ecx, r15d; shl ecx, 3`; FUN_013493e0 gets `sub r12d, ebx;
     * jne` from the same source), the block grown, one memmove from
     * `&data[index]` to the next element, the copy's raise after it; a
     * trivially copied value is assigned, as add() does (0x13b412c: `mov
     * eax, [r14]; mov rcx, [r12]; mov [rcx+rbx*4], eax`) */
    void insert(int index, const T &value) /* derived name */
    {
        if (unsigned(index) == count) {
            add(value);
            return;
        }
        if (index < 0)
            return;
        const unsigned bytes = (count - index) * unsigned(sizeof(T));
        ++count;
        if (count > capacity)
            grow(count);
        memmove(&data[unsigned(index)] + 1, &data[unsigned(index)], bytes);
        if (__has_trivial_copy(T))
            data[unsigned(index)] = value;
        else
            new (&data[unsigned(index)]) T(value);
    }

    /* copies another array: the array is emptied, the capacity made the
     * other's count exactly and, for a count that is not zero, the count
     * stored and the elements copy-constructed one by one from the other's
     * block, read once (FUN_003431f0: `cmp rbx, r14; je`, `mov r15d,
     * [r14+8]; mov [rbx+8], 0`, the reallocation, `test r15d, r15d; je; mov
     * [rbx+8], r15d; xor ecx, ecx; mov rax, [r14]`, then the loop up to the
     * count read again). The emptying is clear(size): over Names the
     * elements are released first, by the out-of-line FUN_01344d90
     * (FUN_00464d20, FUN_004bb5f0). Elements with a trivial copy go over
     * in one memcpy of the other's count as read first, the byte count
     * 32-bit (FUN_00cfa640, 12-byte elements: `shl r15d, 2; lea edx,
     * [r15+r15*2]`; FUN_00d417d0: `shl r14d, 2; mov rdx, r14`), the other's
     * block read before the array's own (`mov rsi, [r14]; mov rdi, [rbx +
     * 0xc8]`), the trait the destructor tests. */
    void operator=(const Array05943280 &other)
    {
        if (this == &other)
            return;
        unsigned size = other.count;
        clear(size);
        if (size) {
            count = size;
            const T *values = other.data;
            if (__has_trivial_copy(T)) {
                memcpy(data, values, size * unsigned(sizeof(T)));
                return;
            }
            for (unsigned i = 0; i < count; ++i)
                new (&data[i]) T(values[i]);
        }
    }

    /* operator=() with the emptying going through the owner the block's
     * header names (FUN_013af280: `movzx edx, byte [rsi-0x10]; xor edi,
     * edi; cmp edx, 0xa; jne` at 0x13af2cc, then the owner's slot 5) */
    void assignOwned(const Array05943280 &other) /* derived name */
    {
        if (this == &other)
            return;
        unsigned size = other.count;
        clearOwned(size);
        if (size) {
            count = size;
            const T *values = other.data;
            if (__has_trivial_copy(T)) {
                memcpy(data, values, size * unsigned(sizeof(T)));
                return;
            }
            for (unsigned i = 0; i < count; ++i)
                new (&data[i]) T(values[i]);
        }
    }

    /* sets the count: the array is emptied (its elements destroyed first
     * to last, as clear(size) does: FUN_013e71b0's lists each give their
     * block back in line before `mov [r15+8], 0`), the capacity made the
     * count exactly (the block reallocated when it differs) and, for a
     * count that is not zero, the count stored and the elements
     * default-constructed one by one. FUN_013fb000 (0x70-byte elements): `mov [rbx+8], 0; cmp
     * [rbx+0xc], r14d; je`, the reallocation, `test r14d, r14d; je`, then
     * `mov [rbx+8], r14d` and the constructors' loop up to the count read
     * again. Over ints the loop is nothing and the caller clears them itself
     * (FUN_00a18a70: `test r14d, r14d; je; mov [rbx+0x90], r14d`, and on the
     * other path `cmp [rbx+0x90], 0` before its own loop). The byte count
     * and the array's owner are worked out before the block is read (the
     * base's `lea eax, [r14*4]` before the table's `lea` at 0xa18aa4, and the
     * owner's index read before the block at 0x13d28c8 and 0x13fb338). The
     * block's own owner is looked up by ownerOfBlock() (tlg_game_block.h):
     * inferred, the base holds no copy of it. The growths show it in two
     * forms: no test of the header's tag where the function that grows is
     * the final one (FUN_01442a60), the test kept where the link takes that
     * function into another (0x8758a3, 0x1026d91 to 0x1027072, 0x1277491 to
     * 0x1277782, 0x110e458, 0x11bd99a). An array whose growth has no test in
     * such a copy got its size from setSize(), whose emptying is clear(size)
     * (0x137f850, 0x961ebd, 0x13d3c23) */
    void resize(unsigned size)
    {
        for (unsigned i = 0; i < count; ++i)
            data[i].~T();
        count = 0;
        if (capacity != size) {
            capacity = size;
            const unsigned bytes = size * sizeof(T);
            Owner05943280 *first = D_5943280[allocator].get();
            data = static_cast<T *>(reallocateThroughOwner(data, bytes, alignof(T), first));
        }
        if (size) {
            count = size;
            for (unsigned i = 0; i < count; ++i)
                new (&data[i]) T;
        }
    }

    /* the array emptied with a capacity of `size` exactly (clear(size)),
     * then, for a size that is not zero, the count stored and the elements
     * default-constructed one by one, the count read again at each: where
     * resize() empties the array itself, this one calls the emptying, so
     * over Names it is the out-of-line FUN_01344d90 (FUN_00fe9ad0 and
     * FUN_012561a0: `mov esi, 5; call 0x1344d90; mov dword [r14+8], 5`, then
     * the constructors' loop) */
    void setSize(unsigned size) /* derived name */
    {
        clear(size);
        if (size) {
            count = size;
            for (unsigned i = 0; i < count; ++i)
                new (&data[i]) T;
        }
    }

    /* setSize() with the block reallocated through the owner its header
     * names, as assignOwned() empties its array (0x133d01a to 0x133d111:
     * the count cleared, the capacity compared and stored, the header's tag
     * tested at 0x133d074 to 0x133d080, slot 5 or slot 4, then the count
     * stored for a size that is not zero and the elements made) */
    void setSizeOwned(unsigned size) /* derived name */
    {
        clearOwned(size);
        if (size) {
            count = size;
            for (unsigned i = 0; i < count; ++i)
                new (&data[i]) T;
        }
    }

    /* setSize() with the elements value-initialised: FUN_008d19c0 clears
     * all 0xa8 bytes of each of its 1,024 records (`call 0x1373a80`, the
     * count stored at 0x8d2148, five ymm and a qword of zeros at 0x8d2172),
     * a record whose own construction leaves its plain fields alone
     * (0x8d9f87) */
    void setSizeZeroed(unsigned size) /* derived name */
    {
        clear(size);
        if (size) {
            count = size;
            for (unsigned i = 0; i < count; ++i)
                new (&data[i]) T();
        }
    }

    /* empties the array and makes the capacity `size` exactly: the elements
     * destroyed first to last, the array and the count read again at each
     * one, the count cleared, then the block reallocated where the capacity
     * differs (FUN_0138c8d0 over counted references: the loop of the
     * destructor, `mov ebx, [rbp-0x2c]; mov [r15+8], 0; cmp [r15+0xc], ebx;
     * je; mov [r15+0xc], ebx; shl ebx, 3`, the reallocation). The byte
     * count and the owner are worked out before the block is read, as in
     * resize(): the copies over elements with no destructor read the owner's
     * index before the block (FUN_003431f0: `lea rcx, [D_5943280]; mov edx,
     * [rbx+0x10]; mov rsi, [rbx]`, FUN_00fbb4b0, FUN_00796d90). Not inlined
     * at stage 1 (cost 315 over counted references, threshold 225): about 40
     * sites call it with 0 (0xa7b920). Where every caller of one
     * instantiation passes 0, the link folds the 0 in and drops the argument:
     * FUN_00f2b550, called with no size by seven table functions
     * (FUN_00f27820). */
    void clear(unsigned size);

    /* clear(size) with the block reallocated through the owner its header
     * names (the emptying of assignOwned, 0x13af2cc) */
    void clearOwned(unsigned size); /* derived name */

    T &operator[](unsigned index)
    {
        return data[index];
    }

    /* makes room for `size` elements: a smaller capacity becomes the size
     * exactly and the block is reallocated (FUN_0134cdf0: `cmp [r15+0xc],
     * eax; jae`, then the capacity stored and the growth's reallocation) */
    void reserve(unsigned size)
    {
        if (capacity < size) {
            capacity = size;
            const unsigned bytes = size * sizeof(T);
            Owner05943280 *first = D_5943280[allocator].get();
            data = static_cast<T *>(reallocateBlock(data, bytes, alignof(T), first));
        }
    }

    /* reserve() with the block reallocated through the owner its header
     * names (FUN_00c74fd0, twice: `movzx edx, byte [rsi-0x10]; xor edi, edi;
     * cmp edx, 0xa; jne` at 0xc7545c and 0xc75914, then the owner's slot 5) */
    void reserveOwned(unsigned size) /* derived name */
    {
        if (capacity < size) {
            capacity = size;
            const unsigned bytes = size * sizeof(T);
            Owner05943280 *first = D_5943280[allocator].get();
            data = static_cast<T *>(reallocateOwnedBlock(data, bytes, alignof(T), first));
        }
    }

    unsigned size() const
    {
        return count;
    }

    /* the capacity at +0xc (the grid of FUN_00912740 reads it to decide a
     * resize: `mov eax, [rbx+0x54]; cmp r15d, eax; jbe`); named apart from
     * the field it returns */
    unsigned reserved() const
    {
        return capacity;
    }

    /* empties the array and gives its block back: the elements destroyed
     * first to last, the array and the count read again at each one, the
     * count cleared, then a capacity that is not zero cleared and the block
     * reallocated to no bytes (FUN_00326670 and its copies, one for each
     * element class: `mov [r14+8], 0; cmp [r14+0xc], 0; je; mov [r14+0xc],
     * 0`, then the reallocation with `xor edx, edx` or `xor esi, esi`).
     * The owner is worked out before the block is read, as resize() and the
     * copy do (0xae94fb: the table's address formed, then the holder's
     * pointer copied for the call, then the block's load).
     * Declared inline: with the hint (threshold 325) the body over counted
     * references (cost 320) is inlined into the twenty holders' destructors
     * that the base shows with it (0xae7530, 0xaeae40, 0x57edc0: `mov
     * [r15+0x38], 0; cmp [r15+0x3c], 0; je; mov [r15+0x3c], 0`, 459 bytes),
     * whose deleting destructors then call them (28 bytes), where clear(0)
     * stays a call and the deleting destructor inlines the holder's. */
    inline void clear()
    {
        for (unsigned i = 0; i < count; ++i)
            data[i].~T();
        count = 0;
        if (capacity != 0) {
            capacity = 0;
            Owner05943280 *first = D_5943280[allocator].get();
            data = static_cast<T *>(reallocateBlock(data, 0, alignof(T), first));
        }
    }

    /* clear() with the release going through the owner the block's header
     * names (FUN_00f3dc40, the elements at +0x130: `movzx eax, byte
     * [rsi-0x10]; xor edi, edi; cmp eax, 0xa; jne` at 0xf3df8b, then the
     * owner's slot 5 with no bytes) */
    inline void clearOwned() /* derived name */
    {
        for (unsigned i = 0; i < count; ++i)
            data[i].~T();
        count = 0;
        if (capacity != 0) {
            capacity = 0;
            data = static_cast<T *>(
                reallocateOwnedBlock(data, 0, alignof(T), D_5943280[allocator].get()));
        }
    }

    /* empties the array and lets its block go: the count cleared, the
     * block released, then the pointer and the capacity cleared (ten arrays
     * of FUN_00fbe380's class, each `mov dword [r14+0x218], 0`, the release
     * of the block at +0x210, `mov qword [r14+0x210], 0; mov dword
     * [r14+0x21c], 0`). The arrays it is seen on have elements with no
     * destructor, so the block goes back through the release's own copy, as
     * the destructor's does: FUN_00b611a0 has it written out for each of an
     * array of twelve (0xb61221 on), as FUN_00b60680 their destructors
     * (0xb609a2 on). */
    void freeBlock() /* derived name */
    {
        count = 0;
        FUN_00ebf3f0(data);
        data = 0;
        capacity = 0;
    }

    /* the element at a signed index (`movsxd rcx, eax; shl rcx, 4` inside
     * the loops at 0xf1a990 and 0xfc56e0, whose counter is compared
     * unsigned) */
    const T &at(int index) const /* derived name */
    {
        return data[index];
    }

    /* the same of an array that is written through (0x231057: `movsxd rax,
     * r13d; imul rbx, rax, 0xe0` under `cmp r13d, eax; jb`) */
    T &at(int index) /* derived name */
    {
        return data[index];
    }

    /* the index of the first element equal to `key`, or -1 (`test eax,
     * eax; js` on the result at 0xf1a9a9) */
    template <class K> int find(const K &key) const /* derived name */
    {
        for (unsigned i = 0; i < count; ++i)
            if (at(i) == key)
                return i;
        return -1;
    }

    /* the index of the first element equal to `key`, or -1, the elements
     * indexed unsigned (0x4b6fe0: `cmp [rdx+rcx*8], rbx; je; inc rcx; cmp
     * ecx, eax; jb`, the index kept in r15d, -1 before the search), where
     * find() indexes them through at(int) */
    template <class K> int indexOf(const K &key) const /* derived name */
    {
        for (unsigned i = 0; i < count; ++i)
            if (data[i] == key)
                return i;
        return -1;
    }

    /* whether an element equals `key` (the elements indexed unsigned:
     * `cmp [rax+rcx*8], r15; je; inc rcx` at 0xce2320) */
    template <class K> bool contains(const K &key) const /* derived name */
    {
        for (unsigned i = 0; i < count; ++i)
            if (data[i] == key)
                return true;
        return false;
    }

    /* whether no element equals `key`: a value of its own, true until the
     * search finds one (FUN_00968aa0: `mov r14b, 1` at 0x968bbb, `xor r14d,
     * r14d` on the found exit, 0x968bef, tested after the key's release) */
    template <class K> bool lacks(const K &key) const /* derived name */
    {
        return !contains(key);
    }

    /* the element at `index` destroyed and the ones after it moved down;
     * the source is the element's own address plus one (`lea rsi,
     * [rax+r15*8+8]` at 0xf7093f and 0x617b8f, formed from the 32-bit index
     * widened, not from index + 1), the block read again after the
     * destruction and before the count (0xf70934, 0x617b84), and before the
     * index is widened where an element has no destructor (`mov rax, [r14];
     * mov ecx, ebx` at 0xc1a53d; 0x134eb2b); where it has one, the index is
     * widened for the destruction before the block is read (`mov r14d, r13d;
     * mov r13, r15; mov rax, [r13+0x10]` at 0xa0f0a5, `mov rax, r13; mov
     * r13d, r12d; mov rax, [rax+0x10]` at 0xa0f3b9) */
    void removeAt(unsigned index) /* derived name */
    {
        if (!__has_trivial_destructor(T))
            data[index].~T();
        memmove(data + index, data + index + 1, (count - index - 1) * unsigned(sizeof(T)));
        --count;
    }

    /* every element whose object is `object` destroyed and the ones after
     * it moved down, the last first: the index a signed 64-bit count taken
     * from the int count (`movsxd r14, dword [rbx+0xc8]; test r14, r14;
     * jle` at 0xf70873), the element read at `[rax+r14*8-8]` and the
     * removal given the narrowed index (`mov r15d, r12d`); an int index
     * counted down from count - 1 stays 32-bit in the build. The count is
     * taken as an int first: the base widens it signed (`movsxd`), where the
     * unsigned count itself is widened with a plain `mov` */
    template <class U> void removeEvery(const U *object) /* derived name */
    {
        const int references = count;
        for (s64 i = references; i > 0; --i)
            if (data[i - 1].get() == object)
                removeAt(i - 1);
    }

    /* the element at `index` replaced by the last one (assigned, unless it
     * is the last itself), the last one destroyed and the count lowered;
     * returns 1 when an element was moved, as an int (0x1351240 over references another
     * thread may replace: `mov eax, [r15+8]; dec eax; cmp eax, esi; jbe`,
     * the assignment's exchange, `mov r14d, 1`, then the last element's
     * release and `dec dword [r15+8]`) */
    int removeSwap(unsigned index) /* derived name */
    {
        int moved = 0;
        if (index < count - 1) {
            data[index] = data[count - 1];
            moved = 1;
        }
        data[count - 1].~T();
        --count;
        return moved;
    }

    /* the first element equal to `key` replaced by the last one
     * (removeSwap); whether there was one. The search's hit goes straight
     * to the removal, no index tested (0x2c5a36: `je` to the call of
     * FUN_002db3e0 with the loop's counter in esi) */
    template <class K> bool removeSwapFirst(const K &key) /* derived name */
    {
        for (unsigned i = 0; i < count; ++i)
            if (at(i) == key) {
                removeSwap(i);
                return true;
            }
        return false;
    }

    /* the last `number` elements destroyed and the count lowered by it
     * (FUN_00c0a9f0, over floats: `sub ecx, eax` into the count) */
    void removeLast(unsigned number) /* derived name */
    {
        for (unsigned i = 0; i < number; ++i)
            data[count - 1 - i].~T();
        count -= number;
    }

    /* every element destroyed and the count cleared, the block and the
     * capacity kept (0x1343a80, 0x13544e0) */
    void removeAll() /* derived name */
    {
        for (unsigned i = 0; i < count; ++i)
            data[i].~T();
        count = 0;
    }

    /* the block of an emptied array given back through the owner its header
     * names, the capacity 0: the second step of an emptying whose first is
     * removeAll(). The two stand apart in FUN_0057d360 (`mov dword
     * [r13+0x78], 0; cmp dword [r13+0x7c], 0; je`, 0x57d621 to 0x57d699) and
     * in the two graph classes' constructors (0x344c2f to 0x344caa, 0x6745af
     * to 0x67462a and the edges' arrays after them): both constructors hold
     * the same two instances in line, where clearOwned(), one body with two
     * users, is called */
    void shrinkOwned() /* derived name */
    {
        if (capacity != 0) {
            capacity = 0;
            data = static_cast<T *>(
                reallocateOwnedBlock(data, 0, alignof(T), D_5943280[allocator].get()));
        }
    }

    /* every element destroyed and the count cleared, then the block given
     * back and the block and the capacity cleared (0x1392310, a function of
     * its own over an array of counted references: `mov dword [r14+8], 0`,
     * the block's release, `mov qword [r14], 0; mov dword [r14+0xc], 0`) */
    void release() /* derived name */
    {
        for (unsigned i = 0; i < count; ++i)
            data[i].~T();
        count = 0;
        releaseBlock(data);
        data = 0;
        capacity = 0;
    }

    /* the elements from `size` on destroyed and the count made it, the block
     * kept; for no size the whole array released (0xcbd5e7 to 0xcbd6bb:
     * `test eax, eax; je` to the call of release(), `cmp [r15+8], eax; jbe`,
     * then the elements' loop, the count read again at each one) */
    void truncate(unsigned size) /* derived name */
    {
        if (size == 0) {
            release();
        } else if (size < count) {
            for (unsigned i = size; i < count; ++i)
                data[i].~T();
            count = size;
        }
    }

    /* every element destroyed, first to last, the count and the block left
     * as they are: a function of its own over the 32-byte entries at +0x118
     * of two holders (0x13ceda0, called before the count is cleared at
     * 0xf3de6b and before the block is released at 0x13d2338); not inline:
     * the holders' unit calls it (tlg_game_entry013ceda0.h) */
    void destroyElements(); /* derived name */

    T *begin()
    {
        return data;
    }

    const T *begin() const
    {
        return data;
    }

    T *end()
    {
        return data + count;
    }

    const T *end() const
    {
        return data + count;
    }

  protected:
    /* the fields of a copy of another array, its block not made yet: no
     * block, the count and the capacity the other's count, read once for
     * each, and the owner the calling thread's (0x8e3910 to 0x8e394f: `mov
     * qword [rbx], 0; mov eax, [r14+8]; mov [rbx+8], eax; mov eax, [r14+8];
     * mov [rbx+0xc], eax`, then the owner's index). The block is made and
     * the elements copied by the derived array once it has made its own
     * members (tlg_game_array01343a80.h). */
    Array05943280(const Array05943280 &other)
        : data(0), count(other.count), capacity(other.count), allocator(currentHeapIndex())
    {
    }

    /* the same from an array of another element (0xc59f20) */
    template <class U>
    explicit Array05943280(const Array05943280<U> &other)
        : data(0), count(other.size()), capacity(other.size()), allocator(currentHeapIndex())
    {
    }

    /* the fields of an array made with room for `size` elements, its block
     * not made yet: no block, no count, the capacity `size` (one 8-byte
     * store with the count, `movabs rax, 0x200000000; mov [rbp-0x40], rax`
     * at 0xabb77f), then the owner's index; the derived array makes the
     * block (tlg_game_array01343a80.h) */
    explicit Array05943280(unsigned size)
        : data(0), count(0), capacity(size), allocator(currentHeapIndex())
    {
    }

  protected:
    /* the capacity is stored first, then the byte count and the array's
     * owner are worked out before the block is read, as in resize(): the
     * nine growths of the base entered from two places read the owner first
     * (`mov edx, [r12+0x10]; mov rsi, [r12]`, 0x13b3fa6, 0x134c513); in the
     * others the scheduler after allocation puts the block's load first
     * (FUN_001b59d0: `mov [rbx+0xc], eax` at 0x1b5a1b, then `mov rsi, [rbx];
     * mov edx, [rbx+0x10]`). The block is aligned as its elements are (8 for
     * the references, 16 for the 64-byte elements at 0x342e8d).
     *
     * The first block's heap is asked of the table's unit (heapAt): a call
     * when a unit is compiled, gone after the link. The appends' calls show
     * the 25 it adds to their cost at the unit stage: over references
     * (FUN_0138e360, 219 sites, and the pushes of 16 classes, 40 sites),
     * over Float4A (0xa670a0, six sites of FUN_00a66840), over a curve's
     * points (0x4cd860, three sites of FUN_004bcc80), over the lists of
     * FUN_008e08e0 (0x8e36c0, three sites) and in addUnique over Names
     * (0x4cd930, six sites of FUN_00804df0) an append costs 210 or 215
     * without it, in line under the threshold of 225, and the base calls
     * every one; over pointers the append with the call is still in line
     * with its index used (FUN_006e15a0) */
    void grow(unsigned size)
    {
        unsigned step = size / 2 + 1;
        step = step < unsigned(0x400000 / sizeof(T)) ? step : unsigned(0x400000 / sizeof(T));
        unsigned target = size + step;
        target = target < 0x1fffffffu ? target : 0x1fffffffu;
        capacity = target;
        const unsigned bytes = target * sizeof(T);
        Owner05943280 *first = heapAt(allocator);
        data = static_cast<T *>(reallocateBlock(data, bytes, alignof(T), first));
    }

    /* grow() through reallocateOwnedBlock (provisional: see its comment;
     * pushUnique, FUN_00ce22e0, and pushOwned, FUN_008ed120, are its users).
     * The byte count and the owner are worked out before the block is read,
     * as in resize() (FUN_008b5da0: `shl eax, 3; mov edx, [rsi+0x178]; mov
     * rsi, [r13+0x168]` at 0x8b5f56; 0xb1db26 in FUN_00b1d970) */
    void growOwned(unsigned size) /* derived name */
    {
        unsigned step = size / 2 + 1;
        step = step < unsigned(0x400000 / sizeof(T)) ? step : unsigned(0x400000 / sizeof(T));
        unsigned target = size + step;
        target = target < 0x1fffffffu ? target : 0x1fffffffu;
        capacity = target;
        const unsigned bytes = target * sizeof(T);
        Owner05943280 *first = D_5943280[allocator].get();
        data = static_cast<T *>(reallocateOwnedBlock(data, bytes, alignof(T), first));
    }

    /* grow() through reallocateThroughOwner */
    void growThroughOwner(unsigned size) /* derived name */
    {
        unsigned step = size / 2 + 1;
        step = step < unsigned(0x400000 / sizeof(T)) ? step : unsigned(0x400000 / sizeof(T));
        unsigned target = size + step;
        target = target < 0x1fffffffu ? target : 0x1fffffffu;
        capacity = target;
        const unsigned bytes = target * sizeof(T);
        Owner05943280 *first = heapAt(allocator);
        data = static_cast<T *>(reallocateThroughOwner(data, bytes, alignof(T), first));
    }

    T *data;            /* +0x0 */
    unsigned count;     /* +0x8 */
    unsigned capacity;  /* +0xc */
    unsigned allocator; /* +0x10 */
};

/* Defined outside the class: not inline, so a unit that names an explicit
 * instantiation declaration of one of them below calls it. */
template <class T> unsigned Array05943280<T>::add(const T &value)
{
    unsigned index = count++;
    if (count > capacity)
        grow(count);
    if (__has_trivial_copy(T))
        data[index] = value;
    else
        new (&data[index]) T(value);
    return index;
}

template <class T> void Array05943280<T>::append(const Array05943280 &other)
{
    reserve(count + other.count);
    for (const T *value = other.begin(), *last = other.end(); value != last; ++value)
        add(*value);
}

template <class T> void Array05943280<T>::push(const T &value)
{
    unsigned index = count++;
    if (count > capacity)
        grow(count);
    new (&data[index]) T(value);
}

template <class T> void Array05943280<T>::clear(unsigned size)
{
    for (unsigned i = 0; i < count; ++i)
        data[i].~T();
    count = 0;
    if (capacity != size) {
        capacity = size;
        const unsigned bytes = size * sizeof(T);
        Owner05943280 *first = D_5943280[allocator].get();
        data = static_cast<T *>(reallocateBlock(data, bytes, alignof(T), first));
    }
}

template <class T> void Array05943280<T>::clearOwned(unsigned size)
{
    for (unsigned i = 0; i < count; ++i)
        data[i].~T();
    count = 0;
    if (capacity != size) {
        capacity = size;
        const unsigned bytes = size * sizeof(T);
        Owner05943280 *first = D_5943280[allocator].get();
        data = static_cast<T *>(reallocateOwnedBlock(data, bytes, alignof(T), first));
    }
}

template <class T> void Array05943280<T>::destroyElements()
{
    for (unsigned i = 0; i < count; ++i)
        data[i].~T();
}

/* derived names: an array with the capacity it is emptied to as a
 * parameter: reset() is clear(unsigned)'s body with the size a constant and
 * no argument, a function of its own beside the element's clear(unsigned)
 * (0x2e6bd0 with 16 beside 0x138c8d0, over the same counted references;
 * 0x52d740 and 0x52d5f0 with 64: `cmp dword [r14+0xc], 0x40`, the block
 * asked for with `mov edx, 0x200` and `mov edx, 0x400`) */
template <class T, unsigned Size> class Array0052d740 : public Array05943280<T> /* derived name */
{
  public:
    void reset(); /* derived name */
};

template <class T, unsigned Size> void Array0052d740<T, Size>::reset()
{
    for (unsigned i = 0; i < this->count; ++i)
        this->data[i].~T();
    this->count = 0;
    if (this->capacity != Size) {
        this->capacity = Size;
        this->data = static_cast<T *>(reallocateBlock(this->data, Size * sizeof(T), alignof(T),
                                                      D_5943280[this->allocator].get()));
    }
}

/* The arrays of Names: their append and their emptying are compiled once,
 * in their own units (FUN_01344a20, FUN_01344d90), and called everywhere
 * else: about 100 functions of the base call FUN_01344a20 and none holds
 * it in line (FUN_0134cea0's append, FUN_00464d20's copy). */
class Name;
extern template unsigned Array05943280<Name>::add(const Name &);
extern template void Array05943280<Name>::clear(unsigned);
extern template void Array05943280<Name>::append(const Array05943280<Name> &);

#endif
