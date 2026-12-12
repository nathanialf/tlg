/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

/* derived names: passes its arguments on to FUN_0020d740 as a tail call, the
 * only reference to that function, which follows it in the file at +0x1390;
 * 125 call sites. FUN_0020d740 passes scaled floats to the unnamed import
 * ZtjspkJQ+vw (first argument 0, then 1) and stores four floats at +0x0 to
 * +0xc. The shape of a complete-object constructor delegating to the base-
 * object one, emitted on its own as clang 3.3 does for a linkonce definition
 * (NOTES, rounds 74A and 73B on 0x195fe0); written as a free function on that
 * object until the class is modelled. */
struct Object0020d740; /* derived name */

void FUN_0020d740(Object0020d740 *self, float x, float y, float z); /* derived name */

/* OPEN (FINISHING rule 6): its callers declare it under another signature; with one signature
 * the link inlines it into 3 rowed callers where the base calls it (round 513D: cause not found;
 * not its address range, its callers' count, its cost or its unit: a single block, cost 0 under
 * the link's threshold of 262 with its bonuses, and with it outside the module every row holds).
 * Round 1086D: the parameter is a Float4A by the bytes (of 125 call sites, 74 pass a frame local
 * at a multiple of 16 from rbp and 5 one from rsp, the rest a register; FUN_00e725c0 reads the
 * result back as two quadwords: d1086/rdi_scan.py); with this definition on Float4A * a mini of
 * it with leaf_00e7ff00.cpp, leaf_00e7fd90.cpp and leaf_00ab82c0.cpp gives all three equal bytes
 * calling FUN_0020d740 (inlined), so the type was not changed */
NOINLINE void FUN_0020c3b0(Object0020d740 *self, float x, float y, float z) /* derived name */
{
    FUN_0020d740(self, x, y, z);
}
