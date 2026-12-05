/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_vector.h"

/* derived names: FUN_00d300d0 is this file's static initializer. It builds the
 * vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then the file's table of three arrays of
 * pointers, each with its lock at +0x14 made free (tlg_game_array01343a80.h: the
 * volatile store keeps each array's owner index read anew), registered as one with its array
 * destructor FUN_00d302f0 (each array's block released, the last first).
 * FUN_00c32940 sets each array's capacity to 0x2000 and the int at 0x5948758,
 * not built here, picks the array FUN_00d2d0e0 appends to. */

struct Record05948710; /* derived name: what the arrays point to, not traced */

static Array01343a80<Record05948710 *> D_5948710[3];
