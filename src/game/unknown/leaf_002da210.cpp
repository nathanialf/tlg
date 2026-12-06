/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_sensors002dab30.h"

/* FUN_002da210: the sensor at `index` taken out of the object's sensors
 * (called by the script C function "Ai2ImpulseSensorDelete",
 * leaf_002dab30.cpp, and at 0x2c7784): handed to FUN_002d9fd0 and stopped
 * (FUN_002bc7f0), then, when the element still holds it, stopped again and
 * kept in the array at +0x328; the element is released and the ones after
 * it moved down. */
// NONMATCHING: equal in a probe of real units; in the module (land962) addUnique is inlined (510 bytes for 286) until
// FUN_002da330, its other caller, is equal.
void FUN_002da210(Sensors002dab30 *sensors, int index) /* derived name */
{
    if (unsigned(index) < sensors->sensors.size()) {
        AtomicRef0045c470<Object016a7ff8> &sensor = sensors->sensors.at(index);
        FUN_002d9fd0(sensors, sensor.get());
        FUN_002bc7f0(sensor.get());
        if (sensor.get()) {
            FUN_002bc7f0(sensor.get());
            sensors->removed328.addUnique(sensor);
        }
        sensors->sensors.removeAt(index);
    }
}
