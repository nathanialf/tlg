/* src/include/tlg_game_quaternion.h: the rotations about an axis (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_QUATERNION_H
#define TLG_GAME_QUATERNION_H

#include "tlg_math.h"

void FUN_0134b900(Quaternion *out, float degrees); /* derived name; leaf_0134b900.cpp */

/* derived name: the rotation about X by an angle in degrees; leaf_013503a0.cpp */
void FUN_013503a0(Quaternion *out, float degrees);

/* the rotation about Y by an angle in degrees */
inline Quaternion rotationY(float degrees) /* derived name */
{
    Quaternion rotation;
    FUN_0134b900(&rotation, degrees);
    return rotation;
}

/* the same as four floats, a function of leaf_0134b900.cpp: the link puts it
 * in line in its callers */
Float4A rotationAboutY(float degrees); /* derived name */

#endif
