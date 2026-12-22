/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_module00cb57e0.h"
#include "tlg_game_name.h"
#include "tlg_game_object016a76d0.h"
#include "tlg_game_vector.h"

/* derived names: FUN_002030d0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 4 names from strings, in this order,
 * each registered with Name's destructor (0x1331800), then the pairs of
 * tlg_game_cell.h, whose header the file includes after the one that gives it
 * the names (0x20331f stores the first pair behind the last name's
 * registration). */

extern const char D_15c627c[41];
extern const char D_15c62a5[40];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_57c9ad0(D_15cb5dd, false);
Name D_57c9ad4(D_15cb5e6, false);
Name D_57c9ad8(D_15c627c);
Name D_57c9adc(D_15c62a5);

#include "tlg_game_cell.h"

Object016a76d0 D_57c98e0; /* derived name: the command "trico" */

extern const char D_15bf945[6]; /* derived name: the module's name, "trico" */

/* derived name: the module's one named function ("CreateGame", 0x203010); the
 * table is not defined here (docs/DECISIONS.md D18) */
extern const ModuleFunction00cb57e0 D_16a76c0[1];

Module00cb57e0 D_57c9978(D_15bf945, D_16a76c0, 1); /* derived name: the file's module */
