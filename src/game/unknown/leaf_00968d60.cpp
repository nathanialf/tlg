/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_array.h"
#include "tlg_game_block.h"
#include "tlg_game_object016b0ea0.h"

/* derived names: the entries live in one block of the heaps (+0x40),
 * with the size of an entry at +0x48 and their count at +0x4c beside it;
 * +0x50 is the same block as the entries (FUN_00967fc0) */
struct Object00968d60 { /* derived name */
    u8 unknown0[0x40];
    void *block;             /* +0x40 */
    unsigned entrySize;      /* +0x48 */
    unsigned blockCount;     /* +0x4c */
    Object016b0ea0 *entries; /* +0x50 */
    unsigned count;          /* +0x58 */
};

/* derived name: count entries made anew: the old block given back, a block
 * of count entries of 0x100 bytes at 64-byte alignment taken from the
 * calling thread's heap, each entry built for the owner in turn, and the
 * owner told the count when there is one */
void FUN_00967fc0(Object00968d60 *self, Owner00967fc0 *owner, unsigned count) /* derived name */
{
    self->count = count;
    if (self->block) {
        releaseBlock(self->block);
        self->block = 0;
        self->blockCount = 0;
    }
    self->entrySize = 0x100;
    unsigned n = self->count;
    void *block = allocateBlock(n << 8, 0x40);
    self->block = block;
    self->blockCount = n;
    self->entries = static_cast<Object016b0ea0 *>(block);
    for (unsigned i = 0; i < self->count; ++i)
        new (&self->entries[i]) Object016b0ea0(owner, i, self->count);
    if (owner)
        owner->entryCount = self->count;
}

/* derived name: every entry is updated; the answers are or'ed together and
 * returned. No caller found. */
int FUN_00968d60(Object00968d60 *self) /* derived name */
{
    int result = 0;
    for (unsigned i = 0; i < self->count; ++i)
        result |= self->entries[i].update();
    return result;
}
