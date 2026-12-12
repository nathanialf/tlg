/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_lists013b9490.h"

/* derived name: the count cleared and each array emptied to no block */
void FUN_013b9490(Lists013b9490 *self) /* derived name */
{
    self->count = 0;
    self->parents.clear(0);
    self->otherParents.clear(0);
    self->pairs.clear(0);
    self->unpaired.clear(0);
}
