/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_rig00ca30a0.h"

/* derived name: whether the object's named part (namedPart) has the state
 * 1 */
// NONMATCHING: mini (with func_00503fb0.cpp) 262 bytes against 262, 68/76 (round 1113E): the
// flag and the state (unset on a failure) give the base's one failure block and `and al, cl`;
// left, registers only: the part search's loop with found and the components in esi and rdx
// where the base has edx and rsi (FUN_00455050 had the same class with namedPart and lost it
// written as nested ifs, as matched leaf_0046c3e0.cpp: the lead).
bool FUN_00454f40(Object016b9108 *object) /* derived name */
{
    bool found = false;
    int state;
    if (Part05945e10 *part = namedPart(object)) {
        state = part->state58;
        found = true;
    }
    return found && state == 1;
}
