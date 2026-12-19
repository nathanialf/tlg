/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b9108.h"
#include "tlg_game_target004ad600.h"
#include "tlg_hks.h"
#include "tlg_hks_gettop.h"
#include "tlg_hks_index.h"

extern Record057c9390 *D_57c9390;

/* derived names: the script C function
 * "SoldierMission_GetSpellBulletEntityList" (FUN_002212a0 registers it
 * through FUN_00c89b70, 0x22345c): under the lock of the entries of the
 * manager at +0x88 of the record at +0x900 of the record at +0x38 of the
 * object at 0x57c9390, a table sized for them, each entry with neither flag
 * set stored in it at its position (from 1) as its object; returns 1.
 * The lua_settable call stays out of line in the module, which keeps the
 * index's tests in the loop as the base has them (inlined in the unit
 * alone, the loop is unswitched on the index). */
int FUN_0046de30(lua_State *state) /* derived name */
{
    Manager004ae010 *manager = D_57c9390->unknown38->unknown900->unknown88;
    manager->entries.lock.lock();
    const int count = manager->entries.size();
    FUN_00d91880(state, count, 0);
    const int table = hksi_lua_gettop(state);
    for (int i = 0; i < count; ++i) {
        const Entry0046de30 *entry = manager->entries[i];
        if (entry->unknownc || entry->unknownb)
            continue;
        Object016b9108 *object = entry->object80;
        pushNumber(state, float(i + 1));
        FUN_00c89360(state, object);
        lua_settable(state, table);
    }
    manager->entries.lock.unlock();
    return 1;
}
