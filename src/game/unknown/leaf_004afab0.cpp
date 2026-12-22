/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_gameobjectext.h"
#include "tlg_game_object016aa0d0.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_soldierkind.h"

extern Type00503fb0 *D_581b510; /* derived name: the source's type */
extern const Name D_57d788c;    /* derived name: the source's name */

void Object016aa0d0::setNode(Object016b85e0 *node)
{
    held28.set(node);
    held30.clear();
    unknown38 = -1;
    if (!node)
        return;
    unsigned next = 0;
    while (Object01343880 *found = node->findComponent(D_581b510, next)) {
        GameObjectExt *component = static_cast<GameObjectExt *>(found);
        if (component->name == D_57d788c) {
            Source004afdb0 *source =
                static_cast<Source004afdb0 *>(static_cast<Object016b9108 *>(component));
            held30.set(source);
            unknown38 = valueOfKind(source->kind58);
            return;
        }
    }
}
