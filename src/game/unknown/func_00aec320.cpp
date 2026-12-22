/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_quaternion.h"
#include "tlg_game_vector.h"
#include "tlg_math.h"

/* derived names: FUN_00aec320 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, the rotation
 * by -90 degrees about Y and a third name, each name registered with Name's
 * destructor (0x1331800). */

extern const char D_15c8dbb[4];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_582fba0(D_15cb5dd, false);
Name D_582fba4(D_15cb5e6, false);
Float4A D_582fbb0 = rotationAboutY(-90.0f);
Name D_582fbc0(D_15c8dbb, false);
