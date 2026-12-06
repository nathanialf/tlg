/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

/* derived names: a block of bytes, its size at +0x8 (FUN_00c24e60 sizes it
 * to a count of bytes, reading the flags at +0xc) */
struct Block00c24e60 { /* derived name */
    char *data;        /* +0x0 */
    unsigned size;     /* +0x8 */
    unsigned flags;    /* +0xc */
};

void FUN_00c24e60(Block00c24e60 *block, unsigned size); /* derived name; not traced */

struct Holder0139d9f0;                                   /* derived name; not traced */
void FUN_0139d9f0(Holder0139d9f0 *holder, void *object); /* derived name; not traced */

struct Object05938c40 { /* derived name */
    u8 unknown0[0x48];
    Holder0139d9f0 *unknown48; /* +0x48 */
};

extern Object05938c40 *D_5938c40;

/* derived names: records of a fixed size in a block: the size of one at
 * +0x44, the count in use at +0x48; a block that may grow (mode 2) is
 * grown to hold the new ones, and the object at +0x38 handed to
 * FUN_0139d9f0 and forgotten when it does */
struct Records00d66530 { /* derived name */

    /* the next `count` records, taken from the block */
    char *take(unsigned count) /* derived name */
    {
        char *result = block.data + used * stride;
        used += count;
        return result;
    }

    u8 unknown0[0x38];
    void *unknown38;     /* +0x38 */
    int mode;            /* +0x40 */
    unsigned stride;     /* +0x44 */
    unsigned used;       /* +0x48 */
    Block00c24e60 block; /* +0x50 */
};

/* derived name: room for `count` more records, null when the block is full
 * and may not grow */
char *FUN_00d66530(Records00d66530 *records, unsigned count)
{
    const unsigned capacity = records->block.size / records->stride;
    if (records->used + count <= capacity)
        return records->take(count);
    if (records->mode == 2) {
        FUN_00c24e60(&records->block, (capacity + count) * records->stride);
        if (records->unknown38 && D_5938c40->unknown48)
            FUN_0139d9f0(D_5938c40->unknown48, records->unknown38);
        records->unknown38 = 0;
        return records->take(count);
    }
    return 0;
}
