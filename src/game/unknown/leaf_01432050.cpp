/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object0140dc00.h"
#include "tlg_game_placeframe.h"

/* derived names: slot 3 of the vtable at 0x16d5d38 and of six more (0x16d56b0,
 * 0x16d5a10, 0x16d5b90, 0x16d5fd8, 0x16d6358, 0x16d6430), one body for the
 * seven: frame `index` of the seven keys' sets posed under a frame: key 1
 * under it, keys 2 to 6 each under the key before, key 0 under key 1 */
void Object016d5d38::FUN_01432050(const Frame016c1128 &under, int index)
{
    place(frames40.at(1), under, sets28.at(1).frames.at(index));
    for (int i = 2; i < 7; ++i)
        place(frames40.at(i), frames40.at(i - 1), sets28.at(i).frames.at(index));
    place(frames40.at(0), frames40.at(1), sets28.at(0).frames.at(index));
}
