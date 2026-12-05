/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016aad50.h"

/* 0x5073e0: the base made, the members empty or set, then a value-
 * initialised Object016cae70 made and held at +0x110 */
// NONMATCHING: equal in a module of this unit and leaf_0139e0d0.cpp (209 instructions); in the
// whole module the call to 0xd68470 sets no edx, ecx or r8d (the base passes -1, 0, 0): the
// constructor's colour, group and id are unread in its body (leaf_00d687e0.cpp), so the link's
// DeadArgElim (RemoveDeadArgumentsFromCallers, DeadArgumentElimination.cpp) passes undef at every
// direct call. The base's callers all pass them: a question for 0xd68470's model, not this unit.
Object016aad50::Object016aad50(const Name &name)
    : Object016c81c0(name, 0xffffffff, 0, 0), unknownf0(0), unknown130(0), unknown180(0),
      smallAnimalDebugDisp(0)
{
    unknownc8 = 0;
    condorInterrestRange = 4.0f;
    unknownd0 = 0;
    unknown110.set(new Object016cae70());
}
