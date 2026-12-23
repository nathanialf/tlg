/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object004b63a0.h"
#include "tlg_game_object00774560.h"
#include "tlg_libc.h"

extern const Type00503fb0 *D_5948eb8; /* derived name: the parent type that fails the check */

/* derived name: the rotation of the target at +0x140, read whole; false for
 * no target or one that is not usable */
static inline bool targetRotation(const SoldierTargetItem *self, Float4A &rotation)
{
    const Object016b85e0 *target = self->entity.get();
    if (!target || !(target->unknown24 & 1))
        return false;
    const Float4Data &turn = target->unknown140.xyzw;
    rotation.set(turn.x, turn.y, turn.z, turn.w);
    return true;
}

/* derived name: whether the target is of no use standing as it does: none,
 * not usable, or the x axis turned by its rotation rising or falling by more
 * than a quarter (`jbe` on, 0x4b6470). A function of its own: its two early
 * exits leave the rotation's scope through one block (0x4b6414), where the
 * tests that follow it leave by an exit each (0x4b6485, 0x4b6489) */
static inline bool isTargetTilted(const SoldierTargetItem *self)
{
    Float4A rotation;
    if (!targetRotation(self, rotation))
        return true;
    const Float4A axis = FUN_01343bb0(Float4A(1.0f, 0.0f, 0.0f, 0.0f), rotation);
    return fabsf(axis.y) > 0.25f;
}

/* derived name: the check FUN_004b63a0 asks for (also called by FUN_0045cb70
 * and FUN_00ac7c90): the first half (FUN_004b65c0) holds, the target is
 * usable and not tilted, the target (read again) is usable and its parent is
 * not of the type D_5948eb8 points to; then the second half (FUN_004b67d0)
 * decides */
bool FUN_004b63e0(SoldierTargetItem *self)
{
    if (!FUN_004b65c0(self))
        return false;
    if (isTargetTilted(self))
        return false;
    Object016b85e0 *target = self->activeTarget();
    if (!target)
        return false;
    if (target->parent && target->parent->isKindOf(D_5948eb8))
        return false;
    return FUN_004b67d0(self);
}
