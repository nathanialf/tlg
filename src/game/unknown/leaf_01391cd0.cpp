/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <utility>
#include "tlg_game_node.h"

/* FUN_01391cd0: std::swap's instance over the counted reference (a copy of
 * the first held, the first assigned from the second, the second from the
 * copy), out of line: the guide's four sorts call it (tlg_game_object016b4ce0.h),
 * 135 call sites. */
template void std::swap<Ref00503fb0<Object016b9108>>(Ref00503fb0<Object016b9108> &,
                                                     Ref00503fb0<Object016b9108> &);
