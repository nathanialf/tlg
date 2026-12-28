/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016aa320.h"
#include "tlg_game_simplesoldierai2ext.h"
#include "tlg_game_transform00c587f0.h"

extern Float4A D_57d5240; /* derived name: an offset added to the soldier's point */
extern Name D_57d8508;    /* derived name: the joint's name (func_004bace0.cpp) */

/* derived names: a point for the soldier: its pos moved by its dirXZ and the
 * offset at 0x57d5240 (pos's w kept). While the soldier's flag at +0x30 is
 * set and its first target (+0x40 of the record at +0x350) is shown, placed
 * by its model (bit 7 of recognitionFlags clear, the byte at +0x87 set), and
 * that model is the player, the point is the player's: the one kept at
 * +0x90, or, where the joint is asked for, the place of the joint
 * named at 0x57d8508 brought up to date under the world's read lock.
 * FUN_0043c530 is the same with another joint and another point. */
void FUN_004553c0(Float4A *point, SimpleSoldierAi2Ext *soldier,
                  bool isJointAsked) /* derived name */
{
    point->set(soldier->dirXZ.x + soldier->pos.x + D_57d5240.x,
               soldier->dirXZ.y + soldier->pos.y + D_57d5240.y,
               soldier->dirXZ.z + soldier->pos.z + D_57d5240.z, soldier->pos.w);
    if (!soldier->unknown30)
        return;
    const SoldierTargetInfo *target = soldier->targetInfo->shownTarget();
    if (!target || (target->recognitionFlags & 0x80) || !target->taken87)
        return;
    const SoldierTarget *held = target->soldierTarget.get();
    if (!held || !held->isKindOf(D_57d84e0))
        return;
    const SoldierTargetPlayer *player = static_cast<const SoldierTargetPlayer *>(held);
    if (isJointAsked) {
        if (!player->slot5())
            return;
        Object016b85e0 *node = player->jointOrEntity(D_57d8508);
        if (!node)
            return;
        updateTransform(node);
        *point = node->unknown120;
    } else {
        *point = player->unknown90;
    }
}
