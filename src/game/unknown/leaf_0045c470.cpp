/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_component00469b70.h"

/* derived name: sets the counted reference at +0x358 of the soldier
 * component (the type D_57d4a68 points to) to another object, by
 * compare-and-swap */
void FUN_0045c470(Component00469b70 *self, Value0045c470 *value) /* derived name */
{
    self->unknown358.set(value);
}
