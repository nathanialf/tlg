/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_rigidbodyext.h"

/* derived name: FUN_00ced6d0: the volume's shape exchanged for another by
 * compare-and-swap */
void VolumeExt::setPhysicsShape(class PhysicsShape *value)
{
    PhysicsShape.set(value);
}
