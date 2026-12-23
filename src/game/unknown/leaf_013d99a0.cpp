/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_math.h"

/* derived names: replaces a rotation's logarithm in place with the rotation
 * FUN_013d99f0 (func_00f84b30.cpp) makes of it (a 16-byte temporary copied
 * back with one aligned vector move) and returns it, as an in-place operator
 * does; nine callers between 0xf86065 and 0x12c8364 use it. FUN_013d99f0's
 * only caller is this one. */
void FUN_013d99f0(Float4A *out, const Float4A &value); /* derived name */

NOINLINE Float4A &FUN_013d99a0(Float4A &value) /* derived name */
{
    Float4A result;
    FUN_013d99f0(&result, value);
    value = result;
    return value;
}
