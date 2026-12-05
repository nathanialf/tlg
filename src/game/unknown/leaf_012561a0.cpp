/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_namedslot016c2a90.h"

/* derived name: the five names of the lift's goals, each with its slot
 * (leaf_00fe9ad0.cpp) */
extern const NamedSlot016c2a90 D_16c2a90[5];

/* derived name: the name of a string interned as a copy, the empty name
 * for an empty string (as leaf_00fe9ad0.cpp's) */
static inline Name nameOf(const char *string)
{
    Name name;
    name.index = string[0] ? FUN_013baad0(string, FUN_013bad90(string), strlen(string), false) : 0;
    return name;
}

/* derived names: the goals' names of the class whose vtable is at 0x16c28c8
 * (its constructor FUN_01264e10 makes it with new, 0x18 bytes, and keeps it
 * at +0x78), the same table and body as GoalNames00fe9ad0
 * (tlg_game_object016d5140.h) in this class's own file */
class GoalNames012561a0 : public Array01343a80<Name> /* derived name */
{
  public:
    GoalNames012561a0();
};

GoalNames012561a0::GoalNames012561a0()
{
    setSize(5);
    for (int i = 0; i < 5; ++i)
        at(D_16c2a90[i].slot) = nameOf(D_16c2a90[i].string);
}
