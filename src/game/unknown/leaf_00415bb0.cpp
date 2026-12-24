/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a9838.h"

void Object016a9838::clearEntries()
{
    for (unsigned i = 0; i < entries.size(); i++)
        delete[] entries.at(i).records;
    entries.removeAll();
}

/* FUN_00415d50: the names, the entries and the lists emptied, the blocks
 * kept */
void Object016a9838::clear()
{
    names678.removeAll();
    names690.removeAll();
    names6a8.removeAll();
    unknown6c0 = 0;
    unknown6c4 = 0;
    clearEntries();
    unknown7c0 = 0.0f;
    unknown7c4 = 0.0f;
    names790.removeAll();
    records7c8.removeAll();
    lines7e0.removeAll();
    lists7a8.removeAll();
}
