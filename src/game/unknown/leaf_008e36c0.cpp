/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b02e0.h"

/* FUN_008e36c0, compiled once: the append of a list of bodies to an array
 * of such lists (tlg_game_array.h's push; the copy is Array01343a80's copy
 * constructor, called last: `jmp 0x8e3910`). Called three times by
 * FUN_008e08e0 (0x8e099d, 0x8e0ad9, 0x8e0c85) */
template void Array05943280<Object016b02e0::Bodies>::push(const Object016b02e0::Bodies &);
