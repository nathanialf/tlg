/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016aa0d0.h"

/* derived name: whether the node is there and in use: bit 0 of its flags
 * without bit 7, and with bit 6 a child */
static inline bool isInUse(const Object016b85e0 *node) /* derived name */
{
    return node && (node->unknown24 & 0x81) == 1 &&
           (!(node->unknown24 & 0x40) || node->children.size() != 0);
}

/* the component's own flag and int, while the node is in use; every failure
 * before that leaves through one block of the base (0x4afa9f) */
bool SoldierTarget::slot5() const
{
    if (const GameObjectExt *source = isInUse(entity.get()) ? component.get() : 0)
        return !(source->flags5c & 1) && source->unknown30 != 0;
    return false;
}
