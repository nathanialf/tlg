/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b91f0.h"
#include "tlg_game_value00cca970.h"

/* derived names: sets the counted reference at +0x1d8 of the material to
 * another object, by compare-and-swap (FUN_0095be70 hands it a particle
 * renderable's, 0x95c314). The pointer is converted before the exchange */
void FUN_00cca970(Object016b91f0 *self, Value00cca970 *value) /* derived name */
{
    self->reference1d8.set(value);
}
