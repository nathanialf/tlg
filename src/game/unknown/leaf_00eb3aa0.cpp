/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00eb2af0.h"
#include "tlg_game_object016b85e0.h"

/* derived name: slot 8 of the vtable at 0x16be950: 1 at once for an
 * argument whose int at +0x8 is set; 0 when the argument's index is below
 * the count at +0x30 or its body is not valid in the index's world and in
 * its broad phase. Then, for the index that is the count, the body's
 * velocities are read back into the component's "velocity" and
 * "angularVelocity" (w 1); for a later index the body is given the
 * transform of the component's node (its position at +0x120, w 0, and its
 * rotation at +0x140, normalized); 1. */
// NONMATCHING: 47/97 single-unit at 437 bytes of 446 (round 1684E, 3 compiles and 1 diagnostic): the
// body is the base's; two things are left. (1) The frame: the base keeps the transform in a slot of its
// own BELOW the two velocities (0x70 bytes: -0x40 velocity and orientation, -0x50 angular velocity,
// -0x90 transform); a scoped local shares the velocity's slot (0x60 bytes, this form), one declared
// before the arms comes first in the frame. So the transform is a TEMPORARY made in the second arm (no
// lifetime, allocated after the velocities): a transform built by value from the node's rotation and
// position and bound to the call (Havok's setBodyTransform takes a const reference; the tree declares
// FUN_0005d6b0 with a pointer). Diagnostic, not kept (scratch e1684/leaf_00eb3aa0.cpp.temporary: a
// unit-local inline function returning the transform, bound to a const reference): the frame and every
// instruction the base's but (2): the two constants of normalize() read through `lea reg, [rip + D]`,
// which the matched row FUN_00ea0a90 differs by in the same way outside the whole module (they are
// the library's objects there). A ruling is needed on where the by-value transform lives (a
// constructor of hkTransform, or a function of the game's), and on the downcast of ext20.
int Object016be950::isValid(const Argument00eb2af0 *argument) const
{
    if (argument->unknown8 != 0)
        return 1;
    const unsigned index = argument->index;
    if (index < unknown30)
        return 0;
    const int bodyId = bodyIds[index].value;
    if (bodyId == 0x7fffffff)
        return 0;
    hknpWorld &world = record28->world[index];
    if (!(world.isBodyValid(bodyId) && world.bodyManager.bodies[bodyId].broadPhaseId != u32(-1)))
        return 0;
    CharacterBodyExt *ext = static_cast<CharacterBodyExt *>(ext20);
    if (index == unknown30) {
        Vec4 velocity;
        Vec4 angularVelocity;
        world.FUN_0005dbc0(bodyId, velocity, angularVelocity);
        ext->velocity.set(component<0>(velocity), component<1>(velocity), component<2>(velocity),
                          1.0f);
        ext->angularVelocity.set(component<0>(angularVelocity), component<1>(angularVelocity),
                                 component<2>(angularVelocity), 1.0f);
    } else {
        const Object016b85e0 *node = ext->node;
        hkTransform transform;
        transform.translation = loadXYZ_0(&node->unknown120.x);
        hkQuaternion orientation;
        orientation.vec = loadUnaligned4(&node->unknown140.x);
        orientation.normalize();
        transform.rotation.FUN_0000bd30(orientation);
        FUN_0005d6b0(&world, bodyId, &transform, 0);
    }
    return 1;
}
