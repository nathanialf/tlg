/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_sndx_lock.h"
#include "tlg_sndx_settings05a8e0e0.h"
#include "tlg_sndx_slot.h"

/* derived name: a slot given back to its pool under the runtime's lock: its
 * bit cleared, one less in use, and the holder emptied; nothing when the
 * holder has no pool, its index is past the pool's capacity or the slot is
 * not in use */
void FUN_00f004c0(Slot00f004c0 *slot) /* derived name */
{
    if (!slot || !slot->pool || slot->pool->capacity <= slot->index)
        return;
    sndxSpinLock(&D_5a8e0e0->lock);
    const u32 word = slot->index / 32;
    const u32 bit = 1u << (slot->index % 32);
    SlotPool00f004c0 *pool = slot->pool;
    if (pool->bits.words[word] & bit) {
        pool->bits.words[word] &= ~bit;
        --pool->used;
        slot->pool = 0;
        slot->index = 0;
        slot->data = 0;
        slot->size = 0;
    }
    sndxSpinUnlock(&D_5a8e0e0->lock);
}
