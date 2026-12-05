/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_creation.h"
#include "tlg_game_name.h"
#include "tlg_game_vector.h"

/* derived names: FUN_00d67050 is this file's static initializer. Among its
 * objects are, after the vector constants of tlg_game_vector.h
 * (config/header_statics.base.txt), a lock and 1 list of names built from
 * strings, each destroyed by the array destructor the compiler writes for it
 * (0xd67af0, registered with __cxa_atexit). */

extern const char D_14b2a4e[7];
extern const char D_15b8025[9];
extern const char D_15b802e[7];
extern const char D_15b8035[8];
extern const char D_15b803d[17];
extern const char D_15b804e[19];
extern const char D_15b8061[7];
extern const char D_15c054e[7];
extern const char D_15c12b6[10];
extern const char D_15c18bc[7];

/* derived name: a lock of the file's (made free here; nothing else in the
 * executable names its word) */
Lock059458a4 D_5989ac0;
// NONMATCHING: the file's initializer (FUN_00d67050) is equal in the module, but its list's
// array destructor (0xd67af0) is the held loop class of ten names (docs/NOTES.md, round 192B's
// unroll boundary: the build unrolls ten), so the helper it registers has no row
static Name D_5949950[] = {Name(D_15c054e), Name(D_15c18bc), Name(D_15c12b6), Name(D_14b2a4e),
                           Name(D_15b8025), Name(D_15b802e), Name(D_15b8035), Name(D_15b803d),
                           Name(D_15b804e), Name(D_15b8061)};
