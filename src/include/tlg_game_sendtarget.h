/* src/include/tlg_game_sendtarget.h: what the soldier AI modes send of a soldier's second target
 * (game region; docs/TARGETS.md). */
#ifndef TLG_GAME_SENDTARGET_H
#define TLG_GAME_SENDTARGET_H

#include "tlg_game_object057c9390.h"
#include "tlg_game_simplesoldierai2ext.h"
#include "tlg_game_soldiers00481ec0.h"

/* the soldier's second target sent to its list under a key, unless the soldier or the world holds
 * it back (0xac7e8b and 0xac7ed4 of FUN_00ac7c90, 0xac8828, 0xaca6f9 and 0xaca767 of
 * FUN_00ac8170; the same at 0xac0cb8 of FUN_00ac0230) */
inline void sendTarget(const SimpleSoldierAi2Ext *soldier, int key) /* derived name */
{
    if (soldier->suspend == 0 && !D_57c9390->unknown38->unknown900->unknown1e6)
        FUN_00abc5b0(soldier->list, key, soldier->targetInfo->target50);
}

#endif
