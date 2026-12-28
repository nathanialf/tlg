/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_item00d85230.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016bad40.h"

/* slot 7, FUN_00d85230 (derived description): the objects under the node's
 * parent gathered (the node's own passed over), then for each of the
 * class's references the object whose key is the reference's key given the
 * reference, and the state at +0x68 set to 2 */
void Object016bad40::FUN_001af750()
{
    Array01343a80<Object016b9108 *> objects;
    Object016b85e0 *node = this->node;
    if (node && node->parent)
        FUN_00d85ad0(node->parent, &objects, true);
    if (objects.size() != 0) {
        for (unsigned i = 0; i < record38.size(); ++i) {
            Object016bac50 *found = bufferOfHash(objects, array50.at(i));
            if (found) {
                found->saveHash = array50.at(i);
                found->loadE.set(Ref00503fb0<Object016b9108>(record38.at(i)).get());
                found->bufferFlags |= 1;
            }
        }
    }
    unknown68 = 2;
}
