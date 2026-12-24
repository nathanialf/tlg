/* src/include/tlg_game_stream00c24ff0.h: a stream of bytes being written
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_STREAM00C24FF0_H
#define TLG_GAME_STREAM00C24FF0_H

#include "tlg_game_array01343a80.h"
#include "tlg_libc.h"
#include "tlg_types.h"

/* derived names: the bytes from `first` to `last`, both counted. That it is a function of
 * its own is inferred: the base keeps 1 - first beside last (0xc24ffe, 0xc2501c, 0xc2501f),
 * where the same difference written in the caller folds against the array's data. `last`
 * stands ahead of `first`, as in the difference: the base forms its index before it loads the
 * data (0xc2500d, 0xc25012, 0xc25015) and takes the data away behind it (0xc2501c) */
inline size_t byteCount(const u8 *last, const u8 *first)
{
    return last - first + 1;
}

/* derived names: the bytes that take `size` to a multiple of `alignment`. Inferred: that it
 * is a function of its own, and that it works in 32 bits: the base adds 0xffffffff and 32 in
 * 64 bits (0xc25003, 0xc25022), an unsigned `step - 1` widened before 32 stood for the
 * parameter; 32 - 1 would be 31. The result is an unsigned: it is widened again only for the
 * memset (0xc250bd). Written out in FUN_00c24ff0 the sum folds: 239 bytes, base 249 */
inline unsigned paddingOf(size_t size, size_t alignment)
{
    const unsigned bytes = size;
    const unsigned step = alignment;
    const unsigned rounded = (bytes + step - 1) & ~(step - 1);
    return rounded - size;
}

/* derived names: the bytes in an array with its lock (cleared at 0xcfd906)
 * and at +0x18 the largest alignment asked of the stream so far, 16 at first
 * (0xcfd910) */
class Stream00c24ff0 : public Array01343a80<u8> /* derived name */
{
  public:
    Stream00c24ff0() : alignment(16) {}

    /* room for `size` bytes more, not cleared; the place of the first. The
     * block grows through the owner its header names, none for a header not
     * tagged 10 (0xcfd979, 0xcfda46, 0xcfdb30, 0xcfdbf9: `movzx edx, byte
     * [rsi-0x10]; xor edi, edi; cmp edx, 0xa`) */
    int skip(unsigned size) /* derived name */
    {
        const int offset = this->count;
        this->count += size;
        if (this->count > this->capacity)
            this->growOwned(this->count);
        return offset;
    }

    int write(const void *source, size_t size) /* derived name */
    {
        const int offset = skip(size);
        memcpy(&this->at(offset), source, size);
        return offset;
    }

    /* zero bytes up to a multiple of `alignment`, which becomes the stream's
     * unless a larger one was asked before (FUN_00c24ff0 with 32). That it is
     * a member with the alignment its parameter is inferred, as for paddingOf() */
    void padTo(unsigned alignment) /* derived name */
    {
        const int size = this->size();
        const unsigned pad =
            paddingOf(byteCount(&this->at(this->size() - 1), this->begin()), alignment);
        if (pad) {
            this->addDefault(pad);
            memset(&this->at(size), 0, pad);
        }
        this->alignment = this->alignment > alignment ? this->alignment : alignment;
    }

    unsigned alignment; /* +0x18 */
};

/* derived name: the stream padded with zero bytes to a multiple of 32
 * (leaf_00c24ff0.cpp) */
void FUN_00c24ff0(Stream00c24ff0 *self);

#endif
