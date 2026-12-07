/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_clipapply013f9e20.h"

/* derived name: FUN_013f9e20's form with the set's block at +0x188 for
 * destination 0: the owner's records applied at the clip's position
 * (applyClip013f9e20); called by FUN_01475660 with mode 1, by FUN_014753f0
 * with mode 2 and no position. */
void FUN_01474cc0(ClipBlockOwner01474cc0 *owner, const int &mode, u64 key,
                  const ClipPosition013fa6f0 *position, float weight) /* derived name */
{
    applyClip013f9e20(owner, mode, key, *position, weight);
}
