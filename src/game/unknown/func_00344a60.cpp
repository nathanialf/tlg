/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a8830.h"

/* derived names: the constructor (FUN_00344a60, called by the creator
 * FUN_00344900): the two bases' constructors inlined, the members set,
 * slot 10 run (`call [rax+0x50]`) and
 * the folder named */
// The name at +0x2d0 is made from an empty C string: its zero was not known to this file, since the base
// has +0x2bc to +0x2cb as one vector (0x344e28) with +0x2cc and +0x2d0 apart, where Name() joins +0x2c4 to
// +0x2d3. The two names of FUN_0032e7e0 show the same. The call itself is inferred: the link folds it to 0.
Object016a8830::Object016a8830(const Name &name)
    : Object016c7608(name), unknown29c(0), unknown2a0(0), isFocus(0), pathWalk(0),
      pathWalkRequest(0), pathWalkBhvPathReady(0), pathWalkIndex(0), pathWalkType(),
      pathWalkStartIndex(-1), pathWalkGoalIndex(-1), pathWalkIsLoop(0), pathWalkIsGoal(0),
      pathWalkIsNeckSupport(0), pathWalkPivotSetName(Name::intern("")), pathWalkLookAtLength(7.0f)
{
    setTypes();
    folder = Name("ai/condor/common", false);
}
