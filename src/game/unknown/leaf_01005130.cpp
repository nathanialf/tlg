/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object0139b6b0.h"

/* FUN_01005130 empties an array of the 80-byte records of
 * tlg_game_object0139b6b0.h's Entry013e9a00 (the array at +0x8 of
 * Object013e99e0, which FUN_013e96f0 empties before it fills it), each
 * holding a counted reference at +0x48, and gives its block back
 * (tlg_game_array.h's clear), out of line: the array's own member,
 * instantiated here until a caller of it is written. */
template void Array05943280<Entry013e9a00>::clear();
