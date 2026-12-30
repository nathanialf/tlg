/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_vector.h"
#include "tlg_simd.h"

/* derived names: FUN_003e4090 appends a copy of an array of 16-byte vectors
 * to an array of such arrays (the 0x18-byte elements grown with alignment 8
 * through the plain growth): the copy is Array01343a80's owned one, its lock
 * made free (`mov dword [..+0x14], 0`), the block asked for with alignment
 * 16 through the owner the old block's header names, and the vectors copied
 * in one memcpy (the tail jump). Called from 3 sites in FUN_0041c7c0, each
 * after FUN_003e4f00 filled the local array; what the vectors hold is not
 * traced. */
void FUN_003e4090(Array05943280<Array01343a80<Vector4>> *arrays,
                  const Array01343a80<Vector4> &points) /* derived name */
{
    new (arrays->append()) Array01343a80<Vector4>(points, Array01343a80<Vector4>::Owned());
}
