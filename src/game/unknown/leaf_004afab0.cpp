/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_gameobjectext.h"
#include "tlg_game_object016aa0d0.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_soldierkind.h"

extern Type00503fb0 *D_581b510; /* derived name: the source's type */
extern const Name D_57d788c;    /* derived name: the source's name */

void SoldierTarget::setNode(Object016b85e0 *node)
{
    entity.set(node);
    component.clear();
    kind = -1;
    if (!node)
        return;
    unsigned next = 0;
    while (Object01343880 *found = node->findComponent(D_581b510, next)) {
        GameObjectExt *source = static_cast<GameObjectExt *>(found);
        if (source->name == D_57d788c) {
            component.set(source);
            kind = valueOfKind(source->name58.index);
            return;
        }
    }
}
