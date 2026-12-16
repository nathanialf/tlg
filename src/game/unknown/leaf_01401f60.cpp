/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_math.h"

/* derived names: copies into out the vector FUN_013d0100 computes into an
 * aligned local, read back through the reference FUN_013d0100 returns (one
 * unaligned vector move); the second and third arguments are passed through
 * unchanged. FUN_013d0100 writes its result with an aligned move and returns
 * its first argument; most of its 43 callers read their own temporary, these
 * three (0x1401f60, 0x140b340, 0x1435fd0) read through the returned address.
 * The vector's meaning is not traced. Its out is untyped (round 1926C, from
 * the base's bytes): it stores four floats unaligned (`vmovups [rbx]`,
 * 0x1401f89), while FUN_01401a00 passes it a 16-byte aligned vector (the
 * same slot copied whole from FUN_013f33a0's out by `vmovaps` at 0x1401c4d
 * and 0x1401c71), as FUN_013439c0's arguments. */
const Float4Data &FUN_013d0100(Float4A &result, const void *object,
                               const Float4 &value); /* derived name */

NOINLINE void FUN_01401f60(void *out, const void *from, const Float4 &to) /* derived name */
{
    Float4A result;
    *static_cast<Float4Data *>(out) = FUN_013d0100(result, from, to);
}
