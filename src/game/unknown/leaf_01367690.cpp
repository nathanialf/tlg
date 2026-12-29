/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01367690.h"

/* derived names: the walker reset: its member at +0x1c0 (FUN_013618c0), its
 * edges' count, then the counted reference of each element of the array at
 * +0x298 dropped (the block and the count read again at each one) and its
 * count cleared; the blocks are kept */
void FUN_01367690(Object01367690 *self) /* derived name */
{
    self->member1c0.reset();
    self->route.edgeCount = 0;
    self->route.elements.removeAll();
}
