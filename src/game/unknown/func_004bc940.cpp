/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_valued004bc940.h"
#include "tlg_game_vector.h"

/* derived names: FUN_004bc940 is this file's static initializer. Among its
 * objects are, after the vector constants of tlg_game_vector.h
 * (config/header_statics.base.txt), 1 list of names built from strings, each
 * destroyed by the array destructor the compiler writes for it (0x4bcb80,
 * registered with __cxa_atexit), then an empty name. */

extern const char D_156f4ab[14];
extern const char D_156f4b9[12];
extern const char D_15b953a[5];
extern const char D_15bd10e[5];

// NONMATCHING: the file's initializer (FUN_004bc940): equal (96 of 96) with the table external,
// but then its array destructor's row (0x4bcb80) has no proven module symbol (the helper must
// reach an internal object); with the table static, as here, the four values are never read in
// the module and GlobalOpt drops their stores
static Valued004bc940 D_57d8730[] = {
    {0, D_15bd10e}, {1, D_156f4ab}, {2, D_156f4b9}, {3, D_15b953a}};
Name D_57d8750;
