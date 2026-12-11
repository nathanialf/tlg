/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b1c18.h"
#include "tlg_types.h"

/* derived names: the script C function "SaveData_FactoryReset" (FUN_001bd010
 * registers it through FUN_00c87e30, lea at 0x1db542): on the record the
 * pointer at +0x108 of the object the pointer at 0x57c9390 holds (the save
 * record, tlg_game_object016b1c18.h), resets its progress
 * (Object016ce240::FUN_00a17930) and its perpetual data
 * (Object016ce308::FUN_00a1bdd0), then passes the record to FUN_00a26540 and
 * FUN_00a26130, and returns 0 (no
 * results). The state is not read; the callees' results are not traced. The
 * C function's own name is unknown. */
struct lua_State;

struct Object057c9390 /* derived name */
{
    u8 unknown0[0x108];
    Object016b1c18 *unknown108; /* +0x108: the save record */
};

extern Object057c9390 *D_57c9390;

void FUN_00a26540(Object016b1c18 *member); /* derived name */
void FUN_00a26130(Object016b1c18 *member); /* derived name */

int FUN_001b3090(lua_State *) /* derived name */
{
    Object016b1c18 *save = D_57c9390->unknown108;
    save->GameProgress.get()->FUN_00a17930();
    save->PerpetualData.get()->FUN_00a1bdd0();
    FUN_00a26540(save);
    FUN_00a26130(save);
    return 0;
}
