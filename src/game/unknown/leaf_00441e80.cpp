/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00441e80.h"

/* derived names: an amount added to the direction's sector (one of eight
 * around the y axis by atan2 of z over x, a random one for no direction),
 * and past 1 to its neighbours on both sides, less 1 a step, two steps at
 * most; then FUN_0045e500 with the direction (4 call sites in
 * FUN_004422b0) */
void FUN_00441e80(Object00441e80 *self, const Float4 *direction, float amount) /* derived name */
{
    const int sector = sectorOf(*direction);
    self->sectors[sector].weight += amount;
    if (amount > 1.0f) {
        float spread = amount - 1.0f;
        for (int step = 1; step <= 2 && spread > 0.0f; ++step) {
            self->sectors[(sector + step) % 8].weight += spread;
            self->sectors[(sector + 8 - step) % 8].weight += spread;
            spread -= 1.0f;
        }
    }
    FUN_0045e500(self, direction->x, direction->y, direction->z, amount);
}
