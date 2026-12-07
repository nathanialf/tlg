/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_record057cb848.h"
#include "tlg_libc.h"

/* derived names: the entry of the record's list whose name is the string
 * (interned as a copy; the empty name for no string or an empty
 * one), else the first entry, null for an empty list; called by
 * FUN_00307100 and FUN_00334620 (call sites 0x3071a5, 0x3349ea). */
Entry057cb848 *FUN_002c06a0(Record057cb848 *self, const char *string) /* derived name */
{
    Name name;
    if (string && *string)
        name.index = FUN_013baad0(string, FUN_013bad90(string), strlen(string), false);
    for (unsigned i = 0; i < self->entries.size(); ++i)
        if (name == self->entries.at(i)->name)
            return self->entries.at(i);
    return self->entries.size() ? self->entries[0] : 0;
}
