/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016c8208.h"

/* FUN_013bb300: the emptying of an array of the task manager's entries to a
 * given capacity (tlg_game_array.h's clear(size)), out of line: the array's
 * own member, instantiated here (its callers FUN_00d69cc0 and FUN_00d6b0a0
 * call it; the element, Element013bb300, is in tlg_game_object016c8208.h) */
template void Array05943280<Element013bb300>::clear(unsigned);
