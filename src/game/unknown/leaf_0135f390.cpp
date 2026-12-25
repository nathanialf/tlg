/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object0135e680.h"

/* derived name: the pointer cleared and the entries emptied to no capacity
 * (the calls at 0x6156ff, 0x723484, 0x723609, 0x7238b1, 0x135ec83) */
void FUN_0135f390(Object0135f390 *object)
{
    object->unknown48 = 0;
    object->entries30.clear(0);
}
