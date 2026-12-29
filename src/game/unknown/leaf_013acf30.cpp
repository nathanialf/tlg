/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

/* derived names: a region of a pool, 16 bytes: its state in the low four
 * bits of the first byte (0 free, 1 taken, 2 a spare entry) and the bit that
 * lets it grow, its offset, the size taken and its size */
struct Region013acf30 {
    u8 state : 4;
    u8 growable : 1;
    u32 offset; /* +0x4 */
    u32 used;   /* +0x8 */
    u32 size;   /* +0xc */
};

/* derived names: the pool's regions and their count, the size the regions
 * cover and whether a request has failed */
struct Pool013acf30 {
    Region013acf30 *regions; /* +0x0 */
    int count;               /* +0x8 */
    u32 total;               /* +0xc */
    int failed;              /* +0x10 */
};

/* derived name: the first free region that holds `size` (a growable one
 * grown to it with four to spare) taken; its index, -1 when none holds it
 * (the pool marked failed). What the region has over `size` goes to the spare
 * entry after it when there is one */
int FUN_013acf30(Pool013acf30 *pool, int size)
{
    if (size <= 0)
        return -1;
    for (int i = 0; i < pool->count; ++i) {
        Region013acf30 &region = pool->regions[i];
        if (region.state != 0)
            continue;
        if (region.growable) {
            if (region.size < static_cast<u32>(size)) {
                const u32 grow = size + 4 - region.size;
                pool->total += grow;
                region.size += grow;
            }
        } else if (region.size < static_cast<u32>(size)) {
            continue;
        }
        if (i < pool->count && pool->regions[i + 1].state == 2) {
            pool->regions[i + 1].state = 0;
            pool->regions[i + 1].growable = pool->regions[i].growable;
            pool->regions[i + 1].offset = pool->regions[i].offset + size;
            pool->regions[i + 1].size = pool->regions[i].size - size;
            pool->regions[i].size = size;
            pool->regions[i].growable = 0;
        }
        pool->regions[i].used = size;
        pool->regions[i].state = 1;
        return i;
    }
    if (!pool->failed)
        pool->failed = 1;
    return -1;
}
