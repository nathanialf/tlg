/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_debugtext.h"
#include "tlg_game_name.h"

/* the class: tlg_game_command003e4440.h */
Object0134f430::~Object0134f430() {}

// NONMATCHING: instruction order (list-ilp): the base loads the two floats
// between the two words of the colour (0x3e3d93), the build after the
// colour's stores.
void Object0134f430::slot3() /* derived name; FUN_003e3d70 */
{
    TextStyle00205810 colour = {unknownc | unknown10, 1.0f};
    FUN_00205cc0(&colour, 0, D_17ac870[unknown14.index].string0, unknown18, unknown1c);
}
