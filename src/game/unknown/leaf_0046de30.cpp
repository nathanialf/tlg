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
 * set stored in it at its position (from 1) as its object; returns 1 */
// NONMATCHING: 163/168, 696 bytes against 696, in a mini with hksi_lua_gettop.cpp and lua_settable.cpp
// (round 1854C, 3 compiles). Left: (a) the wait's thread-local queue read general-dynamic (`lea rdi;
// call`, R_X86_64_TLSGD) where the base reads it initial-exec (`mov rax, fs:[0]; add rax, [rip]`,
// 0x46dec4); the rowed FUN_008d5650 shows the same in a mini of its unit alone, so this is the mini's
// stand-in, not the source; (b) the reload of the lock's spilled address (-0x78) after `xor eax, eax`
// in the base before the wait's second try (0x46df20) and the unlock (0x46e0ac), before it here
// (FUN_00a45680's residual). The lua_settable call out of line keeps the index's tests in the loop as
// the base has them (inlined in the unit, the loop is unswitched on the index: 821 bytes).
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
