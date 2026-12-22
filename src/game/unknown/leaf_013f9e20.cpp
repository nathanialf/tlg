/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_clipapply013f9e20.h"

/* derived names: the owner's records applied at the clip's position
 * (applyClip013f9e20), a record of destination 0 into the owner's set
 * itself; called by FUN_013fa6f0 (mode 1) and FUN_01064c30, which passes no
 * position with mode 0 (0x1066f31). The same bytes: 0x1489ca0, 0x148ac70,
 * 0x148b730. */
// NONMATCHING: 113/522 at 2012 bytes against 1884. The template is FUN_01474cc0's, which is
// equal; here the registers differ function-wide. The allocator's first round is the base's
// (owner r13, count r14, record r15, element r12, the curves' search in rbx). In the second the
// position is split first, into rbx; the mode's split then takes r8 (cost 1.578) over r9
// (1.633), and as r8 holds the position's pieces over kinds 3 and 4 the mode only comes back at
// their end: the channel's index keeps rbx (base rsi, the timing in r9) and the position ends
// in r10 (base r8). The costs are sums of block frequencies.
void FUN_013f9e20(ClipOwner013f9e20 *owner, const int &mode, u64 key,
                  const ClipPosition013fa6f0 *position, float weight) /* derived name */
{
    applyClip013f9e20(owner, mode, key, *position, weight);
}
