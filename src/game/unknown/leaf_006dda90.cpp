/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_holder006dda90.h"
#include "tlg_game_object016b9108.h"

/* derived names: FUN_006d9db0 calls it four times, each with two arrays of
 * names of its object (+0x2898 and on, +0x28f8 and on) and two arrays of
 * the object at -0xc0 of its frame (+0x47d8 and on, +0x4838 and on): the
 * first names made as many as the objects and set to the objects' names,
 * the second emptied and given every holder's names (FUN_0134cea0, a call:
 * compiled in its own unit and declared for every other, tlg_game_array.h;
 * FUN_011e3df0 is its second caller in the module) */
void FUN_006dda90(Array05943280<Name> &names, Array05943280<Name> &gathered,
                  const Array05943280<Object016b9108 *> &objects,
                  const Array05943280<Holder006dda90 *> &holders) /* derived name */
{
    const unsigned count = objects.size();
    names.setSize(count);
    gathered.removeAll();
    for (unsigned i = 0; i < count; ++i)
        names.at(i) = objects.at(i)->name;
    for (unsigned i = 0; i < holders.size(); ++i)
        gathered.append(holders.at(i)->names);
}
