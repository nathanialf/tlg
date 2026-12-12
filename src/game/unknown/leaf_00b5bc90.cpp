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
 * added to the node, and bit 0 of its flags at +0x16 set. Called twice by
 * FUN_00b5db20 (0xb5df3e, 0xb5e72f). */
// NONMATCHING: 172/269 in a mini with func_00503fb0.cpp and leaf_00cbc5a0.cpp (1122 bytes against
// 1106; four compiles): the first 171 instructions are the base's. What remains is the new record's
// type: the base walks the chain and, when no entry has the name, skips the call (0xb5bf78 `je
// 0xb5c092`), and for an entry found passes its type untested (`mov rsi, [rcx+8]`, 0xb5bf82): the
// call is made from the entry, not from type()'s result (here a null type is passed on and the
// call always made; with `if (type)` the entry's type is tested too). The empty name's store
// (0xb5bf5b) is before the walk as here. Lead: a registry member that takes the type's name and
// the object's name, finds the entry and calls FUN_00cbc5a0 with the entry's type. r12 and r15
// are exchanged from the first removal on, which may follow from it. The base has the same block
// (the walk, `mov rsi, [entry+8]`, the call; no call without an entry) at four more sites:
// 0xa46697 (FUN_00a46330), 0xb4c2cc (FUN_00b4c160), 0xb51b1f (FUN_00b51aa0) and 0xe75a6e
// (FUN_00e758f0): one inline member of the registry (tlg_game_object05945a38.h) serves the five.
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
    GameObjectExt *record =
        static_cast<GameObjectExt *>(registry->object(Name(), registry->type(D_58343d8)));
    if (record) {
        record->name = name;
        addLocked(static_cast<Object016b85e0 *>(unknown28), record);
        record->flags16 |= 1;
    }
}
