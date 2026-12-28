/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00eb2af0.h"

/* derived names: slot 4 of the overlap sensor's body (the vtable at
 * 0x16be710, its pointer at 0x16be740): under the record's lock (+0x70 of
 * the record at +0x28; the sensor at +0x20 and the record read before it),
 * when the count at +0x30 is 0, the first body made static or moving by
 * bit 3 of the sensor's flags (0xeabed8) and its flag 0x40 set or cleared
 * by bit 0 of the volume's flags (0x601e0, 0x60310), in the first world;
 * the int at +0x38 cleared in any case */
void Object016be710::slot4()
{
    OverlapSensorExt *sensor = static_cast<OverlapSensorExt *>(ext20);
    Record00eb2af0 *record = record28;
    record->lock.lock();
    if (unknown30 == 0) {
        hknpWorld *world = record->world;
        world->FUN_0005c470(bodyIds[0].value, !(sensor->sensorFlags & 8), 0);
        if (sensor->volumeFlags & 1)
            world->FUN_000601e0(bodyIds[0], 0x40, 0);
        else
            world->FUN_00060310(bodyIds[0], 0x40, 0);
    }
    unknown38 = 0;
    record->lock.unlock();
}

/* derived name: slot 7 of the overlap sensor's body (0xeabf40): 0 when the
 * base's slot gives 0. Then, under the record's lock, the index's body is
 * taken to the node's position and rotation: put there when bit 3 of the
 * sensor's flags is set (a static body, slot 4) or the argument's int at
 * +0x8 is set, in that case stopped as well (both velocities zero); else
 * moved there over the argument's time step (FUN_0005e420); 1. */
// NONMATCHING: 639 bytes for 637, 24 of 153 instructions in place (round 2930F, a mini). Left:
// the answer's register: the base holds it in eax and sets the 1 behind the lock's release
// (0xeac197), the build holds it in ecx and sets it ahead of the release
int Object016be710::slot7(const Argument00eb2af0 *argument)
{
    if (!Object00eb2af0::slot7(argument))
        return 0;
    Record00eb2af0 *record = record28;
    record->lock.lock();
    const OverlapSensorExt *sensor = static_cast<OverlapSensorExt *>(ext20);
    const unsigned index = argument->index;
    const Object016b85e0 *node = sensor->node;
    hknpWorld &world = record->world[index];
    const Vec4 position = havokPosition(node);
    const hkQuaternion orientation = havokRotation(node);
    if (sensor->sensorFlags & 8) {
        const int bodyId = bodyIds[index].value;
        const hkTransform &transform = transformAt(position, orientation);
        FUN_0005d6b0(&world, bodyId, &transform, 0);
    } else if (argument->unknown8 != 0) {
        const int bodyId = bodyIds[index].value;
        const hkTransform &transform = transformAt(position, orientation);
        FUN_0005d6b0(&world, bodyId, &transform, 0);
        world.FUN_0005dc50(bodyIds[index].value, D_14b2060[2], D_14b2060[2]);
    } else {
        world.FUN_0005e420(bodyIds[index].value, position, orientation, argument->deltaTime);
    }
    record->lock.unlock();
    return 1;
}
