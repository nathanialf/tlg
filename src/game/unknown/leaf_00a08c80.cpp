/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b1bc8.h"
#include "tlg_hks.h"

/* derived names: the script C function "RBRelocater_AllDo" ("rigid bodies
 * Do in all RBRelocateExt."; FUN_00a07af0 registers it, lea at 0xa07ba2),
 * the RBSnooper_All ones' form (leaf_00cf2ab0.cpp): with the object at
 * +0x118 of the record the pointer at 0x57c9390 holds
 * (tlg_game_object016b1bc8.h), under its mutex, FUN_00b48a80 runs on each
 * relocater of its array; no results. This unit emits the class's vtable
 * and destructors (FUN_00a07910, FUN_00a07a00) too. */
struct Object057c9390 { /* derived name */
    u8 unknown0[0x118];
    Object016b1bc8 *relocaters118; /* +0x118 */
};

extern Object057c9390 *D_57c9390;

void FUN_00b48a80(Relocater00a089f0 *relocater); /* derived name */

int FUN_00a08c80(lua_State *) /* derived name: RBRelocater_AllDo */
{
    if (D_57c9390) {
        if (Object016b1bc8 *relocaters = D_57c9390->relocaters118) {
            relocaters->lock();
            for (unsigned i = 0; i < relocaters->size(); ++i)
                FUN_00b48a80(relocaters->at(i));
            relocaters->unlock();
        }
    }
    return 0;
}
