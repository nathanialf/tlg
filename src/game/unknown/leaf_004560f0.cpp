/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_component0043c0c0.h"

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
// NONMATCHING: 39/125, 504 bytes against 500 (round 1603S, mini with func_00503fb0.cpp; 4 compiles).
// The point's three sums and every test to the player's type are the base's but the flag tests of
// Target0043c0c0::shown(), the residual of the FUN_00430580 draft (bit 0 folded with bit 8, `and
// 0x101; cmp 1`, where the base tests bit 0 alone and then `(rec & 0x100) | (ai & 3)`); grouping
// `!((rec & 0x100) || (ai & 3))` gives the base's `or` but turns the bit 3 test into a select (`sete`),
// 521 bytes, taken back. Then the three arms' lanes: one tail with the w read through an address phi
// as the base's, but x and z are float phis (`vmovss`) where the base's are integers (`mov ecx,
// [rax+0x80]` in the arms, `vmovd ecx, xmm3` after the lerp: an SROA slice typed i32), and the
// height in xmm1 for the base's xmm2. A temporary in the lerp arm (`placed = Float4A(...)`) and
// `placed.set(...)` compile the same.
void FUN_004560f0(Float4A *point, Component0043c0c0 *soldier) /* derived name */
{
    point->set(soldier->dirXZ.x + soldier->pos.x + D_57d5240.x,
               soldier->dirXZ.y + soldier->pos.y + D_57d5240.y,
               soldier->dirXZ.z + soldier->pos.z + D_57d5240.z, soldier->pos.w);
    if (!soldier->unknown30)
        return;
    TargetInfo0043c0c0 *record = soldier->targetInfo;
    if (!record->target40 || !record->target40->shown())
        return;
    Target0043c0c0 *target = record->target40;
    if (!target || (target->recognitionFlags & 0x80) || !target->unknown87)
        return;
    Model00430580 *model = target->model;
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
