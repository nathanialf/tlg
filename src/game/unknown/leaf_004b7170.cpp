/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_holder004b6fe0.h"

/* FUN_004b7170: a reference to the target appended to the array
 * (FUN_004b7b20, called with a temporary reference; an empty reference
 * for a null one). Called by FUN_004b6d00, FUN_004b7270 and FUN_004b7700. */
void FUN_004b7170(Array004b7b20 *targets, SoldierTarget *target) /* derived name */
{
    targets->push(Ref00503fb0<SoldierTarget>(target));
}
