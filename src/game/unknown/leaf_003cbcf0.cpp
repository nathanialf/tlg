/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_distancexz.h"
#include "tlg_game_heading.h"
#include "tlg_game_object016a8430.h"
#include "tlg_game_object016b9108.h"
#include "tlg_hks.h"
#include "tlg_math.h"

/* the script C function "CondorPathGenIsInAdjustArea" (FUN_002212a0 registers
 * it, 0x222d0e): for a condor (first argument), a place, a direction and a
 * radius, with two switches behind them: whether the path generator's way has
 * to be adjusted there, and whether the place lies within the radius of the
 * generator's point at +0x320. Pushes two numbers; no results without a
 * condor. */
int FUN_003cbcf0(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_57cc6c8))
        return 0;
    Object016a8430 *condor = static_cast<Object016a8430 *>(object);
    Holder00301740 *generator = Ref00503fb0<Holder00301740>(condor->CondorPathGen).get();
    Float4A place;
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c8edb0(&second, &place);
    Float4A direction;
    ArgumentReader00c8c290 third(state, 2);
    FUN_00c8edb0(&third, &direction);
    float radius = 0.0f;
    ArgumentReader00c8c290 fourth(state, 3);
    FUN_00c8d380(&fourth, &radius);
    long byRadius = 0;
    long twice = 0;
    ArgumentReader00c8c290 fifth(state, 4);
    FUN_00c8d080(&fifth, &byRadius);
    ArgumentReader00c8c290 sixth(state, 5);
    FUN_00c8d080(&sixth, &twice);
    const float x = place.x - generator->unknown320.x;
    const float y = place.y - generator->unknown320.y;
    const float z = place.z - generator->unknown320.z;
    const float distance = sqrtf(x * x + y * y + z * z);
    const bool within = distance <= radius;
    int adjusted = 0;
    if (generator->unknown450) {
        float limit =
            (distanceXZ(place, generator->unknown310) <= generator->unknown348 ? 3.0f : 2.0f) *
            generator->totalFrontLen;
        if (degreesBetweenXYZ(generator->unknown440, direction) > 75.0f)
            limit += 1.0f;
        if (byRadius) {
            if (twice)
                limit = radius * 2.0f < 10.0f ? radius * 2.0f : 10.0f;
            else
                limit = radius > limit ? radius : limit;
        }
        const bool over = limit > generator->unknown454;
        adjusted = !over && within ? generator->line4f8.size() == 2 : over;
    }
    pushInteger(state, adjusted);
    pushInteger(state, within);
    return 2;
}
