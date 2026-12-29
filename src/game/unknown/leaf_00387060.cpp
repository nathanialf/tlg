/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_record00385d30.h"
#include "tlg_game_record0134e060.h"

/* FUN_00387060: an entry made of a record, put behind the others where the
 * holder is in use (+0x30): the vectors, the place's position, whether the
 * entry is not kept or the record says so (1 without a place), the name, an int and a float */
// NONMATCHING: 240 of 262 instructions, 1004 of 1007 bytes. The base holds the
// record in r12 and the count in ebx (0x38707e, 0x3870da), ours in rbx and r12d
void Record0134e060::add(const Record00385d30 &record, int isKept) /* derived name */
{
    if (!unknown30)
        return;
    Entry0134e060 entry;
    entry.vectors = record.vectors;
    if (record.unknown50) {
        entry.unknown30 = record.unknown84 == 1 || !isKept;
        entry.position20 = record.unknown50->position30;
    } else {
        entry.unknown30 = 1;
    }
    entry.name34 = record.name88;
    entry.values38.unknown0 = record.unknown58;
    entry.values38.unknown4 = record.unknown5c;
    entries80.pushOwned(entry);
}
