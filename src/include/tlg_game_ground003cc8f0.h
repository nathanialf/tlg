/* src/include/tlg_game_ground003cc8f0.h: directions and points laid on the
 * ground plane, as FUN_003cc8f0 holds them in line. Every name here is
 * derived. */
#ifndef TLG_GAME_GROUND003CC8F0_H
#define TLG_GAME_GROUND003CC8F0_H

#include "tlg_math.h"

/* derived name: a direction laid on the ground plane and made unit, its w
 * kept (ground_direction.cpp) */
Float4A groundDirection(const Float4A &direction); /* derived name */

/* derived name: the place on the line through `point` along the unit
 * `direction` that is nearest `target`, all on the ground plane, the point's
 * w kept (nearest_on_ground.cpp) */
Float4A nearestOnGround(const Float4 &point, const Float4 &direction,
                        const Float4A &target); /* derived name */

#endif
