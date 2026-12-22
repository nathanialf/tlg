/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a8618.h"

/* derived names: FUN_00326670 empties an array of references to rigid
 * bodies and gives its block back (tlg_game_array01343a80.h's typed clear),
 * out of line, instantiated here: Object016a8618's constructor (0x325cca)
 * and FUN_00326200 call it on the arrays its registration names
 * "RigidBodyExt", whose destructors are the untyped array's (0x134f620). */
template void RefArray0134f620<RigidBodyExt>::clear();
