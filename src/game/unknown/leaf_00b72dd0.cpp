/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00b72dd0.h"

/* derived names: empties what the object holds: the counted references of
 * the array at +0x88 dropped and its count cleared (the block kept), the int
 * at +0x80 cleared and the exchanged reference at +0x78 emptied. */
void FUN_00b72dd0(Object00b72dd0 *self) /* derived name */
{
    self->unknown88.removeAll();
    self->unknown80 = 0;
    self->unknown78.clear();
}
