/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_simplesoldierai2ext.h"

extern Type00503fb0 *D_57d4a68; /* derived name: the soldier component's type */

/* derived names: a script C function (its address is not stored where a
 * table was found): reads its first argument as the soldier's component;
 * when it is one and its int at +0x30 is not 0, pushes the node of the
 * target its "SoldierTargetInfoManager" (+0x350) holds at +0x50, null when
 * it holds none; pushes null for any other argument; returns 1. */
int FUN_0046bc50(lua_State *state) /* derived name */
{
    Object016b9108 *object = objectArgument(state, D_57d4a68);
    SimpleSoldierAi2Ext *component = static_cast<SimpleSoldierAi2Ext *>(object);
    if (object && component->unknown30 != 0) {
        SoldierTargetInfo *target = component->targetInfo->target50;
        FUN_00c89360(state, target ? target->soldierTarget.get()->entity.get() : 0);
    } else {
        FUN_00c89360(state, 0);
    }
    return 1;
}
