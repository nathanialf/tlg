/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the types FUN_00ca2f80 and FUN_00ca30a0 look for, and the
 * type of the children whose own children are searched with them */
extern const Type00503fb0 *D_5948b00; /* derived name: a group of nodes */
extern const Type00503fb0 *D_5948ec8; /* derived name */
extern const Type00503fb0 *D_59473c8; /* derived name */

/* derived name: under the world's reader lock, the first child of the node
 * of the type the pointer holds (or one derived from it), a child of the
 * group type standing for its own children (searched one level down, the
 * group itself never the answer); null when none. One copy for each type:
 * the base holds the whole walk in each function. */
template <const Type00503fb0 *const *TYPE> Object016b85e0 *findChildOfType(Object016b85e0 *node)
{
    D_5938c40->world->lockRead();
    Object016b85e0 *found = 0;
    for (unsigned i = 0; i < node->childCount; ++i) {
        Object016b85e0 *child = node->childAt(i);
        if (child->isKindOf(D_5948b00)) {
            for (unsigned j = 0; j < child->childCount; ++j) {
                Object016b85e0 *grandchild = child->childAt(j);
                if (grandchild->isKindOf(*TYPE)) {
                    found = grandchild;
                    goto done;
                }
            }
        } else if (child->isKindOf(*TYPE)) {
            found = child;
            break;
        }
    }
done:
    D_5938c40->world->unlockRead();
    return found;
}

/* the model of an object: its child of the model's type (the model is a
 * node, its class over Object016b85e0 not written: Model0148a5e0 holds only
 * its fields from +0x238) */
Model0148a5e0 *FUN_00ca2f80(Object016b9108 *object) /* derived name */
{
    return reinterpret_cast<Model0148a5e0 *>(
        findChildOfType<&D_5948ec8>(static_cast<Object016b85e0 *>(object)));
}

Object016b85e0 *FUN_00ca30a0(Object016b85e0 *node) /* derived name */
{
    return findChildOfType<&D_59473c8>(node);
}
