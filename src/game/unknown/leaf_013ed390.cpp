/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016d4ed0.h"

/* derived name: FUN_013ed3c0, the base-object destructor (D2) of Object016d4f90:
 * the body is empty; the reference at +0x20 is released, then the base's
 * destructor (FUN_013ed4f0, below), inlined here, releases
 * the one at +0x10. FUN_013ed3a0, slot 1, is the deleting one. The destructor
 * is the class's key function, so this file emits the vtable. */
Object016d4f90::~Object016d4f90() {}

/* derived name: the complete destructor (D1) in slot 0, a jump to the D2:
 * the separate D1 the game compiler emits for an inline destructor (D45),
 * where this file's out-of-line one aliases D1 to D2. Kept as the call of
 * the class's destructor until the class's own unit is found. */
void FUN_013ed390(Object016d4f90 *self) /* derived name */
{
    self->Object016d4f90::~Object016d4f90();
}

/* derived name: FUN_013ed4f0, the destructor of the base, Object016d4ed0: the body
 * is empty; the reference at +0x10 is released. FUN_013ed580, slot 1, is the
 * deleting one. The destructor is the class's key function, so this file
 * emits that vtable too. In this unit because Object016d4f90's destructor
 * holds its body at the unit's stage: with the base's destructor in another
 * unit the deleting destructor above takes Object016d4f90's destructor in
 * line (172 bytes for the base's 28), where the base calls it. */
Object016d4ed0::~Object016d4ed0() {}

/* derived names: slot 6 of the vtables at 0x16d4ed0, 0x16d4f30, 0x16d4f90
 * and 0x16d4ff0: when the node's parent is the joint the link names in its
 * rig's model, the node placed at the frame relative to the joint's fade
 * entry: its position less the entry's, turned by the inverse of the
 * entry's rotation (w 1), and its rotation turned the same way, that one
 * held as one vector (0x13eb448), its lanes taken for the four compares. */
void Object016d4ed0::FUN_013eb270(Object016d3ef8 *fade, const Link013eb270 *link,
                                  const Frame013eb270 *frame) /* derived name */
{
    Object016b85e0 *node = held10.get();
    if (!node)
        return;
    Object016b85e0 *parent = node->parent;
    if (!parent)
        return;
    Object016b9108 *object = link->rig->object;
    if (!object)
        return;
    Model0148a5e0 *model = FUN_00ca2f80(object);
    if (!model)
        return;
    Joint0148a5e0 *joint = model->joints.at(link->rig->jointIndices[link->index]).get();
    if (!joint || parent != joint)
        return;
    FadeTargetEntry013d2490 &entry = fadeEntry(fade, link->index);
    Pose013eb270 pose = fromOrigin(*frame, entry.unknown50.unknown0);
    pose.turnByInverse(entry.unknown50.unknown10);
    const Float4A position(pose.position.x, pose.position.y, pose.position.z, 1.0f);
    const Vector4 rotation(pose.rotation);
    held10.get()->setPosition(position);
    held10.get()->setRotation(rotation.floats());
}
