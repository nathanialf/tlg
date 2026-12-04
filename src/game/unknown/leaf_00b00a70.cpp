/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_object016ceb40.h"
#include "tlg_game_registry00cb8240.h"

/* derived name: the table of every Object016ceb40 made (the record of its
 * type, leaf_00b005b0.cpp's D_5831268, seen as the table it is here) */
extern Registry00cb8240 *D_5831268;

/* derived name: appends to `found` every Object016ceb40 whose name is the
 * one given, from a list of all of them made first (FUN_00cb8240); the
 * list's count read from the list, not the call's result (0xb00ad5) */
void FUN_00b00a70(const Name &name, Array01343a80<Object016b9108 *> *found)
{
    Array01343a80<Object016b9108 *> objects;
    FUN_00cb8240(D_5831268, &objects);
    const unsigned count = objects.size();
    for (unsigned i = 0; i < count; ++i) {
        Object016ceb40 *object = static_cast<Object016ceb40 *>(objects.at(i));
        if (object->name24 == name)
            found->push(object);
    }
}
