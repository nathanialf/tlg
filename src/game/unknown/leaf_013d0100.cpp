/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_math.h"

/* derived names: the vector FUN_00f541c0 makes of the value's three lanes
 * about the axis (the axis passed through in rsi untouched, the lanes read
 * at 0x13d0120..0x13d0129), into a temporary and then assigned to the
 * result with one aligned move (0x13d0133, 0x13d0138); the result
 * returned (`mov rax, rbx`, 0x13d0145) as four floats of plain data: FUN_01401f60
 * reads through the returned reference unaligned (`vmovups`, 0x1401f85).
 * The object is untyped as FUN_01401f60's from (round 1926C): its callers
 * pass a Float4 (FUN_00fd91a0) or a 16-byte aligned vector (FUN_01401a00),
 * of which the axis's three lanes are read.
 * kept out of line (NOINLINE, D106): the base calls it at all 43 sites, from
 * 34 functions (0xf6acbb, 0xf99e0a, 0xfd9383, ...: callctx.py, round 1866S),
 * no inlined copy of its body in any caller (round 1794F's twin search,
 * f1794/classk_cause.tsv: cause f, a wrapper's target only), 87 bytes: under
 * the link's threshold, so this build would inline it at every written call
 * (k106.tsv, round 1864S) */
NOINLINE const Float4Data &FUN_013d0100(Float4A &result, const void *object,
                                        const Float4 &value) /* derived name */
{
    result = FUN_00f541c0(*static_cast<const Float4Data *>(object), value.x, value.y, value.z);
    return result;
}
