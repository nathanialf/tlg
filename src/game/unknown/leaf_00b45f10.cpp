/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array058339c0.h"
#include "tlg_game_object016b6138.h"

Object016b6138::~Object016b6138()
{
    FUN_00b45f80();
}

/* derived name: the references of the shared array at 0x58339c0 dropped and
 * its block let go, then the object's own at +0x10 */
void Object016b6138::FUN_00b45f80()
{
    D_58339c0.clear();
    components.clear();
}

/* derived name: a new object of the class (called from FUN_001bd010) */
Object016b6138 *FUN_00b45e50() /* derived name */
{
    return new Object016b6138;
}
