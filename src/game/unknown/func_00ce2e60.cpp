/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016d1dc0.h"
#include "tlg_game_vector.h"

/* derived names: FUN_00ce2e60 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then three Object016c7020
 * (tlg_game_object016c7020.h), each registered with its complete destructor
 * (0x1331ee0), then an Object016d1dc0, its vtable alone, never registered
 * (its destructor is empty; cookbook 1195; the constructor is written, so
 * the vtable is stored at run time; tlg_game_object016d1dc0.h). The three's
 * readers are not traced. */

Object016c7020 D_59460d0;
Object016c7020 D_59461f0;
Object016c7020 D_5946310;
Object016d1dc0 D_5946430;
