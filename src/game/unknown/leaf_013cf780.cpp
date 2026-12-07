/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object013cf780.h"

/* derived name: the list's constructor: no block, the two ints -1 and no
 * holder, then a new holder put in (its count raised, the old one's dropped)
 * and the list cleared */
Object013cf780::Object013cf780() : items(0), count(0), capacity(0), unknown10(-1), unknown14(-1)
{
    unknown18.set(new Object016cae70);
    clear();
}
