/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_block.h"
#include "tlg_libc.h"

/* derived names: an element of 40 bytes of the fifth array; not traced */
struct Record00beb230 { /* derived name */
    u8 unknown0[0x28];
};

/* derived names: a block of seven arrays of one count after a header of
 * 0x50 bytes, the sizes rounded up to 16 bytes, then the caller's own bytes:
 * the whole size, the count, each array (null for a count of 0) and the
 * caller's bytes */
struct Arrays00beb230 {        /* derived name */
    u32 size;                  /* +0x0 */
    u32 count;                 /* +0x4 */
    u64 *unknown8;             /* +0x8 */
    u32 *unknown10;            /* +0x10 */
    int *unknown18;            /* +0x18: each set to 0 */
    u64 *unknown20;            /* +0x20 */
    Record00beb230 *unknown28; /* +0x28 */
    u32 *unknown30;            /* +0x30 */
    u8 *unknown38;             /* +0x38 */
    u8 *extra;                 /* +0x40: the caller's bytes */
    u8 unknown48[0x8];
};

/* derived name: the block made from a heap (slot 4, alignment 0x20) for a
 * count and a number of the caller's bytes, cleared, its header filled and
 * the ints of the third array set to 0 */
// NONMATCHING: 2 compiles, 14/109, size equal: register assignment and the products' order: the base keeps 8n in r12, 4n in r13
// (zero-extended at its first pointer use) and 40n in r9 moved to rbx across the allocation, the heap in r10; this build zero-extends 4n at once and spills it
Arrays00beb230 *FUN_00beb230(u32 count, u32 extraSize, Owner05943280 *heap)
{
    const u32 bytes8 = count * 8;
    const u32 bytes10 = count * 4;
    const u32 bytes18 = count * 4;
    const u32 bytes20 = count * 8;
    const u32 bytes28 = count * 40;
    const u32 bytes30 = count * 4;
    const u32 bytes38 = count;
    u32 arraysSize = (sizeof(Arrays00beb230) + bytes8 + bytes10 + bytes18 + bytes20 + bytes28 +
                      bytes30 + bytes38 + 15) &
                     ~15u;
    u32 size = arraysSize + extraSize;
    char *block = 0;
    if (size)
        block = static_cast<char *>(heap->slot4(size, 0x20, 1));
    Arrays00beb230 *arrays = reinterpret_cast<Arrays00beb230 *>(block);
    char *array8 = count ? block + sizeof(Arrays00beb230) : 0;
    char *array10 = count ? array8 + bytes8 : 0;
    char *array18 = count ? array10 + bytes10 : 0;
    char *array20 = count ? array18 + bytes18 : 0;
    char *array28 = count ? array20 + bytes20 : 0;
    char *array30 = count ? array28 + bytes28 : 0;
    char *array38 = count ? array30 + bytes30 : 0;
    memset(block, 0, size);
    arrays->size = size;
    arrays->count = count;
    arrays->unknown8 = reinterpret_cast<u64 *>(array8);
    arrays->unknown10 = reinterpret_cast<u32 *>(array10);
    arrays->unknown18 = reinterpret_cast<int *>(array18);
    arrays->unknown20 = reinterpret_cast<u64 *>(array20);
    arrays->unknown28 = reinterpret_cast<Record00beb230 *>(array28);
    arrays->unknown30 = reinterpret_cast<u32 *>(array30);
    arrays->unknown38 = reinterpret_cast<u8 *>(array38);
    arrays->extra = count ? reinterpret_cast<u8 *>(block + arraysSize) : 0;
    for (int i = 0; i < count; ++i)
        arrays->unknown18[i] = 0;
    return arrays;
}
