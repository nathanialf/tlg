/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016ba2a0.h"
#include "tlg_game_value00c36880.h"

/* derived names: the destructor of the class of tlg_game_object016ba2a0.h,
 * its key function, and the function that sets its objects up */
Object016ba2a0::~Object016ba2a0()
{
    FUN_00d42320(this);
}

int Object016ba2a0::FUN_00d42880(const char *name, int width, int height, int unknown54,
                                 Object016b9108 *reference, int unknowna0)
{
    FUN_00d42320(this);
    held60.set(FUN_00c36880(D_5938c40, Name(Name::intern(name)), 1, width, height, unknown54,
                            AtomicRef0045c470<Object016b9108>()));
    held68.set(reference);
    this->unknowna0 = unknowna0;
    return 1;
}
