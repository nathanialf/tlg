/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_links00c63970.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b1e98.h"
#include "tlg_game_object016c8208.h"

/* derived name: the object handed to the object at 0x5989c08 (not traced) */
void FUN_00d6c930(Object016c8208 *owner, Object016b9108 *object);

/* the fourteen script functions (leaf_00a44df0.cpp and its neighbours) */
int FUN_00a44df0(lua_State *state); /* derived name */
int FUN_00a44f20(lua_State *state); /* derived name */
int FUN_00a44f70(lua_State *state); /* derived name */
int FUN_00a44fa0(lua_State *state); /* derived name */
int FUN_00a45430(lua_State *state); /* derived name */
int FUN_00a45680(lua_State *state); /* derived name */
int FUN_00a45980(lua_State *state); /* derived name */
int FUN_00a45c20(lua_State *state); /* derived name */
int FUN_00a45c90(lua_State *state); /* derived name */
int FUN_00a45d90(lua_State *state); /* derived name */
int FUN_00a46210(lua_State *state); /* derived name */
int FUN_00a462e0(lua_State *state); /* derived name */
int FUN_00a46330(lua_State *state); /* derived name */
int FUN_00a46970(lua_State *state); /* derived name */

/* the fourteen script names and their descriptions, the base's own string
 * objects, in the order of the calls (name, then description) */
extern const char D_15a4769[20];
extern const char D_15a477d[22];
extern const char D_15a4793[19];
extern const char D_15a47a6[29];
extern const char D_15a47c3[19];
extern const char D_15a47d6[21];
extern const char D_15a47eb[28];
extern const char D_15a4807[38];
extern const char D_15a482d[18];
extern const char D_15a483f[20];
extern const char D_15a4853[21];
extern const char D_15a4868[23];
extern const char D_15a487f[14];
extern const char D_15a488d[20];
extern const char D_15a48a1[13];
extern const char D_15a48ae[15];
extern const char D_15a48bd[17];
extern const char D_15a48ce[19];
extern const char D_15a48e1[17];
extern const char D_15a48f2[19];
extern const char D_15a4905[17];
extern const char D_15a4916[32];
extern const char D_15a4936[17];
extern const char D_15a4947[23];
extern const char D_15a495e[25];
extern const char D_15a4977[63];
extern const char D_15a49b6[19];
extern const char D_15a49c9[35];

extern Name D_5826494; /* derived name: the name the links go under */

/* derived name: the object handed to the object at 0x5989c08, its fourteen
 * script functions registered with their descriptions (D_5938c40 read again
 * for each), then the links with room for 256 made and linked under one name
 * with an empty second name, as Object016b3a20::slot5 (leaf_00ad5e20.cpp) */
void Object016b1e98::setUp()
{
    FUN_00d6c930(D_5989c08, this);
    FUN_00c87e30(D_5938c40->functions, D_15a4769, FUN_00a44df0, D_15a477d);
    FUN_00c87e30(D_5938c40->functions, D_15a4793, FUN_00a44f20, D_15a47a6);
    FUN_00c87e30(D_5938c40->functions, D_15a47c3, FUN_00a44f70, D_15a47d6);
    FUN_00c87e30(D_5938c40->functions, D_15a47eb, FUN_00a44fa0, D_15a4807);
    FUN_00c87e30(D_5938c40->functions, D_15a482d, FUN_00a45430, D_15a483f);
    FUN_00c87e30(D_5938c40->functions, D_15a4853, FUN_00a45680, D_15a4868);
    FUN_00c87e30(D_5938c40->functions, D_15a487f, FUN_00a45980, D_15a488d);
    FUN_00c87e30(D_5938c40->functions, D_15a48a1, FUN_00a45c20, D_15a48ae);
    FUN_00c87e30(D_5938c40->functions, D_15a48bd, FUN_00a45c90, D_15a48ce);
    FUN_00c87e30(D_5938c40->functions, D_15a48e1, FUN_00a45d90, D_15a48f2);
    FUN_00c87e30(D_5938c40->functions, D_15a4905, FUN_00a46210, D_15a4916);
    FUN_00c87e30(D_5938c40->functions, D_15a4936, FUN_00a462e0, D_15a4947);
    FUN_00c87e30(D_5938c40->functions, D_15a495e, FUN_00a46330, D_15a4977);
    FUN_00c87e30(D_5938c40->functions, D_15a49b6, FUN_00a46970, D_15a49c9);
    held238.set(FUN_00c63220(0x100));
    FUN_00c633b0(D_5938c40->links, D_5826494, Name(), held238);
}
