/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_clipapply013f9e20.h"

/* derived names: the owner's records applied at the clip's position
 * (applyClip013f9e20), a record of destination 0 into the owner's set
 * itself; called by FUN_013fa6f0 (mode 1) and FUN_01064c30. The same bytes:
 * 0x1489ca0, 0x148ac70, 0x148b730 (not written). */
// NONMATCHING: FUN_01474cc0's residual (leaf_01474cc0.cpp), the same template.
void FUN_013f9e20(ClipOwner013f9e20 *owner, const int &mode, u64 key,
                  const ClipPosition013fa6f0 &position, float weight) /* derived name */
{
    applyClip013f9e20(owner, mode, key, position, weight);
}
