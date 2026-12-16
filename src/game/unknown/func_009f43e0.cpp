/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_holder01384780.h"
#include "tlg_game_mutex.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object01384a30.h"
#include "tlg_game_vector.h"

/* derived names: FUN_009f43e0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt; VECTOR_Z at 0x58224c0 and VECTOR_W at
 * 0x5822b10 lie apart from the others), then, in this order, 2 names from
 * strings, each registered with Name's destructor (0x1331800); a locked
 * array of counted references (0x1384a30); two event flags' holders
 * (0x1384780) and a semaphore's (0x13847b0), whose handles FUN_009c2c80,
 * FUN_0059cc80 and FUN_010ef520 use; two mutexes (0x13847e0) those functions
 * lock; an empty counted reference that other functions replace by
 * compare-and-swap (0x1346b00); and a name looked up and added (0x1331800). */

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];
extern const char D_15a2910[14];

Name D_58237e0(D_15cb5dd, false);
Name D_58237e4(D_15cb5e6, false);
Object01384a30 D_58222d8;
Holder01384780 D_5823548;
Holder01384780 D_5823558;
Holder013847b0 D_5823568;
Mutex013847e0 D_5823570;
Mutex013847e0 D_5823588;
AtomicRef0045c470<Object016b9108> D_58235a0;
Name D_5822458(D_15a2910, true);
