/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_memory.h"
#include "tlg_sndx_lock.h"
#include "tlg_sndx_random.h"
#include "tlg_sndx_record05a8e170.h"

/* derived name: chooses one of `count` for `key` and `part` by `mode`: 0 at
 * random, 1 each once a round (up to 112 of them), 2 at random but not the
 * last one again, 3 in turn. The choices made are kept in a generator's slot,
 * the least recently used one taken where none is theirs yet, and the slot
 * moved to the ring's front */
// NONMATCHING: 1331 bytes of 1291, 350 instructions of the base's 352, 236 of them in line with it: the
// base's search tests the index once for both ways in (0xf03106), and its two divisions stand apart (0xf0325e, 0xf0327c)
u32 FUN_00f03000(u32 key, u32 part, u32 mode, u32 count) /* derived name */
{
    if (count < 2)
        return 0;
    if (mode == 0)
        return ((sndxRandom() >> 12) & 0x7fff) % count;

    sndxSpinLock(const_cast<s32 *>(&D_5a8e170->unknown17dc));
    Generator05a8e170 *const slots = D_5a8e170->generators;
    if (mode == 1 && count > sizeof(slots->used) * 8)
        mode = 2;

    Generator05a8e170 *slot = slots;
    bool found = false;
    u16 index = slots[0].next;
    while (index) {
        slot = &slots[index];
        if (!slot->key)
            break;
        if (slot->key == key && slot->part == part) {
            found = true;
            break;
        }
        index = slot->next;
    }
    if (!found) {
        index = slots[0].prev;
        slot = &slots[index];
    }
    if (!found || slot->mode != mode) {
        slots[index].key = key;
        slots[index].part = part;
        slots[index].mode = mode;
        slots[index].left = 0;
        slots[index].last = mode == 3 ? 0 : ((sndxRandom() >> 12) & 0x7fff) % count;
    }

    u32 choice = 0;
    switch (slot->mode) {
    case 1:
        if (slot->left) {
            /* the choice is counted down over the round's unused ones */
            choice = ((sndxRandom() >> 12) & 0x7fff) % slot->left;
            bool taken = false;
            for (u32 i = 0; i < sizeof(slot->used) && !taken; i++) {
                const u8 used = slot->used[i];
                for (u32 bit = 0; bit < 8; bit++) {
                    const u8 mask = 1 << bit;
                    if (used & mask)
                        continue;
                    if (choice == 0) {
                        choice = i * 8 + bit;
                        slot->used[i] = used | mask;
                        slot->left--;
                        slot->last = choice;
                        taken = true;
                        break;
                    }
                    choice--;
                }
            }
        } else {
            choice = (slot->last + ((sndxRandom() >> 12) & 0x7fff) % (count - 1) + 1) % count;
            slot->left = count - 1;
            slot->last = choice;
            clearMemory(slot->used, sizeof(slot->used));
            slot->used[choice >> 3] |= 1 << (choice & 7);
        }
        break;
    case 2:
        choice = slot->last;
        slot->last = (choice + ((sndxRandom() >> 12) & 0x7fff) % (count - 1) + 1) % count;
        break;
    case 3:
        choice = slot->last;
        slot->last = (choice + 1) % count;
        break;
    }

    Generator05a8e170 *const ring = D_5a8e170->generators;
    ring[slot->prev].next = slot->next;
    ring[slot->next].prev = slot->prev;
    slot->prev = 0;
    slot->next = ring[0].next;
    ring[0].next = index;
    ring[slot->next].prev = index;
    sndxSpinUnlock(const_cast<s32 *>(&D_5a8e170->unknown17dc));
    return choice;
}
