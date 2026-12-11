/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_hks.h"
#include "tlg_game_object016b1c18.h"

/* derived names: the script C function "MSC_GetTatooLevel" (FUN_001db8b0
 * registers it through FUN_00c87e30, lea at 0x1de219, signature string
 * "MSC_GetTatooLevel()"): pushes the float at +0x50 of the record at +0x38 of
 * the record at +0x108 of the object the pointer at 0x57c9390 holds as a
 * number and returns one result. The C function's own name is unknown. */
struct Object057c9390 { /* derived name */
    u8 unknown0[0x108];
    Object016b1c18 *unknown108; /* +0x108: the save record */
};

extern Object057c9390 *D_57c9390;

int FUN_008d8ea0(lua_State *state) /* derived name */
{
    pushNumber(state, D_57c9390->unknown108->GameProgress.get()->tatooLevel);
    return 1;
}
