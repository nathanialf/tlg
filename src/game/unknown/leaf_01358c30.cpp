/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_parameters01358c30.h"
#include "tlg_game_object016cb108.h"
#include "tlg_game_object016cb240.h"

/* derived names: a work's default rate, 30 steps a second (Work016cb108::reset()) */
const float workInterval = 1.0f / 30.0f;
const float workFrequency = 30.0f;

/* derived name: an empty slot of a record (tlg_game_object016cb240.h) */
const int noEntryId = -1;

/* derived name: the name made new from the string, after its block (`mov
 * edi, 4; call _Znwm` before the string is read, 0x1358c60). Defined here,
 * out of line: the constructors over Object016cb108 that bind their own
 * tables reach it as a call at the unit stage, so their constant-count
 * loops over the tables are small enough to be unrolled whole (seven
 * tables in FUN_0057c270), and the link inlines it into every copy. */
void NameSlot01358c30::bind()
{
    name = new Name(Name::intern(string));
}

/* derived names: each of the table's entries gets its three names, each
 * made new from the entry's string (FUN_00ad8d30, FUN_0057c270 and the
 * other constructors over Object016cb108 call it on their tables at +0x38
 * the first time one of them is made). The table and its count are read
 * once (`mov r13d, [rdi+0x38]` and `mov r12, [rdi+0x30]` before the loop,
 * the count counted down): the names' stores could reach them otherwise
 * (the game is built without type-based aliasing). */
void Parameters01358c30::bindNames() /* derived name */
{
    const int count = count38;
    Parameter01358c30 *entries = entries30;
    for (int i = 0; i < count; ++i) {
        Parameter01358c30 &entry = entries[i];
        entry.first.bind();
        entry.second.bind();
        entry.third.bind();
    }
}
