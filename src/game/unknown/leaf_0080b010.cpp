/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_gameobjectext.h"
#include "tlg_game_node.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016ae2c8.h"
#include "tlg_game_object05945a38.h"

extern Type00503fb0 *D_581b510; /* derived name: the "AreaFx" component's type */

/* derived name: the constructor (0x80b010, called by the creator
 * FUN_0080ad50): the multiplier set to 1, then a component of the type at
 * 0x581b510 made under the empty name, marked (bit 0 of its flags at +0x16),
 * named "AreaFx" from a name made once (its guard at 0x581af10, the name at
 * 0x581af18) and added as a child under the world's write lock */
Object016ae2c8::Object016ae2c8(const Name &name) : Object016b85e0(name), multiplier(1.0f)
{
    GameObjectExt *component = static_cast<GameObjectExt *>(D_5945a38->object(Name(), D_581b510));
    component->flags16 |= 1;
    static Name D_581af18("AreaFx", false);
    component->name = D_581af18;
    D_5938c40->world->lockWrite();
    addChild(component);
    D_5938c40->world->unlockWrite();
}
