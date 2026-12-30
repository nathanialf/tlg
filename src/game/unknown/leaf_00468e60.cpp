/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_holder004b6fe0.h"
#include "tlg_game_object016aa320.h"
#include "tlg_game_object016b9108.h"

#include "tlg_hks.h"

/* derived names: the script C function "Soldier_GetPlayerEscapeStatus"
 * (FUN_002212a0 registers it through FUN_00c89b70, lea at 0x2232e6): when the
 * record at +0x18 of the record at +0x50 of the object the pointer at +0x900
 * of the record at +0x38 of the object the pointer at 0x57c9390 holds is set
 * and its int at +0x5ac is not 0, passes the state and its pointer at +0x4e0
 * to FUN_00c89360 (the callee's push), pushes whether that int is 1 as a
 * boolean and returns 2 (two results); else returns 0. The C function's own
 * name is unknown; the fields' meaning is not traced. */
struct Member057c9390_38_900 { /* derived name */
    u8 unknown0[0x50];
    Holder004b6fe0 *unknown50; /* +0x50 */
};

struct Member057c9390_38 { /* derived name */
    u8 unknown0[0x900];
    Member057c9390_38_900 *unknown900; /* +0x900 */
};

struct Object057c9390 { /* derived name */
    u8 unknown0[0x38];
    Member057c9390_38 *unknown38; /* +0x38 */
};

extern Object057c9390 *D_57c9390;

int FUN_00468e60(lua_State *state) /* derived name */
{
    const SoldierTargetPlayer *target = static_cast<const SoldierTargetPlayer *>(
        D_57c9390->unknown38->unknown900->unknown50->playerTarget.get());
    if (!target)
        return 0;
    int status = target->unknown5ac;
    if (!status)
        return 0;
    FUN_00c89360(state, target->reference4e0.get());
    pushBoolean(state, status == 1);
    return 2;
}
