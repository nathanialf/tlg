/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_namedslot016c2a90.h"
#include "tlg_game_object016d5140.h"

/* derived name: the five names of the lift's goals, each with its slot
 * (read by FUN_012561a0 too) */
extern const NamedSlot016c2a90 D_16c2a90[5];
const NamedSlot016c2a90 D_16c2a90[5] = {
#include "gen/D_16c2a90.inc"
};

/* derived name: the name of a string interned as a copy, the empty name
 * for an empty string (as leaf_00e778e0.cpp's) */
static inline Name nameOf(const char *string)
{
    Name name;
    name.index = string[0] ? FUN_013baad0(string, FUN_013bad90(string), strlen(string), false) : 0;
    return name;
}

/* FUN_00fe9ad0 */
// NONMATCHING: the base empties the array through the out-of-line clear(5)
// (FUN_01344d90), then stores the count and constructs the five names; the
// build inlines resize's own emptying (402 bytes against 370). resize written
// as clear(size) and the tail gives the call but breaks seven matched rows
// that read the owner before the block (FUN_013d92a0, FUN_013e5560, ...:
// round 675D), and the pre-screen inlines clear (its only caller there)
GoalNames00fe9ad0::GoalNames00fe9ad0()
{
    resize(5);
    for (int i = 0; i < 5; ++i)
        (*this)[D_16c2a90[i].slot] = nameOf(D_16c2a90[i].string);
}
