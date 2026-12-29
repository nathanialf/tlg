/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b06b0.h"
#include "tlg_game_transform0136b1f0.h"

/* derived names: a ripple at the x and z of a point of the water target's own space, as a tail
 * call; the pointer at 0x57adf70 holds it, behind the water target's surface functions
 * (tlg_game_element013742e0.h). */
void FUN_0136b1d0(Object016b06b0 *target, const Vector0136b1d0 *point, float amount, float size,
                  float scale) /* derived name */
{
    FUN_008f05f0(target, amount, point->x, point->z, size, scale);
}
