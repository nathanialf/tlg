/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_lock.h"
#include "tlg_sndx_player.h"
#include "tlg_sndx_player00ef0800.h"
#include "tlg_types.h"

extern s32 D_5a8e0a0; /* the players' lock */
extern u32 D_179efa0; /* the log mask */
/* volatile: no code of the executable stores to it, eight tests read it (0xee839e) */
extern volatile s32 D_5a8e0f0; /* derived name: every player is traced */

static const u32 kTraceObject = 0x80000; /* derived name */

/* derived name: a player stopped (slot 12 of the players' functions, the word
 * at 0x57ad8c0): off its list, its nodes and its ramps, with the ramps on top
 * of them, given back to the free lists, under the players' lock; returns 0 */
// NONMATCHING: in the diagnostic, not linked, D_5a8e0a8 made local: 589 bytes against 573, 139
// instructions against 138, 134 of them the base's. Left are the lock's lines alone (0xee81c7 to
// 0xee8245): its two tries, joined in the base as in FUN_00ee7a90. The unit alone, not linked:
// 636 bytes, 148 instructions, 84 aligned
int FUN_00ee81b0(Player00ef0800 *player) /* derived name */
{
    sndxSpinLock(&D_5a8e0a0);
    linkRemove(&player->link);
    while (Node00ef0050 *node = player->nodes.prev->node)
        linkMove(&D_5a8e0a8->freeNodes, &node->link);
    while (Ramp00ef0280 *ramp = player->ramps.prev->ramp)
        rampFree(&D_5a8e0a8->freeRamps, ramp);
    if ((D_179efa0 & kTraceObject) || D_5a8e0f0 != 0)
        FUN_00eeb160(player, "Trans-Stop");
    sndxSpinUnlock(&D_5a8e0a0);
    return 0;
}
