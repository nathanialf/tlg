/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_condorai2controlmode.h"

/* derived name: FUN_002ef7f0 appends a reference to a control mode to the
 * condor's array of them (tlg_game_array.h's push; the growth is the
 * header's); the body is FUN_001b59d0's byte for byte. Called from 1 site in
 * 1 function (FUN_002ef2b0). */
void FUN_002ef7f0(Array05943280<Ref00503fb0<CondorAi2ControlMode>> *array,
                  const Ref00503fb0<CondorAi2ControlMode> &value) /* derived name */
{
    array->push(value);
}
