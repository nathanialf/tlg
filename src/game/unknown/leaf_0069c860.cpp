/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_owner0069c860.h"

/* derived name: each list's objects marked off (at(int): the unsigned
 * counter taken as a signed index, `cdqe`, under the count read again after
 * each), then the list's references released and its count cleared, the
 * block kept (removeAll()). FUN_001f4f10 calls it after FUN_0069c2c0. */
void FUN_0069c860(Owner0069c860 *owner)
{
    for (unsigned i = 0; i < owner->listD0.size(); ++i)
        owner->listD0.at(i).get()->flags40 &= ~1u;
    owner->listD0.removeAll();
    for (unsigned i = 0; i < owner->listE8.size(); ++i)
        owner->listE8.at(i).get()->state440 = 0;
    owner->listE8.removeAll();
    for (unsigned i = 0; i < owner->list100.size(); ++i)
        owner->list100.at(i).get()->flags4c &= ~2u;
    owner->list100.removeAll();
}
