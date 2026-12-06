/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b9a08.h"
#include "tlg_hks.h"

/* derived names: the script C functions "RBSnooper_AllSuspend" ("rigid
 * bodies suspend in all RBSnoopExt.") and "RBSnooper_AllResume" (FUN_00cf1c10
 * registers them, lea at 0xcf1ca5 and 0xcf1cc2): with the object at +0xf78 of
 * the record the pointer at 0x5938c40 holds (tlg_game_object016b9a08.h),
 * under its mutex, each snooper of its array is suspended (FUN_00cf14d0) or
 * resumed (FUN_00cf1630); no results. This unit emits the class's vtable
 * and destructors (FUN_00cf1a30, FUN_00cf1b20) too. */
struct Object05938c40 { /* derived name */
    u8 unknown0[0xf78];
    Object016b9a08 *snoopersf78; /* +0xf78 */
};

extern Object05938c40 *D_5938c40;

int FUN_00cf2ab0(lua_State *) /* derived name: RBSnooper_AllSuspend */
{
    if (D_5938c40) {
        if (Object016b9a08 *snoopers = D_5938c40->snoopersf78) {
            snoopers->lock();
            for (unsigned i = 0; i < snoopers->size(); ++i)
                FUN_00cf14d0(snoopers->at(i));
            snoopers->unlock();
        }
    }
    return 0;
}

int FUN_00cf2b30(lua_State *) /* derived name: RBSnooper_AllResume */
{
    if (D_5938c40) {
        if (Object016b9a08 *snoopers = D_5938c40->snoopersf78) {
            snoopers->lock();
            for (unsigned i = 0; i < snoopers->size(); ++i)
                FUN_00cf1630(snoopers->at(i));
            snoopers->unlock();
        }
    }
    return 0;
}
