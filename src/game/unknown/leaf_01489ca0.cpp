/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_clipapply013f9e20.h"

/* derived name: FUN_013f9e20's copy for the owner of FUN_0148a400 and
 * FUN_012964f0, with the same bytes: the owner's records applied at the clip's
 * position (applyClip013f9e20). */
// NONMATCHING: 113/522 at 2012 bytes against 1884, as FUN_013f9e20 (leaf_013f9e20.cpp has the
// mechanism)
void FUN_01489ca0(ClipOwner01489ca0 *owner, const int &mode, u64 key,
                  const ClipPosition013fa6f0 *position, float weight) /* derived name */
{
    applyClip013f9e20(owner, mode, key, *position, weight);
}
