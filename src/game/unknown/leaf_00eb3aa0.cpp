/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00eb2af0.h"
#include "tlg_game_object016b85e0.h"

/* derived names: a node's position and rotation as Havok takes them: w 0, and
 * unit length; given by value (each is bound to its call from a slot of its
 * own, -0x80 and -0x90 in FUN_00eb34d0) */
static inline Vec4 havokPosition(const Object016b85e0 *node) /* derived name */
{
    return loadXYZ_0(&node->unknown120.x);
}

static inline hkQuaternion havokRotation(const Object016b85e0 *node) /* derived name */
{
    hkQuaternion rotation;
    rotation.vec = loadUnaligned4(&node->unknown140.x);
    rotation.normalize();
    return rotation;
}

/* derived name: slot 4 of the vtable at 0x16be950: under the record's lock,
 * with the count at +0x30 zero, the first world's body put at the node's
 * position (+0x120, w 0) and orientation (+0x140, normalized) and stopped
 * (both velocities zero), and three of its flags set by the component's
 * "volumeFlags": 0x10 without bit 3, 0x40 with bit 0, 0x80 with bit 1. Then
 * the second world's id is cleared */
// NONMATCHING: 637 bytes for 643 (round 2188E, two compiles, D_14b4360 and D_14b4390 taken as the library's
// objects, which every reference of the base shows: config/modules.base.txt has them in the game's run):
// (1) the base loads D_14b4390 before the first call and keeps it in the frame (0xeb35d2 to 0xeb35f2), as if
// the rotation had been worked out there too and dropped; (2) each flag is in edx before its branch
// (0xeb36a8, 0xeb36d1, 0xeb36fa), here in both arms; the registers of the object and the node follow
void Object016be950::slot4()
{
    Record00eb2af0 *record = record28;
    record->lock.lock();
    if (unknown30 == 0) {
        const CharacterBodyExt *ext = static_cast<CharacterBodyExt *>(ext20);
        const Object016b85e0 *node = ext->node;
        hknpWorld *world = record->world;
        world->FUN_0005d130(bodyIds[0].value, havokPosition(node), 0);
        world->FUN_0005d330(bodyIds[0].value, havokRotation(node), 0, 0);
        world->FUN_0005dc50(bodyIds[0].value, D_14b2060[2], D_14b2060[2]);
        if (!(ext->volumeFlags & 8))
            world->FUN_000601e0(bodyIds[0], 0x10, 0);
        else
            world->FUN_00060310(bodyIds[0], 0x10, 0);
        if (!(ext->volumeFlags & 1))
            world->FUN_00060310(bodyIds[0], 0x40, 0);
        else
            world->FUN_000601e0(bodyIds[0], 0x40, 0);
        if (!(ext->volumeFlags & 2))
            world->FUN_00060310(bodyIds[0], 0x80, 0);
        else
            world->FUN_000601e0(bodyIds[0], 0x80, 0);
    }
    unknown38 = 0;
    record->lock.unlock();
}

/* derived name: a transform of a position and a rotation */
static inline hkTransform havokTransform(const Vec4 &position, const hkQuaternion &orientation)
{
    hkTransform transform;
    transform.translation = position;
    transform.rotation.FUN_0000bd30(orientation);
    return transform;
}

/* derived name: a record's lock held for a scope. The two arms of slot 7
 * each hold a wait loop of their own behind one first exchange (0xeb384e,
 * 0xeb3868, 0xeb3998): the lock is taken through an object of each arm */
class ScopedLock00eb3760 /* derived name */
{
  public:
    explicit ScopedLock00eb3760(Lock059458a4 &held) : lock(held)
    {
        lock.lock();
    }

    ~ScopedLock00eb3760()
    {
        lock.unlock();
    }

  private:
    Lock059458a4 &lock;
};

/* derived name: slot 7 of the vtable at 0x16be950: 1 at once for an
 * argument whose int at +0x8 is set; 0 when the base's slot gives 0. Then,
 * under the record's lock, the index's body is taken to the node's position
 * and rotation: over the argument's time step (FUN_0005e420), or, with the
 * int at +0x8 set since, put there and stopped (both velocities zero); 1. */
// NONMATCHING: 832 bytes as the base (round 2210E, 2 compiles) over the module map that gives 0x14b4360 and
// 0x14b4390 to the library: one instruction left, `cmp edx, 0` for the int at +0x8 (0xeb3856, its load folded
// into the compare and taken out again round the exchange's flags), here `test edx, edx`
int Object016be950::slot7(const Argument00eb2af0 *argument)
{
    if (argument->unknown8 != 0)
        return 1;
    if (!Object00eb2af0::slot7(argument))
        return 0;
    const Object016b85e0 *node = static_cast<CharacterBodyExt *>(ext20)->node;
    const unsigned index = argument->index;
    Record00eb2af0 *record = record28;
    hknpWorld &world = record->world[index];
    const Vec4 position = havokPosition(node);
    const hkQuaternion orientation = havokRotation(node);
    if (argument->unknown8 != 0) {
        ScopedLock00eb3760 locked(record->lock);
        const int bodyId = bodyIds[index].value;
        const hkTransform &transform = havokTransform(position, orientation);
        FUN_0005d6b0(&world, bodyId, &transform, 0);
        world.FUN_0005dc50(bodyIds[index].value, D_14b2060[2], D_14b2060[2]);
    } else {
        ScopedLock00eb3760 locked(record->lock);
        world.FUN_0005e420(bodyIds[index].value, position, orientation, argument->deltaTime);
    }
    return 1;
}

/* derived name: slot 8 of the vtable at 0x16be950: 1 at once for an
 * argument whose int at +0x8 is set; 0 when the argument's index is below
 * the count at +0x30 or its body is not valid in the index's world and in
 * its broad phase. Then, for the index that is the count, the body's
 * velocities are read back into the component's "velocity" and
 * "angularVelocity" (w 1); for a later index the body is given the
 * transform of the component's node (its position at +0x120, w 0, and its
 * rotation at +0x140, normalized); 1. */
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
        const hkTransform &transform = nodeTransform(ext->node);
        FUN_0005d6b0(&world, bodyId, &transform, 0);
    }
    return 1;
}
