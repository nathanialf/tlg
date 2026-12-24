/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_links002e1b30.h"
#include "tlg_game_node.h"
#include "tlg_game_object016a7978.h"
#include "tlg_game_object016c7d08.h"
#include "tlg_game_simpleai2ext.h"
#include "tlg_hks.h"

extern const Type00503fb0 *D_57d49c0; /* derived name: SimpleAi2Ext's type */

/* the script C function "Ai2PulseManager_IsDispCondorElectricity"
 * (FUN_002212a0 registers it, 0x223900): pushes 1.0 when the pulse manager's
 * electricity is on and the SimpleAi2Ext its srcAi2ExtName names is of the
 * condor's kind, 2; else 0.0: the answer is a bool, pushed as a number
 * (0x236d59: `je` to the 1.0, the 0.0 ahead of it). Returns 1. */
int FUN_00236cb0(lua_State *state) /* derived name */
{
    bool displayed = false;
    const Object016a7978 *manager = D_57c9390->world38->pulseManager8c8;
    if (manager->isEnableElectricity && manager->srcAi2ExtName.index) {
        const SimpleAi2Ext *source = findNamed<SimpleAi2Ext>(manager->srcAi2ExtName, D_57d49c0);
        displayed = source && source->kind() == 2;
    }
    pushNumber(state, displayed);
    return 1;
}

/* the script C function "Ai2PulseManager_IsDispTailCharaElectricity"
 * (0x223916): the same for the kind 8 */
int FUN_00236d90(lua_State *state) /* derived name */
{
    bool displayed = false;
    const Object016a7978 *manager = D_57c9390->world38->pulseManager8c8;
    if (manager->isEnableElectricity && manager->srcAi2ExtName.index) {
        const SimpleAi2Ext *source = findNamed<SimpleAi2Ext>(manager->srcAi2ExtName, D_57d49c0);
        displayed = source && source->kind() == 8;
    }
    pushNumber(state, displayed);
    return 1;
}
