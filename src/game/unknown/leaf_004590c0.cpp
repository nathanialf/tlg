/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <algorithm>

#include "tlg_game_simplesoldierai2ext.h"

/* derived names: whether the soldier lets a shown target be: its turn
 * (bit 7 of its recognitionFlags) come and its value at +0x64, not below 0
 * and less 10, 180 or more (0x459157 to 0x459189, 0x4591f7 to 0x459222) */
static inline bool isSettled(const SoldierTargetInfo *target) /* derived name */
{
    if (!(target->recognitionFlags & 0x80))
        return false;
    const float value = std::max(target->value64, 0.0f) - 10.0f;
    return value > 0.0f && value >= 180.0f;
}

/* derived names: whether the soldier may go on: its state at +0x390 set and
 * its byte at +0x2f with it, and neither of the manager's targets at +0x40
 * and +0x48 shown and not settled (7 call sites) */
bool FUN_004590c0(const SimpleSoldierAi2Ext *soldier) /* derived name */
{
    if (!soldier->state390)
        return false;
    if (!soldier->state390->enabled)
        return false;
    const SoldierTargetInfo *first = soldier->targetInfo->shownTarget();
    if (first && !isSettled(first))
        return false;
    const SoldierTargetInfo *second = soldier->targetInfo->shownTarget48();
    if (second && !isSettled(second))
        return false;
    return true;
}
