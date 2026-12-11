/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_condorai2controlmode.h"
#include "tlg_game_name.h"
#include "tlg_game_object016a8430.h"

/* derived names: reads the argument of a reader as a list of Names into the
 * array (leaf_00a9a4b0.cpp); its body is a draft (leaf_01348360.cpp) */
void FUN_01348360(ArgumentReader00c8c290 *reader, lua_State *state, Array05943280<Name> *names,
                  int index, int unknown14, int unknown18);

/* derived name: a script C function: for a CondorAi2Ext (first argument) a
 * new CondorAi2ControlMode named by the second argument, its four command
 * lists read from the third to the sixth, appended to the condor's modes;
 * no results. */
// NONMATCHING: 203/208, 958 bytes of 958 in a mini (round 1743E: this unit with
// argumentreader00c8c290, func_00503fb0, leaf_002ef7f0, func_00c14bc0, leaf_00cbc5a0, leaf_00c91140
// and leaf_00d66e30). The frame is the base's (the reference's temporary -0xf8, the object -0x100,
// the name -0x108): the temporary is the alloca of the condor's inline addControlMode(), placed
// before this function's own, and the factory is called in the body. Left, ONE instruction: after
// the append the base tests the count through the register that holds its address (`cmp dword
// [rbx], 0xdeadc0de`, 0x2ef5ac), here `cmp dword [r15+8]` (and the two branch displacements after
// it). That is docs/COOKBOOK.md 6481: the append's body (FUN_002ef7f0) was in THIS unit at stage 1
// and not inlined there. Measured (round 1743E, log/leaf_002ef7f0.cpp.oneunit43): with this
// definition placed after FUN_002ef7f0 in leaf_002ef7f0.cpp this function is EQUAL 208/208, but
// stage 1 then inlines the free-function form of FUN_002ef7f0 into it (the call goes to the
// array's push and FUN_002ef7f0 is left a 5-byte jump: its row would move), so the two stay in
// two units. The pair needs the push's own instance kept out of line with ONE call site in the
// module (round 1741E-2: the module makes it local and the link inlines it): the supervisor's.
// The name's read once (r13d) and the temporary name's release gone need the units of
// FUN_00c91140, FUN_00d66e30 and FUN_00cbc5a0 in the module; the reference forwarded over the
// append needs the cast before the kind test (docs/COOKBOOK.md 31100).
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
