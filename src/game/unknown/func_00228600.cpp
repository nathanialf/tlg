/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object016a7950.h"
#include "tlg_game_vector.h"

/* derived names: FUN_00228600 is this file's static initializer, func_00a918e0.cpp's
 * twin up to its last object. It builds the vector constants of tlg_game_vector.h
 * into the file's own copies (config/header_statics.base.txt), then 5 names from
 * strings, in this order, each registered with Name's destructor (0x1331800), then
 * the file's static Object016a7950 (its vtable stored; its empty destructor's
 * registration is dropped in the module). */

extern const char D_15ca420[7];
extern const char D_1560149[23];
extern const char D_1560160[22];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_57ca830(D_15cb5dd, false);
Name D_57ca834(D_15cb5e6, false);
Name D_57ca838(D_15ca420, false);
Name D_57ca6e8(D_1560149);
Name D_57ca6ec(D_1560160);
Object016a7950 D_57ca6f0;
