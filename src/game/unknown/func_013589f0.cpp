/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cb108.h"

/* 0x13589f0: the base made, the members zeroed or set, the arrays empty
 * on the calling thread's heap, and the work named "DUMMYWORK" */
// NONMATCHING: 102/104 in the whole module: after the name's constructor the base makes the timing's zero (`vxorps xmm0`) before the index copy (`mov ecx, eax`) for the name's count, the build after it (pre-RA order; the store merge at +0x15c/+0x160 is gone with the work's rate read from the constants of another unit, round 766C)
// Round 1653E, the unit's machine code after each pass (e1653/pa.sh, single unit): selection, the
// scheduler before the allocator and the allocator all have the zero (rematerialised just after the
// name's call), then the two stores, then the index copy: the IR's order and the base's. The swap is
// made by the post-RA scheduler alone (top-down, by latency: it takes the copy first because the
// copy's path to the block's end is the longer here), so what differs from the base is a dependence
// LATER in the same region (after the `lock inc`), not these two instructions.
Object016cb108::Object016cb108(const Name &name)
    : Object016b9108(name), unknownb0(0), unknownf0(0), unknown110(), unknown120(0), unknown128(1),
      unknown12c(1), unknown130(), unknown140(-1.0f), unknown144(1.0f), work(Name("DUMMYWORK"))
{
}
