/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00ced6d0.h"

/* derived name: sets the counted reference at +0x68 of the object to
 * another object, by compare-and-swap */
void FUN_00ced6d0(Object00ced6d0 *self, Value00ced6d0 *value) /* derived name */
{
    self->unknown68.set(value);
}
