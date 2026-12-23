/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_record0052d2f0.h"

/* derived names: a record of the two names appended to the owner's records */
void FUN_0052c610(Owner0052c610 *owner, const Name &first, const Name &second) /* derived name */
{
    Record0052d2f0 record;
    record.name0 = first;
    record.name4 = second;
    owner->records.push(record);
}
