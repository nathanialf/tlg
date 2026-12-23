/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_argumentreader00c8c290.h"
#include "tlg_game_links002e1b30.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_soldiers00481ec0.h"
#include "tlg_hks.h"

/* derived names: the script C function "Soldier_AddDropSoldierParts"
 * (FUN_002212a0 registers it through FUN_00c89b70, lea at 0x22315a): reads
 * its first argument as an object through FUN_00c8c290 with a reader of
 * the frame (as leaf_0046bc50.cpp's); when it is of the type D_5939080
 * points to (or one derived from it) hands its name to FUN_0048acc0 with
 * the holder of the soldiers at +0x900 of the global's member at +0x38; returns 0 (no
 * results). The C function's own name is unknown. */

extern Type00503fb0 *D_5939080; /* derived name: the object's type */

void FUN_00c8c290(ArgumentReader00c8c290 *reader, Object016b9108 **object); /* derived name */
void FUN_0048acc0(Object00481ec0 *soldiers, const Name *name);              /* derived name */

int FUN_0046a770(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (object && object->isKindOf(D_5939080))
        FUN_0048acc0(D_57c9390->world38->soldiers900, &object->name);
    return 0;
}
