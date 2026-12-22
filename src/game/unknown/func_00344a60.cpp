/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a8830.h"

/* derived names: the constructor (FUN_00344a60, called by the creator
 * FUN_00344900): the two bases' constructors inlined, the members set,
 * slot 10 run (`call [rax+0x50]`) and
 * the folder named */
// NONMATCHING: with +0x2d0's name Name(), the zeros from +0x2c4 to +0x2d3 are one block, where the base has
// +0x2bc to +0x2cb as one vector (0x344e28) and +0x2cc and +0x2d0 apart: the name's zero is not known to
// this unit there (equal so in round 2170F with it made from the name of an empty C string, that function
// out of line in a unit of its own); no byte of the base shows how it was written.
Object016a8830::Object016a8830(const Name &name)
    : Object016c7608(name), unknown29c(0), unknown2a0(0), isFocus(0), pathWalk(0),
      pathWalkRequest(0), pathWalkBhvPathReady(0), pathWalkIndex(0), pathWalkType(),
      pathWalkStartIndex(-1), pathWalkGoalIndex(-1), pathWalkIsLoop(0), pathWalkIsGoal(0),
      pathWalkIsNeckSupport(0), pathWalkPivotSetName(), pathWalkLookAtLength(7.0f)
{
    setTypes();
    folder = Name("ai/condor/common", false);
}
