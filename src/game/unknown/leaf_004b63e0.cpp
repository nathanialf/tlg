/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object004b63a0.h"
#include "tlg_game_object00774560.h"
#include "tlg_libc.h"

extern const Type00503fb0 *D_5948eb8; /* derived name: the parent type that fails the check */

/* derived name: the check FUN_004b63a0 asks for (also called by FUN_0045cb70
 * and FUN_00ac7c90): the first half (FUN_004b65c0) holds, the node is
 * usable and the x axis turned by its rotation at +0x140 rises or falls by
 * no more than a quarter, the node (read again) is usable and its parent is
 * not of the type D_5948eb8 points to; then the second half (FUN_004b67d0)
 * decides */
// NONMATCHING: 254 bytes against 244 (1 compile): the rotation's copy is four dword moves
// where the base copies it as one `vmovups` load and `vmovaps` store (the lanes of a
// four-byte aligned source set into the Float4A, cookbook 16022: next lead, the node's
// member read as such a source), and the parent's type walk is a call (::isKindOf) where the
// base has it in line; in a mini with func_00503fb0.cpp (round 1216E) the walk is in line but
// 267 bytes, 17/80: the null target's exits are laid out apart from the first test on
bool FUN_004b63e0(Object004b63a0 *self)
{
    if (!FUN_004b65c0(self))
        return false;
    Object016b85e0 *target = self->activeTarget();
    if (!target)
        return false;
    Float4A rotation = target->unknown140;
    Float4A axis = FUN_01343bb0(Float4A(1.0f, 0.0f, 0.0f, 0.0f), rotation);
    if (fabsf(axis.y) > 0.25f)
        return false;
    target = self->activeTarget();
    if (!target)
        return false;
    if (target->parent && target->parent->isKindOf(D_5948eb8))
        return false;
    return FUN_004b67d0(self);
}
