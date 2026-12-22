/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_pool00908fb0.h"
#include "tlg_libc.h"

/* derived names: under the owner's lock, while fewer than 64 are in use, a
 * free element taken, cleared but for its generation, marked used and set
 * to the point and the two floats, and listed with its handle (the
 * generation in the high half, the index in the low); returns the handle,
 * 0 when none was taken; the entry is value-initialised and its word set
 * before the handle (`mov qword [e], 0` then `mov dword [e], 0`). Called by
 * FUN_003e8300 and FUN_00911780, whose point has a w too, not read (0x3e8428);
 * its three lanes are read as four-byte aligned floats (0x908fc1 to 0x908fc8) */
u32 FUN_00908fb0(Owner00908fb0 *owner, const Float4Data &point, float radius,
                 float height) /* derived name */
{
    const float x = point.x;
    const float y = point.y;
    const float z = point.z;
    ScopedLock00908fb0 guard(owner->lock);
    u32 handle = 0;
    Pool00908fb0 *pool = owner->pool;
    if (pool->count < 64) {
        if (Element00908fb0 *element = pool->free) {
            pool->free = element->next;
            element->next = 0;
            const u16 generation = element->generation;
            memset(element, 0, sizeof *element);
            element->generation = generation;
            element->used = 1;
            element->point.x = x;
            element->point.y = y;
            element->point.z = z;
            element->unknownc = radius;
            element->unknown10 = height;
            Entry00908fb0 &entry = pool->entries[pool->count++];
            entry = Entry00908fb0();
            entry.unknown0 = 0;
            handle = pool->handleOf(element);
            entry.handle = handle;
        }
    }
    return handle;
}

/* derived names: under the owner's lock, every element of the pool in use
 * listed with its handle (the entry's word set to 1), while fewer than 64
 * are listed; an element's handle is 0 when it has none. Called by
 * FUN_003ebc90 and FUN_00911780. */
void FUN_009090d0(Owner00908fb0 *owner) /* derived name */
{
    ScopedLock00908fb0 guard(owner->lock);
    for (int i = 0; i < owner->pool->capacity; ++i) {
        Element00908fb0 *element = &owner->pool->elements[i];
        if (!element->used)
            continue;
        if (const u32 handle = owner->pool->handleOf(element))
            owner->pool->list(1, handle);
    }
}
