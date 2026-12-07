/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_valued004bc940.h"
#include "tlg_hks.h"

/* the table of soldier states (func_004bc940.cpp's own) */
extern Valued004bc940 D_57d8730[4];

/* derived name: a soldier's saved state set by the name of its state
 * (func_004bc940.cpp) */
void FUN_004bc570(unsigned soldier, int state, bool force);

/* the script C function "SoldierMission_SetSoldierSaveData" (FUN_002212a0
 * registers it): the soldier's name (first argument), the state's name
 * (second) and whether the change is forced (third, a boolean); the state
 * whose name the table holds is saved for the soldier (FUN_004bc570), a name
 * not in the table or a state of -1 changes nothing. Returns 0. */
int FUN_0046c580(lua_State *state) /* derived name */
{
    Name soldier = nameArgument(state, 1);
    Name stateName = nameArgument(state, 2);
    bool force = toBoolean(state, 3);
    int saved = -1;
    for (const Valued004bc940 &entry : D_57d8730) {
        if (entry.name == stateName) {
            saved = entry.value;
            break;
        }
    }
    if (saved != -1)
        FUN_004bc570(soldier.index, saved, force);
    return 0;
}
