/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_types.h"

/* derived names: where one value of an object's block of values lies: its
 * byte offset into the block (+0x4), whether it is an array (bit 9 of the
 * flag bits in the first two bytes) and how many four-byte entries the array
 * holds (the byte at +0x2). The flag bits are a 16-bit run of a u32 bit-field
 * (an i16 load aligned to 4, which GVN widens to the word to give the count's
 * first read: the base's `mov eax, [r15]; test ah, 2; shr eax, 0x10`). The
 * other bits are not traced. */
struct ValueSlot00e53ba0 { /* derived name */
    u32 unknown0 : 9;
    u32 isArray : 1; /* bit 9 */
    u32 unknown10 : 6;
    u8 count; /* +0x2 */
    u8 unknown3;
    u32 offset; /* +0x4 */
};

/* derived names: the owner of the block: its size at +0x838, the block
 * from +0x83c. The other fields are not traced. */
struct Object00e53ba0 { /* derived name */
    u8 unknown0[0x838];
    u32 blockSize; /* +0x838 */
    u8 block[1];   /* +0x83c */

    /* the name at a byte offset into the block */
    Name *nameAt(size_t offset) /* derived name */
    {
        return reinterpret_cast<Name *>(block + offset);
    }
};

/* derived name: releases the name, or each name of the array, that the slot
 * places in the owner's block; a slot past the block's end is left alone.
 * FUN_00e10280 calls it three times. */
void FUN_00e53ba0(Object00e53ba0 *owner, const ValueSlot00e53ba0 *slot)
{
    if (slot->offset >= owner->blockSize)
        return;
    if (!slot->isArray) {
        owner->nameAt(slot->offset)->release();
        return;
    }
    for (u32 i = 0; i < slot->count; ++i)
        owner->nameAt(slot->offset + i * sizeof(Name))->release();
}
