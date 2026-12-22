/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object00d317f0.h"
#include "tlg_game_object013b3a80.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_value00c36880.h"

extern Type00503fb0 *D_593aa98; /* derived name: Material's type (leaf_00e10cd0.cpp) */

/* called once by FUN_00c32940 on the game's member at +0xa8 (0xc35d05):
 * a material without a name, a 256 by 256 viewport of mode 2 for the
 * shadows to start with, the pass's words cleared, and the registry of the
 * shadowed objects made and set up */
int Object00d317f0::FUN_00d37b20()
{
    material.set(FUN_00cbc5a0(D_5945a38, D_593aa98, Name(), 0));
    viewport = FUN_00c36880(D_5938c40, Name("vp_shadow_dummy"), 2, 256, 256, 0xffffffff,
                            AtomicRef0045c470<Object016b9108>());
    reset();
    registry = new Registry0593a938;
    registry->FUN_00c82620();
    return 1;
}
