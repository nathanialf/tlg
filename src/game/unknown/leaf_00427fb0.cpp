/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_game_object016a98a8.h"

/* FUN_00427fb0: slot 10 of the player's sensor: under its lock, the first
 * record copied whole to the second, the registered one, unless the rate is
 * under 1e-5 (0x42809e) */
void Object016a98a8::slot10(float rate) /* derived name */
{
    lock4c.lock();
    if (fabsf(rate) >= 1e-5f)
        record160 = *this;
    lock4c.unlock();
}
