/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_object016a7be0.h"
#include "tlg_hks_string.h"

extern Type00503fb0 *D_57caf68; /* derived name: Object016a7be0's type */

/* the script C function "Ai2GetPathMinCondorMoveGear" (FUN_002212a0
 * registers it), FUN_002a14e0's ("Ai2GetPathMinWidth") on the second
 * track: its first argument read as an object, the next two as numbers (two
 * times); with bit 3 of +0x80 set and +0x110 not zero, the lowest level of
 * the second track between the times (FUN_0029e280, step +0x70) floored to a
 * whole gear and pushed as { min = <the gear> }, 1 returned; else 0. The
 * gear is Object016a7be0::lowestGear's */
int FUN_002a1920(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object)
        return 0;
    Object016a7be0 *track = object->isKindOf(D_57caf68) ? static_cast<Object016a7be0 *>(object) : 0;
    float from = 0.0f;
    float to = 0.0f;
    ArgumentReader00c8c290 first(state, 1);
    FUN_00c8d380(&first, &from);
    ArgumentReader00c8c290 second(state, 2);
    FUN_00c8d380(&second, &to);
    if (!(track->flags80 & 8) || track->unknown110 == 0)
        return 0;
    unsigned gear;
    if (!track->lowestGear(from, to, &gear))
        return 0;
    FUN_00d91880(state, 0, 0);
    pushString(state, "min");
    pushInteger(state, gear);
    setTable(state);
    return 1;
}
