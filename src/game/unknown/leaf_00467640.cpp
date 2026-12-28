/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_links002e1b30.h"
#include "tlg_game_object00481ec0.h"
#include "tlg_game_soldierkind.h"
#include "tlg_game_soldiersetups004a9d30.h"
#include "tlg_hks_string.h"

extern Type00503fb0 *D_57d4a68; /* derived name: the component's type (leaf_00467a20.cpp) */
extern Type00503fb0 *D_581b510; /* derived name: the named object's type (leaf_00467a20.cpp) */

extern Name D_57d6b70; /* derived name: the empty name after them */
extern Name D_57d6b8c; /* derived name: "_soldier" */
extern Name D_57d6c44; /* derived name */
extern Name D_57d71b8; /* derived name: the parameters taken for a name without any */

void FUN_00457a30(SimpleSoldierAi2Ext *soldier, SoldierSetupParameters016cae20 *parameters,
                  const Name &name); /* derived name: not written */
void FUN_004a6bf0(const Name &first, const Name &second, const Name &third); /* derived name */

/* the script C function "Soldier_SetupSoldierSetupParam" (FUN_002212a0
 * registers it, 0x222fa2): the soldier of the node the first argument holds
 * set up from the parameters of the name in the second, or of the name at
 * 0x57d71b8 when it has none; the object the third holds first gives the
 * soldier its name. One result, the name of the parameters' kind, or none. */
// NONMATCHING: 974 bytes for 981, 40 of 250 instructions the base's by position (round 2926D, linked mini). The base
// keeps the answer in memory (0x46776e, 0x4679a7), compares the kind unsigned (0x467930), tests the name before its
// reference is counted (0x467936) and calls HashedString's other constructor (0x4676f0)
int FUN_00467640(lua_State *state) /* derived name */
{
    Object016b85e0 *node = static_cast<Object016b85e0 *>(nodeArgument(state));
    const Name key = nameArgument(state, 2);
    SimpleSoldierAi2Ext *soldier = static_cast<SimpleSoldierAi2Ext *>(node->component(D_57d4a68));
    if (!soldier)
        return 0;
    Object016b9108 *named = 0;
    ArgumentReader00c8c290 third(state, 2);
    FUN_00c8c290(&third, &named);
    if (named && named->isKindOf(D_581b510)) {
        soldier->unknown49b = true;
        soldier->namea78 = named->name;
    }
    Object00481ec0 *holder = D_57c9390->world38->soldiers900;
    if (!holder)
        return 0;
    SoldierSetupParameters016cae20 *parameters = 0;
    if (key.index) {
        if (const SoldierSetup004a9d30 *entry = holder->setups68->findByHash(key.index))
            parameters = entry->value.get();
    }
    if (!parameters) {
        if (const SoldierSetup004a9d30 *entry = holder->setups68->findByHash(D_57d71b8.index))
            parameters = entry->value.get();
        if (!parameters)
            return 0;
    }
    FUN_00457a30(soldier, parameters, key);
    FUN_00481c10(holder, soldier, parameters->group1c);
    if (parameters->isSuspended2c)
        soldier->suspend = 1;
    const int kind = parameters->kind10;
    const Name kindName = kind < 0 ? Name() : Name(kind < 13 ? D_57d6b00[kind].name : D_57d6b70);
    if (parameters->unknown3d)
        FUN_004a6bf0(D_57d6c44, D_57d6b8c, node->name);
    if (!kindName.index)
        return 0;
    FUN_013aacc0(state, kindName.string(), kindName.length());
    return 1;
}
