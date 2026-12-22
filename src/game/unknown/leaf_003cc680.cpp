/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_object016a8430.h"
#include "tlg_hks.h"
#include "tlg_math.h"

/* the script C function "CondorGetWallScanResult" (FUN_002212a0 registers
 * it): for a condor (first argument) and a distance (second), walks the
 * holder's wall samples a step at a time to the first two in a row the
 * distance passes (each kept at +0x3500 when bit 13 of the flags is set,
 * the kept sample's float at +0x20 first made -1); pushes whether there
 * were two and the length walked to them; returns 2, or 0 without a
 * condor. The holder is read through a copy of the condor's reference to
 * it, dropped at once (FUN_0031de50's form). */
int FUN_003cc680(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_57cc6c8))
        return 0;
    Object016a8430 *condor = static_cast<Object016a8430 *>(object);
    float distance = 0.0f; /* derived name */
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c8d380(&second, &distance);
    Holder00301740 *holder = Ref00503fb0<Holder00301740>(condor->CondorPathGen).get();
    float length = 0.0f;
    const int found = holder->wallScanResult(distance, &length);
    pushInteger(state, found);
    pushNumber(state, length);
    return 2;
}
