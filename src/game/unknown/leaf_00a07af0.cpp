/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01388080.h"

/* the rigid body relocater's script functions (derived names) */
int FUN_00a08420(lua_State *state); /* derived name */
int FUN_00a08700(lua_State *state); /* derived name */
int FUN_00a089f0(lua_State *state); /* derived name */
int FUN_00a08af0(lua_State *state); /* derived name */
int FUN_00a08bb0(lua_State *);      /* derived name */
int FUN_00a08c80(lua_State *);      /* derived name */

/* The six script names and their six descriptions, the base's own string
 * objects, in the order of the calls (name, then description). */
extern const char D_15a3065[19];
extern const char D_15b53a6[19];
extern const char D_15a3078[21];
extern const char D_15b53cc[21];
extern const char D_15a308d[20];
extern const char D_15a30a1[39];
extern const char D_15a30c8[15];
extern const char D_15a30d7[34];
extern const char D_15a30f9[23];
extern const char D_15a3110[43];
extern const char D_15a313b[18];
extern const char D_15a314d[38];

/* derived name: registers the relocater's script functions with their
 * descriptions, when the registry is there (called by FUN_001db8b0) */
// Each call's function `lea` comes after the name's only where the handler is defined in the
// module (round 995B's probe); every handler is defined since round 1002B (FUN_00a08420 and
// FUN_00a08700 in leaf_00a089f0.cpp). Single-unit the undefined ones are GOT loads hoisted first.
void FUN_00a07af0()
{
    if (ScriptFunctions05938c40 *functions = D_5938c40->functions) {
        FUN_00c87e30(functions, D_15a3065, FUN_00a08420, D_15b53a6);
        FUN_00c87e30(functions, D_15a3078, FUN_00a08700, D_15b53cc);
        FUN_00c87e30(functions, D_15a308d, FUN_00a089f0, D_15a30a1);
        FUN_00c87e30(functions, D_15a30c8, FUN_00a08af0, D_15a30d7);
        FUN_00c87e30(functions, D_15a30f9, FUN_00a08bb0, D_15a3110);
        FUN_00c87e30(functions, D_15a313b, FUN_00a08c80, D_15a314d);
    }
}
