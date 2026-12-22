/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b70b0.h"
#include "tlg_game_object016b85e0.h"

/* the registered type of SnapshotSwitcher (leaf_00b85dd0.cpp) */
extern Type00503fb0 *D_5835f18;

/* the class's own registered type (FUN_00b87f10 stores it at 0xb88367;
 * the creator leaf_00b87da0.cpp leaves it for the constructor) */
extern Type00503fb0 *D_5835f20;

/* slot 5: the object takes a node that has neither a SnapshotSwitcher nor
 * another object of this class among its components, each asked under the
 * node's read count (0xb8869b, 0xb886ee); the 0 stands once, reached from
 * both (0xb88747) */
int Object016b70b0::FUN_000058a0(Object016b85e0 *node)
{
    if (!node->component(D_5835f18) && !node->hasComponent(D_5835f20))
        return 1;
    return 0;
}
