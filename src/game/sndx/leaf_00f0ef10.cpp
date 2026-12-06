/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_game_memory.h"
#include "tlg_sndx_lock.h"
#include "tlg_types.h"

struct Node05ace480 { /* derived name: a free node, the next at +0x0 */
    Node05ace480 *next;
};

/* derived names: the 32-byte record the pointer at 0x5ace480 holds: a list
 * of free nodes, a count FUN_00f0ef40 lowers and the lock word over both */
struct Record05ace480 {      /* derived name */
    Node05ace480 *freeNodes; /* +0x0 */
    u8 unknown8[0xc];
    s32 count; /* +0x14 */
    s32 lock;  /* +0x18: sndxSpinLock's */
    u8 unknown1c[0x4];
};

extern Record05ace480 *D_5ace480;

/* derived name: the record released when there is one: zeroed and the
 * pointer cleared; returns 0 */
int FUN_00f0ef10() /* derived name */
{
    if (D_5ace480 != 0) {
        clearMemory(D_5ace480, sizeof(Record05ace480));
        D_5ace480 = 0;
    }
    return 0;
}

/* derived name: gives a node back to the free list under the lock, one
 * fewer counted */
void FUN_00f0ef40(Node05ace480 *node) /* derived name */
{
    sndxSpinLock(&D_5ace480->lock);
    Record05ace480 *record = D_5ace480;
    node->next = record->freeNodes;
    record->freeNodes = node;
    --record->count;
    sndxSpinUnlock(&D_5ace480->lock);
}
