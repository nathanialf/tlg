/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_math.h"

/* derived names: FUN_01401f60's shape (leaf_01401f60.cpp) over FUN_0140c010,
 * which computes the vector from the object at 0x5ad1770 instead of an object
 * argument (the same FUN_00f541c0 call; the result written with an aligned
 * move, its first argument returned): copies into out the vector read back
 * through the returned reference, the second argument passed through. The
 * out is untyped as FUN_01401f60's (round 1926C) and the reference returned
 * is the four floats as plain data (FUN_013d0100's ruling, round 1928C). */
const Float4Data &FUN_0140c010(Float4A &result, const Float4 &value); /* derived name */

NOINLINE void FUN_0140b340(void *out, const Float4 &value) /* derived name */
{
    Float4A result;
    *static_cast<Float4Data *>(out) = FUN_0140c010(result, value);
}
