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
