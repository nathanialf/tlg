/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_vector.h"
#include "tlg_libc.h"

/* derived names: FUN_00ab8ce0 is this file's static initializer. It builds the
 * vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then the file's own float: the sine of 55
 * degrees, through _FSin at start-up (func_003a6fc0.cpp's last object).
 * FUN_00ab2fb0 reads it. */

static const float D_582aa40 = sin(0.9599311f);
