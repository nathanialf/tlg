/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_game_object016ae5f8.h"

static const float TWO_PI = 6.28318531f; /* derived name */

/* derived name: an angle in (0, 2 pi] from rand() (the base multiplies by
 * the one constant 2 pi / 2^30 and subtracts from 2 pi) */
static inline float randomAngle()
{
    return TWO_PI - rand() / (float)RAND_MAX * TWO_PI;
}

/* derived name: FUN_00812ec0: the three references set by compare-and-swap,
 * then two random angles */
void Object016ae5f8::setObjects(Object00812ec0 *first, Object00812ec0 *second,
                                Object00812ec0 *third)
{
    held11f0.set(first);
    held11f8.set(second);
    held1200.set(third);
    angle60 = randomAngle();
    angle64 = randomAngle();
}
