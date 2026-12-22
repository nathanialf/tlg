/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_holder006dda90.h"
#include "tlg_game_name.h"
#include "tlg_game_object011e3df0.h"

/* derived name: FUN_011e3df0 (called twice by FUN_011d38f0, the result
 * tested `test eax, eax`): a flag worked out from the owner's state and
 * record, then cleared where any holder of the owner's group carries the name
 * "DISABLE_TAIL_SUPPORT" (made once: its guard at 0x5ad7150, the name at
 * 0x5ad7158), the holders' names gathered into a local array first */
int Object011e3df0::FUN_011e3df0()
{
    Record011e3df0 *record = owner->record;
    int enabled = owner->state->unknown1e8 == 0;
    if (unknownC0 == 1)
        enabled = 0;
    if (record->unknown48 != 0)
        enabled = 0;
    if (unknownD8 == 1)
        enabled = 0;
    if (record->unknown3e38 == 3)
        enabled = 0;
    if (record->unknown14 == 2 || (record->kind >= 5 && record->kind <= 7) || record->kind == 18 ||
        record->kind == 21 || (record->kind >= 30 && record->kind <= 34) || record->unknown2c != 0)
        enabled = 0;
    if (record->unknown770 == 1 && record->unknownC == 6)
        enabled = 0;
    if (!enabled)
        return 0;

    static Name D_5ad7158("DISABLE_TAIL_SUPPORT");
    Array01343a80<Name> names;
    Group011e3df0 *group = owner->group;
    const unsigned count = group->holders.size();
    for (unsigned i = 0; i < count; ++i)
        names.append(group->holders.at(i)->names);
    if (names.contains(D_5ad7158))
        enabled = 0;
    return enabled;
}
