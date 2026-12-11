/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_hks.h"
#include "tlg_game_object016b1c18.h"

struct Object057c9390 { /* derived name */
    u8 unknown0[0x108];
    Object016b1c18 *unknown108; /* +0x108: the save record */
};

extern Object057c9390 *D_57c9390;

struct Trophies00cb5f90; /* derived name: what the object at 0x5938c40 holds at +0xf68 */

struct Object05938c40 { /* derived name: the object, seen from here */
    u8 unknown0[0xf68];
    Trophies00cb5f90 *trophies; /* +0xf68 */
};

extern Object05938c40 *D_5938c40;

float FUN_00db6f40(lua_State *state, const HksObject *value);    /* derived name */
void FUN_00a1cd10(const char *name, int stage);                  /* derived name */
void FUN_00cb5f90(Trophies00cb5f90 *trophies, const char *name); /* derived name */

/* derived names: the script C function "Trophy_AchieveCondorStrokeStage"
 * (FUN_001bd010 registers it through FUN_00c87e30, lea at 0x1db602): with at
 * least one argument, the stage its number gives (truncated to an int, 0
 * when the frame is empty), when not yet stroked, is marked and handed to
 * FUN_00a1cd10 with "TROPHY_Pet_Trico_in_All_Stages", and the trophy is
 * given (FUN_00cb5f90) once the stages 2 to 17 are all marked; returns 0
 * (no results). The C function's own name is unknown. */
int FUN_001b3410(lua_State *state) /* derived name */
{
    int count = state->top - state->base;
    if (count > 0) {
        int value = 0;
        if (state->base < state->top)
            value = FUN_00db6f40(state, state->base);
        Object016ce308 *record = D_57c9390->unknown108->PerpetualData.get();
        const int bit = 1 << value;
        if (!(record->condorStrokeStages & bit)) {
            record->condorStrokeStages |= bit;
            FUN_00a1cd10("TROPHY_Pet_Trico_in_All_Stages", value);
            if (record->condorStrokeStages == 0x3fffc)
                FUN_00cb5f90(D_5938c40->trophies, "TROPHY_Pet_Trico_in_All_Stages");
        }
    }
    return 0;
}
