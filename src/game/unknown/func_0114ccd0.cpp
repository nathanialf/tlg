/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_object01439e30.h"
#include "tlg_game_name.h"
#include "tlg_game_vector.h"

/* derived names: FUN_0114ccd0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5ad40c0(D_15cb5dd, false);
Name D_5ad40c4(D_15cb5e6, false);

/* FUN_01439d50: sets the count of an array of them (tlg_game_array.h's
 * resize). Called from 3 sites in 2 functions (FUN_01142c80, FUN_014397e0). */
template void Array05943280<Element01439d50>::resize(unsigned);
