/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_math.h"

/* derived names: passes its arguments on to FUN_0020d740 as a tail call, the
 * only reference to that function, which follows it in the file at +0x1390;
 * 125 call sites. FUN_0020d740 passes scaled floats to the unnamed import
 * ZtjspkJQ+vw (first argument 0, then 1) and stores four floats at +0x0 to
 * +0xc. The shape of a complete-object constructor delegating to the base-
 * object one, emitted on its own as clang 3.3 does for a linkonce definition
 * (NOTES, rounds 74A and 73B on 0x195fe0); written as a free function on the
 * rotation (a Float4A: every caller's) until the class is modelled. */
void FUN_0020d740(Float4A *rotation, float x, float y, float z); /* derived name */

/* OPEN (FINISHING rule 6): the noinline. Round 513D: with one signature the link inlined it into 3
 * rowed callers where the base calls it (cause not found; not its address range, its callers' count,
 * its cost or its unit). Round 1086D: the parameter is a Float4A by the bytes (of 125 call sites, 74
 * pass a frame local at a multiple of 16 from rbp and 5 one from rsp, the rest a register;
 * FUN_00e725c0 reads the result back as two quadwords). Round 1874C: one signature, Float4A *, here,
 * in FUN_0020d740 and in every caller: minis {this, 0020d740, e7ff00, e7fd90, ab82c0} and {this,
 * 0020d740, c09230, e725c0 (+ c89ca0)} give e7ff00, e7fd90, c09230, e725c0, this and 0020d740 equal,
 * ab82c0 the same 23/86 as with the old signature (its own context). The shape is a complete-object
 * constructor calling the base-object one (C1 at 0x20c3b0, C2 at 0x20d740): the lead is the rotation
 * class with that constructor, the attribute then gone */
NOINLINE void FUN_0020c3b0(Float4A *rotation, float x, float y, float z) /* derived name */
{
    FUN_0020d740(rotation, x, y, z);
}
