/* src/game/joints.cpp: the lookup of a model's joint by name and the count
 * of its joints, out of line. They have no address of their own in the base:
 * the link inlines them at each caller (tlg_game_joints0148a5e0.h). The
 * file's name is derived. */
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"

extern Type00503fb0 *D_59453d8; /* derived name: Model's type (regs) */

/* derived name: with no entries in the table each joint in turn, else the
 * table's entry of the name (NameTable::find). The table's search stands
 * last: where a caller keeps a value across the lookup each miss stores it
 * for itself (0x7a0372, 0x7a03b5, 0x7a03bf, 0x7a03c9 in FUN_007a01e0; the
 * same in FUN_007661e0, FUN_00772680, FUN_00790e50), which the code
 * generator folds into one when a search's end stands before the join and
 * not the entry's index. */
s16 Skeleton0148a5e0::jointIndex(const Name &name) const
{
    const Model0148a5e0 *joints = model;
    if (!joints->indices.size()) {
        for (unsigned i = 0; i < joints->joints.size(); ++i)
            if (joints->joints.at(i).get()->name210 == name)
                return i;
        return -1;
    }
    const JointEntry0148a5e0 *entry = joints->indices.find(name.index);
    return entry ? entry->value : -1;
}

Joint0148a5e0 *Skeleton0148a5e0::jointNamed(const Name &name) const
{
    if (!model)
        return 0;
    const s16 index = jointIndex(name);
    if (index < 0)
        return 0;
    return model->joints.at(index).get();
}

s16 Model0148a5e0::jointCount() const
{
    return joints.size();
}

Joint0148a5e0 *Model0148a5e0::jointAt(s16 index) const
{
    Ref00503fb0<Joint0148a5e0> joint(joints.at(index));
    return joint.get();
}

Object016b85e0 *modelNode(Object016b85e0 *node) /* derived name */
{
    while (node) {
        if (node->isKindOfInLine(D_59453d8))
            return node;
        node = node->parent;
    }
    return 0;
}
