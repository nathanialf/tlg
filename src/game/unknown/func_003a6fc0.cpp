/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"

/* derived names: FUN_003a6fc0 is this file's static initializer, func_012b3e30.cpp's
 * twin up to its last object. It builds the vector constants of tlg_game_vector.h
 * into the file's own copies (config/header_statics.base.txt), then 3 names from
 * strings, in this order, each registered with Name's destructor (0x1331800), then
 * the file's own float: the sine of 55 degrees, through _FSin at start-up.
 * FUN_0039de50 reads it. */

extern const char D_15ca420[7];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_57d1580(D_15ca420, false);
Name D_57d1584(D_15cb5dd, false);
Name D_57d1588(D_15cb5e6, false);
static const float D_57d1480 = sin(0.9599311f);
