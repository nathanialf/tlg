/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a86d8.h"

/* derived name: the part's constructor (Object016a86d8's constructor calls
 * it nine times): the box empty, the array empty with its owner's index,
 * then the body: the other fields zero and the array made one entry long */
Member0033a440::Member0033a440() : min10(1e9f, 1e9f, 1e9f, 1.0f), max20(-1e9f, -1e9f, -1e9f, 1.0f)
{
    unknown0 = 0;
    unknown8 = 0;
    unknown68 = 0;
    unknown60 = 0;
    unknown30.clear();
    entries48.resize(1);
}
