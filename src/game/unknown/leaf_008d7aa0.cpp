/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b02e0.h"
#include "tlg_hks.h"

/* derived names: the script C function FUN_001db8b0 registers (lea at
 * 0x1de119) under the script name "MC_IsReadyAll_OnRegion": under the lock
 * of the array at +0x168 of the object the pointer at 0x581f4b8 holds,
 * whether no item of it has +0x30 set with +0x50 below zero; pushes that
 * truth and returns 1 (one result). The C function's own name is unknown. */
int FUN_008d7aa0(lua_State *state) /* derived name */
{
    D_581f4b8->items168.lock.lock();
    bool ready = true;
    for (unsigned i = 0; i < D_581f4b8->items168.size(); ++i) {
        const Item016b02e0_168 *item = D_581f4b8->items168.at(i).get();
        if (item->unknown30 != 0 && item->unknown50 < 0) {
            ready = false;
            break;
        }
    }
    D_581f4b8->items168.lock.unlock();
    pushBoolean(state, ready);
    return 1;
}
