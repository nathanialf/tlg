/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"

/* derived names: FUN_00ab2940 empties an array of counted references to a
 * capacity of 256 (tlg_game_array.h's reset() with 256: `cmp dword [r14+0xc],
 * 0x100`, the block asked for with `mov edx, 0x800`), out of line.
 * Instantiated here, where its callers' unit is not known. The referenced
 * class is not traced. */
template void Array0052d740<Ref00503fb0<Object016b9108>, 256>::reset();
