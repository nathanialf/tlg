/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_owner0069c860.h"

/* derived name: as FUN_0069c860 over the first six lists (the last only
 * released) */
void FUN_0069c2c0(Owner0069c860 *owner)
{
    for (unsigned i = 0; i < owner->list40.size(); ++i) {
        Element0069c2c0a *element = owner->list40.at(i).get();
        element->unknown2b2 = true;
        element->flags25 &= ~0x20;
    }
    owner->list40.removeAll();
    for (unsigned i = 0; i < owner->list58.size(); ++i)
        owner->list58.at(i).get()->flags4c &= ~0x44u;
    owner->list58.removeAll();
    for (unsigned i = 0; i < owner->list70.size(); ++i)
        owner->list70.at(i).get()->unknownDC = 0;
    owner->list70.removeAll();
    for (unsigned i = 0; i < owner->list88.size(); ++i)
        owner->list88.at(i).get()->flags40 &= ~2u;
    owner->list88.removeAll();
    for (unsigned i = 0; i < owner->listA0.size(); ++i)
        owner->listA0.at(i).get()->unknown3C = 0;
    owner->listA0.removeAll();
    owner->listB8.removeAll();
}
