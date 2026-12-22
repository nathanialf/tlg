/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_argumentreader00c8c290.h"
#include "tlg_game_object016ab1d8.h"
#include "tlg_hks.h"

/* derived names: the script C function "Ai2CutPath" (FUN_002212a0 registers
 * it through FUN_00c89b70, lea at 0x22236e): reads its first argument as an
 * object through FUN_00c8c290 (as leaf_0031d9a0.cpp's); when it is of the
 * type D_57dad78 points to (Object016ab1d8's, a path, tlg_game_object016ab1d8.h), hands the path to
 * FUN_0051b380. Returns 0. */

void FUN_00c8c290(ArgumentReader00c8c290 *reader, Object016b9108 **object); /* derived name */

int FUN_00ab6850(lua_State *state) /* derived name */
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (object && object->isKindOf(D_57dad78))
        FUN_0051b380(static_cast<Object016ab1d8 *>(object));
    return 0;
}
