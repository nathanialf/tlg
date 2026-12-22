/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_entry00a00720.h"
#include "tlg_game_name.h"
#include "tlg_game_vector.h"

/* derived names: FUN_00a00440 is this unit's static initializer: among
 * the rest it registers the destructor of the twelve-slot array at
 * 0x5823c30 (FUN_00a01890, `lea rdi` at 0xa005f9), which
 * releases each slot's three references from the last slot to the first
 * (FUN_009f9430 and FUN_009fa9f0 empty them while the game runs). */
// NONMATCHING: the initializer FUN_00a00440 is equal; the array's destructor it registers (FUN_00a01890,
// __cxx_global_array_dtor) is 159 bytes for 488 (round 1601C, again round 2162E): stage 1 keeps
// Entry00a00720's destructor out of line and unrolls the twelve-slot loop into twelve calls, where
// the base keeps the loop with the three releases in line.
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5824200(D_15cb5dd, false);
Name D_5824204(D_15cb5e6, false);

static Slot009f9430 D_5823c30[12];
AtomicRef0045c470<Object016b9108> D_5823c28; /* derived name */
