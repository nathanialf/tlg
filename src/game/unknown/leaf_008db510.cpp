/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object0581f4b8.h"

/* derived name: the other set made current and emptied, its names and its
 * lists, the one in use until now kept as the one before */
void FUN_008db510(Object0581f4b8 *list)
{
    list->previous = list->current;
    list->current = list->current == 1 ? 0 : 1;
    list->names[list->current].clear(0);
    list->lists[list->current].clear();
}
