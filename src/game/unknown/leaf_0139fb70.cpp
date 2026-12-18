/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016d0300.h"

/* FUN_0139fb70: the Vec4 curve's clear(), called by its destructor
 * (FUN_0139f750). The quaternion curve's below has the same code and the
 * link keeps one copy of the two at this address (its destructor,
 * FUN_0139fa10, calls 0x139fb70 too); this one is the first of the two
 * classes, as the vtables are laid out. */
void Object016d0488::clear()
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

/* the quaternion curve's clear(): the same code as the one above, kept by
 * the link at its address (0x139fb70) */
void Object016d04f8::clear()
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
