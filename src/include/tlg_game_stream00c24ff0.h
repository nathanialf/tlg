/* src/include/tlg_game_stream00c24ff0.h: a stream of bytes being written
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_STREAM00C24FF0_H
#define TLG_GAME_STREAM00C24FF0_H

#include "tlg_game_array01343a80.h"
#include "tlg_libc.h"
#include "tlg_types.h"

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

    unsigned alignment; /* +0x18 */
};

/* derived name: the stream padded with zero bytes to a multiple of 32
 * (leaf_00c24ff0.cpp) */
void FUN_00c24ff0(Stream00c24ff0 *self);

#endif
