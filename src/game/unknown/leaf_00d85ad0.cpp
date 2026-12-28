/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_item00d85230.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016bad40.h"
#include "tlg_game_object05945a38.h"
#include "tlg_libc.h"

/* the hash of a path's file name (leaf_00d84ba0.cpp) */
u32 FUN_00d84ba0(const char *path); /* derived name */

/* derived name: the class whose vtable is at 0x16bad10, the hook of
 * Object016bad40's type */
class Object016bad10;

/* derived name: slot 2 of the vtable at 0x16bad10 (0x16bad30; it does not
 * read its object): once the class has handed its references out (its state
 * 2), each object that took one is named "<the node's name>_<the
 * reference's number>", at +0x454 and on the object at +0x470, and its key
 * made again from its own name, in the object and in the class's keys */
void FUN_00d85680(Object016bad10 *, Object016bad40 *owner) /* derived name */
{
    if (owner->unknown68 != 2)
        return;
    Array01343a80<Object016b9108 *> objects;
    FUN_00d85ad0(owner->node->parent, &objects, true);
    const char *nodeName = owner->node->name.string();
    if (objects.size() != 0) {
        for (unsigned i = 0; i < owner->record38.size(); ++i) {
            const u32 key = owner->array50.at(i);
            Object016bac50 *found = bufferOfHash(objects, key);
            if (!found)
                continue;
            { /* the name is let go ahead of the key (0xd858ca) */
                char text[1024];
                sprintf(text, "%s_%d", nodeName, i);
                const Name name(Name::intern(text));
                found->savePath = name;
                if (found->saveE.get() && !(found->saveE.get()->name == name))
                    FUN_00cbc2d0(D_5945a38, found->saveE.get(), name);
            }
            const u32 made = FUN_00d84ba0(found->name.string());
            found->saveHash = made;
            owner->array50.at(i) = made;
        }
    }
}

extern Type00503fb0 *D_5948180; /* derived name: the component's type */

/* derived name: a component of the type at 0x5948180 and the object at
 * +0xa0 it refers to */
struct Component00d85ad0 : public Object01343880 { /* derived name */
    u8 unknown34[0x68];
    Object016b9108 *object; /* +0xa0 */
};

/* derived name: the objects of the components of the type at 0x5948180
 * (those with flag 2 at +0x16), each once, gathered from the node and the
 * nodes under it; `skip` passes the node's own over */
void FUN_00d85ad0(Object016b85e0 *node, Array05943280<Object016b9108 *> *objects,
                  bool skip) /* derived name */
{
    if (!node)
        return;
    if (!skip) {
        Component00d85ad0 *component = static_cast<Component00d85ad0 *>(node->component(D_5948180));
        if (component) {
            Object016b9108 *object = component->object;
            if (object && (object->flags16 & 2) && !objects->contains(object))
                objects->push(object);
        }
    }
    for (unsigned i = 0; i < node->children.size(); ++i)
        FUN_00d85ad0(node->childAt(i), objects, false);
}
