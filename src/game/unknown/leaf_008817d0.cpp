/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_links00c63970.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016af2d8.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_object05989c08.h"

/* derived name: the object handed to the object at 0x5989c08 (not traced) */
void FUN_00d6c930(Object05989c08 *owner, Object016b9108 *object);

/* derived name: the game menu's next step after its resources (not traced) */
void FUN_00881d80(Object016af2d8 *menu);

/* the game menu's script functions (leaf_00880be0.cpp and its neighbours) */
int FUN_00880be0(lua_State *state); /* derived name */
int FUN_00881560(lua_State *state); /* derived name */
int FUN_00881670(lua_State *state); /* derived name */
int FUN_00881690(lua_State *state); /* derived name */
int FUN_008816e0(lua_State *state); /* derived name */
int FUN_00881740(lua_State *state); /* derived name */
int FUN_00881760(lua_State *state); /* derived name */
int FUN_00881780(lua_State *state); /* derived name */

/* the eight script names ("GameMenu_..."), the base's own string objects */
extern const char D_1599e34[22];
extern const char D_1599e4a[15];
extern const char D_1599e59[19];
extern const char D_1599e6c[15];
extern const char D_1599e7b[19];
extern const char D_1599e8e[26];
extern const char D_1599ea8[31];
extern const char D_1599ec7[39];

/* the names of the two resources: the menu manager's setting and the
 * resident resource */
extern const char D_1599eee[35];
extern const char D_1599f11[19];

extern Type00503fb0 *D_581e428; /* derived name: the menu manager setting's type */
extern Type00503fb0 *D_5939080; /* derived name: the resident resource's type */
extern Name D_581e7a0;          /* derived name: the name the menu's links go under */

/* derived name: slot 8: the menu handed to the object at 0x5989c08, its
 * eight script functions registered with no description (D_5938c40 read
 * again for each), the setting fetched by name (the name dropped before the
 * exchange) and the resident resource (the name dropped after it), then
 * FUN_00881d80, and the links with room for 1024 made and linked under one
 * name with an empty second name */
// NONMATCHING: 274/282 in the module (land1035 gate), 8 bytes differ; equal in round 1015B's probe apart from
// linker-filled fields, so the difference is the module's (not traced).
void Object016af2d8::slot8()
{
    FUN_00d6c930(D_5989c08, this);
    FUN_00c87e30(D_5938c40->functions, D_1599e34, FUN_00880be0, 0);
    FUN_00c87e30(D_5938c40->functions, D_1599e4a, FUN_00881560, 0);
    FUN_00c87e30(D_5938c40->functions, D_1599e59, FUN_00881670, 0);
    FUN_00c87e30(D_5938c40->functions, D_1599e6c, FUN_00881690, 0);
    FUN_00c87e30(D_5938c40->functions, D_1599e7b, FUN_008816e0, 0);
    FUN_00c87e30(D_5938c40->functions, D_1599e8e, FUN_00881740, 0);
    FUN_00c87e30(D_5938c40->functions, D_1599ea8, FUN_00881760, 0);
    FUN_00c87e30(D_5938c40->functions, D_1599ec7, FUN_00881780, 0);
    Object016b9108 *setting = D_5945a38->object(Name(D_1599eee), D_581e428);
    MenuManagerSetting.set(setting);
    held1a0.set(D_5945a38->object(Name(D_1599f11), D_5939080));
    FUN_00881d80(this);
    held1e8.set(FUN_00c63220(0x400));
    FUN_00c633b0(D_5938c40->links, D_581e7a0, Name(), held1e8);
}
