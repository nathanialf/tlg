/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_simplesoldierai2ext.h"

/* derived names: the position the soldier (tlg_game_simplesoldierai2ext.h)
 * keeps at +0x280: its target's (+0x40 of its record at +0x350) while that
 * target is shown (SoldierTargetInfo::shown), its own at +0x50 otherwise.
 * Called by FUN_00ac0fe0 and FUN_00ac8170. */
void FUN_00430580(SimpleSoldierAi2Ext *soldier) /* derived name */
{
    const SoldierTargetInfo *target = soldier->targetInfo->shownTarget();
    if (target)
        soldier->shownPosition = target->worldPosition();
    else
        soldier->shownPosition = soldier->pos;
}
