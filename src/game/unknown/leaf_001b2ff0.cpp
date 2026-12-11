/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_game_object016b1c18.h"
#include "tlg_game_treasure.h"

/* derived names: the script C function "SaveData_NewGame" (FUN_001bd010,
 * lea at 0x1db512): over the save record (+0x108 of the object at
 * 0x57c9390): FUN_00a17bb0 on its "GameProgress" (+0x38); its
 * "PerpetualData" (+0x30) marked ("lap" set to 1 unless already set,
 * "numGameover" and "numCaptured" cleared: one store of eight bytes at
 * 0x1b301e); the int at +0x30 of the object at 0x5827190 cleared when there
 * is one; 0x20000 bytes at +0x52000 of the buffer at +0x40 cleared; then
 * FUN_00a26540 and the save, FUN_00a26130 (as "SavePerpetual" does).
 * Returns no results. */
struct lua_State;

void FUN_00a26540(Object016b1c18 *member); /* derived name */
void FUN_00a26130(Object016b1c18 *member); /* derived name */

int FUN_001b2ff0(lua_State *) /* derived name */
{
    Object016b1c18 *data = D_57c9390->unknown108;
    data->GameProgress.get()->FUN_00a17bb0();
    Object016ce308 *counts = data->PerpetualData.get();
    if (counts->lap == 0)
        counts->lap = 1;
    counts->numGameover = 0;
    counts->numCaptured = 0;
    if (D_5827190)
        D_5827190->unknown30 = 0;
    memset(static_cast<u8 *>(data->block40.get()) + 0x52000, 0, 0x20000);
    FUN_00a26540(data);
    FUN_00a26130(data);
    return 0;
}
