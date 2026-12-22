/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_math.h"

/* derived names: a copy of FUN_00f51a20 (leaf_00f51a20.cpp), byte for byte:
 * v with its component along the unit normal (nx, ny, nz) removed, the fourth
 * word copied, written through out; one helper per unit, called from its own
 * neighbourhood. The result is a 16-byte aligned vector: FUN_00fb2500 reads
 * it back by two 64-bit loads (0xfb2d8d, 0xfb2da7). */
NOINLINE void FUN_00fbd180(Float4A &out, const Float4A &v, float nx, float ny,
                           float nz) /* derived name */
{
    Float4A r(v);
    const float d = v.x * nx + v.y * ny + v.z * nz;
    r.x = v.x - d * nx;
    r.y = v.y - d * ny;
    r.z = v.z - d * nz;
    out = r;
}
