/* src/include/tlg_game_front0042da30.h: the direction a rotation turns the
 * z axis to, as FUN_0042da30 and FUN_004affb0 hold it in line. Every name
 * here is derived. */
#ifndef TLG_GAME_FRONT0042DA30_H
#define TLG_GAME_FRONT0042DA30_H

#include "tlg_math.h"

/* derived name: the third row of the rotation's matrix (FUN_01343890's,
 * each entry divided by the rotation's squared length), its w 1
 * (rotation_front.cpp) */
Float4A rotationFront(const Float4A &rotation); /* derived name */

#endif
