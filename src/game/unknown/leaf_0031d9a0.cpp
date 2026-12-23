/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_argumentreader00c8c290.h"
#include "tlg_game_object016ab1d8.h"
#include "tlg_game_object016b9108.h"
#include "tlg_hks.h"

/* derived names: the script C function "Ai2MakePath" (FUN_002212a0
 * registers it through FUN_00c89b70): reads its first argument as an object
 * through FUN_00c8c290 and, when it is of the type D_57cc6c8 points to (or
 * one derived from it: Object016a8430's, leaf_002ef8b0.cpp), its second into
 * the same variable; when that is of the type D_57dad78 points to
 * ("DetailPath", Object016ab1d8, leaf_00511380.cpp), reads the third and then the fourth
 * argument as numbers (FUN_00c8d380) into one float and hands the path to
 * FUN_0051afa0 with that float (the fourth argument's), 0 and 0. Returns 0. */

extern Type00503fb0 *D_57cc6c8; /* derived name: the condor's type */

void FUN_00c8c290(ArgumentReader00c8c290 *reader, Object016b9108 **object); /* derived name */
void FUN_00c8d380(ArgumentReader00c8c290 *reader, float *value);            /* derived name */

int FUN_0031d9a0(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (object && object->isKindOf(D_57cc6c8)) {
        ArgumentReader00c8c290 second(state, 1);
        FUN_00c8c290(&second, &object);
        if (object && object->isKindOf(D_57dad78)) {
            Object016ab1d8 *path = static_cast<Object016ab1d8 *>(object);
            float value = 0.0f;
            ArgumentReader00c8c290 third(state, 2);
            FUN_00c8d380(&third, &value);
            ArgumentReader00c8c290 fourth(state, 3);
            FUN_00c8d380(&fourth, &value);
            FUN_0051afa0(path, value, 0, 0);
        }
    }
    return 0;
}
