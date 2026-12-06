/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_lock.h"
#include "tlg_sndx_settings05a8e0e0.h"
#include "tlg_types.h"

/* derived names: what a slot holds at +0x20, its count of readers at +0x14 */
struct Holder00f02010 { /* derived name */
    u8 unknown0[0x14];
    s32 readers; /* +0x14 */
};

/* derived names: a slot of the runtime's pool, its link first */
struct Slot00f02010 { /* derived name */
    Link05a8e0e0 link;
    u8 unknown10[0x10];
    Holder00f02010 *holder; /* +0x20 */
};

/* derived name: a link taken off its ring, alone again; one alone is left */
static inline void ringRemove(Link05a8e0e0 *link) /* derived name */
{
    Link05a8e0e0 *next = link->next;
    if (next != link) {
        next->prev = link->prev;
        link->prev->next = next;
        link->prev = link;
        link->next = link;
    }
}

/* derived name: a link put in a ring, after its head */
static inline void ringInsert(Link05a8e0e0 *ring, Link05a8e0e0 *link) /* derived name */
{
    link->next = ring->next;
    link->prev = ring;
    link->next->prev = link;
    link->prev->next = link;
}

/* derived name: a slot given back (callers FUN_00f01e00 and FUN_00f021a0):
 * its holder's reader let go, the slot moved onto the runtime's free ring
 * under the ring's lock, and the runtime's reader let go */
void FUN_00f02010(Slot00f02010 *slot) /* derived name */
{
    if (Holder00f02010 *holder = slot->holder)
        sndxReadUnlock(&holder->readers);
    sndxSpinLock(&D_5a8e0e0->freeLock);
    ringRemove(&slot->link);
    Settings05a8e0e0 *settings = D_5a8e0e0;
    ringInsert(&settings->freeRing, &slot->link);
    sndxSpinUnlock(&settings->freeLock);
    sndxReadUnlock(&settings->readers94);
}
