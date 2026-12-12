/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_gameobjectext.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b6ac8.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object05945a38.h"

extern Type00503fb0 *D_581b510; /* derived name: the GameObjectExt component's type */

/* the child taken out of the node under the world's write lock
 * (leaf_00b554d0.cpp's) */
static inline void removeLocked(Object016b85e0 *node, Object016b9108 *child) /* derived name */
{
    D_5938c40->world->lockWrite();
    node->removeChild(child);
    D_5938c40->world->unlockWrite();
}

/* the child added to the node under the world's write lock
 * (leaf_00466420.cpp's) */
static inline void addLocked(Object016b85e0 *node, Object016b9108 *child) /* derived name */
{
    D_5938c40->world->lockWrite();
    node->addChild(child);
    D_5938c40->world->unlockWrite();
}

/* derived names: every GameObjectExt record of the object's node whose
 * "Type" is "_snd_buss" (the string at 0x15adecf) is taken out of the node,
 * the search starting again from the first component after each; then a new
 * GameObjectExt (the type looked up by the name at 0x15aded9, a guarded
 * static at 0x58343d8) is made under the empty name, given that "Type",
 * added to the node, and bit 0 of its flags at +0x16 set; nothing is made
 * when no type has the name (the registry's object() by a type's name).
 * Called twice by FUN_00b5db20 (0xb5df3e, 0xb5e72f). */
void Object016b6ac8::FUN_00b5bc90()
{
    const Name name("_snd_buss");
    unsigned next = 0;
    for (Component00503fb0 *component =
             static_cast<Object016b85e0 *>(unknown28)->nextComponent(D_581b510, next);
         component;
         component = static_cast<Object016b85e0 *>(unknown28)->nextComponent(D_581b510, next)) {
        GameObjectExt *record = static_cast<GameObjectExt *>(component);
        const Name type = record->name;
        if (name == type) {
            removeLocked(static_cast<Object016b85e0 *>(unknown28), record);
            next = 0;
        }
    }
    Object05945a38 *registry = D_5945a38;
    static Name D_58343d8("GameObjectExt", false);
    GameObjectExt *record = static_cast<GameObjectExt *>(registry->object(D_58343d8, Name()));
    if (record) {
        record->name = name;
        addLocked(static_cast<Object016b85e0 *>(unknown28), record);
        record->flags16 |= 1;
    }
}
