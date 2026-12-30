/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_simplesoldierai2ext.h"
#include "tlg_game_object016aa320.h"

extern Float4A D_57d5240; /* derived name: an offset added to the soldier's point */

/* derived names: the soldier's point, its pos moved by its dirXZ and the
 * offset at 0x57d5240 (pos's w kept). While the soldier's flag at +0x30
 * is set and its first target (+0x40 of the record at +0x350) is shown,
 * placed by its model (bit 7 of recognitionFlags clear, the byte at +0x87
 * set), and that model is the player (SoldierTargetPlayer), the point is
 * the player's lower point raised toward the upper one as far as the
 * soldier's height (its y and 0.9) lies between their heights: the lower
 * point at or below it, the upper at or above. Called by FUN_00455740,
 * FUN_004562f0 and FUN_00ac8170. */
// NONMATCHING: 60/125, 502 bytes against 500 (round 2164S, mini). The point's three sums and the
// tests of the shown target (SoldierTargetInfo::shown(), proved by FUN_00430580) are the base's.
// Left: the three arms' lanes: one tail with the w read through an address phi as the base's, but x
// and z are float phis (`vmovss`) where the base's are integers (`mov ecx, [rax+0x80]` in the arms,
// `vmovd ecx, xmm3` after the lerp: an SROA slice typed i32), and the height in xmm1 for the base's
// xmm2. A temporary in the lerp arm (`placed = Float4A(...)`) and `placed.set(...)` compile the same.
void FUN_004560f0(Float4A *point, SimpleSoldierAi2Ext *soldier, int) /* derived name */
{
    point->set(soldier->dirXZ.x + soldier->pos.x + D_57d5240.x,
               soldier->dirXZ.y + soldier->pos.y + D_57d5240.y,
               soldier->dirXZ.z + soldier->pos.z + D_57d5240.z, soldier->pos.w);
    if (!soldier->unknown30)
        return;
    const SoldierTargetInfo *target = soldier->targetInfo->shownTarget();
    if (!target || (target->recognitionFlags & 0x80) || !target->taken87)
        return;
    SoldierTarget *model = target->soldierTarget.get();
    if (!model || !model->isKindOf(D_57d84e0))
        return;
    const SoldierTargetPlayer *player = static_cast<SoldierTargetPlayer *>(model);
    const float height = soldier->pos.y + 0.9f;
    const Float4A &lower = player->lower;
    const Float4A &upper = player->upper;
    Float4A placed;
    if (height <= lower.y) {
        placed = lower;
    } else if (height >= upper.y) {
        placed = upper;
    } else {
        const float t = (height - lower.y) / (upper.y - lower.y);
        placed = Float4A((upper.x - lower.x) * t + lower.x, (upper.y - lower.y) * t + lower.y,
                         (upper.z - lower.z) * t + lower.z, lower.w);
    }
    *point = placed;
}
