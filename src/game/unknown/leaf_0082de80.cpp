/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_gameobjectext.h"
#include "tlg_game_name.h"
#include "tlg_game_node0082f070.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object013d35e0.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_text0136fd80.h"

extern Type00503fb0 *D_5948b00; /* SceneRoot's registered type */
extern Type00503fb0 *D_581b510; /* derived name */

int FUN_0082abe0(Object016b85e0 *node, const Name &name); /* derived name; leaf_0082abe0.cpp */

/* derived names: the scene root of a node that has none yet: made under the name "Region[<name>]"
 * and read from the node's record, then given a component of the type "Region" with the node's own
 * name as its subtype, added under the world's write lock; the node keeps both */
void FUN_0082de80(Node0082f070 *node)
{
    if (node->owner.get())
        return;
    Text0136fd80 text;
    text.format("Region[%s]", node->region.string());
    node->owner.set(
        static_cast<Object016b85e0 *>(D_5945a38->object(Name(Name::intern(text.text)), D_5948b00)));
    FUN_0082abe0(node->owner.get(), node->record34);
    GameObjectExt *component = static_cast<GameObjectExt *>(D_5945a38->object(Name(), D_581b510));
    component->name = Name("Region");
    component->name58 = node->region;
    Object016b85e0 *owner = node->owner.get();
    D_5938c40->world->lockWrite();
    owner->addChild(component);
    D_5938c40->world->unlockWrite();
    node->component120.set(component);
}
