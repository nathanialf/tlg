/* src/include/tlg_game_up0078e160.h: the direction a rotation turns the y axis
 * to (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_UP0078E160_H
#define TLG_GAME_UP0078E160_H

#include "tlg_math.h"

/* derived name: a rotation's y axis, as a point (w 1), of a rotation of any
 * length: a function of its own unit that the link puts in line at its calls
 * (rotation_up.cpp) */
Float4A rotationUp(const Float4A &q); /* derived name */

#endif
