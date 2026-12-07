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
    Array01343a80() = default;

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
            Owner05943280 *first = D_5943280[this->allocator];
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
            Owner05943280 *first = D_5943280[this->allocator];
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
        Owner05943280 *first = D_5943280[this->allocator];
        this->data = static_cast<T *>(reallocateBlock(this->data, bytes, alignof(T), first));
    }

    /* the elements copied, never the lock word (FUN_00464d20, FUN_004bb5f0:
     * nothing stored at +0x14) */
    Array01343a80 &operator=(const Array01343a80 &other)
    {
        Array05943280<T>::operator=(other);
        return *this;
    }

    Lock059458a4 lock; /* +0x14 */
};

#endif
