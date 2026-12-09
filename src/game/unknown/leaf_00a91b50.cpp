/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b2930.h"

/* derived names: FUN_00a91b50 empties an array of counted references and
 * gives its block back (tlg_game_array.h's clear(unsigned)), out of line:
 * its two callers, the constructor and the destructor of Object016b2930
 * (func_00a8b610.cpp), pass 0, which the link folds in. Instantiated here
 * explicitly; the referenced class is the commands' (tlg_game_command003e4440.h). */
template void Array05943280<Ref00503fb0<Command003e4440>>::clear(unsigned size);
