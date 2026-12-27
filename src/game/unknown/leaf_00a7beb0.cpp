/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b2430.h"

/* derived name: in state 1, whether the point at +0x50 stands where a ray
 * cast down from it lands (x and z the same), then each ray's weight: the
 * length at +0x24, times what the segment request finds when the point
 * stands, written to weights[i] */
void Object016b2430::FUN_00a7beb0(const Member013455b0 *members, float *weights,
                                  const Object016b2930 *holder)
{
    weighRays(holder, weights, members);
}
