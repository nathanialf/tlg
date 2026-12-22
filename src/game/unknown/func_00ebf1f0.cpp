/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_module00cb57e0.h"
#include "tlg_game_name.h"
#include "tlg_game_vector.h"

/* derived names: FUN_00ebf1f0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then a name from the string at 0x15c1a52
 * ("underwater_common_v01"), registered with Name's destructor (0x1331800),
 * and the file's module (tlg_game_module00cb57e0.h) under the name at
 * 0x15c1a68 ("sndx") with the table of one named function at 0x16bead0, its
 * destructor registered last (a tail call). The table is not defined here,
 * as func_01078a90.cpp's. */

extern const char D_15c1a52[22];

Name D_5a8de9c(D_15c1a52, false);

extern const char D_15c1a68[5];

/* derived name: the table of the module's named functions */
extern const ModuleFunction00cb57e0 D_16bead0[1];

Module00cb57e0 D_5a8dd20(D_15c1a68, D_16bead0, 1); /* derived name: the file's module */
