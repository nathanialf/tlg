/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_condorcmnpathspchkvol.h"

/* the complete destructor of CondorCmnPathSpchkVol
 * (tlg_game_condorcmnpathspchkvol.h), FUN_0134dc10: the body is empty, the
 * members are released in reverse order and the base's destructor is a
 * tail call. */
// NONMATCHING: the deleting destructor FUN_0134dd20: the base inlines this complete destructor into it (268 bytes);
// the build calls it. The base holds both among the functions the link merges, so the
// destructor is implicit or in the class body there. As an implicit one (hinted, limit 325) it costs 335 at the unit
// stage: the array of Names' destructor 215 of it, the Name's 45
CondorCmnPathSpchkVol::~CondorCmnPathSpchkVol() {}
