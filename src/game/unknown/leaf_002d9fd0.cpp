/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a7fc0.h"
#include "tlg_game_object016a7ff8.h"
#include "tlg_game_sensors002dab30.h"

/* FUN_002d9fd0: each object the sensor holds at +0x30 put back to its empty
 * state (FUN_002bc040) and kept once in the sensors' pool, the element read
 * again at each use; then the sensor's array emptied, its block kept */
void FUN_002d9fd0(Sensors002dab30 *sensors, Object016a7ff8 *sensor) /* derived name */
{
    const unsigned count = sensor->array30.size();
    for (unsigned i = 0; i < count; ++i) {
        Ref00503fb0<Object016b9108> &element = sensor->array30.at(i);
        if (!element.get())
            continue;
        static_cast<Object016a7fc0 *>(element.get())->FUN_002bc040();
        if (sensors->pool340.contains(element))
            continue;
        new (sensors->pool340.appendOwned()) Ref00503fb0<Object016b9108>(element.get());
    }
    sensor->array30.removeAll();
}
