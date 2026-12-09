/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_sce_kernel.h"
#include "tlg_game_gomalloc012fe750.h"

/* derived name: `size` bytes (rounded up to 64, 64 for none) aligned to
 * `alignment` (64 at least) taken from the allocator under its mutex: a
 * request labelled 2 from the second list when there is one, then from the
 * first; any other from the first list (its end for a small request or a
 * thread that asks for it), then from the second; the entry is put with the
 * blocks given out under its address and labelled. Null, with the largest
 * free block reported and the allocator dumped, when nothing has room. */
void *FUN_0131e0c0(Gomalloc012fe750 *heap, u64 size, u64 alignment, u32 label) /* derived name */
{
    int rc = scePthreadMutexLock(&heap->mutex);
    if (rc < 0) {
        printf("[Gomalloc] ");
        printf("scePthreadMutexLock(&mutex) failed %08x\n", rc);
    }
    if (alignment == 0)
        alignment = 1;
    size = size ? (size + 63) & ~63u : 64;
    if (alignment < 64)
        alignment = 64;
    GomallocBlock012fe750 *block;
    if (label == 2 && heap->blocks80) {
        block = FUN_012fe840(heap, heap->blocks80, size, alignment);
        if (!block)
            block = FUN_012fe840(heap, heap->blocks70, size, alignment);
    } else {
        if (D_16dc0c8 || size < heap->threshold60)
            block = FUN_012fea80(heap, heap->last70, size, alignment);
        else
            block = FUN_012fe840(heap, heap->blocks70, size, alignment);
        if (!block && heap->blocks80)
            block = FUN_012fe840(heap, heap->blocks80, size, alignment);
    }
    void *address;
    if (block) {
        const u64 bucket = (block->base >> 6) & 0x1ff;
        block->next = heap->used[bucket];
        heap->used[bucket] = block;
        block->kind = label;
        block->unknown24 = 0;
        address = reinterpret_cast<void *>(block->base);
    } else {
        printf("[Gomalloc] ");
        u32 largest = 0;
        for (GomallocBlock012fe750 *free = heap->blocks70; free; free = free->next) {
            if (free->size > largest)
                largest = free->size;
        }
        const char *name = heap->name;
        if (heap->blocks80) {
            u32 largest80 = 0;
            for (GomallocBlock012fe750 *free = heap->blocks80; free; free = free->next) {
                if (free->size > largest80)
                    largest80 = free->size;
            }
            largest = largest > largest80 ? largest : largest80;
        }
        printf("%s: Out of Memory! Largest block is %u bytes though %zu bytes is required.\n", name,
               largest, size);
        FUN_012fdf60(heap, 0);
        address = nullptr;
    }
    rc = scePthreadMutexUnlock(&heap->mutex);
    if (rc < 0) {
        printf("[Gomalloc] ");
        printf("scePthreadMutexUnlock has returned %08x\n", rc);
    }
    return address;
}
