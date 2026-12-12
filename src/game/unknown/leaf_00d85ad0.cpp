/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"

extern Type00503fb0 *D_5948180; /* derived name: the component's type */

/* derived name: a component of the type at 0x5948180 and the object at
 * +0xa0 it refers to */
struct Component00d85ad0 : public Component00503fb0 { /* derived name */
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
