/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b3730.h"

/* derived names: FUN_00ac7420 (1891 bytes) is this unit's static
 * initializer: after the header's vectors and the file's names it fills the
 * twelve entries of the table at 0x582ba10 (the keys 0x79, 0x64, 0x65, 0x52,
 * 0x50, 0x5d, 0x5e and others, each with two names and an int) and
 * registers the table's destructor (FUN_00ac7b90, `lea rdi` at 0xac7b27)
 * with __cxa_atexit. FUN_00ac6280 (leaf_00ac6280.cpp) looks a key up in it. */

// NONMATCHING: the entries are not written: the initializer is a draft and only the table's
// destructor (FUN_00ac7b90, __cxx_global_array_dtor) is claimed
static Entry0582ba10 D_582ba10[12];
