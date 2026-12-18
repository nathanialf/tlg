/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016d0300.h"

/* FUN_013a0090: the float curve's clear(), called by its destructor
 * (FUN_0139ef10). The Vec2, Vec3 and colour curves' below have the same code
 * (their elements aligned to 4 as the float's) and the link keeps one copy
 * of the four at this address (their destructors, FUN_0139f1d0,
 * FUN_0139f490 and FUN_0139ff30, call 0x13a0090 too); this one is the first
 * of the four classes, as the vtables are laid out. */
void Object016d0338::clear()
{
    readers.lockWrite();
    tangents.clear();
    values.clear();
    points.clear();
    unknown48 = 0;
    fps = 60.0f;
    maxTime = 0.0f;
    readers.unlockWrite();
}

/* the same code as the float curve's clear(), kept by the link at its
 * address (0x13a0090) */
void Object016d03a8::clear()
{
    readers.lockWrite();
    tangents.clear();
    values.clear();
    points.clear();
    unknown48 = 0;
    fps = 60.0f;
    maxTime = 0.0f;
    readers.unlockWrite();
}

/* the same code as the float curve's clear(), kept by the link at its
 * address (0x13a0090) */
void Object016d0418::clear()
{
    readers.lockWrite();
    tangents.clear();
    values.clear();
    points.clear();
    unknown48 = 0;
    fps = 60.0f;
    maxTime = 0.0f;
    readers.unlockWrite();
}

/* the same code as the float curve's clear(), kept by the link at its
 * address (0x13a0090) */
void Object016d0568::clear()
{
    readers.lockWrite();
    tangents.clear();
    values.clear();
    points.clear();
    unknown48 = 0;
    fps = 60.0f;
    maxTime = 0.0f;
    readers.unlockWrite();
}
