/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"

#include "tlg_game_slots0136efa0.h"

/* FUN_0136efa0: each slot's data cleared and its second name released, then
 * the tail cleared */
void Slots0136efa0::clear()
{
    for (int i = 0; i < 3; ++i) {
        memset(slots[i].unknown0, 0, sizeof(slots[i].unknown0));
        slots[i].name24.release();
    }
    for (int i = 0; i < 4; ++i)
        unknown78[i] = 0;
    unknown88 = 0;
}

/* FUN_0136f080: the names made empty, the set cleared, then each slot's
 * first name released */
Slots0136efa0::Slots0136efa0()
{
    clear();
    for (int i = 0; i < 3; ++i)
        slots[i].name20.release();
}

/* FUN_0136f150: the slots' names released, the last slot first, each
 * slot's second name before its first */
Slots0136efa0::~Slots0136efa0() {}
