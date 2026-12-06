/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_clipapply013f9e20.h"

/* derived names: FUN_013f9e20's set with the block a record of destination
 * 0 is written into at +0x188 (FUN_01474b40's ParamBlockTarget01474b40) */
struct ClipBlockSet01474cc0 { /* derived name */

    u64 block() const
    {
        return reinterpret_cast<u64>(target);
    } /* derived name */

    u8 unknown0[0x68];
    const ClipRecord013f9e20 *records; /* +0x68 */
    int recordCount;                   /* +0x70 */
    u8 unknown74[0xfc];
    ParamElement013f9ca0 **elements; /* +0x170 */
    int count;                       /* +0x178 */
    u8 unknown17c[0xc];
    u8 *target; /* +0x188 */
};

/* derived name: the object whose +0x28 holds that set */
struct ClipBlockOwner01474cc0 { /* derived name */
    u8 unknown0[0x28];
    ClipBlockSet01474cc0 *set; /* +0x28 */
};

/* derived name: FUN_013f9e20's form with the set's block at +0x188 for
 * destination 0: the owner's records applied at the clip's position
 * (applyClip013f9e20); called by FUN_01475660 with mode 1. */
// NONMATCHING: 293/470 at 1851 bytes against 1835, the same 470 instructions: registers
// only. In the two byte samplers the timing is in rsi (base r8), the channel count in edi
// (base esi), the index extended before the channels' offset is read (base after: offset in
// edi, index in rsi, the value's place in rax); in the two number samplers the index goes to
// rdi (base stays in rax, `cdqe`); in the element search the set is in rdx and the id in rcx
// (base the other way round).
void FUN_01474cc0(ClipBlockOwner01474cc0 *owner, const int &mode, u64 key,
                  const ClipPosition013fa6f0 &position, float weight) /* derived name */
{
    applyClip013f9e20(owner, mode, key, position, weight);
}
