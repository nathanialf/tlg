/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object004b63a0.h"
#include "tlg_game_object00774560.h"
#include "tlg_libc.h"

extern const Type00503fb0 *D_5948eb8; /* derived name: the parent type that fails the check */

/* derived name: whether the usable node's x axis, turned by its rotation at
 * +0x140, rises or falls by no more than a quarter */
static inline bool isLevel(const Object004b63a0 *self)
{
    Object016b85e0 *target = self->activeTarget();
    if (!target)
        return false;
    const Float4Data &turn = target->unknown140;
    Float4A rotation(turn.x, turn.y, turn.z, turn.w);
    Float4A axis = FUN_01343bb0(Float4A(1.0f, 0.0f, 0.0f, 0.0f), rotation);
    return !(fabsf(axis.y) > 0.25f);
}

/* derived name: the check FUN_004b63a0 asks for (also called by FUN_0045cb70
 * and FUN_00ac7c90): the first half (FUN_004b65c0) holds, the node is
 * usable and the x axis turned by its rotation at +0x140 rises or falls by
 * no more than a quarter, the node (read again) is usable and its parent is
 * not of the type D_5948eb8 points to; then the second half (FUN_004b67d0)
 * decides */
// NONMATCHING: 64/72, 244 bytes as the base (round 2174B, mini with func_00503fb0.cpp); the turn test as an
// inline function is the base's. Left: the turn's false exit follows its test in the base (`jbe; xor eax,
// eax; jmp` at 0x4b6470) and stands after the second target's here (`ja`): the build before, with the
// test an `if (...) return false;`, had it (lead: that form inside isLevel, `return true` after it).
bool FUN_004b63e0(Object004b63a0 *self)
{
    if (!FUN_004b65c0(self))
        return false;
    if (!isLevel(self))
        return false;
    Object016b85e0 *target = self->activeTarget();
    if (!target)
        return false;
    if (target->parent && isA(target->parent, D_5948eb8))
        return false;
    return FUN_004b67d0(self);
}
