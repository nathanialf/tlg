/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_command003e4440.h"
#include "tlg_game_object016a8430.h"
#include "tlg_game_object016b9108.h"
#include "tlg_hks.h"

/* derived names: the readers of a list of ints and of a list of longs
 * (leaf_0134ea50.cpp, leaf_01348360.cpp) */
void FUN_0134e5d0(ArgumentReader00c8c290 *reader, lua_State *state, Array05943280<int> *values,
                  int index, int operation, int element);
void FUN_01348c30(ArgumentReader00c8c290 *reader, lua_State *state, Array05943280<long> *values,
                  int index, int operation, int element);

/* the script C function "CondorPathGenFeedbackTo" (FUN_002212a0 registers
 * it, 0x222caf): for a condor (first argument), a kind (second) and a list
 * (third): kind 1 writes seven fields of the path generator from seven numbers;
 * kind 2 sets or clears the low four bits of the condor's approach flags
 * from four ints. No results. The generator is read through a copy of
 * the condor's reference to it, dropped at once (FUN_0031de50's form). */
int FUN_003cad00(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object || !object->isKindOf(D_57cc6c8))
        return 0;
    Object016a8430 *condor = static_cast<Object016a8430 *>(object);
    Holder00301740 *generator = Ref00503fb0<Holder00301740>(condor->CondorPathGen).get();
    long kind = 0;
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c8d080(&second, &kind);
    if (kind == 1) {
        Array01343a80<long> values;
        values.clear(8);
        ArgumentReader00c8c290 third(state, 2, 2, 0);
        FUN_01348c30(&third, state, &values, third.index, third.unknown14, third.unknown18);
        if (values.size() >= 7) {
            generator->readyAp = values[0];
            generator->suspendTick = values[1];
            generator->suspendReqMakePath = values[2];
            generator->moveFront = values[3];
            generator->isSpApproach = values[4];
            generator->isOnAwkeFromEscape = values[5];
            generator->isActionArea = values[6];
        }
    } else if (kind == 2) {
        Array01343a80<int> flags;
        flags.clear(4);
        ArgumentReader00c8c290 third(state, 2, 2, 0);
        FUN_0134e5d0(&third, state, &flags, third.index, third.unknown14, third.unknown18);
        if (flags.size() >= 4) {
            if (flags[0])
                condor->approachFlags |= 1;
            else
                condor->approachFlags &= ~1;
            if (flags[1])
                condor->approachFlags |= 2;
            else
                condor->approachFlags &= ~2;
            if (flags[2])
                condor->approachFlags |= 4;
            else
                condor->approachFlags &= ~4;
            if (flags[3])
                condor->approachFlags |= 8;
            else
                condor->approachFlags &= ~8;
        }
    }
    return 0;
}
