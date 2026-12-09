/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00eb3c90.h"
#include "tlg_sndx.h"
#include "tlg_types.h"

/* FUN_00ebe0a0, slot 8 (vtable 0x16be9a8) */
/* derived names: the volume of the sound category `category` (0 to 1) */
// NONMATCHING: 22/129 at 473 of 507 in a mini with src/game/sndx/leaf_00ed7980.cpp (the report's second argument is dropped by the link there, as the base's `mov r8d, esi` with esi untouched shows; single-unit it is passed). The enter and leave loops, the read before the block's lock, the conversion kept in the frame (rbp-0x44), the lock with its back-off, the scaling before the unlock, the one reload of the block for the unlock and the two level reads are the base's. LEFT: the answer's slot (rbp-0x40): the base stores 0.0 to it AFTER the enter loop, once in each of the three ways on (the runtime not running, 0xebe12a; the bad category, before the report's call, 0xebe10f; the good one, before the block's read, 0xebe142), makes the zero again in each (`vxorps xmm0`), and carries the read value as a float (0.0 after the report); this build stores the 0 once at the entry and carries the value's bits in ebx. So the slot's first store stands after the three-way decision in the base's source order (a join of the three ways that jump threading copied the store into, each way's work after it), not before the enter. Next: the unit IR (ua.sh) of a form where the answer is cleared after `entered and category in range` is decided and before either way's work.
float Object00eb3c90::FUN_0007fac0(u32 category)
{
    return sndxCategoryGetVolume(category);
}
