/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_lock.h"
#include "tlg_sndx_player.h"
#include "tlg_sndx_player00ef0800.h"
#include "tlg_types.h"

extern s32 D_5a8e0a0; /* the players' lock */
extern u32 D_179efa0; /* the log mask */
extern s32 D_5a8e0f0; /* derived name: every player is traced */

static const u32 kTraceObject = 0x80000; /* derived name */

/* derived name: a player stopped (slot 12 of the players' functions, the word
 * at 0x57ad8c0): off its list, its nodes and its ramps, with the ramps on top
 * of them, given back to the free lists, under the players' lock; returns 0 */
// NONMATCHING: 589 bytes for 573 (round 2188E, one compile): (1) the lock's loop is rotated, its exchange
// copied before the loop, as in FUN_00ee7a90; (2) the base reads D_5a8e0a8 at the entry of each loop, after
// its first test (0xee828d, 0xee82f7): each move reads it and the link's LICM hoists the read, which a
// variable known to be local to the link allows (docs/DECISIONS-2.md D102)
int FUN_00ee81b0(Player00ef0800 *player) /* derived name */
{
    sndxSpinLock(&D_5a8e0a0);
    linkRemove(&player->link);
    NodeLink00ef0050 *freeNodes = &D_5a8e0a8->freeNodes;
    while (Node00ef0050 *node = player->nodes.prev->node)
        linkMove(freeNodes, &node->link);
    RampLink00ef0280 *freeRamps = &D_5a8e0a8->freeRamps;
    while (Ramp00ef0280 *ramp = player->ramps.prev->ramp)
        rampFree(freeRamps, ramp);
    if ((D_179efa0 & kTraceObject) || D_5a8e0f0 != 0)
        FUN_00eeb160(player, "Trans-Stop");
    sndxSpinUnlock(&D_5a8e0a0);
    return 0;
}
