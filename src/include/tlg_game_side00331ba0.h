/* src/include/tlg_game_side00331ba0.h: the direction a rotation turns the
 * x axis to, as FUN_00331ba0 and FUN_0041c7c0 hold it in line. Every name
 * here is derived. */
#ifndef TLG_GAME_SIDE00331BA0_H
#define TLG_GAME_SIDE00331BA0_H

#include "tlg_math.h"

/* derived name: the first row of the rotation's matrix (FUN_01343890's,
 * each entry divided by the rotation's squared length), its w 1
 * (rotation_side.cpp) */
Float4A rotationSide(const Float4A &rotation); /* derived name */

#endif
