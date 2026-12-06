/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01388080.h"

/* the rigid body relocater's script functions (derived names) */
int FUN_00a08420(lua_State *state); /* derived name: "RBRelocater_Regist" */
int FUN_00a08700(lua_State *state); /* derived name: "RBRelocater_Unregist" */
int FUN_00a089f0(lua_State *state); /* derived name: "RBRelocater_Prepare" */
int FUN_00a08af0(lua_State *state); /* derived name: "RBRelocater_Do" */
int FUN_00a08bb0(lua_State *);      /* derived name: "RBRelocater_AllPrepare" */
int FUN_00a08c80(lua_State *);      /* derived name: "RBRelocater_AllDo" */

/* derived name: registers the relocater's script functions with their
 * descriptions, when the registry is there (called by FUN_001db8b0) */
// NONMATCHING: 33/45, each call's name and function `lea` exchanged (the build forms the function's
// address first): the functions are declarations here, a GOT load each at the unit stage, where in
// the base they are defined after this function (0xa08420 to 0xa08c80) and every argument is a
// `lea` in source order; not compared in the module (round 850E)
void FUN_00a07af0()
{
    if (ScriptFunctions05938c40 *functions = D_5938c40->functions) {
        FUN_00c87e30(functions, "RBRelocater_Regist", FUN_00a08420, "regist rigid body.");
        FUN_00c87e30(functions, "RBRelocater_Unregist", FUN_00a08700, "unregist rigid body.");
        FUN_00c87e30(functions, "RBRelocater_Prepare", FUN_00a089f0,
                     "rigid bodies Prepare in RBRelocateExt.");
        FUN_00c87e30(functions, "RBRelocater_Do", FUN_00a08af0,
                     "rigid bodies Do in RBRelocateExt.");
        FUN_00c87e30(functions, "RBRelocater_AllPrepare", FUN_00a08bb0,
                     "rigid bodies Prepare in all RBRelocateExt.");
        FUN_00c87e30(functions, "RBRelocater_AllDo", FUN_00a08c80,
                     "rigid bodies Do in all RBRelocateExt.");
    }
}
