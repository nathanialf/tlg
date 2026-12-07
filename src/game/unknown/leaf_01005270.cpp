/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_object0139b6b0.h"

/* the 0x50-byte record FUN_01005270 appends (its callers FUN_00ff1940,
 * FUN_013e96f0 and FUN_013e9c80): tlg_game_object0139b6b0.h's
 * Entry013e9a00, the array FUN_01005130 empties: its three points copied
 * lane by lane, the reference's count raised behind the null test and the
 * released mark (`cmp dword [rdx+8], 0xdeadc0de; je; lock inc`). */

/* FUN_01005270 */
template void Array05943280<Entry013e9a00>::push(const Entry013e9a00 &);

/* FUN_010053b0: a copy of an array of them with its own lock (the lock's word
 * cleared after the four fields, then the block made and the elements
 * copied one by one) */
template Array01343a80<Entry013e9a00>::Array01343a80(const Array01343a80<Entry013e9a00> &);
