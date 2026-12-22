/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016aa0d0.h"
#include "tlg_game_soldierkind.h"

/* FUN_004afdb0 (tlg_game_object016aa0d0.h), called at 0x4b78d6 */
void SoldierTarget::setComponent(GameObjectExt *source, int value)
{
    entity.set(source->node);
    component.set(source);
    if (value < 0)
        value = valueOfKind(source->name58.index);
    kind = value;
}
