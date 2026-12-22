/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_argumentreader00c8c290.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_type.h"

#include "tlg_hks.h"

void FUN_00c8c290(ArgumentReader00c8c290 *reader, Object016b9108 **object); /* derived name */

/* derived names: the script C function "IsSerializable" (FUN_001bd010
 * registers it through FUN_00c87e30, lea at 0x1db178): reads its first
 * argument as an object through FUN_00c8c290; with one, pushes whether
 * neither the object nor its type has bit 0 of its flags set (false for an
 * object with no type) and returns 1; else returns 0. */
int FUN_001b08b0(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (!object)
        return 0;
    pushBoolean(state, !(object->flags16 & 1) && object->type && !(object->type->flags & 1));
    return 1;
}
