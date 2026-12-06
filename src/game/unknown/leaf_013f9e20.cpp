/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_clipapply013f9e20.h"

/* derived names: the owner's records applied at the clip's position
 * (applyClip013f9e20), a record of destination 0 into the owner's set
 * itself; called by FUN_013fa6f0 (mode 1) and FUN_01064c30. The same bytes:
 * 0x1489ca0, 0x148ac70, 0x148b730 (not written). */
// NONMATCHING: 113/522 at 2012 bytes against 1884. The template is FUN_01474cc0's, which is
// equal; here the allocation differs function-wide: the position is in r10 (base r8), the
// whole frame in r8 (base r9), the stride in rbx, and the field's offset of the two byte
// kinds is kept in rbx/r9 across the call where the base stores it at [rbp-0x60]. The loads'
// places in the number sampler's row block follow from those registers. Before allocation the
// machine code is FUN_01474cc0's but for the block, which here is the set's own register, live
// from the entry: its spill weight (3.80) stands just above the mode's (3.62), so the element
// evicts the mode, the mode is split in the allocator's second round and the offset takes rbx
// where the base keeps the mode.
void FUN_013f9e20(ClipOwner013f9e20 *owner, const int &mode, u64 key,
                  const ClipPosition013fa6f0 &position, float weight) /* derived name */
{
    applyClip013f9e20(owner, mode, key, position, weight);
}
