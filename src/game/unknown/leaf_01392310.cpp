/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: FUN_01392310 is the release of an array of counted
 * references to the root class (tlg_game_array.h's release(): every
 * reference dropped, the count cleared, the block given back), out of line:
 * the array's own member, instantiated here. The guide's reset calls it for
 * its entries (+0x20) and for each array of its array at +0x38
 * (FUN_00b127e0: `lea rdi, [r14+0x20]` at 0xb127f6). */
template void Array05943280<Ref00503fb0<Object016b9108>>::release();
