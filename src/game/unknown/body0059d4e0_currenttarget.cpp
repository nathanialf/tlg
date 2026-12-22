/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_mover0059d4e0.h"

/* derived name: the target of the body's last slot, null without a slot; a
 * reference is held while it is read (the slot's index a signed int:
 * `dec eax; cdqe`). It has no address of its own: the link takes it in line,
 * and its callers test the answer once more after the reference is dropped
 * (`test r12, r12` at 0x5a4f93) */
Target0059d4e0 *Body0059d4e0::currentTarget() const
{
    if (!slotCount)
        return 0;
    Ref00503fb0<Target0059d4e0> target(slots[int(slotCount - 1)].target);
    return target.get();
}
