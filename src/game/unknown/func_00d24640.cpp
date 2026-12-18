/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_array01343a80.h"
#include "tlg_game_creation.h"
#include "tlg_game_pool00d24810.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"

/* derived names: FUN_00d24640 is this file's static initializer. It builds the
 * vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then the file's pool of 65536 records of
 * 0x110 bytes per block (0x5948198, registered with its destructor
 * FUN_00d24810), the pool's lock (0x5948194: FUN_00d1fb50 takes it with the
 * creation lock's wait before it hands out a record, FUN_00d1fd20 likewise)
 * and an array under its own lock (0x5948488, registered with its destructor
 * 0x1370420; the element type is not traced). */
Pool00d24810 D_5948198;
Lock059458a4 D_5948194;
Array01343a80<void *> D_5948488;
