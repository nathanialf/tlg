/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_gameobjectext.h"
#include "tlg_game_object016aa0d0.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the table at 0x57d6b00 of a value for each kind, ended by
 * kind 0 (leaf_004afdb0.cpp's) */
struct KindValue004afdb0 /* derived name */
{
    int value;
    int kind;
};

extern KindValue004afdb0 D_57d6b00[];
extern Type00503fb0 *D_581b510; /* derived name: the source's type */
extern const Name D_57d788c;    /* derived name: the source's name */

/* derived name: the table's value for a kind, -1 for a kind it lacks */
static inline int valueOfKind(int kind)
{
    for (const KindValue004afdb0 *entry = D_57d6b00; entry->kind != 0; ++entry)
        if (entry->kind == kind)
            return entry->value;
    return -1;
}

void Object016aa0d0::setNode(Value004afdb0 *node)
{
    held28.set(node);
    held30.clear();
    unknown38 = -1;
    if (!node)
        return;
    Object016b85e0 *scene = static_cast<Object016b85e0 *>(static_cast<Object016b9108 *>(node));
    unsigned next = 0;
    while (Component00503fb0 *found = scene->findComponent(D_581b510, next)) {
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
