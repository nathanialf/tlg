/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01388080.h"

/* the guide's script functions (derived names; leaf_008751a0.cpp and its
 * neighbours) */
int FUN_008751a0(lua_State *state); /* derived name */
int FUN_008752d0(lua_State *state); /* derived name */
int FUN_008753d0(lua_State *state); /* derived name */
int FUN_008753f0(lua_State *state); /* derived name */
int FUN_00875410(lua_State *state); /* derived name */
int FUN_008754d0(lua_State *state); /* derived name */
int FUN_008754f0(lua_State *state); /* derived name */
int FUN_00875600(lua_State *state); /* derived name */
int FUN_00875780(lua_State *state); /* derived name */
int FUN_008757a0(lua_State *state); /* derived name */
int FUN_00874ea0(lua_State *state); /* derived name */
int FUN_00875940(lua_State *state); /* derived name */
int FUN_00875960(lua_State *state); /* derived name */
int FUN_00875980(lua_State *state); /* derived name */
int FUN_008759a0(lua_State *state); /* derived name */
int FUN_008759c0(lua_State *state); /* derived name */
int FUN_008759e0(lua_State *state); /* derived name */
int FUN_00875bd0(lua_State *state); /* derived name */
int FUN_00875d70(lua_State *state); /* derived name */
int FUN_00875da0(lua_State *state); /* derived name */

/* The twenty script names ("Guide_...") and their descriptions, the base's
 * own string objects, in the order of the calls (name, then description). */
extern const char D_1599574[16];
extern const char D_1599584[27];
extern const char D_159959f[17];
extern const char D_15995b0[23];
extern const char D_15995c7[15];
extern const char D_15995d6[27];
extern const char D_15995f1[17];
extern const char D_1599602[30];
extern const char D_1599620[19];
extern const char D_1599633[32];
extern const char D_1599653[17];
extern const char D_1599664[30];
extern const char D_1599682[13];
extern const char D_159968f[27];
extern const char D_15996aa[14];
extern const char D_15996b8[28];
extern const char D_15996d4[20];
extern const char D_15996e8[38];
extern const char D_159970e[15];
extern const char D_159971d[17];
extern const char D_159972e[22];
extern const char D_1599744[30];
extern const char D_1599762[18];
extern const char D_1599774[72];
extern const char D_15997bc[24];
extern const char D_15997d4[39];
extern const char D_15997fb[18];
extern const char D_159980d[24];
extern const char D_1599825[20];
extern const char D_1599839[36];
extern const char D_159985d[21];
extern const char D_1599872[34];
extern const char D_1599894[14];
extern const char D_15998a2[16];
extern const char D_15998b2[14];
extern const char D_15998c0[16];
extern const char D_15998d0[12];
extern const char D_15998dc[14];
extern const char D_15998ea[24];
extern const char D_1599902[40];

/* derived name: registers the guide's script functions with their
 * descriptions (called by FUN_00872a80, the guide's creator: 0x872bbe); the
 * registry is not tested for null */
void FUN_00874ec0()
{
    ScriptFunctions05938c40 *functions = D_5938c40->functions;
    FUN_00c87e30(functions, D_1599574, FUN_008751a0, D_1599584);
    FUN_00c87e30(functions, D_159959f, FUN_008752d0, D_15995b0);
    FUN_00c87e30(functions, D_15995c7, FUN_008753d0, D_15995d6);
    FUN_00c87e30(functions, D_15995f1, FUN_008753f0, D_1599602);
    FUN_00c87e30(functions, D_1599620, FUN_00875410, D_1599633);
    FUN_00c87e30(functions, D_1599653, FUN_008754d0, D_1599664);
    FUN_00c87e30(functions, D_1599682, FUN_008754f0, D_159968f);
    FUN_00c87e30(functions, D_15996aa, FUN_00875600, D_15996b8);
    FUN_00c87e30(functions, D_15996d4, FUN_00875780, D_15996e8);
    FUN_00c87e30(functions, D_159970e, FUN_008757a0, D_159971d);
    FUN_00c87e30(functions, D_159972e, FUN_00874ea0, D_1599744);
    FUN_00c87e30(functions, D_1599762, FUN_00875940, D_1599774);
    FUN_00c87e30(functions, D_15997bc, FUN_00875960, D_15997d4);
    FUN_00c87e30(functions, D_15997fb, FUN_00875980, D_159980d);
    FUN_00c87e30(functions, D_1599825, FUN_008759a0, D_1599839);
    FUN_00c87e30(functions, D_159985d, FUN_008759c0, D_1599872);
    FUN_00c87e30(functions, D_1599894, FUN_008759e0, D_15998a2);
    FUN_00c87e30(functions, D_15998b2, FUN_00875bd0, D_15998c0);
    FUN_00c87e30(functions, D_15998d0, FUN_00875d70, D_15998dc);
    FUN_00c87e30(functions, D_15998ea, FUN_00875da0, D_1599902);
}
