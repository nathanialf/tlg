/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_condorai2controlmode.h"
#include "tlg_game_name.h"
#include "tlg_game_object016a8430.h"

/* derived names: reads the argument of a reader as a list of Names into the
 * array (leaf_00a9a4b0.cpp); its body is a draft (leaf_01348360.cpp) */
void FUN_01348360(ArgumentReader00c8c290 *reader, lua_State *state, Array05943280<Name> *names,
                  int index, int unknown14, int unknown18);

/* derived name: FUN_002ef7f0 appends a reference to a control mode to the
 * condor's array of them (tlg_game_array.h's push; the growth is the
 * header's); the body is FUN_001b59d0's byte for byte. Never inlined (D106):
 * the base's one call site is a call (0x2ef59c, in FUN_002ef2b0: its only
 * reference, no data slot holds the address); its body is in sight here, so
 * the caller's unit knows it keeps no reference to the appended temporary
 * (the count tested after it through the raise's address, 0x2ef5ac) */
NOINLINE void FUN_002ef7f0(Array05943280<Ref00503fb0<CondorAi2ControlMode>> *array,
                           const Ref00503fb0<CondorAi2ControlMode> &value)
{
    array->push(value);
}

/* derived name: a script C function: for a CondorAi2Ext (first argument) a
 * new CondorAi2ControlMode named by the second argument, its four command
 * lists read from the third to the sixth, appended to the condor's modes;
 * no results. */
int FUN_002ef2b0(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    Object016a8430 *condor = static_cast<Object016a8430 *>(object);
    if (!condor || !condor->isKindOf(D_57cc6c8))
        return 0;
    Name name;
    ArgumentReader00c8c290 second(state, 1);
    FUN_00c91140(&second, &name);
    CondorAi2ControlMode *mode =
        static_cast<CondorAi2ControlMode *>(D_5945a38->object(Name(), D_57cc570));
    mode->modeName = name;
    ArgumentReader00c8c290 third(state, 2, 2, 0);
    FUN_01348360(&third, state, &mode->singleCommands, third.index, third.unknown14, 0);
    ArgumentReader00c8c290 fourth(state, 3, 2, 0);
    FUN_01348360(&fourth, state, &mode->multiCommands, fourth.index, fourth.unknown14, 0);
    ArgumentReader00c8c290 fifth(state, 4, 2, 0);
    FUN_01348360(&fifth, state, &mode->defaultSingleCommands, fifth.index, fifth.unknown14, 0);
    ArgumentReader00c8c290 sixth(state, 5, 2, 0);
    FUN_01348360(&sixth, state, &mode->defaultMultiCommands, sixth.index, sixth.unknown14, 0);
    condor->addControlMode(mode);
    return 0;
}
