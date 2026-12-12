/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b85e0.h"

/* derived name: the part of a node a name names, under the world's read
 * lock: for an object of exactly the type D_59453d8 points to, the joint of
 * its model with the name; for any other node, its first child with the
 * name. The node itself when nothing has the name or the name is empty (no
 * lock then), null for no node. */
// NONMATCHING: 30/108 in a mini with src/game/joints.cpp (jointIndex inlined there), 336 bytes against
// 385: the build keeps the result in the node's register (r14), the base keeps it apart in rbx, set from
// the node on each way that finds nothing (`mov rbx, r14; jmp` five times) and 0 for no node.
Object016b9108 *FUN_00a48580(Object016b85e0 *node, const Name *name) /* derived name */
{
    if (!node)
        return 0;
    if (name->index == 0)
        return node;
    D_5938c40->world->lockRead();
    Object016b9108 *found = node;
    if (node->type == D_59453d8) {
        Skeleton0148a5e0 skeleton = {FUN_00ca2f80(node)};
        if (skeleton.model) {
            const s16 index = skeleton.jointIndex(*name);
            if (index >= 0)
                found = skeleton.model->joints.at(index);
        }
    } else {
        for (unsigned i = 0; i < node->children.size(); ++i) {
            if (node->childAt(i)->name210 == *name) {
                found = node->childAt(i);
                break;
            }
        }
    }
    D_5938c40->world->unlockRead();
    return found;
}
