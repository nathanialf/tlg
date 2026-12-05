/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b1c50.h"

/* the treasure system's script functions (derived names) */
int FUN_00a27260(lua_State *state); /* derived name: "Treasure_SystemInit" */
int FUN_00a273d0(lua_State *state); /* derived name: "Treasure_PickUp" */
int FUN_00a273e0(lua_State *state); /* derived name: "Treasure_GetNext" */
int FUN_00a273f0(lua_State *state); /* derived name: "Treasure_AddItemInfo" */
int FUN_00a27400(lua_State *state); /* derived name: "Treasure_DbgFullOpen" */
int FUN_00a27850(lua_State *state); /* derived name: "Treasure_Lua_DbgReset" */
int FUN_00a278a0(lua_State *state); /* derived name: "Treasure_Lua_DbgRemove" */
int FUN_00a27ac0(lua_State *state); /* derived name: "Treasure_UpdateEquipAbility" */
int FUN_00a27ad0(lua_State *state); /* derived name: "Treasure_GetEquipEntityName" */

/* FUN_00a27090: the base built from the name, the members cleared, then the
 * int at +0x30, then the nine script functions registered with no
 * description, the last a tail call */
Object016b1c50::Object016b1c50(const Name &name) : Object016b9108(name)
{
    unknown30 = 0;
    FUN_00c87e30(D_5938c40->functions, "Treasure_SystemInit", FUN_00a27260, 0);
    FUN_00c87e30(D_5938c40->functions, "Treasure_PickUp", FUN_00a273d0, 0);
    FUN_00c87e30(D_5938c40->functions, "Treasure_GetNext", FUN_00a273e0, 0);
    FUN_00c87e30(D_5938c40->functions, "Treasure_AddItemInfo", FUN_00a273f0, 0);
    FUN_00c87e30(D_5938c40->functions, "Treasure_DbgFullOpen", FUN_00a27400, 0);
    FUN_00c87e30(D_5938c40->functions, "Treasure_Lua_DbgReset", FUN_00a27850, 0);
    FUN_00c87e30(D_5938c40->functions, "Treasure_Lua_DbgRemove", FUN_00a278a0, 0);
    FUN_00c87e30(D_5938c40->functions, "Treasure_UpdateEquipAbility", FUN_00a27ac0, 0);
    FUN_00c87e30(D_5938c40->functions, "Treasure_GetEquipEntityName", FUN_00a27ad0, 0);
}
