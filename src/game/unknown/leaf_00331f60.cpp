/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_object016a8430.h"
#include "tlg_game_object016a8650.h"

/* derived names: a script C function: reads its first argument as an object
 * through FUN_00c8c290 and, when it is a condor (the type D_57cc6c8 points
 * to, as leaf_00338660.cpp's), its second as an int (FUN_00c8c570, no value
 * names); the condor's part at +0x738 then takes the third argument's vector
 * (FUN_00c8edb0) with w 1 when the int is set, else a zero vector. Returns 0
 * without a condor, else 1. */
int FUN_00331f60(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_57cc6c8))
        return 0;
    Object016a8430 *condor = static_cast<Object016a8430 *>(object);
    int enabled = 0;
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c8c570(&second, &enabled, 0);
    Object016a8650 *part = condor->part().get();
    if (enabled) {
        Float4A vector(0.0f, 0.0f, 0.0f, 0.0f);
        ArgumentReader00c8c290 third(state, 2);
        FUN_00c8edb0(&third, &vector);
        _mm_store_ps(part->overwriteTailDstPos.v, vector.vector());
        part->overwriteTailDstPos.v[3] = 1.0f;
    } else {
        part->overwriteTailDstPos = FieldVector(0.0f, 0.0f, 0.0f, 0.0f);
    }
    return 1;
}
