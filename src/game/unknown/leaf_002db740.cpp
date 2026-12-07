/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_record002db4b0.h"

/* derived names: FUN_002db740 appends a copy of an array of the 0x50-byte
 * records (tlg_game_record002db4b0.h) to an array of such arrays, as
 * FUN_003e4090 does for vectors: the 0x18-byte elements grown with
 * alignment 8 through the plain growth, the copy Array01343a80's owned one
 * (its lock made free, `mov dword [..+0x14], 0`; the block asked for with
 * alignment 16 through the owner the old block's header names) and the
 * records copied one by one. Called from 3 sites in FUN_002d8aa0. */
void FUN_002db740(Array05943280<Array01343a80<Record002db4b0>> *arrays,
                  const Array01343a80<Record002db4b0> &records) /* derived name */
{
    new (arrays->append())
        Array01343a80<Record002db4b0>(records, Array01343a80<Record002db4b0>::Owned());
}
