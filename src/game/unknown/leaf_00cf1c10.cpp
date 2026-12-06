/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01388080.h"

/* the rigid body snooper's script functions (derived names) */
int FUN_00cf2610(lua_State *state); /* derived name */
int FUN_00cf27a0(lua_State *state); /* derived name */
int FUN_00cf2930(lua_State *state); /* derived name */
int FUN_00cf29f0(lua_State *state); /* derived name */
int FUN_00cf2ab0(lua_State *);      /* derived name */
int FUN_00cf2b30(lua_State *);      /* derived name */

/* The six script names ("RBSnooper_Regist" on) and their six descriptions,
 * the base's own string objects, in the order of the calls (name, then
 * description); the first two descriptions are the relocater's own
 * (leaf_00a07af0.cpp). */
extern const char D_15b5395[17];
extern const char D_15b53a6[19];
extern const char D_15b53b9[19];
extern const char D_15b53cc[21];
extern const char D_15b53e1[18];
extern const char D_15b53f3[36];
extern const char D_15b5417[17];
extern const char D_15b5428[35];
extern const char D_15b544b[21];
extern const char D_15b5460[40];
extern const char D_15b5488[20];
extern const char D_15b549c[39];

/* derived name: registers the snooper's script functions with their
 * descriptions, when the registry is there (FUN_00a07af0's form). Each
 * call's function `lea` comes after the name's only where the handler is
 * defined in the module. */
void FUN_00cf1c10()
{
    if (ScriptFunctions05938c40 *functions = D_5938c40->functions) {
        FUN_00c87e30(functions, D_15b5395, FUN_00cf2610, D_15b53a6);
        FUN_00c87e30(functions, D_15b53b9, FUN_00cf27a0, D_15b53cc);
        FUN_00c87e30(functions, D_15b53e1, FUN_00cf2930, D_15b53f3);
        FUN_00c87e30(functions, D_15b5417, FUN_00cf29f0, D_15b5428);
        FUN_00c87e30(functions, D_15b544b, FUN_00cf2ab0, D_15b5460);
        FUN_00c87e30(functions, D_15b5488, FUN_00cf2b30, D_15b549c);
    }
}
